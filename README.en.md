# Xiaomi Electric Scooter 5 Pro

**Reverse engineering the BLE, battery management, and motor firmware, with a local emulation dashboard.**

[Français](README.md) · [How the scooter works (French)](docs/COMMENT-CA-MARCHE.md) · [Security review (French)](docs/securite.md) · [MIT license](LICENSE)

This project follows how the scooter measures, calculates, and publishes its data. It includes component reports, readable C pseudocode, REA evidence, and verification scripts that compare the models with the original ARM Thumb instructions.

[5 Pro hardware inventory (French)](docs/REVERSE-MATERIEL-5-PRO.md) · [5 Pro BLE read catalog (French)](analyse-ble/donnees-lecture-5pro.md) · [US speed profile selection (French)](docs/profil-vitesse-us.md) · [5, 5 Pro, 5 Max, and 5 Plus firmware comparison (French)](docs/COMPARAISON-SERIE-5.md)

| Component | Analysis coverage |
| --- | --- |
| **BLE AppPatch and RomPatch** | Telemetry, display, trip statistics, analog signal processing, and internal routines. [Architecture](analyse-ble/architecture-ble.md) · [Telemetry](analyse-ble/telemetrie-sortante.md) |
| **Battery management MCU** | Cell and temperature readings, charge estimation, and calculations using firmware lookup tables. [BMS image](analyse-mcu/image-principale.md) · [Measurement review](analyse-mcu/revue-fonctions-principales.md) |
| **Motor MCU** | Startup, acquisition, temperature conversion, counters, and the publication of measurements. [Motor image](analyse-mcu/image-secondaire.md) · [Telemetry](analyse-mcu/telemetrie-moteur.md) |

## Quick start

1. Install Python 3.10 or later, the [Unicorn](https://www.unicorn-engine.org/) 2 Python package, and [Zig](https://ziglang.org/). Use `zig` on your PATH or set `PRO5_ZIG` to its location.
2. Place the two firmware files listed below at the root of your clone.
3. Run the dashboard from the repository root and open its local address.

```sh
python -m dashboard.serveur
```

[Open the dashboard at 127.0.0.1:8765](http://127.0.0.1:8765/) · [Scenarios and tests](dashboard/README.md)

The dashboard compares original Thumb code with compiled C pseudocode. Its three scenarios cover trip calculations, battery cell summaries, and motor temperature curves.

### Local inputs

| File | SHA-256 |
| --- | --- |
| `xiaomi.scooter.5pro-ble-2.7.0_0015.bin` | `061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7` |
| `xiaomi.scooter.5pro-mcu-0007.bin` | `ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8` |

These binaries are local inputs. The MIT license covers original project contributions and the emulation dashboard. Third-party firmware and material remain subject to their own rights. [License text](LICENSE)

## Reverse-engineering progress

<!-- progression-reverse:debut -->
| Image | Known entries | With C | Reviewed | Compared in emulation |
| --- | ---: | ---: | ---: | ---: |
| AppPatch | 975 | 419 (43.0%) | 341 (35.0%) | 179 (18.4%) |
| RomPatch 1 | 169 | 22 (13.0%) | 24 (14.2%) | 19 (11.2%) |
| RomPatch 2 | 134 | 39 (29.1%) | 41 (30.6%) | 38 (28.4%) |
| BMS MCU | 780 | 714 (91.5%) | 238 (30.5%) | 146 (18.7%) |
| Motor MCU | 153 | 139 (90.8%) | 106 (69.3%) | 91 (59.5%) |
| **Total** | 2211 | 1333 (60.3%) | 750 (33.9%) | 473 (21.4%) |
<!-- progression-reverse:fin -->

**With C** includes raw decompiler output and rewritten models. **Reviewed** counts entries with a supporting reference. **Compared in emulation** counts entries for which at least one behavior was checked against original Thumb code. The chip ROM and an opaque RomPatch region limit measurable coverage. [Address register](suivi-reverse.tsv) · [Research history](docs/HISTORIQUE.md)

## Repository layout

```text
docs/           User guide, technical overview, security review, and research history
analyse-ble/    BLE reports, evidence, and models
analyse-mcu/    Battery and motor reports, evidence, and models
dashboard/      Emulation harness and local web interface
tools/          Repository maintenance tools
```

[BLE index](analyse-ble/README.md) · [MCU index](analyse-mcu/README.md) · [Technical overview](docs/SYNTHESE.md) · [Maintainer’s guide](docs/ARBORESCENCE.md)
