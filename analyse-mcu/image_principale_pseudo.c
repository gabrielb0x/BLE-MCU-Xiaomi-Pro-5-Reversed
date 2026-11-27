/*
 * Xiaomi 5 Pro, MCU 0007, image principale DEPRD5C.
 * Reconstruction en C de l'application DEPRD5C. Les adresses Thumb sont
 * affichées avec le bit 0 effacé. Les noms décrivent les rôles établis.
 * Les déclarations externes désignent un appel conservé à la frontière du
 * modèle. Lire le rapport pour les sources et les correspondances matérielles.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum {
    TASK_COUNT = 6,
    SERIAL_SLOTS = 3,
    SERIAL_CAPACITY = 150
};

/* == Horloge, sections critiques et ordonnanceur ======================== */

typedef void (*TaskCallback)(uintptr_t);

/* Disposition de 16 octets sur la cible ARM 32 bits. */
typedef struct {
    uint8_t state;
    uint8_t ready;
    uint8_t reserved[2];
    uint32_t deadline;
    TaskCallback callback;
    uintptr_t argument;
} Task;

enum { TASK_IDLE = 0, TASK_SCHEDULED = 1, TASK_DISPATCHED = 2 };
#define NO_DEADLINE UINT32_MAX
static const uint32_t tick_epoch_length = 0xFFC91170u; /* 0x08006C80 */

static volatile uint32_t tick;
static volatile uint32_t dispatch_poll_count;
static volatile uint32_t max_task_lateness;
static volatile Task tasks[TASK_COUNT];

extern void disable_interrupts(void);
extern void enable_interrupts(void);
static volatile uint32_t interrupt_nesting;

/* 0x08004D1C */
static void enter_irq_critical(void)
{
    if (interrupt_nesting == 0)
        disable_interrupts();
    ++interrupt_nesting;
}

/* 0x08004D34 */
static void leave_irq_critical(void)
{
    if (interrupt_nesting <= 1) {
        enable_interrupts();
        interrupt_nesting = 0;
    } else {
        --interrupt_nesting;
    }
}

/* 0x08006BE8 */
void task_table_init(void)
{
    tick = 0;
    for (size_t i = 0; i < TASK_COUNT; ++i) {
        tasks[i].state = TASK_IDLE;
        tasks[i].ready = 0;
        tasks[i].deadline = NO_DEADLINE;
    }
}

/* 0x08006BC0 */
void task_register(size_t slot, TaskCallback callback, uintptr_t argument)
{
    if (slot >= TASK_COUNT)
        return;
    enter_irq_critical();
    tasks[slot].callback = callback;
    tasks[slot].argument = argument;
    leave_irq_critical();
}

/* 0x08006C84 */
void task_schedule(size_t slot, uint32_t delay)
{
    if (slot >= TASK_COUNT)
        return;
    enter_irq_critical();
    tasks[slot].deadline = tick + delay;
    tasks[slot].state = TASK_SCHEDULED;
    tasks[slot].ready = delay == 0;
    leave_irq_critical();
}

/* 0x08013CAC → 0x08006C14 */
void systick_handler(void)
{
    ++tick;
    if (tick >= tick_epoch_length) {
        /* Recalage modulo 2^32. Une tâche déjà prête conserve ce drapeau. */
        for (size_t i = 0; i < TASK_COUNT; ++i) {
            if (tasks[i].deadline != NO_DEADLINE)
                tasks[i].deadline -= tick_epoch_length;
        }
        tick -= tick_epoch_length;
    }
    for (size_t i = 0; i < TASK_COUNT; ++i) {
        if (tasks[i].state == TASK_SCHEDULED && tasks[i].deadline <= tick)
            tasks[i].ready = 1;
    }
}

/* 0x08006CBC */
void dispatch_one_task(void)
{
    ++dispatch_poll_count;
    enter_irq_critical();
    for (size_t i = 0; i < TASK_COUNT; ++i) {
        volatile Task *task = &tasks[i];
        if (task->state != TASK_SCHEDULED || task->ready != 1)
            continue;

        uint32_t lateness = tick - task->deadline;
        if (lateness > max_task_lateness)
            max_task_lateness = lateness;
        TaskCallback callback = task->callback;
        uintptr_t argument = task->argument;
        task->deadline = NO_DEADLINE;
        task->state = TASK_DISPATCHED;
        task->ready = 0;

        if (callback != NULL) {
            leave_irq_critical();
            callback(argument);
            enter_irq_critical();
        }
        break;
    }
    leave_irq_critical();
}

extern void init_clocks_fpu_and_vector_table(void); /* 0x08013CB4 */
extern void use_initial_stack_pointer(void);        /* 0x08003148 */
extern void expand_initial_data_to_ram(uintptr_t source, uintptr_t destination,
                                       size_t size); /* 0x0800352A */
extern void clear_uninitialized_ram(uintptr_t destination, size_t size); /* 0x08018168 */
extern void init_application_defaults(void);         /* 0x080056F4 */
extern void prepare_peripheral_clocks(void);         /* 0x080050E0 */
extern void select_systick_core_clock(void);         /* 0x08013C84 avec argument 4 */
extern uint32_t read_core_frequency_hz(void);        /* Champ AHB de 0x0800E708 */
extern void write_systick_reload(uint32_t reload);
extern void set_systick_priority(uint8_t priority);
extern void clear_systick_current_value(void);
extern void start_systick_interrupt(void);           /* Contrôle à 7 */
extern void prepare_board_interfaces(void);          /* 0x0800EED0 à 0x08004A94 */
static void configure_adc_input_sequence(void);      /* 0x0800375C */
bool start_adc_and_dma(void);                        /* 0x0800378C */
extern void finish_board_setup(void);               /* 0x08009ED4 à 0x0800BA20 */
extern void feed_watchdog(void);
extern void initialize_runtime_data_and_check_spi(void); /* 0x080071D8, 0x08015C5C, 0x0800A2B8 */
void load_runtime_clock_record(void);                /* 0x0801530C */
extern void finish_application_state_init(void);     /* 0x08010DDC à 0x080128D8 */

/* 0x08005600. Horloge AHB et réarmement nominal toutes les millisecondes. */
static void configure_systick(void)
{
    select_systick_core_clock();
    uint32_t reload = read_core_frequency_hz() / 1000u - 1u;
    if (reload >= 0x01000000u)
        return;

    write_systick_reload(reload);
    set_systick_priority(0xF0u);
    clear_systick_current_value();
    start_systick_interrupt();
}

/* 0x08005034. Les appels détaillés aux pilotes restent dans les externes. */
static void init_board_peripherals(void)
{
    prepare_peripheral_clocks();
    configure_systick();
    prepare_board_interfaces();
    configure_adc_input_sequence();
    (void)start_adc_and_dma();
    finish_board_setup();
    feed_watchdog();
}

/* == Tâches d'application ============================================== */

enum { MODE_0 = 0, MODE_1 = 1, MODE_2 = 2, MODE_4 = 4 };
static volatile uint8_t application_mode;
static uint8_t periodic_phase;
static uint8_t housekeeping_io_phase;
static uint8_t housekeeping_phase;
static uint8_t slow_phase;

extern void service_uart1_driver(void); /* 0x08014C24 */
extern void service_uart3_driver(void); /* 0x08014E64 */
static void process_pending_uart1_frame(void); /* 0x08006B04 */
static void process_pending_uart3_frame(void); /* 0x08006A30 */
extern void update_fast_application_state(void); /* 0x080062B8 */

/* 0x080144C0 */
static void service_fast_application(void)
{
    if (application_mode == MODE_0 || application_mode == MODE_2 ||
        application_mode == MODE_4) {
        service_uart1_driver();
        service_uart3_driver();
        process_pending_uart1_frame();
        process_pending_uart3_frame();
    }

    if (application_mode == MODE_0 || application_mode == MODE_1)
        update_fast_application_state();
}

extern void advance_operating_state(void);      /* 0x08013DE8 */
extern void update_status_fields(void);         /* 0x08013D98 */
extern void poll_auxiliary_operations(void);    /* 0x08010658 */
static void advance_measurement_startup(void);  /* 0x08013894 */
static void update_fault_groups(void);          /* 0x080066EC */
extern void check_pending_status(void);         /* 0x0800A1B4 */
extern void sample_inputs(void);                /* 0x08003DEC */
extern void advance_gpio_state(void);           /* 0x08005DE4 */
extern void update_timed_condition(void);       /* 0x08006344 */

/* 0x08014470, appelé au début du callback toutes les dix pulsations. */
static void service_supervision(void)
{
    advance_operating_state();
    update_status_fields();
    poll_auxiliary_operations();

    if (application_mode == MODE_0 || application_mode == MODE_1) {
        advance_measurement_startup();
        update_fault_groups();
        check_pending_status();
        sample_inputs();
        advance_gpio_state();
    }

    if (application_mode == MODE_0 || application_mode == MODE_1 ||
        application_mode == MODE_2)
        update_timed_condition();
}

