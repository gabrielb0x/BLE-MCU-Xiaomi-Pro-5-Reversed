"""Servir le banc d'émulation sur la boucle locale."""

import argparse
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
from threading import Lock

from actualiser_progression import charger_progression
from dashboard.emulation import catalogue, executer


STATIQUE = Path(__file__).resolve().parent / "public"
ASSETS = {
    "/": ("index.html", "text/html"),
    "/app.js": ("app.js", "text/javascript"),
    "/styles.css": ("styles.css", "text/css"),
}
LIMITE_JSON = 4096
VERROU_EMULATION = Lock()


def progression():
    return [
        {"image": image, "entrees": entrees, "c": avec_c, "relues": relues, "comparees": comparees}
        for image, entrees, avec_c, relues, comparees in charger_progression()
    ]


class Dashboard(BaseHTTPRequestHandler):
    def _envoyer(self, statut, type_contenu, contenu):
        self.send_response(statut)
        self.send_header("Content-Type", f"{type_contenu}; charset=utf-8")
        self.send_header("Content-Length", str(len(contenu)))
        self.send_header("Content-Security-Policy", "default-src 'self'; object-src 'none'; frame-ancestors 'none'")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(contenu)

    def _json(self, contenu, statut=HTTPStatus.OK):
        donnees = json.dumps(contenu, ensure_ascii=False, allow_nan=False).encode("utf-8")
        self._envoyer(statut, "application/json", donnees)

    def _local(self):
        port = self.server.server_port
        hosts = {f"localhost:{port}", f"127.0.0.1:{port}"}
        return self.headers.get("Host") in hosts

    def do_GET(self):
        if not self._local():
            self._json({"erreur": "Origine locale requise."}, HTTPStatus.FORBIDDEN)
            return
        if self.path in ASSETS:
            fichier, type_contenu = ASSETS[self.path]
            self._envoyer(HTTPStatus.OK, type_contenu, (STATIQUE / fichier).read_bytes())
        elif self.path == "/api/scenarios":
            self._json(catalogue())
        elif self.path == "/api/progression":
            try:
                self._json(progression())
            except (OSError, ValueError):
                self._json({"erreur": "Le registre de progression est indisponible."}, HTTPStatus.SERVICE_UNAVAILABLE)
        else:
            self._json({"erreur": "Page introuvable."}, HTTPStatus.NOT_FOUND)

    def do_POST(self):
        host = self.headers.get("Host")
        if not self._local() or self.headers.get("Origin") not in (None, f"http://{host}"):
            self._json({"erreur": "Origine locale requise."}, HTTPStatus.FORBIDDEN)
            return
        if self.path != "/api/executer":
            self._json({"erreur": "Page introuvable."}, HTTPStatus.NOT_FOUND)
            return
        if self.headers.get_content_type() != "application/json":
            self._json({"erreur": "Corps JSON attendu."}, HTTPStatus.UNSUPPORTED_MEDIA_TYPE)
            return
        try:
            longueur = int(self.headers.get("Content-Length", "0"))
            if not 0 < longueur <= LIMITE_JSON:
                raise ValueError("Corps de la requête hors limites.")
            contenu = json.loads(self.rfile.read(longueur).decode("utf-8"))
            if not isinstance(contenu, dict) or set(contenu) != {"id", "valeurs"}:
                raise ValueError("La requête doit contenir un identifiant et les valeurs du scénario.")
            if not isinstance(contenu["id"], str) or not isinstance(contenu["valeurs"], dict):
                raise ValueError("Identifiant ou valeurs invalides.")
            with VERROU_EMULATION:
                rapport = executer(contenu["id"], contenu["valeurs"])
            self._json(rapport)
        except (UnicodeDecodeError, json.JSONDecodeError):
            self._json({"erreur": "Corps JSON invalide."}, HTTPStatus.BAD_REQUEST)
        except ValueError as erreur:
            self._json({"erreur": str(erreur)}, HTTPStatus.BAD_REQUEST)
        except RuntimeError as erreur:
            self._json({"erreur": str(erreur)}, HTTPStatus.SERVICE_UNAVAILABLE)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", default=8765, type=int, help="Port HTTP de la boucle locale")
    args = parser.parse_args()
    with ThreadingHTTPServer(("127.0.0.1", args.port), Dashboard) as serveur:
        print(f"Banc d'émulation · http://127.0.0.1:{serveur.server_port}/", flush=True)
        try:
            serveur.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
