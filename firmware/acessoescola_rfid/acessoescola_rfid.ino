/*
 * AcessoEscola — controle de acesso RFID independente (ESP32-C3 + Wi-Fi)
 *
 * O ESP32-C3 guarda os cartoes, decide o acesso sozinho e hospeda o painel web.
 * Nao depende de computador ligado nem de internet.
 *
 * Rede:
 *   - Cria a propria rede Wi-Fi (padrao "AcessoEscola", senha "acesso2026").
 *     Painel: http://192.168.4.1  (ou http://acessoescola.local)
 *   - Opcional: tambem entra numa rede comum (nome + senha, WPA2) configurada
 *     no painel. Redes com pagina de login (portal cativo) NAO funcionam.
 *
 * Painel protegido por senha (usuario "admin", senha padrao "admin").
 * TROQUE as senhas na aba "Configuracoes" no primeiro uso.
 *
 * Bibliotecas (Arduino IDE > Gerenciar bibliotecas):
 *   - MFRC522 (GithubCommunity)   - ArduinoJson (Benoit Blanchon) v7   - U8g2 (olikraus)
 * Placa: "ESP32C3 Dev Module" (pacote esp32 da Espressif)
 *   - USB CDC On Boot: Enabled   (para ver o Serial pela COM do USB nativo)
 *   - Partition Scheme: um esquema com SPIFFS/LittleFS (ex.: "Default 4MB with spiffs")
 *
 * Placa: ESP32-C3 com OLED 0,42" embutido (72x40, SSD1306, I2C em GPIO5/GPIO6).
 * Ligacao do leitor RC522: veja a tabela de PINAGEM abaixo e o README.
 */

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ArduinoJson.h>
#include <time.h>
#include <sys/time.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "painel.h"

// ============================================================
// PINAGEM — placa ESP32-C3 com OLED 0,42" embutido
// Ocupados pela placa: GPIO5 = SDA e GPIO6 = SCL do display (nao use no leitor),
//                      GPIO8 = LED azul, GPIO9 = botao BOOT, GPIO2/8/9 = pinos de boot.
// Leitor RC522 (SPI) nos GPIOs livres:
//   RC522   ->  ESP32-C3
//   SDA(SS) ->  7
//   SCK     ->  4
//   MOSI    ->  10
//   MISO    ->  3
//   RST     ->  1
//   3.3V    ->  3V      (NUNCA 5V)
//   GND     ->  GD
// Teste a ligacao com a placa desligada do USB.
// ============================================================
#define OLED_SDA   5
#define OLED_SCL   6
#define RC_SCK     4
#define RC_MISO    3
#define RC_MOSI   10
#define SS_PIN     7
#define RST_PIN    1
#define TELA_MS 3000   // tempo que o resultado fica na tela

#define MAX_USERS        30
#define MAX_EVENTS       2000   // ao passar disso, mantem os 1500 mais recentes
#define KEEP_EVENTS      1500
#define DEBOUNCE_MS      2000
#define CAPTURE_MS       20000
#define USERS_FILE       "/usuarios.json"
#define EVENTS_FILE      "/acessos.txt"
#define HOSTNAME         "acessoescola"

struct User { String id; String nome; String matricula; String uid; bool ativo; };

User users[MAX_USERS];
int nUsers = 0;

WebServer server(80);
Preferences prefs;
MFRC522 rfid(SS_PIN, RST_PIN);
// OLED 0,42" 72x40 (SSD1306). Se a imagem sair deslocada, troque por
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C e desenhe com deslocamento x=30, y=12.
U8G2_SSD1306_72X40_ER_F_HW_I2C tela(U8G2_R0, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);
bool telaOk = false;
unsigned long telaVoltaEm = 0;   // quando voltar para a tela de espera

String cfgNome, cfgApSsid, cfgApPass, cfgStaSsid, cfgStaPass, cfgAdminPass;
bool rfidOk = false;
bool fsOk = false;
bool ntpStarted = false;

// Ultimo acesso (para o painel acompanhar ao vivo)
uint32_t eventSeq = 0;
String lastUid, lastNome, lastRes, lastMotivo;
time_t lastTs = 0;
uint32_t eventCount = 0;

