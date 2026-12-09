"""Gera firmware/acessoescola_rfid/painel.h a partir de painel/index.html.

Rode sempre que alterar o painel:  python ferramentas/gerar_painel.py
"""
from pathlib import Path

raiz = Path(__file__).resolve().parent.parent
html = (raiz / "painel" / "index.html").read_text(encoding="utf-8")
delim = "PAINEL"
if ")" + delim + '"' in html:
    raise SystemExit("O HTML contem o delimitador do raw string; troque 'delim'.")
saida = raiz / "firmware" / "acessoescola_rfid" / "painel.h"
saida.write_text(
    "// GERADO AUTOMATICAMENTE por ferramentas/gerar_painel.py a partir de painel/index.html\n"
    "// Nao edite aqui: edite painel/index.html e rode o script de novo.\n"
    "#pragma once\n#include <Arduino.h>\n\n"
    f'const char PAINEL_HTML[] PROGMEM = R"{delim}(' + html + f'){delim}";\n',
    encoding="utf-8", newline="\n")
print(f"{saida.relative_to(raiz)}: {len(html.encode('utf-8'))} bytes")
