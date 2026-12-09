# AcessoEscola — versão para PC (leitor via cabo USB)

Versão de teste que roda inteira no navegador do computador, com o leitor ESP32 ligado pelo cabo USB (Web Serial).
O sistema principal é o firmware Wi-Fi em `firmware/`; use esta pasta para testar cadastros e o leitor sem rede.

- Abra `index.html` no Chrome ou Edge, ou rode `iniciar.cmd` (Node.js) para abrir em http://localhost:8091.
- Os dados ficam no navegador deste computador (não são os mesmos do equipamento). O backup exportado aqui pode ser restaurado no painel do equipamento.
- Para usar este modo, o ESP32 precisa de um firmware que envie `CARD:<UID>` pela serial (o firmware Wi-Fi também envia, mas decide o acesso sozinho).