extern void service_14784(void);      /* Action conditionnelle, 0x08014784 */
extern void service_14798(void);      /* Appels d'application, 0x08014798 */
static void service_147E4(void);      /* Rafraîchit les mesures reçues, 0x080147E4 */
extern void service_i2c_driver(void); /* 0x080143C0 */
static void run_diagnostics_and_feed_watchdog(void); /* 0x080143D4 */
extern void service_14428(void);
extern void service_14444(void);
extern void service_housekeeping_common(void);     /* 0x0801438C */
extern void service_i2c_and_input_drivers(void);    /* 0x0801474C */
static void service_adc_dma(void);                  /* 0x0801477C */
extern void service_14500(void);
extern void service_14530(void);
static void service_1455C(void);                    /* Résume les mesures, 0x0801455C */
extern void service_14578(void);
extern void service_14598(void);
extern void service_145C8(void);
extern void service_145FC(void);
extern void service_14630(void);
extern void service_14650(void);
extern void service_14680(void);
extern void flush_pending_runtime_records(void); /* 0x080146D8 */
extern void service_14710(void);
extern void poll_runtime_storage_state(void);    /* 0x08006508 */
extern void expire_update_inactivity_timer(void); /* 0x08017FFC avec argument 0 */
extern uint8_t read_update_reception_flag(void);  /* 0x08017C7C */
static void poll_transfer_completion(void);       /* 0x08017CE0 */

/* 0x0801469C. Le mode peut changer au milieu de ce passage. */
static void service_update_clock(void)
{
    if (application_mode == MODE_0)
        poll_runtime_storage_state();
    if (application_mode == MODE_0 || application_mode == MODE_4) {
        expire_update_inactivity_timer();
        application_mode = read_update_reception_flag() == 1 ? MODE_4 : MODE_0;
        poll_transfer_completion();
    }
}

void run_fast_task(uintptr_t argument) /* 0x08014A64 */
{
    (void)argument;
    task_schedule(0, 1);
    service_fast_application();
}

void run_periodic_task(uintptr_t argument) /* 0x080149B4 */
{
    (void)argument;
    task_schedule(1, 10);
    service_supervision();

    /* Les appels vides et les lectures dont le résultat n'est pas utilisé
       par ce callback sont omis. Le numéro de phase reste celui du binaire. */
    switch (periodic_phase) {
    case 0:
        service_14784();
        service_i2c_driver();
        break;
    case 1:
        service_14798();
        run_diagnostics_and_feed_watchdog();
        break;
    case 2:
        service_14428();
        break;
    case 3:
        service_14444();
        break;
    case 4:
    case 9:
        service_147E4();
        break;
    case 5:
        service_14784();
        break;
    case 6:
        service_14798();
        break;
    case 7:
    case 8:
        break;
    default:
        periodic_phase = 0;
        break;
    }
    if (++periodic_phase > 9)
        periodic_phase = 0;
}

void run_housekeeping_task(uintptr_t argument) /* 0x080148E4 */
{
    (void)argument;
    task_schedule(3, 100);
    service_housekeeping_common();
    if (housekeeping_io_phase == 0)
        service_i2c_and_input_drivers();
    if (housekeeping_io_phase == 3)
        service_adc_dma();
    if (++housekeeping_io_phase > 4)
        housekeeping_io_phase = 0;

    switch (housekeeping_phase) {
    case 0: service_14500(); break;
    case 1: service_14530(); break;
    case 2: service_1455C(); break;
    case 3: service_14578(); break;
    case 4: service_14598(); break;
    case 5: service_145C8(); break;
    case 6: service_145FC(); break;
    case 7: service_14630(); break;
    case 8: service_14650(); break;
    case 9: break;
    default: housekeeping_phase = 0; break;
    }
    if (++housekeeping_phase > 9)
        housekeeping_phase = 0;
}

void run_slow_task(uintptr_t argument) /* 0x08014A78 */
{
    (void)argument;
    task_schedule(4, 500);
    switch (slow_phase) {
    case 0:
        service_14680();
        flush_pending_runtime_records();
        break;
    case 1:
        service_update_clock();
        service_14710();
        break;
    case 2:
        service_14680();
        break;
    case 3:
        service_update_clock();
        break;
    default:
        slow_phase = 0;
        break;
    }
    if (++slow_phase > 3)
        slow_phase = 0;
}

/* 0x0801907A, avec la table de callbacks de 0x0800BA44 */
static void firmware_main(void)
{
    task_table_init();
    task_register(0, run_fast_task, 0);
    task_register(1, run_periodic_task, 0);
    task_register(3, run_housekeeping_task, 0);
    task_register(4, run_slow_task, 0);

    task_schedule(0, 4);
    task_schedule(1, 4);
    task_schedule(3, 4);
    task_schedule(4, 4);
    init_application_defaults();
    init_board_peripherals();
    /* L'ordre suivant est celui de l'initialisation 0x08003DF4. */
    initialize_runtime_data_and_check_spi();
    load_runtime_clock_record();
    finish_application_state_init();

    for (;;)
        dispatch_one_task();
}

/* 0x0800315C → 0x08003148 → 0x080034C4 → 0x0801907A.
   Les paramètres de RAM proviennent des deux descripteurs à 0x0801AD28.
   Le descripteur de mise à zéro contient aussi une source, laissée inutilisée. */
void reset_path(void)
{
    init_clocks_fpu_and_vector_table();
    use_initial_stack_pointer();
    expand_initial_data_to_ram(0x0801AD48u, 0x20000000u, 0x0F10u);
    clear_uninitialized_ram(0x20000F10u, 0x3F30u);
    firmware_main();
}

typedef struct {
    uint16_t length;
    uint8_t bytes[SERIAL_CAPACITY];
} ReceivedFrame;

/* == Réception série par DMA ============================================ */

/* Disposition observée dans chaque file. Le point de départ de la recherche
   est le dernier emplacement consommé, avec retour de 2 vers 0. */
typedef struct {
    uint8_t occupied;
    uint8_t last_consumed;
    ReceivedFrame frames[SERIAL_SLOTS];
} SerialReceiveQueue;

static volatile SerialReceiveQueue uart1_receive_queue;
static volatile SerialReceiveQueue uart3_receive_queue;

extern bool rx_event_pending(unsigned serial);
extern void pause_rx_dma(unsigned serial);
extern uint16_t rx_dma_remaining(unsigned serial);
extern const uint8_t *rx_dma_buffer(unsigned serial);
extern void reload_and_resume_rx_dma(unsigned serial, size_t capacity);
extern void reset_rx_event_state(unsigned serial);

static uint8_t next_serial_slot(uint8_t current)
{
    uint8_t next = (uint8_t)(current + 1);
    return next < SERIAL_SLOTS ? next : 0;
}

/* 0x08014B50 et 0x08014D90, séquence commune d'IRQ réception */
static void serial_rx_handler(unsigned serial, volatile SerialReceiveQueue *queue)
{
    if (!rx_event_pending(serial))
        return;

    pause_rx_dma(serial);
    uint16_t length = SERIAL_CAPACITY - rx_dma_remaining(serial);
    if (length != 0 && (queue->occupied & 7u) != 7u) {
        uint8_t slot = queue->last_consumed;
        do {
            slot = next_serial_slot(slot);
        } while ((queue->occupied & (1u << slot)) != 0);

        const uint8_t *buffer = rx_dma_buffer(serial);
        queue->occupied |= (uint8_t)(1u << slot);
        for (uint16_t i = 0; i < length; ++i)
            queue->frames[slot].bytes[i] = buffer[i];
        queue->frames[slot].length = length;
    }

    reload_and_resume_rx_dma(serial, SERIAL_CAPACITY);
    reset_rx_event_state(serial);
}

void handle_uart1_receive(void) /* 0x08014FD0 */
{
    serial_rx_handler(1, &uart1_receive_queue);
}

void handle_uart3_receive(void) /* 0x08014FD8 */
{
    serial_rx_handler(3, &uart3_receive_queue);
}

/* 0x08014D04 et 0x08014F44, lecture d'une trame par la tâche rapide. */
static bool take_received_frame(volatile SerialReceiveQueue *queue,
                                ReceivedFrame *frame)
{
    if ((queue->occupied & 7u) == 0)
        return false;

    uint8_t slot = queue->last_consumed;
    do {
        slot = next_serial_slot(slot);
    } while ((queue->occupied & (1u << slot)) == 0);

    queue->last_consumed = slot;
    frame->length = queue->frames[slot].length;
    for (uint16_t i = 0; i < frame->length; ++i)
        frame->bytes[i] = queue->frames[slot].bytes[i];
    queue->occupied &= (uint8_t)~(1u << slot);
    return true;
}

