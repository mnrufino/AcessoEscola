/*
 * AcessoEscola — controle de acesso RFID
 * Firmware ESP32-C3: Leitor RFID RC522
 *
 * Funcao: ler UID de cartoes RFID e enviar pela serial USB
 * ao navegador. Receber resultado (AUTHORIZED/DENIED) e
 * exibir no display, quando confirmado.
 *
 * Protocolo serial (115200 baud, 8N1):
 *   ESP32 -> Navegador:  CARD:<UID>\n
 *   Navegador -> ESP32:  RESULT:AUTHORIZED\n  ou  RESULT:DENIED\n
 *
 * IMPORTANTE: Os pinos abaixo sao PROVISORIOS e precisam ser
 * confirmados para a revisao exata da placa ESP32-C3 utilizada.
 * NAO conecte fisicamente sem verificar a pinagem real.
 */

#include <SPI.h>
#include <MFRC522.h>

// ============================================================
// PINAGEM — PENDENTE DE CONFIRMACAO
// Verifique a revisao da placa e os GPIOs disponiveis antes de
// conectar. Nao copie pinagens genericas de outras placas.
// ============================================================
#define RST_PIN   10   // PENDENTE — Confirmar GPIO do RST
#define SS_PIN     7   // PENDENTE — Confirmar GPIO do SDA/SS
// SPI padrao do ESP32-C3: SCK=4, MISO=5, MOSI=6
// PENDENTE — Confirmar se esses GPIOs estao livres na placa

MFRC522 mfrc522(SS_PIN, RST_PIN);

// Debounce: evitar leituras repetidas do mesmo cartao
String lastUID = "";
unsigned long lastReadTime = 0;
const unsigned long DEBOUNCE_MS = 2000;

// Timeout para aguardar resposta do navegador
const unsigned long RESPONSE_TIMEOUT_MS = 5000;

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }

  SPI.begin();
  mfrc522.PCD_Init();

  delay(100);
  Serial.println("ACESSOESCOLA:READY");
}

void loop() {
  // Verificar se ha um cartao presente
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Montar o UID como string hexadecimal
  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) {
      uid += "0";
    }
    uid += String(mfrc522.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  // Debounce: ignorar se o mesmo cartao ainda esta no leitor
  if (uid == lastUID && (millis() - lastReadTime) < DEBOUNCE_MS) {
    mfrc522.PICC_HaltA();
    return;
  }

  lastUID = uid;
  lastReadTime = millis();

  // Enviar UID ao navegador
  Serial.print("CARD:");
  Serial.println(uid);

  // Aguardar resposta do navegador
  String response = waitForResponse(RESPONSE_TIMEOUT_MS);

  if (response.startsWith("RESULT:")) {
    String result = response.substring(7);
    result.trim();

    if (result == "AUTHORIZED") {
      // TODO: Exibir "AUTORIZADO" no display OLED
      // O controlador e endereco I2C do display precisam ser confirmados
    } else {
      // TODO: Exibir "NEGADO" no display OLED
    }
  } else {
    // Timeout ou resposta invalida
    // TODO: Exibir "SEM RESPOSTA" no display OLED
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

String waitForResponse(unsigned long timeout) {
  unsigned long start = millis();
  String buffer = "";

  while ((millis() - start) < timeout) {
    while (Serial.available()) {
      char c = Serial.read();
      if (c == '\n') {
        buffer.trim();
        return buffer;
      }
      buffer += c;
    }
    delay(10);
  }

  return "";
}