// Captura de UID para cadastro
bool captureMode = false;
unsigned long captureUntil = 0;
String capturedUid;
uint32_t captureSeq = 0;

String lastReadUid;
unsigned long lastReadMs = 0;
unsigned long restartAt = 0;

// ------------------------------------------------------------
// Utilidades
// ------------------------------------------------------------
bool horaValida() { return time(nullptr) > 1700000000; }

String limpar(String s, size_t maxLen) {
  s.replace(";", ","); s.replace("\n", " "); s.replace("\r", " ");
  s.trim();
  if (s.length() > maxLen) s = s.substring(0, maxLen);
  return s;
}

String normUid(String s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) {
    char c = toupper(s[i]);
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F')) o += c;
    else if (c == ' ' || c == ':' || c == '-') continue;
    else return "";
  }
  return (o.length() >= 4 && o.length() <= 20) ? o : "";
}

int findUid(const String& uid) {
  for (int i = 0; i < nUsers; i++) if (users[i].uid == uid) return i;
  return -1;
}

int findId(const String& id) {
  for (int i = 0; i < nUsers; i++) if (users[i].id == id) return i;
  return -1;
}

String novoId() {
  char b[13];
  snprintf(b, sizeof(b), "%08lx%04x", (unsigned long)esp_random(), (unsigned)(millis() & 0xFFFF));
  return String(b);
}

// Display: 72x40 pixels, cabe ~12 caracteres por linha na fonte 6x10.
String corta(const String& s, size_t n) { return s.length() > n ? s.substring(0, n) : s; }

void desenhar(const String& l1, const String& l2, const String& l3, bool destaque) {
  if (!telaOk) return;
  tela.clearBuffer();
  if (destaque) {                       // resultado em fonte maior
    tela.setFont(u8g2_font_7x14B_tf);
    tela.drawStr(0, 13, corta(l1, 10).c_str());
    tela.setFont(u8g2_font_5x8_tf);
    tela.drawStr(0, 26, corta(l2, 14).c_str());
    tela.drawStr(0, 37, corta(l3, 14).c_str());
  } else {
    tela.setFont(u8g2_font_6x10_tf);
    tela.drawStr(0, 10, corta(l1, 12).c_str());
    tela.setFont(u8g2_font_5x8_tf);
    tela.drawStr(0, 24, corta(l2, 14).c_str());
    tela.drawStr(0, 36, corta(l3, 14).c_str());
  }
  tela.sendBuffer();
}

void telaEspera() {
  telaVoltaEm = 0;
  if (!rfidOk) { desenhar("LEITOR", "nao encontrado", "veja a ligacao", false); return; }
  desenhar("APROXIME", "o cartao", WiFi.softAPIP().toString(), false);
}

// Mostra uma mensagem e volta para a tela de espera depois de TELA_MS
void mostrar(const String& l1, const String& l2, const String& l3 = "", bool destaque = true) {
  Serial.println("DISPLAY:" + l1 + "|" + l2 + "|" + l3);
  desenhar(l1, l2, l3, destaque);
  telaVoltaEm = millis() + TELA_MS;
}

// ------------------------------------------------------------
// Configuracao (memoria nao volatil)
// ------------------------------------------------------------
void loadConfig() {
  prefs.begin("acesso", true);
  cfgNome      = prefs.getString("nome", "AcessoEscola");
  cfgApSsid    = prefs.getString("apSsid", "AcessoEscola");
  cfgApPass    = prefs.getString("apPass", "acesso2026");
  cfgStaSsid   = prefs.getString("staSsid", "");
  cfgStaPass   = prefs.getString("staPass", "");
  cfgAdminPass = prefs.getString("admin", "admin");
  prefs.end();
}

void saveConfig() {
  prefs.begin("acesso", false);
  prefs.putString("nome", cfgNome);
  prefs.putString("apSsid", cfgApSsid);
  prefs.putString("apPass", cfgApPass);
  prefs.putString("staSsid", cfgStaSsid);
  prefs.putString("staPass", cfgStaPass);
  prefs.putString("admin", cfgAdminPass);
  prefs.end();
}

