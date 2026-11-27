"use strict";

const lire = (id) => document.getElementById(id);
const canvas = lire("graphique");
const dessin = canvas.getContext("2d");
const formatNombre = new Intl.NumberFormat("fr-FR", { maximumFractionDigits: 3 });
const couleurs = { thumb: "#ffa26b", c: "#93c3ff", entree: "#b2a5df" };
const codes = { "ble-trajet": "BLE", "bms-cellules": "BMS", "moteur-thermistance": "ADC" };

let scenario;
let rapport;
let scenarios = [];
let attente;
let intervalle;
let survol = null;
let cadre;

function element(nom, texte, classe) {
  const el = document.createElement(nom);
  if (texte !== undefined) el.textContent = texte;
  if (classe) el.className = classe;
  return el;
}

function nombre(valeur, unite = "") {
  return typeof valeur === "number"
    ? formatNombre.format(valeur) + (unite ? " " + unite : "")
    : valeur == null ? "—" : String(valeur);
}

async function requete(url, options) {
  const reponse = await fetch(url, options);
  const json = await reponse.json();
  if (!reponse.ok) throw new Error(json.erreur || "Le serveur local a signalé une erreur.");
  return json;
}

function statut(texte, type = "neutral") {
  lire("statut").textContent = texte;
  lire("statut").className = "status " + type;
  lire("annonce").textContent = texte;
}

function afficherErreur(message) {
  lire("erreur").textContent = message || "";
  lire("erreur").hidden = !message;
}

function changerChamps() {
  const champs = lire("champs");
  champs.replaceChildren();
  for (const champ of scenario.champs) {
    const cadre = element("div", undefined, "field");
    const etiquette = element("label", champ.nom + (champ.unite ? " (" + champ.unite + ")" : ""));
    const saisie = element("input");
    const curseur = element("input");
    for (const entree of [saisie, curseur]) {
      entree.min = champ.min;
      entree.max = champ.max;
      entree.step = champ.pas;
      entree.value = champ.defaut;
    }
    saisie.type = "number";
    saisie.required = true;
    saisie.name = champ.id;
    saisie.id = "valeur-" + champ.id;
    etiquette.htmlFor = saisie.id;
    curseur.type = "range";
    curseur.setAttribute("aria-label", champ.nom + ", curseur");
    curseur.addEventListener("input", () => {
      saisie.value = curseur.value;
      statut("Entrées modifiées");
    });
    saisie.addEventListener("input", () => {
      if (saisie.validity.valid) curseur.value = saisie.value;
      statut("Entrées modifiées");
    });
    cadre.append(etiquette, saisie, curseur);
    if (champ.note) {
      const note = element("small", champ.note, "field-note");
      note.id = saisie.id + "-note";
      saisie.setAttribute("aria-describedby", note.id);
      cadre.append(note);
    }
    champs.append(cadre);
  }
}

function afficherScenarios() {
  const liste = lire("scenarios");
  liste.replaceChildren();
  for (const choix of scenarios) {
    const bouton = element("button", undefined, "scenario-button");
    bouton.type = "button";
    bouton.setAttribute("aria-pressed", String(choix.id === scenario?.id));
    bouton.dataset.id = choix.id;
    bouton.addEventListener("click", () => {
      if (scenario?.id !== choix.id) selectionner(choix);
    });
    const icone = element("span", codes[choix.id] || "ARM", "scenario-icon");
    icone.setAttribute("aria-hidden", "true");
    const texte = element("span");
    texte.append(element("strong", choix.nom, "scenario-name"), element("small", choix.image, "scenario-image"));
    bouton.append(icone, texte);
    liste.append(bouton);
  }
}

function selectionner(choix) {
  scenario = choix;
  for (const bouton of lire("scenarios").querySelectorAll("button")) {
    bouton.setAttribute("aria-pressed", String(bouton.dataset.id === choix.id));
  }
  lire("description").textContent = choix.description;
  lire("note-scenario").textContent = choix.note;
  lire("titre-graphique").textContent = choix.graphique.titre;
  lire("routine").textContent = "ROUTINE THUMB · " + choix.adresse;
  canvas.setAttribute("aria-label", choix.graphique.titre + ". Les données du point sélectionné sont indiquées sous le graphique.");
  changerChamps();
  effacerResultat("Calcul en cours…");
  executer();
}

