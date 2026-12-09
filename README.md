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
2. **Ferramentas › Placa › Gerenciador de placas**: instale **esp32** (Espressif Systems).
3. **Gerenciar bibliotecas**: instale **MFRC522** (GithubCommunity) e **ArduinoJson** (Benoit Blanchon, versão 7).
4. Abra `firmware/acessoescola_rfid/acessoescola_rfid.ino`.
5. Ferramentas:
   - Placa: **ESP32C3 Dev Module**
   - **USB CDC On Boot: Enabled**
   - Partition Scheme: um que tenha SPIFFS (ex.: **Default 4MB with spiffs**)
   - Porta: a COM do ESP32. No Windows aparece como **Dispositivo Serial USB (COMx)**, ID USB `303A:1001` (neste computador foi a **COM7**).
6. Clique em **Carregar**. No Monitor Serial (115200) deve aparecer `Rede do equipamento: AcessoEscola  painel: http://192.168.4.1` e `ACESSOESCOLA:READY`.

Depois disso o cabo pode ser substituído por qualquer fonte USB de 5 V.

## Ligação do leitor — PENDENTE

A pinagem do firmware é **provisória** (RC522 em SPI: SCK 4, MISO 5, MOSI 6, SS 7, RST 10).
**Atenção:** em placas ESP32-C3 com display OLED embutido, o display costuma usar os GPIO 5 e 6 (I2C), os mesmos do SPI padrão. Confirme a sua placa antes de ligar os fios. Se for o caso, mova o SPI para outros GPIOs (`SPI.begin(SCK, MISO, MOSI, SS)` no `setup()`).

- Use 3,3 V no RC522 e nos sinais lógicos.
- Não ligue fechaduras, relés ou cargas direto nos GPIOs.
- O display está previsto na função `mostrar()` do firmware, mas só será desenhado depois de confirmar o controlador e o endereço I2C.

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

- Confirmar placa ESP32-C3, modelo do leitor RFID e pinagem (atenção ao conflito com o display).
- Compilar e gravar o firmware (o pacote esp32 e as bibliotecas ainda precisam ser instalados no Arduino IDE).
- Testar com cartão físico.
- Desenhar as mensagens no display depois de identificar o controlador.
