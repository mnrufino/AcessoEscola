# AcessoEscola

Controle de acesso escolar com cartões RFID, rodando **sozinho num ESP32-C3 com Wi-Fi**.
Versão simplificada do [SmartAccess IoT](https://github.com/mnrufino/SmartAccess-IoT).

- O ESP32-C3 guarda os cartões, decide o acesso e grava o histórico. **Não precisa de computador ligado nem de internet.**
- O painel abre no navegador de qualquer celular ou computador conectado à rede do equipamento.
- Até 30 usuários (nome, matrícula, cartão), bloqueio e reativação, histórico de até 2000 acessos.
- Relatório com filtros, exportação CSV e backup/restauração em JSON.
- Painel protegido por senha.

## Como funciona a rede

O ESP32-C3 **cria a própria rede Wi-Fi**, que fica sempre ligada:

| | Padrão de fábrica |
|---|---|
| Rede (SSID) | `AcessoEscola` |
| Senha da rede | `acesso2026` |
| Painel | http://192.168.4.1 ou http://acessoescola.local |
| Usuário / senha do painel | `admin` / `admin` |

> **Troque as duas senhas** na aba **Configurações** logo no primeiro uso. Este repositório é público, então as senhas de fábrica são conhecidas.

Opcionalmente, o equipamento também entra numa rede que já existe, se ela for do tipo **nome + senha** (WPA2 comum). Aí o painel também fica disponível pelo IP que essa rede der a ele. **Redes com página de login (portal cativo), como a rede da escola, não funcionam no ESP32**. Nesse caso, use a rede própria do equipamento.

O relógio do ESP32 é acertado automaticamente quando alguém abre o painel, ou pela internet se ele estiver numa rede com acesso. Acessos registrados antes disso aparecem como "sem hora".

## Gravar o firmware (uma vez, pelo cabo USB)

1. Arduino IDE → **Arquivo › Preferências › URLs adicionais**: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. **Ferramentas › Placa › Gerenciador de placas**: instale **esp32** (Espressif Systems) na versão **3.3.13**. A versão 4.0.0 falha na etapa final da compilação no Windows quando o nome do usuário tem espaço (ex.: `C:\Users\Manoel Rufino`).
3. **Gerenciar bibliotecas**: instale **MFRC522** (GithubCommunity), **ArduinoJson** (Benoit Blanchon, versão 7) e **U8g2** (olikraus).
4. Abra `firmware/acessoescola_rfid/acessoescola_rfid.ino`.
5. Ferramentas:
   - Placa: **ESP32C3 Dev Module**
   - **USB CDC On Boot: Enabled**
   - Partition Scheme: um que tenha SPIFFS (ex.: **Default 4MB with spiffs**)
   - Porta: a COM do ESP32. No Windows aparece como **Dispositivo Serial USB (COMx)**, ID USB `303A:1001` (neste computador foi a **COM7**).
6. Clique em **Carregar**. No Monitor Serial (115200) deve aparecer `Rede do equipamento: AcessoEscola  painel: http://192.168.4.1` e `ACESSOESCOLA:READY`.

Depois disso o cabo pode ser substituído por qualquer fonte USB de 5 V.

## Placa e ligação do leitor

Placa usada: **ESP32-C3 com display OLED 0,42" embutido** (72×40, SSD1306). O display já vem ligado por dentro em **GPIO5 (SDA)** e **GPIO6 (SCL)**, então esses dois pinos ficam fora do leitor. O LED azul fica no GPIO8, e o botão BOOT no GPIO9.

Ligação do leitor **RC522** (faça com a placa desligada do USB):

| RC522 | ESP32-C3 (serigrafia da placa) |
|---|---|
| SDA (SS) | 7 |
| SCK | 4 |
| MOSI | 10 |
| MISO | 3 |
| RST | 1 |
| 3.3V | 3V |
| GND | GD |
| IRQ | não ligar |

- Alimente o RC522 com **3,3 V** (pino 3V). **Nunca 5 V.**
- Não ligue fechaduras, relés ou cargas direto nos GPIOs.
- Evite os pinos 2, 8 e 9: eles definem o modo de boot da placa.
- Confirme o modelo impresso no seu módulo leitor. A tabela vale para o RC522 (13,56 MHz) com 8 pinos.

O display mostra a rede e o IP ao ligar, depois "APROXIME o cartão", e o resultado (LIBERADO / NEGADO, com o nome) por 3 segundos a cada leitura.

## Estrutura

```
firmware/acessoescola_rfid/acessoescola_rfid.ino   firmware do ESP32-C3 (Wi-Fi, painel, regras de acesso)
firmware/acessoescola_rfid/painel.h                painel embutido (gerado — não edite à mão)
painel/index.html                                  código-fonte do painel
ferramentas/gerar_painel.py                        gera o painel.h a partir do painel/index.html
pc-usb/                                            versão para PC, com leitor via cabo USB (testes sem Wi-Fi)
```

Para alterar o painel, edite `painel/index.html` e rode `python ferramentas/gerar_painel.py` antes de gravar o firmware.

## Regras de acesso

| Situação | Resultado |
|---|---|
| Cartão cadastrado e usuário ativo | AUTORIZADO |
| Cartão não cadastrado | NEGADO |
| Usuário bloqueado | NEGADO |

O firmware também escreve na serial USB `CARD:<UID>` e `RESULT:AUTHORIZED` / `RESULT:DENIED`, para diagnóstico.

## Pendências

- Confirmar o modelo do módulo leitor RFID antes de ligar os fios.
- ~~Compilar e gravar o firmware~~: feito em 09/12/2026 na COM7 (esp32 3.3.13; 94% da memória de programa).
- Testar com cartão físico.
- Conferir o display na placa real. Se a imagem sair deslocada, há uma alternativa comentada no firmware.