function effacerResultat(message) {
  rapport = undefined;
  survol = null;
  arreterLecture();
  lire("message-graphique").hidden = false;
  lire("message-graphique").textContent = message;
  lire("legende").replaceChildren();
  lire("lecture").hidden = true;
  lire("nombre-cas").textContent = "";
  remplirMesures([]);
  lire("journal").replaceChildren(element("li", "En attente d’exécution", "muted"));
  tracer();
}

function remplirMesures(mesures) {
  const corps = lire("mesures");
  corps.replaceChildren();
  if (mesures.length === 0) {
    const cellule = element("td", "En attente d’exécution", "muted");
    cellule.colSpan = 3;
    corps.append(element("tr"));
    corps.firstChild.append(cellule);
  }
  for (const mesure of mesures) {
    const ligne = element("tr");
    const valeurs = [mesure.nom, nombre(mesure.thumb, mesure.unite), nombre(mesure.c, mesure.unite)];
    for (const valeur of valeurs) ligne.append(element("td", valeur));
    corps.append(ligne);
  }
}

function afficherRapport(resultat) {
  rapport = resultat;
  const points = resultat.graphique.x.length;
  lire("message-graphique").hidden = true;
  statut(resultat.concordant ? "Concordant" : "Écart détecté", resultat.concordant ? "good" : "bad");
  lire("nombre-cas").textContent = nombre(resultat.cas) + (resultat.cas === 1 ? " comparaison" : " comparaisons");
  remplirMesures(resultat.mesures);
  lire("journal").replaceChildren(...resultat.journal.map((message) => element("li", message)));
  lire("legende").replaceChildren();
  for (const serie of resultat.graphique.series) {
    const item = element("span");
    item.append(element("i", undefined, "swatch swatch-" + serie.moteur), element("b", serie.nom));
    lire("legende").append(item);
  }
  lire("lecture").hidden = points < 2;
  lire("point").max = points - 1;
  lire("point").value = points - 1;
  tracer();
}

async function executer() {
  if (!scenario) return;
  attente?.abort();
  arreterLecture();
  const action = new AbortController();
  attente = action;
  statut("Calcul en cours");
  afficherErreur();
  lire("executer").disabled = true;
  lire("defauts").disabled = true;
  lire("formulaire").setAttribute("aria-busy", "true");
  const valeurs = Object.fromEntries(scenario.champs.map((champ) => [
    champ.id, lire("valeur-" + champ.id).valueAsNumber,
  ]));
  for (const entree of lire("champs").querySelectorAll("input")) entree.disabled = true;
  try {
    const resultat = await requete("/api/executer", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ id: scenario.id, valeurs }),
      signal: action.signal,
    });
    if (attente === action) afficherRapport(resultat);
  } catch (erreur) {
    if (action.signal.aborted) return;
    effacerResultat("L’émulation n’a pas abouti.");
    statut("Erreur", "bad");
    afficherErreur(erreur.message);
  } finally {
    if (attente === action) {
      lire("executer").disabled = false;
      lire("defauts").disabled = false;
      for (const entree of lire("champs").querySelectorAll("input")) entree.disabled = false;
      lire("formulaire").removeAttribute("aria-busy");
    }
  }
}

function pasAxe(ecart, nombreTraits) {
  const brut = ecart / nombreTraits;
  const ordre = 10 ** Math.floor(Math.log10(brut));
  const facteur = brut / ordre;
  return (facteur <= 1 ? 1 : facteur <= 2 ? 2 : facteur <= 5 ? 5 : 10) * ordre;
}