// ------------------------------------------------------------
// Usuarios (LittleFS, JSON)
// ------------------------------------------------------------
void loadUsers() {
  nUsers = 0;
  if (!fsOk || !LittleFS.exists(USERS_FILE)) return;
  File f = LittleFS.open(USERS_FILE, "r");
  JsonDocument doc;
  if (deserializeJson(doc, f)) { f.close(); Serial.println("Erro lendo usuarios"); return; }
  f.close();
  for (JsonObject u : doc.as<JsonArray>()) {
    if (nUsers >= MAX_USERS) break;
    users[nUsers].id        = u["id"] | "";
    users[nUsers].nome      = u["nome"] | "";
    users[nUsers].matricula = u["matricula"] | "";
    users[nUsers].uid       = u["uid"] | "";
    users[nUsers].ativo     = u["ativo"] | true;
    if (users[nUsers].uid.length()) nUsers++;
  }
}

bool saveUsers() {
  if (!fsOk) return false;
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  for (int i = 0; i < nUsers; i++) {
    JsonObject u = arr.add<JsonObject>();
    u["id"] = users[i].id; u["nome"] = users[i].nome; u["matricula"] = users[i].matricula;
    u["uid"] = users[i].uid; u["ativo"] = users[i].ativo;
  }
  File f = LittleFS.open("/usuarios.tmp", "w");
  if (!f) return false;
  serializeJson(doc, f);
  f.close();
  LittleFS.remove(USERS_FILE);
  return LittleFS.rename("/usuarios.tmp", USERS_FILE);
}

void usersToJson(JsonArray arr) {
  for (int i = 0; i < nUsers; i++) {
    JsonObject u = arr.add<JsonObject>();
    u["id"] = users[i].id; u["nome"] = users[i].nome; u["matricula"] = users[i].matricula;
    u["uid"] = users[i].uid; u["status"] = users[i].ativo ? "ativo" : "bloqueado";
  }
}

// ------------------------------------------------------------
// Historico de acessos (LittleFS, uma linha por acesso)
// formato: epoch;uid;A|N;motivo;nome   (epoch 0 = relogio ainda nao acertado)
// ------------------------------------------------------------
void countEvents() {
  eventCount = 0;
  if (!fsOk || !LittleFS.exists(EVENTS_FILE)) return;
  File f = LittleFS.open(EVENTS_FILE, "r");
  while (f.available()) if (f.read() == '\n') eventCount++;
  f.close();
}

void trimEvents() {
  File in = LittleFS.open(EVENTS_FILE, "r");
  if (!in) return;
  File out = LittleFS.open("/acessos.tmp", "w");
  uint32_t skip = eventCount - KEEP_EVENTS, line = 0;
  while (in.available()) {
    String l = in.readStringUntil('\n');
    if (line++ >= skip && l.length()) { out.print(l); out.print('\n'); }
  }
  in.close(); out.close();
  LittleFS.remove(EVENTS_FILE);
  LittleFS.rename("/acessos.tmp", EVENTS_FILE);
  eventCount = KEEP_EVENTS;
}

void appendEvent(time_t ts, const String& uid, bool ok, const String& motivo, const String& nome) {
  if (!fsOk) return;
  File f = LittleFS.open(EVENTS_FILE, "a");
  if (!f) return;
  f.printf("%ld;%s;%c;%s;%s\n", (long)ts, uid.c_str(), ok ? 'A' : 'N', motivo.c_str(), limpar(nome, 80).c_str());
  f.close();
  if (++eventCount > MAX_EVENTS) trimEvents();
}

// ------------------------------------------------------------
// Decisao de acesso
// ------------------------------------------------------------
void handleCard(const String& uid, bool fromReader) {
  if (captureMode && millis() < captureUntil) {
    captureMode = false;
    capturedUid = uid; captureSeq++;
    mostrar("LIDO", uid, "veja no painel");
    return;
  }
  captureMode = false;

  int i = findUid(uid);
  bool ok; String motivo, nome;
  if (i < 0)                { ok = false; motivo = "nao_cadastrado"; }
  else if (!users[i].ativo) { ok = false; motivo = "bloqueado"; nome = users[i].nome; }
  else                      { ok = true;  nome = users[i].nome; }
  if (!fromReader) motivo = motivo.length() ? motivo + ",teste" : "teste";

  time_t ts = horaValida() ? time(nullptr) : 0;
  appendEvent(ts, uid, ok, motivo, nome);

  lastUid = uid; lastNome = nome; lastRes = ok ? "AUTORIZADO" : "NEGADO"; lastMotivo = motivo; lastTs = ts;
  eventSeq++;

  Serial.println("CARD:" + uid);
  Serial.println(ok ? "RESULT:AUTHORIZED" : "RESULT:DENIED");
  mostrar(ok ? "LIBERADO" : "NEGADO", ok ? nome : (i < 0 ? String("nao cadastrado") : String("bloqueado")),
          ok ? (i >= 0 ? users[i].matricula : String("")) : (i >= 0 ? nome : uid));
  // TODO (opcional): acionar rele/buzzer aqui — nunca ligue cargas direto no GPIO
}

