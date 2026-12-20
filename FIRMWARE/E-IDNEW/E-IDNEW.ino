#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "images.h"

// ================= PCB PINOUT =================
#define TFT_CS     5
#define TFT_RST    17
#define TFT_DC     16
#define TFT_MOSI   23
#define TFT_SCLK   18

#define SW_MODE    32   // Switch 1: Mode Change
#define SW_STATUS  33   // Switch 2: Status Change
#define BUZZER     25   // Buzzer

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

// Colors
#define BG_DARK       0x0841
#define CARD_BG       0x10A2
#define NEON_CYAN     0x07FF
#define SNAP_YELLOW   0xFFE0
#define STATUS_BG     0x18E3

int currentMode = 0;
int statusIndex = 0;

const int TOTAL_STATUSES = 4;
String statuses[TOTAL_STATUSES] = {"Sleeping", "Clubbing", "Gaming", "Chilling"};
uint16_t statusColors[TOTAL_STATUSES] = {0x319F, 0xF81F, 0x07E0, 0x07FF};

unsigned long lastPress1 = 0;
unsigned long lastPress2 = 0;
const unsigned long DEBOUNCE_MS = 250;

// Universal ESP32 Buzzer Beep (Works on all ESP32 versions)
void beep(int freq, int duration) {
  tone(BUZZER, freq);
  delay(duration);
  noTone(BUZZER);
}

// Top Status Box
void drawStatusBar() {
  uint16_t boxBg = (currentMode == 1) ? ST77XX_BLACK : STATUS_BG;
  uint16_t borderCol = (currentMode == 1) ? ST77XX_BLACK : NEON_CYAN;
  uint16_t textCol = statusColors[statusIndex];

  tft.fillRoundRect(10, 6, 220, 30, 6, boxBg);
  tft.drawRoundRect(10, 6, 220, 30, 6, borderCol);

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE, boxBg);
  tft.setCursor(18, 13);
  tft.print("Status:");

  tft.setTextColor(textCol, boxBg);
  tft.setCursor(105, 13);
  tft.print(statuses[statusIndex]);
}

// Mode 1: ID Card
void drawMode1_IDCard() {
  tft.fillScreen(BG_DARK);
  drawStatusBar();

  tft.fillRoundRect(10, 44, 220, 186, 10, CARD_BG);
  tft.drawRoundRect(10, 44, 220, 186, 10, NEON_CYAN);

  tft.fillRoundRect(10, 44, 220, 22, 8, NEON_CYAN);
  tft.fillRect(10, 56, 220, 10, NEON_CYAN);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_BLACK, NEON_CYAN);
  tft.setCursor(62, 51);
  tft.print("STUDENT IDENTITY CARD");

  int leftX = 18;
  tft.setTextSize(1);
  tft.setTextColor(NEON_CYAN, CARD_BG);
  tft.setCursor(leftX, 76);
  tft.print("Name:");
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE, CARD_BG);
  tft.setCursor(leftX, 87);
  tft.print("Abdul");
  tft.setCursor(leftX, 105);
  tft.print("Hadi");

  tft.setTextSize(1);
  tft.setTextColor(NEON_CYAN, CARD_BG);
  tft.setCursor(leftX, 130);
  tft.print("College:");
  tft.setTextColor(ST77XX_WHITE, CARD_BG);
  tft.setCursor(leftX, 141);
  tft.print("F.G College");

  tft.setTextColor(NEON_CYAN, CARD_BG);
  tft.setCursor(leftX, 162);
  tft.print("Age: ");
  tft.setTextColor(ST77XX_WHITE, CARD_BG);
  tft.print("16");

  tft.setTextColor(NEON_CYAN, CARD_BG);
  tft.setCursor(leftX, 180);
  tft.print("Class: ");
  tft.setTextColor(ST77XX_WHITE, CARD_BG);
  tft.print("11");

  // Cat Avatar Box
  tft.drawRect(146, 78, 74, 112, ST77XX_WHITE);
  tft.drawRGBBitmap(147, 79, my_avatar, 72, 110);

  tft.drawFastHLine(18, 204, 204, 0x5AEB);
  tft.setTextSize(1);
  tft.setTextColor(NEON_CYAN, CARD_BG);
  tft.setCursor(55, 212);
  tft.print("ID: FG-11-2026");
}

// Mode 2: Snapchat QR
void drawMode2_SnapQR() {
  tft.fillScreen(SNAP_YELLOW);
  drawStatusBar();

  int logoX = 48;
  int logoY = 54;
  tft.fillCircle(logoX, logoY, 9, ST77XX_WHITE);
  tft.fillRoundRect(logoX - 9, logoY, 18, 12, 4, ST77XX_WHITE);
  tft.drawCircle(logoX, logoY, 9, ST77XX_BLACK);
  tft.drawRoundRect(logoX - 9, logoY, 18, 12, 4, ST77XX_BLACK);

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_BLACK, SNAP_YELLOW);
  tft.setCursor(66, 48);
  tft.print("Snapchat");

  // Snap QR Box
  tft.fillRoundRect(52, 76, 136, 136, 12, ST77XX_WHITE);
  tft.drawRoundRect(52, 76, 136, 136, 12, ST77XX_BLACK);
  tft.drawRect(64, 88, 112, 112, ST77XX_BLACK);
  tft.drawRGBBitmap(65, 89, qr_code, 110, 110);

  tft.setTextSize(1);
  tft.setTextColor(ST77XX_BLACK, SNAP_YELLOW);
  tft.setCursor(82, 220);
  tft.print("@its_shiekh08");
}

void setup() {
  pinMode(SW_MODE, INPUT_PULLUP);
  pinMode(SW_STATUS, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);

  tft.init(240, 240);
  tft.setRotation(0);

  beep(1000, 60);
  delay(80);
  beep(1500, 80);

  drawMode1_IDCard();
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(SW_MODE) == LOW && (now - lastPress1 > DEBOUNCE_MS)) {
    lastPress1 = now;
    beep(1200, 70);
    currentMode = (currentMode == 0) ? 1 : 0;
    if (currentMode == 0) drawMode1_IDCard();
    else drawMode2_SnapQR();
  }

  if (digitalRead(SW_STATUS) == LOW && (now - lastPress2 > DEBOUNCE_MS)) {
    lastPress2 = now;
    beep(1600, 70);
    statusIndex = (statusIndex + 1) % TOTAL_STATUSES;
    drawStatusBar();
  }
}