function tracer() {
  const largeur = canvas.clientWidth;
  const hauteur = canvas.clientHeight;
  if (!largeur || !hauteur) return;
  const densite = Math.min(window.devicePixelRatio || 1, 2);
  canvas.width = Math.round(largeur * densite);
  canvas.height = Math.round(hauteur * densite);
  dessin.setTransform(densite, 0, 0, densite, 0, 0);
  dessin.clearRect(0, 0, largeur, hauteur);
  const gauche = largeur < 390 ? 53 : 66;
  const droite = largeur - 19;
  const haut = 28;
  const bas = hauteur - 54;
  const font = '12px "IBM Plex Mono", Consolas, monospace';
  dessin.font = font;
  dessin.textBaseline = "middle";

  if (!rapport) {
    cadre = null;
    dessin.strokeStyle = "#232c3d";
    for (let i = 0; i <= 5; i++) {
      trait(gauche, haut + i * (bas - haut) / 5, droite, haut + i * (bas - haut) / 5);
    }
    return;
  }

  const graph = rapport.graphique;
  const dernier = graph.x.length - 1;
  const limite = Number(lire("point").value);
  const index = Math.min(survol ?? limite, limite);
  const xMin = Math.min(...graph.x);
  const xMax = Math.max(...graph.x);
  const y = graph.series.flatMap((serie) => serie.valeurs);
  const yMin = Math.min(...y);
  const yMax = Math.max(...y);
  const pad = Math.max((yMax - yMin) * .06, .01);
  const pasY = pasAxe(yMax - yMin + 2 * pad, 4);
  const minY = yMin === 0 ? 0 : Math.floor((yMin - pad) / pasY) * pasY;
  const maxY = Math.ceil((yMax + pad) / pasY) * pasY;
  const fx = (v) => gauche + (droite - gauche) * (v - xMin) / (xMax - xMin || 1);
  const fy = (v) => bas - (bas - haut) * (v - minY) / (maxY - minY);
  cadre = { fx, gauche, droite };

  dessin.fillStyle = "#a4afc5";
  dessin.textAlign = "left";
  dessin.fillText(scenario.graphique.axe_y + (graph.unite_y ? " (" + graph.unite_y + ")" : ""), gauche, 12);
  dessin.textAlign = "right";
  for (let valeur = minY; valeur <= maxY + pasY / 20; valeur += pasY) {
    const niveau = fy(valeur);
    dessin.strokeStyle = "#2b3549";
    trait(gauche, niveau, droite, niveau);
    dessin.fillText(nombre(Number(valeur.toPrecision(10))), gauche - 8, niveau);
  }
  dessin.strokeStyle = "#3a455c";
  trait(gauche, haut, gauche, bas);
  dessin.textAlign = "center";
  const nbTraits = largeur < 430 ? 4 : 5;
  for (let graduation = 0; graduation <= nbTraits; graduation++) {
    const valeur = scenario.id === "bms-cellules"
      ? Math.round(xMin + (xMax - xMin) * graduation / nbTraits)
      : xMin + (xMax - xMin) * graduation / nbTraits;
    const abs = fx(valeur);
    dessin.fillText(nombre(valeur), abs, bas + 15);
  }
  dessin.fillText(scenario.graphique.axe_x + (graph.unite_x ? " (" + graph.unite_x + ")" : ""),
    (gauche + droite) / 2, hauteur - 13);

  const ordre = { entree: 0, thumb: 1, c: 2 };
  for (const serie of [...graph.series].sort((a, b) => ordre[a.moteur] - ordre[b.moteur])) {
    dessinerSerie(graph.x, serie, limite, fx, fy);
  }

  const abs = fx(graph.x[index]);
  dessin.strokeStyle = "#6a7692";
  dessin.setLineDash([3, 5]);
  trait(abs, haut, abs, bas);
  dessin.setLineDash([]);
  for (const serie of graph.series) {
    dessin.fillStyle = couleurs[serie.moteur];
    dessin.beginPath();
    dessin.arc(abs, fy(serie.valeurs[index]), serie.moteur === "thumb" ? 5 : 3, 0, Math.PI * 2);
    dessin.fill();
  }

  if (survol !== null || limite < dernier) etiqueterPoint(graph, index, abs, haut, largeur);
  lire("abscisse").value = nombre(graph.x[index], graph.unite_x);
  lire("point").setAttribute("aria-valuetext", descriptionPoint(graph, index));
}

function trait(x1, y1, x2, y2) {
  dessin.beginPath();
  dessin.moveTo(x1, y1);
  dessin.lineTo(x2, y2);
  dessin.stroke();
}

function dessinerSerie(x, serie, limite, fx, fy) {
  dessin.strokeStyle = couleurs[serie.moteur];
  dessin.lineWidth = serie.moteur === "thumb" ? 3 : 1.7;
  dessin.setLineDash(serie.moteur === "c" ? [5, 5] : []);
  dessin.beginPath();
  dessin.moveTo(fx(x[0]), fy(serie.valeurs[0]));
  for (let i = 1; i <= limite; i++) {
    if (scenario.id === "ble-trajet") dessin.lineTo(fx(x[i]), fy(serie.valeurs[i - 1]));
    dessin.lineTo(fx(x[i]), fy(serie.valeurs[i]));
  }
  dessin.stroke();
  dessin.lineWidth = 1;
  dessin.setLineDash([]);
}