void readCard() {
  if (!rfidOk) return;
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;
  String uid;
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  if (uid == lastReadUid && millis() - lastReadMs < DEBOUNCE_MS) return;
  lastReadUid = uid; lastReadMs = millis();
  handleCard(uid, true);
}

// ------------------------------------------------------------
// Servidor web
// ------------------------------------------------------------
bool auth() {
  if (server.authenticate("admin", cfgAdminPass.c_str())) return true;
  server.requestAuthentication(BASIC_AUTH, "AcessoEscola", "Senha necessaria");
  return false;
}

void sendJson(JsonDocument& doc, int code = 200) {
  String out; serializeJson(doc, out);
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", out);
}

void sendErr(const String& msg, int code = 400) {
  JsonDocument d; d["erro"] = msg; sendJson(d, code);
}

bool readBody(JsonDocument& doc) {
  if (deserializeJson(doc, server.arg("plain"))) { sendErr("JSON invalido"); return false; }
  return true;
}

void sendOk() { JsonDocument d; d["ok"] = true; sendJson(d); }

void handleRoot() {
  if (!auth()) return;
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", PAINEL_HTML);
}

void handleLive() {
  if (!auth()) return;
  if (captureMode && millis() >= captureUntil) captureMode = false;
  JsonDocument d;
  d["seq"] = eventSeq;
  JsonObject l = d["last"].to<JsonObject>();
  l["ts"] = (long)lastTs; l["uid"] = lastUid; l["nome"] = lastNome; l["result"] = lastRes; l["motivo"] = lastMotivo;
  d["capSeq"] = captureSeq; d["capUid"] = capturedUid; d["captura"] = captureMode;
  d["rfid"] = rfidOk; d["hora"] = horaValida() ? (long)time(nullptr) : 0;
  sendJson(d);
}

void handleState() {
  if (!auth()) return;
  JsonDocument d;
  usersToJson(d["users"].to<JsonArray>());
  JsonObject inf = d["info"].to<JsonObject>();
  inf["nome"] = cfgNome; inf["apSsid"] = cfgApSsid; inf["apIp"] = WiFi.softAPIP().toString();
  inf["staSsid"] = cfgStaSsid; inf["staOk"] = WiFi.status() == WL_CONNECTED;
  inf["staIp"] = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : "";
  inf["rfid"] = rfidOk; inf["fs"] = fsOk; inf["eventos"] = eventCount; inf["max"] = MAX_USERS;
  inf["hora"] = horaValida() ? (long)time(nullptr) : 0; inf["uptime"] = millis() / 1000;
  inf["senhaPadrao"] = (cfgAdminPass == "admin" || cfgApPass == "acesso2026");
  d["seq"] = eventSeq;
  sendJson(d);
}

void handleEvents() {
  if (!auth()) return;
  server.sendHeader("Cache-Control", "no-store");
  if (!fsOk || !LittleFS.exists(EVENTS_FILE)) { server.send(200, "text/plain", ""); return; }
  File f = LittleFS.open(EVENTS_FILE, "r");
  server.streamFile(f, "text/plain; charset=utf-8");
  f.close();
}