typedef struct {
    uint8_t bytes[152];
    uint32_t length;
} SerialResponse;

extern void reset_serial_dispatch_context(void); /* 0x08006A04 */
extern bool recognize_update_frame(const ReceivedFrame *frame); /* 0x08017A60 */
extern bool process_update_frame(void);                         /* 0x08017B84 */
extern void encode_update_response(SerialResponse *response);   /* 0x08017C94 */
extern bool select_normal_protocol(const ReceivedFrame *frame); /* 0x0800C6B0 */
extern bool decode_normal_message(const ReceivedFrame *frame);
extern bool handle_normal_message(void);
extern void encode_normal_response(SerialResponse *response);
extern void submit_serial_response(const uint8_t *bytes, uint8_t length);
extern void mark_serial_response_pending(void);
extern void handle_uart3_state_frame(const ReceivedFrame *frame); /* 0x0800FF10 */

/* 0x08006A4C. Les callbacks de la famille sélectionnée ont des rôles
   distincts. Une trame reconnue par le DFU ne retourne pas vers eux. */
static void handle_uart1_frame(const ReceivedFrame *frame)
{
    SerialResponse response = {0};
    reset_serial_dispatch_context();

    if (recognize_update_frame(frame)) {
        if (!process_update_frame())
            return;
        encode_update_response(&response);
    } else {
        if (!select_normal_protocol(frame))
            return;
        if (!decode_normal_message(frame) || !handle_normal_message())
            return;
        encode_normal_response(&response);
    }

    submit_serial_response(response.bytes, (uint8_t)response.length);
    mark_serial_response_pending();
}

/* 0x08006B04 et 0x08006A30. Chaque passage retire au plus une trame. */
static void process_pending_uart1_frame(void)
{
    ReceivedFrame frame;
    reset_serial_dispatch_context();
    if (take_received_frame(&uart1_receive_queue, &frame))
        handle_uart1_frame(&frame);
}

static void process_pending_uart3_frame(void)
{
    ReceivedFrame frame;
    reset_serial_dispatch_context();
    if (take_received_frame(&uart3_receive_queue, &frame))
        handle_uart3_state_frame(&frame);
}

/* == Réception normale d'une mise à jour =============================== */

/* 0x08005BC4. Contrôle d'intégrité avec état continu. */
uint16_t crc16_update(uint16_t state, const uint8_t *data, size_t size)
{
    while (size-- != 0) {
        state ^= (uint16_t)*data++ << 8;
        for (unsigned bit = 0; bit < 8; ++bit) {
            bool carry = (state & 0x8000u) != 0;
            state = (uint16_t)(state << 1);
            if (carry)
                state ^= 0x1021u;
        }
    }
    return state;
}

/* 0x08005B82. Même opération avec état initial à zéro. */
uint16_t crc16(const uint8_t *data, size_t size)
{
    return crc16_update(0, data, size);
}

typedef enum {
    STAGING_WAITING,
    STAGING_PAGE_OK,
    STAGING_PAGE_ERROR
} StagingPageStatus;

extern bool append_transfer_data_to_staging_buffer(void);
extern bool staging_page_complete_or_final(void);
extern void prepare_staging_page_storage(void);
extern void record_source_page_crc(void);
extern bool write_and_compare_staging_page(void);
extern void reset_staging_buffers(void); /* 0x08017758 */

/*
 * 0x080139E4. Une tentative couvre programmation, relecture et comparaison.
 * La taille de page est de 2 Kio. Les deux CRC sont mémorisés pour le bilan.
 */
StagingPageStatus process_staging_block(void)
{
    if (!append_transfer_data_to_staging_buffer())
        return STAGING_PAGE_ERROR;
    if (!staging_page_complete_or_final())
        return STAGING_WAITING;
    prepare_staging_page_storage();
    record_source_page_crc();
    for (unsigned attempt = 0; attempt < 2; ++attempt) {
        if (write_and_compare_staging_page()) {
            reset_staging_buffers();
            return STAGING_PAGE_OK;
        }
    }
    return STAGING_PAGE_ERROR;
}

extern bool transfer_crc_matches_header(void);
extern bool source_and_readback_page_lists_match(void);
extern bool save_verified_transfer_metadata(void); /* 20 octets, 0x0800A0AC */
extern void extend_running_transfer_crc(void);
extern bool received_final_payload_block(void);
static void save_clock_record_to_spi(void);          /* 0x0800F878 */
extern void request_processor_reset(void);        /* 0x0800FD80 */
static volatile bool transfer_complete;
static uint8_t reboot_poll_count;

typedef enum {
    TRANSFER_FINALIZATION_FAILED = 1,
    TRANSFER_BLOCK_ACCEPTED = 2,
    TRANSFER_STORAGE_FAILED = 3,
    TRANSFER_RECORD_SAVED = 7
} TransferStatus;

static uint8_t transfer_status;

/* 0x08017DF4. Le CRC continu avance après acceptation du bloc. La
   finalisation ne s'exécute qu'après réception du dernier bloc attendu. */
void process_transfer_payload(void)
{
    transfer_status = TRANSFER_STORAGE_FAILED;
    if (process_staging_block() == STAGING_PAGE_ERROR)
        return;

    transfer_status = TRANSFER_BLOCK_ACCEPTED;
    extend_running_transfer_crc();
    if (!received_final_payload_block())
        return;

    /* Les CRC des listes sont calculés même si le CRC cumulé diverge. */
    bool page_lists_match = source_and_readback_page_lists_match();
    transfer_status = TRANSFER_FINALIZATION_FAILED;
    if (!transfer_crc_matches_header() || !page_lists_match)
        return;
    if (!save_verified_transfer_metadata())
        return;
    transfer_complete = true;
    transfer_status = TRANSFER_RECORD_SAVED;
}

/* 0x08017CE0, appelé depuis 0x0801469C */
static void poll_transfer_completion(void)
{
    if (!transfer_complete) {
        reboot_poll_count = 0;
        return;
    }
    ++reboot_poll_count;
    if (reboot_poll_count > 2) {
        save_clock_record_to_spi();
        request_processor_reset();
    }
}

/* == Acquisition et regroupement des défauts =========================== */

extern void enable_adc_input_path(void);
extern void enable_adc(void);
extern bool adc_ready(void);
extern void start_adc_calibration(void);
extern bool adc_calibration_busy(void);
extern void start_adc_conversions_for_dma(void);

/* 0x0800378C. Les délais sont des nombres d'itérations de la boucle. */
bool start_adc_and_dma(void)
{
    unsigned unsuccessful_polls = 0;
    enable_adc_input_path();
    enable_adc();
    while (!adc_ready()) {
        if (++unsuccessful_polls > 5000)
            return false;
    }

    start_adc_calibration();
    /* Le firmware réutilise le compteur de l'attente précédente. */
    while (adc_calibration_busy()) {
        if (++unsuccessful_polls > 1000)
            return false;
    }
    start_adc_conversions_for_dma();
    return true;
}

/* == Chaîne des mesures analogiques et télémétrie ======================== */

enum {
    ADC_INPUT_COUNT = 2,
    ADC_WINDOW_LENGTH = 7,
    ADC_TABLE_LAST_INDEX = 130,
    ADC_NOMINAL_REFERENCE_MV = 3300,
    ADC_RESULT_BITS = 12,
    REMOTE_CELL_COUNT = 13
};

extern const volatile uint16_t adc_dma_sample[ADC_INPUT_COUNT]; /* 0x20000B7E */
extern volatile uint8_t adc_sequence_active;                    /* 0x20000B82 */
extern volatile uint8_t measurement_availability;               /* 0x20000A72 */
extern volatile uint8_t remote_snapshot_present;                /* 0x20000A73 */
extern volatile uint8_t adc_inactive_recovery_count;             /* 0x20000A74 */
extern const volatile uint8_t fault_source_a[];                  /* 0x20000F70 */

static uint16_t adc_window[ADC_WINDOW_LENGTH]; /* 0x20001F02 */
static uint16_t last_adc_average;              /* 0x20000B84 */
static uint16_t adc_0_raw;                     /* 0x2000005C */
static uint16_t adc_1_raw;                     /* 0x2000005E */

enum {
    REMOTE_CELLS_UNAVAILABLE = 1u << 0,
    REMOTE_CURRENT_UNAVAILABLE = 1u << 1,
    REMOTE_TEMPERATURE_UNAVAILABLE = 1u << 2,
    LOCAL_ADC_UNAVAILABLE = 1u << 3
};

typedef struct {
    uintptr_t port;
    uint16_t pin;
    uint8_t adc_channel;
} AnalogInput;

/* 0x0801A8D0. Les deux entrées ont une taille de huit octets sur ARM. */
static const AnalogInput analog_inputs[ADC_INPUT_COUNT] = {
    { 0x40010800u, 2, 2 },
    { 0x40010C00u, 1, 9 }
};

