#include <WiFi.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

#define TFT_SCLK D8
#define TFT_MOSI D10
#define TFT_RST  D7
#define TFT_DC   D4
#define TFT_CS   D5
#define TFT_BL   D6

const int buzzer = D9;
const int b1 = D0;
const int b2 = D1;
const int b3 = D2;
const int b4 = D3;

class MyST7789 : public Adafruit_ST7789 {
public:
  MyST7789(int8_t cs, int8_t dc, int8_t mosi, int8_t sclk, int8_t rst)
    : Adafruit_ST7789(cs, dc, mosi, sclk, rst) {}
  void setOffsets(uint8_t col, uint8_t row) {
    _colstart = _colstart2 = col;
    _rowstart = _rowstart2 = row;
  }
};

MyST7789 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

int hr = 7;
int mn = 0;
bool on = true;
bool ring = false;

void setup() {
  Serial.begin(115200);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, LOW);

  tft.init(76, 284);
  tft.setOffsets(82, 18);
  tft.invertDisplay(false);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  pinMode(buzzer, OUTPUT);
  pinMode(b1, INPUT_PULLUP);
  pinMode(b2, INPUT_PULLUP);
  pinMode(b3, INPUT_PULLUP);
  pinMode(b4, INPUT_PULLUP);

  WiFi.begin("wifi", "pass");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  configTime(7200, 0, "pool.ntp.org");
}

void loop() {
  if (digitalRead(b1) == LOW) {
    hr = (hr + 1) % 24;
    delay(200);
  }
  if (digitalRead(b2) == LOW) {
    mn = (mn + 1) % 60;
    delay(200);
  }
  if (digitalRead(b3) == LOW) {
    on = !on;
    delay(200);
  }
  if (digitalRead(b4) == LOW) {
    ring = false;
    digitalWrite(buzzer, LOW);
    delay(200);
  }

  struct tm t;
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(3);
  tft.setCursor(10, 10);

  if (getLocalTime(&t)) {
    tft.print(t.tm_hour);
    tft.print(":");
    tft.print(t.tm_min);
    if (on && t.tm_hour == hr && t.tm_min == mn && t.tm_sec == 0) {
      ring = true;
    }
  } else {
    tft.print("no time");
  }

  tft.setTextSize(2);
  tft.setCursor(10, 48);
  tft.print(hr);
  tft.print(":");
  tft.print(mn);
  if (on) tft.print(" ON");
  else tft.print(" OFF");

  if (ring) {
    digitalWrite(buzzer, HIGH);
    delay(150);
    digitalWrite(buzzer, LOW);
    delay(150);
  } else {
    delay(200);
  }
}
