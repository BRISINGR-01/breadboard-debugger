#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

#define PADDING 4
#define LINE_H 7

const int pins_count = 4;
int pins[pins_count] = {0, 1, 3, 4};

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void print_vertical_bar(int val, Adafruit_SSD1306 *display)
{
  int h = map(val, 0, 100, 0, LINE_H);
  display->writeFillRect(display->getCursorX() + PADDING, display->getCursorY() + LINE_H - h, PADDING, h, WHITE);
}

void print_horizontal_bar(int val, Adafruit_SSD1306 *display)
{
  val = constrain(val, 0, 100);

  const int barW = 30;
  const int barH = 4;

  int x = (display->getCursorX() >= SCREEN_WIDTH / 2) ? SCREEN_WIDTH / 2 : 0;
  int y = display->getCursorY() + LINE_H + 3;

  int fillW = map(val, 0, 100, 0, barW - 2);

  // border
  display->drawRect(x, y, barW, barH, WHITE);

  // filled portion
  display->fillRect(x + 1, y + 1, fillW, barH - 2, WHITE);
}

void setup()
{
  Serial.begin(115200);

  for (int i = 0; i < (pins_count); i++)
  {
    pinMode(pins[i], INPUT);
  }

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("SSD1306 allocation failed"));
    while (true)
      ;
  }

  delay(2000);
  display.clearDisplay();
  display.setTextSize(1);
}

void loop()
{
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextColor(WHITE);
  display.setTextSize(1);

  for (int i = 0; i < pins_count; i++)
  {
    if (i == pins_count / 2)
    {
      display.setCursor(display.getCursorX(), SCREEN_HEIGHT - 7 - LINE_H);
    }

    if (i % 2 == 0)
    {
      display.setCursor(0, display.getCursorY());
    }
    else
    {
      display.setCursor(SCREEN_WIDTH / 2, display.getCursorY());
    }
    auto pin = pins[i];
    int val = map(analogRead(pin), 0, 4095, 0, 100);

    display.print(pin);
    display.print(":");
    if (val < 10)
    {
      display.print(" ");
    }
    if (val < 100)
    {
      display.print(" ");
    }
    display.print(val);

    print_horizontal_bar(val, &display);
  }

  display.display();
  delay(200);
}