extern void reset_adc_and_configure_clocks(void); /* 0x08003940 */
extern void set_analog_gpio(const AnalogInput *input); /* 0x08003858 */
extern void reset_adc_dma_channel(void);             /* 0x08006E50 */
extern void configure_two_adc_dma_transfers(uintptr_t source, uintptr_t destination);
extern void bind_adc_dma_request(void);              /* 0x08006FAC */
extern void set_adc_dma_enabled(bool enabled);       /* 0x08006F38 */
extern void set_adc_channel_rank(uint8_t channel, uint8_t rank); /* 0x080038FC */
extern void stop_adc_peripheral(void);               /* 0x080037F4 */

/* 0x08003670 */
static void configure_adc_dma(void)
{
    reset_adc_dma_channel();
    configure_two_adc_dma_transfers(0x4002084Cu, 0x20000B7Eu);
    bind_adc_dma_request();
    set_adc_dma_enabled(true);
}

/* 0x0800375C. Le binaire recommence la préparation DMA pour chaque rang. */
static void configure_adc_input_sequence(void)
{
    reset_adc_and_configure_clocks();
    for (uint8_t input = 0; input < ADC_INPUT_COUNT; ++input) {
        set_analog_gpio(&analog_inputs[input]);
        configure_adc_dma();
        set_adc_channel_rank(analog_inputs[input].adc_channel, input + 1);
    }
    adc_sequence_active = 1;
}

/* 0x080036D4, appelé par des chemins d'arrêt ou de changement d'état. */
bool stop_adc_input_sequence(void)
{
    reset_adc_and_configure_clocks();
    stop_adc_peripheral();
    for (uint8_t input = 0; input < ADC_INPUT_COUNT; ++input)
        reset_adc_dma_channel();
    adc_sequence_active = 0;
    return true;
}

/* 0x0800706A. Chaque passage compare les voisins de droite à gauche.
   Le bord droit recule à chaque passage. Avec cinq passes, les indices
   0 à 5 sont sollicités et l'ordre final peut rester partiel. */
static void compare_halfword_neighbors(uint16_t *items, uint8_t comparisons)
{
    for (uint8_t pass = 0; pass < comparisons; ++pass) {
        for (uint8_t right = comparisons - pass; right != 0; --right) {
            if (items[right] < items[right - 1]) {
                uint16_t previous = items[right - 1];
                items[right - 1] = items[right];
                items[right] = previous;
            }
        }
    }
}

/* 0x08007044. L'appelant ADC passe une plage non vide. */
static uint16_t average_halfword_slice(const uint16_t *items, uint8_t start,
                                       uint8_t count)
{
    uint32_t total = 0;
    for (uint8_t i = start; i < start + count; ++i)
        total += items[i];
    return (uint16_t)(total / count);
}

/* 0x0800370C. Sept lectures volatiles du même demi-mot DMA. Le septième
   emplacement reste en dehors des permutations et de la moyenne. */
static uint16_t sample_adc_input(uint8_t input)
{
    if (input >= ADC_INPUT_COUNT)
        return last_adc_average;
    for (size_t i = 0; i < ADC_WINDOW_LENGTH; ++i)
        adc_window[i] = adc_dma_sample[input];

    compare_halfword_neighbors(adc_window, 5);
    last_adc_average = average_halfword_slice(adc_window, 2, 3);
    return last_adc_average;
}

/* 0x08019B3C. Les 131 valeurs d'étalonnage sont suivies d'un demi-mot
   dont le rôle de donnée n'est pas établi. Le code natif peut le lire
   en terminant la recherche au dernier point. */
static const uint16_t adc_lookup_words[] = {
    3023, 3010, 2996, 2982, 2967, 2952, 2936, 2920, 2903, 2886,
    2868, 2849, 2830, 2811, 2791, 2770, 2749, 2727, 2705, 2682,
    2659, 2635, 2611, 2587, 2561, 2536, 2510, 2483, 2457, 2429,
    2402, 2374, 2346, 2317, 2288, 2259, 2229, 2199, 2169, 2139,
    2108, 2078, 2047, 2016, 1984, 1953, 1922, 1891, 1859, 1828,
    1797, 1765, 1734, 1703, 1672, 1641, 1610, 1579, 1548, 1517,
    1487, 1457, 1427, 1398, 1368, 1340, 1311, 1283, 1255, 1228,
    1201, 1175, 1148, 1123, 1097, 1073, 1048, 1024, 1001, 978,
    955, 933, 911, 890, 869, 848, 828, 808, 789, 770,
    752, 734, 716, 699, 682, 666, 650, 634, 618, 603,
    589, 574, 561, 547, 534, 521, 508, 496, 484, 472,
    460, 449, 438, 428, 417, 407, 397, 388, 379, 370,
    360, 352, 343, 335, 327, 320, 312, 304, 297, 290,
    283, 54600
};

/* 0x08014804. La forme de la courbe et l'index de sortie sont
   compatibles avec une conversion de thermistance. */
static int8_t convert_adc_millivolts(uint16_t millivolts)
{
    uint8_t low = 0;
    uint8_t high = ADC_TABLE_LAST_INDEX;
    if (millivolts > adc_lookup_words[0])
        return -31;
    if (millivolts < adc_lookup_words[ADC_TABLE_LAST_INDEX])
        return 101;

    while (low < high) {
        uint8_t middle = (low + high) / 2;
        uint16_t point = adc_lookup_words[middle];
        if (millivolts == point)
            return (int8_t)(middle - 30);
        if (millivolts < point)
            low = middle + 1;
        else
            high = middle < 2 ? 0 : middle - 1;
    }

    uint8_t nearest = (low + high) / 2;
    uint16_t point = adc_lookup_words[nearest];
    if (millivolts > point) {
        uint16_t midpoint = (adc_lookup_words[nearest - 1] + point) / 2;
        if (millivolts > midpoint)
            --nearest;
    } else {
        uint16_t midpoint = (point + adc_lookup_words[nearest + 1]) / 2;
        if (millivolts <= midpoint)
            ++nearest;
    }
    return (int8_t)(nearest - 30);
}

static uint16_t nominal_adc_millivolts(uint16_t sample)
{
    return (uint16_t)(((uint32_t)sample * ADC_NOMINAL_REFERENCE_MV) >> ADC_RESULT_BITS);
}

static volatile int8_t thermal_inputs[2];            /* 0x20000044 */
static volatile int8_t second_adc_temperature;       /* 0x20000FCF */
extern volatile int8_t adc_temperature_offset;       /* 0x200000A6 */
static volatile uint8_t adc_temperature_pending;     /* 0x20000048 */

/* 0x0800AB10 */
static void update_first_adc_reading(void)
{
    adc_0_raw = sample_adc_input(0);
    thermal_inputs[1] = (int8_t)(convert_adc_millivolts(nominal_adc_millivolts(adc_0_raw)) +
                                adc_temperature_offset);
    adc_temperature_pending = 0;
}

/* 0x0800AB58. La seconde voie est consommée dans un autre bloc d'état. */
static void update_second_adc_reading(void)
{
    adc_1_raw = sample_adc_input(1);
    second_adc_temperature = (int8_t)(convert_adc_millivolts(nominal_adc_millivolts(adc_1_raw)) +
                                      adc_temperature_offset);
}

/* 0x08003984, via 0x0801477C dans la rotation d'entretien. */
static void service_adc_dma(void)
{
    if (adc_sequence_active == 0) {
        adc_inactive_recovery_count = 0;
        measurement_availability |= LOCAL_ADC_UNAVAILABLE;
    } else if ((measurement_availability & LOCAL_ADC_UNAVAILABLE) != 0) {
        if (++adc_inactive_recovery_count > 2) {
            adc_inactive_recovery_count = 0;
            measurement_availability &= (uint8_t)~LOCAL_ADC_UNAVAILABLE;
        }
    } else {
        adc_inactive_recovery_count = 0;
    }

    if ((measurement_availability & LOCAL_ADC_UNAVAILABLE) == 0) {
        update_second_adc_reading();
        update_first_adc_reading();
    }
}

typedef struct {
    int8_t average;
    int8_t minimum;
    int8_t maximum;
    uint8_t minimum_index;
    uint8_t maximum_index;
} ThermalSummary;

static ThermalSummary thermal_summary;             /* 0x2000004A */
extern volatile ThermalSummary published_thermal_summary; /* 0x20000FC7 */
extern volatile int8_t thermal_peak;               /* 0x20000FCC */
extern volatile uint8_t thermal_status;             /* 0x20000FCD */
extern volatile uint8_t thermal_peak_count;         /* 0x20000060 */
extern volatile uint32_t dirty_record_flags;        /* 0x2000008C */