function descriptionPoint(graph, index) {
  const valeurs = graph.series.map((s) => s.nom + " " + nombre(s.valeurs[index], graph.unite_y));
  return [nombre(graph.x[index], graph.unite_x), ...valeurs].join(", ");
}

function etiqueterPoint(graph, index, x, y, largeur) {
  const lignes = [scenario.graphique.axe_x + " · " + nombre(graph.x[index], graph.unite_x),
    ...graph.series.map((s) => s.nom + " · " + nombre(s.valeurs[index], graph.unite_y))];
  const taille = Math.max(...lignes.map((l) => dessin.measureText(l).width)) + 20;
  const gauche = Math.min(Math.max(6, x + 10), largeur - taille - 6);
  dessin.fillStyle = "#202838";
  dessin.fillRect(gauche, y + 4, taille, lignes.length * 18 + 10);
  dessin.textAlign = "left";
  dessin.fillStyle = "#f0f4fc";
  lignes.forEach((ligne, i) => dessin.fillText(ligne, gauche + 10, y + 18 + i * 18));
}

function arreterLecture() {
  clearInterval(intervalle);
  intervalle = undefined;
  lire("lire").textContent = "▶";
  lire("lire").setAttribute("aria-label", "Lire les points du graphique");
}

function basculerLecture() {
  if (!rapport) return;
  if (intervalle) {
    arreterLecture();
    return;
  }
  const point = lire("point");
  if (point.value === point.max) point.value = 0;
  survol = null;
  lire("lire").textContent = "Ⅱ";
  lire("lire").setAttribute("aria-label", "Mettre la lecture en pause");
  tracer();
  intervalle = setInterval(() => {
    point.value = Number(point.value) + 1;
    tracer();
    if (point.value === point.max) arreterLecture();
  }, Math.max(40, 3600 / Number(point.max)));
}

function afficherProgression(stats) {
  const corps = lire("progression-corps");
  corps.replaceChildren();
  let entrees = 0;
  let relues = 0;
  for (const image of stats) {
    entrees += image.entrees;
    relues += image.relues;
    const ligne = element("tr");
    const valeurs = [image.image, nombre(image.entrees), nombre(image.c), nombre(image.relues), nombre(image.comparees)];
    for (const valeur of valeurs) ligne.append(element("td", valeur));
    corps.append(ligne);
  }
  lire("total-progression").textContent =
    nombre(relues) + " / " + nombre(entrees) + " relues · " + nombre(Math.round(relues * 1000 / entrees) / 10, "%");
}

lire("formulaire").addEventListener("submit", (ev) => {
  ev.preventDefault();
  if (ev.currentTarget.reportValidity()) executer();
});
lire("defauts").addEventListener("click", () => {
  changerChamps();
  executer();
});
lire("point").addEventListener("input", () => {
  arreterLecture();
  survol = null;
  tracer();
});
lire("lire").addEventListener("click", basculerLecture);
canvas.addEventListener("pointermove", (ev) => {
  if (!rapport || !cadre || intervalle) return;
  const abscisse = ev.clientX - canvas.getBoundingClientRect().left;
  if (abscisse < cadre.gauche || abscisse > cadre.droite) return;
  const limite = Number(lire("point").value);
  let choix = 0;
  for (let i = 1; i <= limite; i++) {
    if (Math.abs(cadre.fx(rapport.graphique.x[i]) - abscisse) < Math.abs(cadre.fx(rapport.graphique.x[choix]) - abscisse)) choix = i;
  }
  if (survol !== choix) {
    survol = choix;
    tracer();
  }
});
canvas.addEventListener("pointerleave", () => {
  survol = null;
  tracer();
});
new ResizeObserver(tracer).observe(lire("chart-area"));

for (const lien of document.querySelectorAll("nav a")) {
  lien.addEventListener("click", () => {
    document.querySelector("nav .nav-active")?.classList.remove("nav-active");
    lien.classList.add("nav-active");
  });
}

requete("/api/scenarios").then((liste) => {
  scenarios = liste;
  afficherScenarios();
  if (scenarios.length) selectionner(scenarios[0]);
}).catch((erreur) => {
  lire("scenarios").replaceChildren(element("p", "Scénarios indisponibles", "loading-label"));
  statut("Erreur", "bad");
  afficherErreur(erreur.message);
});
requete("/api/progression").then(afficherProgression).catch(() => {
  lire("progression-corps").querySelector("td").textContent = "Registre indisponible";
});
