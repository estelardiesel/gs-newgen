#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>

// GS-NEWGEN / GS PRO 1.0
// Interface demonstrativa. Não lê ECU, ADC nem controla alimentação.
// Todos os valores de tensão exibidos são fictícios.

TFT_eSPI tft;
constexpr int BTN_TEST = 32;
constexpr int BTN_FAULT = 33;
constexpr int BTN_VERSION = 4;

enum Screen { HOME, RESULTS, FAULTS, VERSION };
Screen currentScreen = HOME;

struct DemoRow { const char* pin; float volts; const char* status; };
const DemoRow demo[] = {
  {"A1 CAN-H", 2.48f, "SIMULACAO"},
  {"A4 CAN-L", 2.51f, "SIMULACAO"},
  {"B01", 5.01f, "SIM OK"},
  {"B02", 3.29f, "SIM OK"},
  {"B03", 1.82f, "SIM FALHA"},
  {"B04", 4.97f, "SIM OK"},
  {"B05", 0.74f, "SIM OK"},
  {"B06", 2.14f, "SIM FALHA"}
};
constexpr int DEMO_COUNT = sizeof(demo)/sizeof(demo[0]);

constexpr uint16_t BG=0x10A2, PANEL=0x2104, NAVY=0x0861;
constexpr uint16_t MUTED=0xBDF7, GREEN=0x2E66, RED=0xD124, AMBER=0xF4A0;

void header(const char* title) {
  tft.fillScreen(BG);
  tft.fillRect(0,0,480,48,NAVY);
  tft.setTextColor(TFT_WHITE,NAVY);
  tft.drawString("GS PRO 1.0",16,10,4);
  tft.setTextColor(0x7DFF,NAVY);
  tft.drawRightString("GS-NEWGEN | DEMO",464,17,2);
  tft.setTextColor(TFT_WHITE,BG);
  tft.drawString(title,18,61,2);
  tft.drawFastHLine(18,88,444,0x4A69);
}

void home() {
  currentScreen=HOME; header("DIAGNOSTICO AUTOMATICO");
  tft.fillRoundRect(18,105,444,78,10,PANEL);
  tft.setTextColor(MUTED,PANEL); tft.drawString("ALIMENTACAO ECU",32,116,2);
  tft.setTextColor(TFT_WHITE,PANEL); tft.drawString("--.- V",32,140,4);
  tft.setTextColor(AMBER,PANEL); tft.drawString("NAO CONECTADO",220,148,2);
  tft.fillRoundRect(18,197,212,72,10,PANEL);
  tft.setTextColor(MUTED,PANEL); tft.drawString("POSICOES",30,207,2);
  tft.setTextColor(TFT_WHITE,PANEL); tft.drawString("36",30,231,4);
  tft.fillRoundRect(244,197,218,72,10,PANEL);
  tft.setTextColor(MUTED,PANEL); tft.drawString("RESULTADO",256,207,2);
  tft.setTextColor(AMBER,PANEL); tft.drawString("AGUARDANDO",256,235,2);
  tft.fillRoundRect(18,282,444,26,6,0x2945);
  tft.setTextColor(TFT_YELLOW,0x2945);
  tft.drawCentreString("MODO SIMULACAO — SEM MEDICOES REAIS",240,287,2);
}

void results() {
  currentScreen=RESULTS; header("LEITURA DOS PINOS — DEMONSTRACAO");
  tft.fillRect(18,100,444,25,NAVY);
  tft.setTextColor(TFT_WHITE,NAVY);
  tft.drawString("PINO",28,105,2); tft.drawString("TENSAO",190,105,2);
  tft.drawString("ESTADO",330,105,2);
  for(int i=0;i<DEMO_COUNT;i++){
    int y=132+i*21; uint16_t bg=(i%2)?BG:PANEL;
    tft.fillRect(18,y,444,20,bg);
    tft.setTextColor(TFT_WHITE,bg); tft.drawString(demo[i].pin,28,y+3,2);
    char v[16]; snprintf(v,sizeof(v),"%.2f V",demo[i].volts);
    tft.drawString(v,190,y+3,2);
    uint16_t c=strstr(demo[i].status,"FALHA")?RED:AMBER;
    tft.setTextColor(c,bg); tft.drawString(demo[i].status,330,y+3,2);
  }
  tft.setTextColor(TFT_YELLOW,BG);
  tft.drawString("Valores ficticios — nao usar para diagnostico.",20,306,2);
}

void faults() {
  currentScreen=FAULTS; header("PONTOS PARA REVISAO — DEMO");
  tft.fillRoundRect(18,108,444,62,8,PANEL);
  tft.setTextColor(RED,PANEL); tft.drawString("B03 | 1.82 V | FALHA FICTICIA",30,128,2);
  tft.fillRoundRect(18,181,444,62,8,PANEL);
  tft.setTextColor(AMBER,PANEL); tft.drawString("REFERENCIAS AINDA NAO VALIDADAS",30,201,2);
  tft.setTextColor(TFT_YELLOW,BG);
  tft.drawString("Nenhum resultado representa uma ECU real.",20,286,2);
}

void version() {
  currentScreen=VERSION; header("INFORMACOES DO EQUIPAMENTO");
  tft.setTextColor(TFT_WHITE,BG);
  tft.drawString("Controlador: ESP32-WROOM-32",24,112,4);
  tft.drawString("Display alvo: TFT 3.5 pol. 480x320",24,160,2);
  tft.drawString("Perfil: GS1 | Firmware: prototipo",24,190,2);
  tft.setTextColor(TFT_YELLOW,BG);
  tft.drawString("Interface demonstrativa, sem leitura real.",24,278,2);
}

bool pressed(int pin) {
  static uint32_t last[3]={0,0,0};
  int idx=(pin==BTN_TEST)?0:(pin==BTN_FAULT)?1:2;
  if(digitalRead(pin)==LOW && millis()-last[idx]>250) {
    last[idx]=millis(); return true;
  }
  return false;
}

void setup() {
  pinMode(BTN_TEST,INPUT_PULLUP);
  pinMode(BTN_FAULT,INPUT_PULLUP);
  pinMode(BTN_VERSION,INPUT_PULLUP);
  Serial.begin(115200);
  tft.init(); tft.setRotation(1); // landscape 480x320
  home();
  Serial.println("GS-NEWGEN UI prototype; no real measurements.");
}
void loop() {
  if(pressed(BTN_TEST)) results();
  if(pressed(BTN_FAULT)) faults();
  if(pressed(BTN_VERSION)) version();
  delay(10);
}