/* 0x080070B0 dans son appel observé avec deux lectures. */
static ThermalSummary summarize_thermal_inputs(void)
{
    ThermalSummary summary = {
        .minimum = thermal_inputs[0],
        .maximum = thermal_inputs[0],
        .minimum_index = 1,
        .maximum_index = 1
    };
    int32_t sum = 0;
    for (uint8_t i = 0; i < 2; ++i) {
        if (thermal_inputs[i] > summary.maximum) {
            summary.maximum = thermal_inputs[i];
            summary.maximum_index = i + 1;
        }
        if (thermal_inputs[i] < summary.minimum) {
            summary.minimum = thermal_inputs[i];
            summary.minimum_index = i + 1;
        }
        sum += thermal_inputs[i];
    }
    summary.average = (int8_t)(sum / 2);
    return summary;
}

/* 0x0801293C. Le maximum est conservé après onze observations au-dessus
   du maximum historique, tant que le bit d'inhibition est à zéro. */
static void publish_thermal_summary(void)
{
    published_thermal_summary.average = thermal_summary.average;
    published_thermal_summary.minimum = thermal_summary.minimum;
    published_thermal_summary.maximum = thermal_summary.maximum;
    published_thermal_summary.minimum_index = thermal_summary.minimum_index;
    published_thermal_summary.maximum_index = thermal_summary.maximum_index;

    if ((thermal_status & 0x40u) != 0 ||
        thermal_peak >= published_thermal_summary.maximum) {
        thermal_peak_count = 0;
        return;
    }
    if (++thermal_peak_count > 10) {
        thermal_peak = published_thermal_summary.maximum;
        dirty_record_flags |= 0x1000u;
        thermal_peak_count = 0;
    }
}

/* 0x080148C8 */
static void refresh_thermal_summary(void)
{
    thermal_summary = summarize_thermal_inputs();
    publish_thermal_summary();
}

/* 0x0801455C */
static void service_1455C(void)
{
    if (application_mode == MODE_0 || application_mode == MODE_1)
        refresh_thermal_summary();
}

typedef struct {
    /* Vue logique des champs lus dans le bloc à 0x200015F7. */
    uint16_t cell_readings[REMOTE_CELL_COUNT]; /* +0x12 à +0x2A */
    int16_t current_raw;                     /* +0x38 */
    int16_t auxiliary_temperature_raw;       /* +0x40 */
    int16_t temperature_raw;                 /* +0x48 */
} RemoteMeasurements;

extern const volatile RemoteMeasurements remote_measurements;
extern const volatile int8_t thermal_check_low;    /* 0x20000FC8 */
extern const volatile int8_t thermal_check_high;   /* 0x20000FC9 */

static uint16_t remote_cell_values[REMOTE_CELL_COUNT]; /* 0x20000F10 */
static int32_t signed_remote_current;                  /* 0x20000FBB */
static int32_t absolute_remote_current;                /* 0x20000FBF */
static int16_t remote_temperature_scaled;              /* 0x20000046 */
static int8_t remote_auxiliary_temperature;            /* 0x20000052 */

static uint32_t magnitude_s32(int32_t value)
{
    uint32_t bits = (uint32_t)value;
    return value < 0 ? 0u - bits : bits;
}

/* Le Thumb compare le résultat signé de RSB. Pour INT32_MIN la négation
   sur 32 bits conserve le motif et sa valeur signée reste négative. */
static int32_t signed_current_magnitude(int32_t current)
{
    if (current < 0 && current != INT32_MIN)
        return -current;
    return current;
}

/* 0x0800ABEC. Les champs de la dernière trame restent en place quand
   elle est indisponible, sauf les valeurs de repli observées ci-dessous. */
static void refresh_remote_measurements(void)
{
    const uint8_t source_unavailable = 1u << 2;
    if ((fault_source_a[3] & source_unavailable) != 0) {
        measurement_availability |= REMOTE_CELLS_UNAVAILABLE;
        for (size_t i = 0; i < REMOTE_CELL_COUNT; ++i)
            remote_cell_values[i] = 2500;
    } else if (remote_snapshot_present != 0) {
        measurement_availability &= (uint8_t)~REMOTE_CELLS_UNAVAILABLE;
        for (size_t i = 0; i < REMOTE_CELL_COUNT; ++i)
            remote_cell_values[i] = remote_measurements.cell_readings[i];
    }

    if ((fault_source_a[3] & source_unavailable) != 0) {
        measurement_availability |= REMOTE_CURRENT_UNAVAILABLE;
    } else {
        measurement_availability &= (uint8_t)~REMOTE_CURRENT_UNAVAILABLE;
        signed_remote_current = remote_measurements.current_raw * 10;
    }
    if (signed_current_magnitude(signed_remote_current) <= 10)
        signed_remote_current = 0;
    absolute_remote_current = (int32_t)magnitude_s32(signed_remote_current);

    if ((fault_source_a[3] & source_unavailable) != 0) {
        measurement_availability |= REMOTE_TEMPERATURE_UNAVAILABLE;
        thermal_inputs[0] = 25;
        remote_temperature_scaled = 250;
    } else if (remote_snapshot_present != 0) {
        measurement_availability &= (uint8_t)~REMOTE_TEMPERATURE_UNAVAILABLE;
        int32_t shifted = remote_measurements.temperature_raw - 2735;
        remote_temperature_scaled = (int16_t)shifted;
        thermal_inputs[0] = (int8_t)(shifted / 10);
    }
    remote_auxiliary_temperature = (int8_t)((remote_measurements.auxiliary_temperature_raw - 2735) / 10);
}

typedef struct {
    uint32_t total;
    uint16_t average;
    uint16_t minimum;
    uint16_t maximum;
    uint8_t first_minimum;  /* Les deux positions commencent à 1. */
    uint8_t first_maximum;
} CellVoltageSummary;

static uint8_t remote_current_class;                         /* 0x20000080 */
static CellVoltageSummary cell_summary;                      /* 0x20000F2C */
static volatile CellVoltageSummary published_cell_summary;   /* 0x20000F95 */

/* 0x08017588. Les codes caractérisent le signe du courant au seuil donné. */
static uint8_t classify_remote_current(int32_t current, int32_t threshold)
{
    if (signed_current_magnitude(current) < threshold)
        return 2;
    return current > 0 ? 0 : 1;
}

/* 0x08007134. L'appelant identifié fournit 13 lectures. Le premier
   parcours teste les demi-mots signés et corrige le tableau en place. */
static CellVoltageSummary summarize_cell_voltages(uint16_t cells[REMOTE_CELL_COUNT])
{
    for (size_t i = 0; i < REMOTE_CELL_COUNT; ++i) {
        if (cells[i] == 0 || cells[i] > INT16_MAX)
            cells[i] = 300;
    }

    CellVoltageSummary summary = {
        .minimum = cells[0], .maximum = cells[0],
        .first_minimum = 1, .first_maximum = 1
    };
    for (size_t i = 0; i < REMOTE_CELL_COUNT; ++i) {
        uint16_t value = cells[i];
        summary.total += value;
        if (value < summary.minimum) {
            summary.minimum = value;
            summary.first_minimum = (uint8_t)(i + 1);
        }
        if (value > summary.maximum) {
            summary.maximum = value;
            summary.first_maximum = (uint8_t)(i + 1);
        }
    }
    summary.average = (uint16_t)(summary.total / REMOTE_CELL_COUNT);
    return summary;
}

/* 0x080129C4. Le code natif écrit successivement les six champs. */
static void publish_cell_summary(void)
{
    published_cell_summary.total = cell_summary.total;
    published_cell_summary.average = cell_summary.average;
    published_cell_summary.minimum = cell_summary.minimum;
    published_cell_summary.maximum = cell_summary.maximum;
    published_cell_summary.first_minimum = cell_summary.first_minimum;
    published_cell_summary.first_maximum = cell_summary.first_maximum;
}

/* 0x08007A38 */
static void refresh_cell_summary_and_current_class(void)
{
    remote_current_class = classify_remote_current(signed_remote_current, 100);
    cell_summary = summarize_cell_voltages(remote_cell_values);
    publish_cell_summary();
}

/* 0x080147E4, phases 4 et 9 du callback à dix ticks. */
static void service_147E4(void)
{
    if (application_mode == MODE_0 || application_mode == MODE_1) {
        refresh_remote_measurements();
        refresh_cell_summary_and_current_class();
    }
}

/* 0x080064C0. Les opérandes correspondent à des champs partagés
   avec la supervision. Les unités restent à confirmer. */
static bool initial_measurements_in_range(void)
{
    return remote_snapshot_present != 0 &&
           published_cell_summary.minimum >= 2001 && published_cell_summary.maximum <= 4499 &&
           thermal_check_low >= -39 && thermal_check_high <= 99;
}