void handleUserSave() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  String id = b["id"] | "";
  String nome = limpar(b["nome"] | "", 80), mat = limpar(b["matricula"] | "", 30), uid = normUid(b["uid"] | "");
  if (!nome.length()) return sendErr("Informe o nome.");
  if (!uid.length()) return sendErr("UID invalido: use letras A-F e numeros (4 a 20).");
  int dono = findUid(uid);
  if (dono >= 0 && users[dono].id != id) return sendErr("Este cartao ja pertence a " + users[dono].nome + ".");
  if (id.length()) {
    int i = findId(id); if (i < 0) return sendErr("Usuario nao encontrado.", 404);
    users[i].nome = nome; users[i].matricula = mat; users[i].uid = uid;
  } else {
    if (nUsers >= MAX_USERS) return sendErr("Limite de " + String(MAX_USERS) + " usuarios atingido.");
    users[nUsers].id = novoId(); users[nUsers].nome = nome; users[nUsers].matricula = mat;
    users[nUsers].uid = uid; users[nUsers].ativo = true; nUsers++;
  }
  if (!saveUsers()) return sendErr("Falha ao gravar na memoria.", 500);
  sendOk();
}

void handleUserToggle() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  int i = findId(b["id"] | ""); if (i < 0) return sendErr("Usuario nao encontrado.", 404);
  users[i].ativo = !users[i].ativo;
  saveUsers(); sendOk();
}

void handleUserDelete() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  int i = findId(b["id"] | ""); if (i < 0) return sendErr("Usuario nao encontrado.", 404);
  for (int j = i; j < nUsers - 1; j++) users[j] = users[j + 1];
  nUsers--;
  saveUsers(); sendOk();
}

void handleRestore() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  bool replace = b["replace"] | false;
  if (replace) nUsers = 0;
  int add = 0, skip = 0;
  for (JsonObject u : b["users"].as<JsonArray>()) {
    String uid = normUid(u["uid"] | ""), nome = limpar(u["nome"] | "", 80);
    if (!uid.length() || !nome.length() || findUid(uid) >= 0 || nUsers >= MAX_USERS) { skip++; continue; }
    String st = u["status"] | "ativo";
    users[nUsers].id = novoId(); users[nUsers].nome = nome; users[nUsers].matricula = limpar(u["matricula"] | "", 30);
    users[nUsers].uid = uid; users[nUsers].ativo = (st != "bloqueado"); nUsers++;
    add++;
  }
  saveUsers();
  JsonDocument d; d["ok"] = true; d["add"] = add; d["skip"] = skip; sendJson(d);
}

void handleCapture() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  captureMode = b["on"] | false;
  captureUntil = millis() + CAPTURE_MS;
  if (captureMode) { mostrar("CADASTRO", "aproxime o", "cartao", false); telaVoltaEm = millis() + CAPTURE_MS; }
  sendOk();
}

void handleSimulate() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  String uid = normUid(b["uid"] | "");
  if (!uid.length()) return sendErr("UID invalido.");
  handleCard(uid, false);
  sendOk();
}

void handleTime() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  long epoch = b["epoch"] | 0L;
  if (epoch > 1700000000 && !(ntpStarted && horaValida())) {
    struct timeval tv = { (time_t)epoch, 0 };
    settimeofday(&tv, nullptr);
  }
  sendOk();
}

void handleClear() {
  if (!auth()) return;
  if (fsOk) LittleFS.remove(EVENTS_FILE);
  eventCount = 0;
  sendOk();
}

void handleConfigGet() {
  if (!auth()) return;
  JsonDocument d;
  d["nome"] = cfgNome; d["apSsid"] = cfgApSsid; d["staSsid"] = cfgStaSsid;
  sendJson(d);
}

void handleConfigSet() {
  if (!auth()) return;
  JsonDocument b; if (!readBody(b)) return;
  String nome = limpar(b["nome"] | cfgNome, 40);
  String apSsid = limpar(b["apSsid"] | cfgApSsid, 32);
  String apPass = b["apPass"] | "";
  String staSsid = b["staSsid"] | cfgStaSsid;
  String staPass = b["staPass"] | "";
  String admin = b["adminPass"] | "";
  if (!apSsid.length()) return sendErr("Informe o nome da rede do equipamento.");
  if (apPass.length() && (apPass.length() < 8 || apPass.length() > 63)) return sendErr("A senha da rede precisa ter de 8 a 63 caracteres.");
  if (admin.length() && admin.length() < 4) return sendErr("A senha do painel precisa ter pelo menos 4 caracteres.");
  cfgNome = nome; cfgApSsid = apSsid;
  if (apPass.length()) cfgApPass = apPass;
  if (b["staSsid"].is<const char*>()) {
    cfgStaSsid = limpar(staSsid, 32);
    if (staPass.length() || !cfgStaSsid.length()) cfgStaPass = staPass;
  }
  if (admin.length()) cfgAdminPass = admin;
  saveConfig();
  JsonDocument d; d["ok"] = true; d["reiniciando"] = true; sendJson(d);
  restartAt = millis() + 1500;   // reinicia para aplicar a rede
}

void setupServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/live", HTTP_GET, handleLive);
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/events", HTTP_GET, handleEvents);
  server.on("/api/user", HTTP_POST, handleUserSave);
  server.on("/api/user/toggle", HTTP_POST, handleUserToggle);
  server.on("/api/user/delete", HTTP_POST, handleUserDelete);
  server.on("/api/restore", HTTP_POST, handleRestore);
  server.on("/api/capture", HTTP_POST, handleCapture);
  server.on("/api/simulate", HTTP_POST, handleSimulate);
  server.on("/api/time", HTTP_POST, handleTime);
  server.on("/api/events/clear", HTTP_POST, handleClear);
  server.on("/api/config", HTTP_GET, handleConfigGet);
  server.on("/api/config", HTTP_POST, handleConfigSet);
  server.onNotFound([]() { server.send(404, "text/plain", "Nao encontrado"); });
  server.begin();
}

// ------------------------------------------------------------
// Wi-Fi
// ------------------------------------------------------------
void setupWifi() {
  WiFi.setHostname(HOSTNAME);   // precisa vir antes de WiFi.mode() no core 3.x
  WiFi.mode(cfgStaSsid.length() ? WIFI_AP_STA : WIFI_AP);
  if (!WiFi.softAP(cfgApSsid.c_str(), cfgApPass.c_str())) {
    Serial.println("Falha ao criar a rede; usando padrao");
    WiFi.softAP("AcessoEscola", "acesso2026");
  }
  Serial.println("Rede do equipamento: " + cfgApSsid + "  painel: http://" + WiFi.softAPIP().toString());
  if (cfgStaSsid.length()) {
    WiFi.begin(cfgStaSsid.c_str(), cfgStaPass.c_str());
    Serial.println("Conectando tambem a rede: " + cfgStaSsid);
  }
  if (MDNS.begin(HOSTNAME)) MDNS.addService("http", "tcp", 80);
}

void checkSta() {
  static bool wasOk = false;
  bool ok = WiFi.status() == WL_CONNECTED;
  if (ok && !wasOk) {
    Serial.println("Conectado a " + cfgStaSsid + "  painel tambem em: http://" + WiFi.localIP().toString());
    configTime(0, 0, "pool.ntp.org", "time.google.com");   // acerta o relogio se houver internet
    ntpStarted = true;
  }
  wasOk = ok;
}

// ------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\nAcessoEscola - iniciando");

  telaOk = tela.begin();
  if (telaOk) { tela.setContrast(200); desenhar("AcessoEscola", "iniciando...", "", false); }

  fsOk = LittleFS.begin(true);
  if (!fsOk) Serial.println("ERRO: memoria de arquivos (LittleFS) indisponivel - verifique o Partition Scheme");

  loadConfig();
  loadUsers();
  countEvents();

  SPI.begin(RC_SCK, RC_MISO, RC_MOSI, SS_PIN);
  rfid.PCD_Init();
  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  rfidOk = (v != 0x00 && v != 0xFF);
  Serial.printf("Leitor RFID: %s (versao 0x%02X)\n", rfidOk ? "OK" : "NAO ENCONTRADO", v);

  setupWifi();
  setupServer();

  Serial.printf("%d usuarios, %lu acessos registrados\n", nUsers, (unsigned long)eventCount);
  Serial.println("ACESSOESCOLA:READY");
  desenhar(corta(cfgNome, 12), "Rede: " + cfgApSsid, WiFi.softAPIP().toString(), false);
  telaVoltaEm = millis() + 5000;   // mostra a rede por 5 s e vai para a espera
}

void loop() {
  server.handleClient();
  readCard();
  checkSta();
  if (telaVoltaEm && millis() > telaVoltaEm) telaEspera();
  if (restartAt && millis() > restartAt) { desenhar("REINICIANDO", "", "", false); delay(200); ESP.restart(); }
  delay(2);
}
