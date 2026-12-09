# AcessoEscola

Controle de acesso escolar com cartões RFID, num único arquivo HTML.
Versão simplificada do [SmartAccess IoT](https://github.com/mnrufino/SmartAccess-IoT).

- Sem instalação, sem internet, sem banco de dados: tudo roda no navegador.
- Até 30 usuários, cada um com nome, matrícula e o UID do cartão.
- Leitor RFID com ESP32 ligado por USB (Web Serial).
- Registro de acessos autorizados e negados, relatório com filtros e exportação CSV.
- Backup e restauração em JSON (aceita também backups do app-local do SmartAccess IoT).

## Como usar

1. Abra o `index.html` no **Google Chrome** ou **Microsoft Edge** (dois cliques no arquivo).
   - Se o leitor USB não conectar abrindo direto, use o `iniciar.cmd` (precisa do [Node.js](https://nodejs.org)), que abre o sistema em `http://localhost:8090`.
2. **Usuários**: cadastre nome, matrícula e UID. O botão **Ler cartão** preenche o UID com o leitor conectado.
3. **Leitor RFID**: clique em **Conectar leitor** e escolha a porta do ESP32.
4. **Painel**: cada cartão lido aparece como AUTORIZADO ou NEGADO. Sem leitor, dá para testar digitando um UID em **Simular leitura**.
5. **Relatório e backup**: filtre por data, resultado ou nome, exporte CSV e faça backup.

> Os dados ficam no navegador do computador onde o sistema foi aberto. Abrir pelo arquivo e por `localhost` usa armazenamentos separados. Para trocar de computador ou navegador, exporte o backup e importe no destino.

## Regras de acesso

| Situação | Resultado |
|---|---|
| Cartão cadastrado e usuário ativo | AUTORIZADO |
| Cartão não cadastrado | NEGADO |
| Usuário bloqueado | NEGADO |

## Leitor RFID (ESP32)

Firmware em `firmware/acessoescola_rfid/acessoescola_rfid.ino` (biblioteca MFRC522).

Protocolo serial, 115200 baud, 8N1, mensagens terminadas em `\n`:

- ESP32 → navegador: `CARD:<UID>`
- navegador → ESP32: `RESULT:AUTHORIZED` ou `RESULT:DENIED`

**Atenção:** a pinagem do firmware é **provisória** (ESP32-C3 + RC522 presumido). Confirme a revisão da placa, o modelo do leitor e os GPIOs antes de ligar os fios. Use 3,3 V nos sinais lógicos e não ligue fechaduras ou cargas direto nos GPIOs.

## Arquivos

```
index.html                                  sistema completo (HTML + CSS + JS)
iniciar.cmd                                 abre em http://localhost:8090 (Windows)
serve.js                                    servidor local mínimo usado pelo iniciar.cmd
firmware/acessoescola_rfid/acessoescola_rfid.ino   firmware do leitor (pinos pendentes)
```

## Pendências

- Confirmar placa ESP32, modelo do leitor RFID e pinagem.
- Testar leitura com cartão físico e o display OLED (0.96", controlador a confirmar).