/* Les noms d'étape suivent les transitions. Le contrôle de démarrage
   utilise les extrêmes de cellule et les deux bornes thermiques publiées. */
enum {
    MEASUREMENT_INITIALIZE = 0,
    MEASUREMENT_CHECK = 1,
    MEASUREMENT_SETTLE = 2,
    MEASUREMENT_APPLY = 3,
    MEASUREMENT_DONE = 4
};

static uint8_t measurement_stage;
static uint16_t measurement_wait;
static uint8_t measurement_failed_checks;
static volatile uint8_t restart_measurement_startup;
static volatile uint8_t measurement_startup_complete;
static volatile uint8_t measurement_check_failed;

extern void reset_measurement_context(void);      /* 0x08010C70 */
extern void restore_initial_measurement_data(void); /* 0x08011038, résultat ignoré ici */
static bool initial_measurements_in_range(void);   /* 0x080064C0 */
extern void apply_initial_measurement_state(void); /* 0x08008FC0 */

/* 0x08013894, progression suspendue si le mode ne permet pas son appel. */
static void advance_measurement_startup(void)
{
    if (restart_measurement_startup == 1) {
        restart_measurement_startup = 0;
        measurement_stage = MEASUREMENT_INITIALIZE;
        measurement_startup_complete = 0;
    }

    switch (measurement_stage) {
    case MEASUREMENT_INITIALIZE:
        reset_measurement_context();
        restore_initial_measurement_data();
        measurement_stage = MEASUREMENT_CHECK;
        break;
    case MEASUREMENT_CHECK:
        if (++measurement_wait > 50) {
            measurement_wait = 0;
            if (initial_measurements_in_range()) {
                measurement_failed_checks = 0;
                measurement_check_failed = 0;
                measurement_stage = MEASUREMENT_SETTLE;
            } else if (++measurement_failed_checks > 9) {
                measurement_failed_checks = 0;
                measurement_check_failed = 1;
                measurement_stage = MEASUREMENT_APPLY;
            }
        }
        break;
    case MEASUREMENT_SETTLE:
        if (++measurement_wait > 100) {
            measurement_wait = 0;
            measurement_stage = MEASUREMENT_APPLY;
        }
        break;
    case MEASUREMENT_APPLY:
        apply_initial_measurement_state();
        measurement_stage = MEASUREMENT_DONE;
        break;
    case MEASUREMENT_DONE:
        measurement_startup_complete = 1;
        break;
    default:
        measurement_stage = MEASUREMENT_INITIALIZE;
        break;
    }
}

/* Les quatre blocs RAM d'entrée du 0x080066EC. Les lettres identifient
   les blocs en l'absence d'un lien établi avec des composants physiques. */
extern const volatile uint8_t fault_source_b[]; /* 0x20000F95 */
extern const volatile uint8_t fault_source_c[]; /* 0x20000FC7 */
extern const volatile uint8_t fault_source_d[]; /* 0x20000FBB */
static volatile bool fault_group_1;
static volatile bool fault_group_2;
static volatile bool fault_group_3;
static volatile bool any_fault_group;
static volatile bool reduced_group_1;
static volatile bool groups_2_3_or_extra_flag;

/*
 * 0x080066EC. Groupes de bits transcrits après recoupement des masques et
 * des décalages. Les champs sont relus dans l'ordre des six sorties.
 */
static void update_fault_groups(void)
{
    fault_group_1 = (fault_source_a[2] & 0x0F) != 0 ||
                    (fault_source_b[12] & 0x80) != 0 ||
                    (fault_source_c[9] & 0x0A) != 0 ||
                    (fault_source_c[6] & 0x40) != 0 ||
                    (fault_source_a[3] & 0x04) != 0;

    fault_group_2 = (fault_source_b[12] & 0x58) != 0 ||
                    (fault_source_d[8] & 0x78) != 0 ||
                    (fault_source_c[6] & 0x28) != 0;

    fault_group_3 = (fault_source_b[12] & 0x01) != 0 ||
                    (fault_source_b[23] & 0x01) != 0 ||
                    (fault_source_b[12] & 0x02) != 0 ||
                    (fault_source_d[8] & 0x03) != 0 ||
                    (fault_source_c[6] & 0x03) != 0;

    any_fault_group = fault_group_1 || fault_group_2 || fault_group_3;
    reduced_group_1 = (fault_source_a[2] & 0x0F) != 0 ||
                      (fault_source_b[12] & 0x80) != 0 ||
                      (fault_source_c[9] & 0x08) != 0 ||
                      (fault_source_c[6] & 0x40) != 0 ||
                      (fault_source_a[3] & 0x04) != 0;
    groups_2_3_or_extra_flag = (fault_source_c[9] & 0x02) != 0 ||
                               fault_group_3 || fault_group_2;
}

/* == Conditions de diagnostic sur des instantanés ===================== */

/*
 * Les vues suivantes modélisent les transitions natives avec des paramètres
 * d'entrée et un état local. Elles décrivent la comparaison et l'ordre de
 * mise à jour. Les adresses d'origine et les appels figurent dans le rapport.
 */
typedef struct {
    uint8_t flags;
    uint16_t detect_count;
    uint16_t release_count;
} DiagnosticState;

typedef struct {
    int8_t detect;
    int8_t release;
    uint16_t detect_samples;
    uint16_t release_samples;
} ThermalDiagnosticLimits;

static bool condition_held(uint16_t *count, bool condition, uint16_t required)
{
    if (condition && ++*count < required)
        return false;
    *count = 0;
    return condition;
}

/* 0x08011290. Une fois levé, l'indicateur reste hors de ce chemin. */
void diagnose_condition_bit_2(DiagnosticState *state, uint8_t protections,
                              uint8_t operating_flag, uint32_t magnitude,
                              uint8_t auxiliary_ready)
{
    const uint8_t mask = 1u << 2;
    if ((state->flags & mask) != 0)
        return;
    bool detected = (protections & 2u) == 0 && operating_flag == 0 &&
                    magnitude >= 1000 && auxiliary_ready == 1;
    if (condition_held(&state->detect_count, detected, 300))
        state->flags |= mask;
}

/* 0x08011304. Le deuxième indicateur a sa propre condition et son compteur. */
void diagnose_condition_bit_3(DiagnosticState *state, uint8_t protections,
                              uint8_t operating_flag, uint32_t magnitude)
{
    const uint8_t mask = 1u << 3;
    if ((state->flags & mask) != 0)
        return;
    bool detected = (protections & 1u) == 0 && operating_flag == 1 && magnitude >= 1000;
    if (condition_held(&state->detect_count, detected, 300))
        state->flags |= mask;
}

static bool thermal_outside_nominal_range(int8_t value)
{
    return value < -30 || value > 100;
}

static void diagnose_thermal_range(DiagnosticState *state, uint8_t mask,
                                   bool thermal_outside)
{
    if ((state->flags & mask) != 0) {
        if (condition_held(&state->release_count, !thermal_outside, 50))
            state->flags &= (uint8_t)~mask;
    } else if (condition_held(&state->detect_count, thermal_outside, 50)) {
        state->flags |= mask;
    }
}

/* 0x0801136C. Température publiée par la deuxième voie ADC. */
void diagnose_second_adc_range(DiagnosticState *state, int8_t measurement)
{
    diagnose_thermal_range(state, 1u << 3, thermal_outside_nominal_range(measurement));
}

/* 0x080115C4. Entrées du résumé thermique. */
void diagnose_thermal_pair_range(DiagnosticState *state, int8_t first, int8_t second)
{
    bool out_of_range = thermal_outside_nominal_range(first) ||
                        thermal_outside_nominal_range(second);
    diagnose_thermal_range(state, 1u << 6, out_of_range);
}

/* 0x080123B8. Évalue l'effacement après la détection dans le même appel. */
void diagnose_high_thermal_peak(DiagnosticState *state, int8_t maximum,
                                ThermalDiagnosticLimits limits)
{
    const uint8_t mask = 1u << 3;
    bool detected = (state->flags & mask) == 0 && maximum >= limits.detect;
    if (condition_held(&state->detect_count, detected, limits.detect_samples))
        state->flags |= mask;
    if ((state->flags & mask) != 0 &&
        condition_held(&state->release_count, maximum <= limits.release, limits.release_samples))
        state->flags &= (uint8_t)~mask;
}

/* 0x08012524. Deux phases exclusives, avec son propre profil de seuils. */
void diagnose_second_adc_threshold(DiagnosticState *state, int8_t value,
                                   ThermalDiagnosticLimits limits)
{
    const uint8_t mask = 1u << 1;
    if ((state->flags & mask) != 0) {
        if (condition_held(&state->release_count, value <= limits.release, limits.release_samples))
            state->flags &= (uint8_t)~mask;
    } else if (condition_held(&state->detect_count, value >= limits.detect, limits.detect_samples)) {
        state->flags |= mask;
    }
}

/* 0x080169A4. L'écart signé n'est pas tronqué à huit bits. */
void diagnose_thermal_difference(DiagnosticState *state, int8_t minimum,
                                 int8_t maximum, ThermalDiagnosticLimits limits)
{
    const uint8_t mask = 1u << 2;
    int16_t difference = (int16_t)maximum - minimum;
    if ((state->flags & mask) != 0) {
        if (condition_held(&state->release_count, difference <= limits.release, limits.release_samples))
            state->flags &= (uint8_t)~mask;
    } else if (condition_held(&state->detect_count, difference >= limits.detect, limits.detect_samples)) {
        state->flags |= mask;
    }
}

/* 0x08016D58. Seuil haut pour la deuxième voie ADC. */
void diagnose_high_second_adc_temperature(DiagnosticState *state, int8_t value,
                                          ThermalDiagnosticLimits limits)
{
    const uint8_t mask = 1u;
    if ((state->flags & mask) != 0) {
        if (condition_held(&state->release_count, value <= limits.release, limits.release_samples))
            state->flags &= (uint8_t)~mask;
    } else if (condition_held(&state->detect_count, value >= limits.detect, limits.detect_samples)) {
        state->flags |= mask;
    }
}

extern void service_diagnostic_input_flags(void);  /* 0x0800B482 */
extern void service_diagnostic_recovery(void);     /* 0x08003ABC */
extern void evaluate_diagnostic_family_16xxxx(void); /* 0x080139C4 */
extern void evaluate_diagnostic_family_11xxxx(void); /* 0x08013998 */
extern void evaluate_diagnostic_family_basic(void);  /* 0x08013978 */

/* 0x080143D4. Les trois familles sont exécutées avant le watchdog. */
static void run_diagnostics_and_feed_watchdog(void)
{
    if (application_mode == MODE_0 || application_mode == MODE_1) {
        service_diagnostic_input_flags();
        service_diagnostic_recovery();
        evaluate_diagnostic_family_16xxxx();
        evaluate_diagnostic_family_11xxxx();
        evaluate_diagnostic_family_basic();
    }
    if (application_mode == MODE_0 || application_mode == MODE_1 ||
        application_mode == MODE_2 || application_mode == MODE_4)
        feed_watchdog();
}

/* == Arithmétique des mesures ========================================== */

/* 0x08018222. L'appelant fournit un dénominateur non nul. Les quotients
   de demi-entier sont arrondis vers la magnitude supérieure. */
static int32_t rounded_division(int32_t numerator, int32_t denominator)
{
    uint32_t absolute_numerator = magnitude_s32(numerator);
    uint32_t absolute_denominator = magnitude_s32(denominator);
    uint32_t quotient = absolute_numerator / absolute_denominator;
    uint32_t remainder = absolute_numerator % absolute_denominator;
    if (2u * remainder >= absolute_denominator)
        ++quotient;
    return (int32_t)((numerator < 0) != (denominator < 0) ? 0u - quotient : quotient);
}

/* 0x080182CE. Le cas de dénominateur zéro est traité dans cette variante. */
int32_t rounded_division_or_signed_limit(int32_t numerator, int32_t denominator)
{
    if (denominator == 0)
        return numerator < 0 ? INT32_MIN : INT32_MAX;
    return rounded_division(numerator, denominator);
}

/* 0x08018328. Division sans arrondi et résultat saturé à la largeur signée. */
static int32_t saturated_truncating_division(int32_t numerator, int32_t denominator)
{
    if (denominator == 0)
        return numerator < 0 ? INT32_MIN : INT32_MAX;

    uint32_t quotient = magnitude_s32(numerator) / magnitude_s32(denominator);
    if ((numerator < 0) != (denominator < 0))
        return quotient > INT32_MAX ? INT32_MIN : -(int32_t)quotient;
    return quotient > INT32_MAX ? INT32_MAX : (int32_t)quotient;
}

/* 0x08008618. Champs applicatifs d'intégration et bloc publié en RAM.
   L'ordre des champs du modèle ne représente pas celui de la mémoire native. */
typedef struct {
    int32_t net;
    int32_t net_remainder;
    int32_t positive_remainder;
    int32_t negative_remainder;
    uint32_t positive_total;
    uint32_t negative_total;
    uint8_t discard_previous_net;
} CurrentIntegrationState;

typedef struct {
    uint16_t reference_ratio;
    volatile uint8_t ready;
    int32_t quarter_current;
    uint32_t positive_total;
    uint32_t negative_total;
    int32_t normalized_net;
} CurrentIntegrationSnapshot;

/* Le calcul Thumb garde le mot de poids faible et le compare comme signé. */
static int32_t signed_word(uint32_t value)
{
    return value <= INT32_MAX ? (int32_t)value : -1 - (int32_t)(UINT32_MAX - value);
}

enum { CURRENT_INTEGRATION_QUANTUM = 3600000 };

static uint32_t integrate_current_direction(uint32_t previous, int32_t *remainder,
                                             uint32_t increment)
{
    int32_t sum = signed_word((uint32_t)*remainder + increment);
    int32_t quanta = 0;
    if (sum >= CURRENT_INTEGRATION_QUANTUM)
        quanta = sum / CURRENT_INTEGRATION_QUANTUM;
    *remainder = sum - quanta * CURRENT_INTEGRATION_QUANTUM;
    uint32_t total = previous + (uint32_t)quanta;
    return total >= UINT32_C(0xFFFFFFFD) ? 0u : total;
}

/* 0x0800AF24 actualise le miroir de la mesure à chaque lecture. */
static int32_t read_current_mirror(const volatile int32_t *source, volatile int32_t *mirror)
{
    *mirror = *source;
    return *mirror;
}

void integrate_battery_current(CurrentIntegrationState *state,
                               CurrentIntegrationSnapshot *snapshot,
                               const volatile int32_t *source,
                               volatile int32_t *mirror)
{
    snapshot->ready = 0;
    bool negative = read_current_mirror(source, mirror) < 0;
    int32_t check = read_current_mirror(source, mirror);
    if (negative)
        check = signed_word(0u - (uint32_t)check);
    int32_t current = check < 500000 ? read_current_mirror(source, mirror) : 0;
    int32_t sum = signed_word((uint32_t)state->net_remainder + (uint32_t)current * 10u);
    int32_t quanta = sum / CURRENT_INTEGRATION_QUANTUM;
    int32_t previous = state->discard_previous_net ? 0 : state->net;
    int32_t net = signed_word((uint32_t)previous + (uint32_t)quanta);

    int32_t ratio = snapshot->reference_ratio;
    if (ratio < 3000)
        ratio = 3000;
    if (ratio > 10000)
        ratio = 10000;
    int32_t divisor = rounded_division(ratio * 9772, 10000);
    snapshot->normalized_net = rounded_division(signed_word((uint32_t)net * 10000u), divisor);
    state->net_remainder = sum % CURRENT_INTEGRATION_QUANTUM;

    uint32_t increment = magnitude_s32(current) * 10u;
    snapshot->positive_total = integrate_current_direction(
        state->positive_total, &state->positive_remainder, current > 0 ? increment : 0u
    );
    snapshot->negative_total = integrate_current_direction(
        state->negative_total, &state->negative_remainder, current < 0 ? increment : 0u
    );
    snapshot->quarter_current = rounded_division(current, 4);
    state->discard_previous_net = net < -150000 || net > 150000;
    state->net = net;
    state->positive_total = snapshot->positive_total;
    state->negative_total = snapshot->negative_total;
    snapshot->ready = 1;
}

typedef void (*CurrentIntegrationTask)(void *context);

/* 0x08010658. Toutes les phases admissibles exécutent l'intégration
   avant une éventuelle tâche complémentaire. */
void service_battery_current(uint8_t mode, uint8_t enabled, uint8_t *phase,
                             CurrentIntegrationTask integrate,
                             const CurrentIntegrationTask tasks[6], void *context)
{
    if (mode > 2 || enabled != 1)
        return;
    integrate(context);
    if (*phase < 6)
        tasks[*phase](context);
    else if (*phase >= 10)
        *phase = 0;
    if (++*phase >= 10)
        *phase = 0;
}

/* 0x08010160 -> 0x08018880. Les sept noeuds de cette table sont signés.
   La fraction Q31 et le produit tronquent séparément. */
int32_t battery_temperature_reference(int32_t temperature)
{
    static const int16_t x[7] = {-10, -5, 0, 10, 25, 40, 50};
    static const int32_t y[7] = {1879, 1909, 2037, 2323, 2443, 2551, 2622};
    if (temperature <= x[0])
        return y[0];
    if (temperature >= x[6])
        return y[6];

    unsigned upper = 1;
    while (temperature >= x[upper])
        ++upper;
    unsigned lower = upper - 1;
    uint64_t numerator = (uint64_t)(temperature - x[lower]) << 31;
    uint32_t fraction = (uint32_t)(numerator / (uint32_t)(x[upper] - x[lower]));
    uint32_t delta = (uint32_t)(y[upper] - y[lower]);
    return y[lower] + (int32_t)(((uint64_t)fraction * delta) >> 31);
}

static int16_t adjust_battery_estimate(int32_t prior, int32_t reference)
{
    int32_t relative = signed_word(10000u - (uint32_t)prior);
    int32_t deduction = rounded_division(signed_word((uint32_t)relative * 2443u), 10000);
    int32_t numerator = signed_word(((uint32_t)reference - (uint32_t)deduction) * 10000u);
    int32_t estimate = rounded_division(numerator, reference);
    if (estimate > 10000)
        return 10000;
    if (estimate < -10000)
        return -10000;
    return (int16_t)estimate;
}

/* 0x0801017C. Le chemin utilisé depuis l'estimation par tension. */
int16_t estimate_battery_at_temperature(int32_t prior, int32_t temperature)
{
    return adjust_battery_estimate(prior, battery_temperature_reference(temperature));
}

/* 0x0800999C. La phase 2 lit le minimum thermique publié et une estimation
   signée en RAM. Elle reporte le résultat dans un champ distinct. */
void publish_temperature_adjusted_battery(int8_t thermal_minimum, int16_t previous_estimate,
                                          volatile uint8_t *in_progress,
                                          int16_t *temperature_mirror, int16_t *published)
{
    *in_progress = 1;
    *temperature_mirror = thermal_minimum;
    int32_t reference = battery_temperature_reference(*temperature_mirror);
    *in_progress = 0;
    *published = adjust_battery_estimate(previous_estimate, reference);
}

/* 0x08018AA2. Interpolation pour les tables d'abscisses croissantes
   observées. La fraction est entière sur 16 bits avec point terminal
   représenté par 65536. */
static int16_t evaluate_piecewise_linear(int32_t input, const uint16_t *x,
                                         const int16_t *y, uint16_t last)
{
    uint16_t low = 0;
    uint16_t high = last;
    uint32_t fraction = 0;
    if (input > x[0]) {
        if (input >= x[last]) {
            low = last - 1;
            fraction = 65536;
        } else {
            while (high - low > 1) {
                uint16_t middle = (low + high) / 2;
                if (input < x[middle])
                    high = middle;
                else
                    low = middle;
            }
            fraction = ((uint32_t)(input - x[low]) << 16) / (x[low + 1] - x[low]);
        }
    }

    /* Le résultat natif conserve les 16 bits de poids faible du calcul. */
    uint32_t delta = (uint32_t)((int32_t)y[low + 1] - y[low]);
    uint16_t adjustment = (uint16_t)((fraction * delta) >> 16);
    return (int16_t)((uint16_t)y[low] + adjustment);
}

/* Table observée pour 0x080103EC. Les valeurs de sortie sont compatibles
   avec une estimation d'état de charge exprimée sur une échelle 0–10000. */
static const uint16_t cell_estimate_knots_input[] = {
    3412, 3446, 3474, 3517, 3550, 3577, 3594, 3607, 3620, 3634, 3650,
    3673, 3713, 3746, 3780, 3819, 3862, 3908, 3955, 4004, 4055, 4111
}; /* 0x0801A036 */

static const int16_t cell_estimate_knots_output[] = {
    -240, 0, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500,
    5000, 5500, 6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500, 10000
}; /* 0x08019FAC */

/* 0x080103EC */
void estimate_cell_scale(int32_t measurement, int16_t *estimate)
{
    *estimate = evaluate_piecewise_linear(measurement, cell_estimate_knots_input,
                                          cell_estimate_knots_output, 21);
}

/* 0x0801036C. Combine deux résultats de la table dans 0x080083B8 et
   0x08008FC0. Les appelants étendent des demi-mots signés. */
void combine_cell_estimates(int16_t first, int16_t second, int16_t *combined)
{
    int32_t lower = first < second ? first : second;
    int32_t upper = first < second ? second : first;
    if (upper - lower >= 10000) {
        *combined = 0;
        return;
    }
    if (upper > 10000 || lower < 0) {
        *combined = (int16_t)(upper > 10000 ? upper : lower);
        return;
    }

    int32_t estimate = saturated_truncating_division(lower * 10000,
                                                     10000 - upper + lower);
    if (estimate > INT16_MAX)
        estimate = INT16_MAX;
    if (estimate < INT16_MIN)
        estimate = INT16_MIN;
    *combined = (int16_t)estimate;
}

/* == Données d'horloge persistantes ==================================== */

/* L'ordre des champs est l'ordre des octets sur la flash SPI. */
typedef struct {
    uint8_t second;
    uint8_t minute;
    uint8_t hour;
    uint8_t day;
    uint8_t month;
    uint8_t year;
    uint8_t weekday;
    uint8_t crc8;
} ClockRecord;

extern uint32_t read_rtc_date_register(void); /* 0x40002804 */
extern uint32_t read_rtc_time_register(void); /* 0x40002800 */
extern bool apply_rtc_date(const uint8_t date_fields[4]); /* 0x0800ED80 */
extern void apply_rtc_time(const uint8_t time_fields[4]); /* 0x0800EA3C */
extern bool read_clock_record_copy(unsigned copy, ClockRecord *record);
extern void erase_clock_record_copy(unsigned copy);
extern bool write_clock_record_copy(unsigned copy, const ClockRecord *record);
extern void spin_for_clock_storage(unsigned count);

/* 0x0800E9A8 */
static uint8_t unpack_bcd(uint32_t packed)
{
    return (uint8_t)((packed >> 4) * 10 + (packed & 0xFu));
}

/* 0x0800AA90, avec 0x0800EC1C (date) puis 0x0800ECBC (heure). */
static ClockRecord capture_clock_record(void)
{
    uint32_t date = read_rtc_date_register();
    uint32_t time = read_rtc_time_register();
    return (ClockRecord) {
        .second = unpack_bcd(time & 0x7Fu),
        .minute = unpack_bcd((time >> 8) & 0x7Fu),
        .hour = unpack_bcd((time >> 16) & 0x3Fu),
        .day = unpack_bcd(date & 0x3Fu),
        .month = unpack_bcd((date >> 8) & 0x1Fu),
        .year = unpack_bcd((date >> 16) & 0xFFu),
        .weekday = (uint8_t)((date >> 13) & 7u),
        .crc8 = 0
    };
}

/* 0x0800A7F8, CRC sur les sept octets qui précèdent le champ de contrôle. */
static uint8_t clock_record_crc8(const ClockRecord *record)
{
    const uint8_t *bytes = (const uint8_t *)record;
    uint8_t crc = 0;
    for (size_t i = 0; i < offsetof(ClockRecord, crc8); ++i) {
        crc ^= bytes[i];
        for (unsigned bit = 0; bit < 8; ++bit) {
            uint8_t shift = (uint8_t)(crc << 1);
            crc = (crc & 0x80u) != 0 ? (uint8_t)(shift ^ 0x2Fu) : shift;
        }
    }
    return crc;
}

/* 0x08012A5C. L'heure est appliquée après succès de la restauration de date. */
static void apply_clock_record(const ClockRecord *record)
{
    uint8_t date[4] = { record->weekday, record->month, record->day, record->year };
    if (apply_rtc_date(date)) {
        uint8_t time[4] = { record->hour, record->minute, record->second, 0x40 };
        apply_rtc_time(time);
    }
}

/* 0x0801530C. La copie de secours est consultée après une erreur de lecture
   ou de CRC. Le délai est une attente active du firmware. */
void load_runtime_clock_record(void)
{
    ClockRecord record;
    bool valid = read_clock_record_copy(0, &record) &&
                 clock_record_crc8(&record) == record.crc8;
    if (!valid) {
        spin_for_clock_storage(100);
        valid = read_clock_record_copy(1, &record) &&
                clock_record_crc8(&record) == record.crc8;
    }
    if (valid)
        apply_clock_record(&record);
}

/* 0x0800F878. Les deux copies sont effacées avant le premier essai
   d'écriture. Chaque copie peut faire l'objet de trois tentatives. */
static void save_clock_record_to_spi(void)
{
    ClockRecord record = capture_clock_record();
    record.crc8 = clock_record_crc8(&record);

    for (unsigned copy = 0; copy < 2; ++copy) {
        erase_clock_record_copy(copy);
        spin_for_clock_storage(1000);
    }
    for (unsigned copy = 0; copy < 2; ++copy) {
        for (unsigned attempt = 0; attempt < 3; ++attempt) {
            spin_for_clock_storage(1000);
            if (write_clock_record_copy(copy, &record))
                break;
        }
    }
}
