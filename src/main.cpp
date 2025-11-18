#include <Arduino.h>
#include "consts.h"
#include "arduino_gfx.h"
// #include "lvgl_helper.h"

#define GFX_BL 1

void setBacklight(int state)
{  
  digitalWrite(GFX_BL, state);
}

void setup() {
  
  Serial.begin(115200);
  while(!Serial);
  
  extern Arduino_DataBus *bus;
  // bus->begin(27000000);

  // Pins
  pinMode(GFX_BL, OUTPUT);

  Serial.println("Serial initialized");
  Serial.printf("PSRAM size: %d\n", ESP.getPsramSize());

  //lvgl_alloc_buffers();

  // Init Display
  if (!gfx->begin())
  {
    Serial.println("gfx->begin() failed!");
  }
  else
  {   
    Serial.println("gfx->begin() successed");
  }


  setBacklight(LOW);
  // gfx->fillScreen(RED);
  //gfx->drawCircle(128,128,64, WHITE);
  

  gfx->fillScreen(BLACK);
  gfx->setCursor(0, 0);
  gfx->setTextColor(RED);
  gfx->setTextSize(2);

  gfx->printf("Moza R5 Instrument cluster v1.0\nBrake Q = 0.5f, noise koeff = 0.8");
 
  //gfx->drawRect(32, 32, 32, 32, RED);

  

  setBacklight(HIGH);
}

void dvd_loop();

void loop() 
{  
  //dvd_loop();
  gfx->flush();      
}


// Параметры текста
const char* LOGO = "DVD";
const int LOGO_W = 18 * 3;   // ширина трёх символов (18 px * 3)
const int LOGO_H = 24;       // высота символов

// Позиция логотипа
float x = 100;
float y = 100;

// Скорости
float dx = 1.8;
float dy = 1.3;

void dvd_loop()
{
    // Очистить кадр
    gfx->fillScreen(BLACK);

    // Нарисовать логотип
    gfx->setCursor((int)x, (int)y);
    gfx->print(LOGO);

    // Обновить экран
    // gfx->flush();

    // Обновить положение
    x += dx;
    y += dy;

    // Отскоки по X
    if (x <= 0) {
        x = 0;
        dx = -dx;
    }
    if (x + LOGO_W >= 480) {
        x = 480 - LOGO_W;
        dx = -dx;
    }

    // Отскоки по Y
    if (y <= 0) {
        y = 0;
        dy = -dy;
    }
    if (y + LOGO_H >= 272) {
        y = 272 - LOGO_H;
        dy = -dy;
    }

   // delay(5);  // лёгкая замедлялка чтобы движение было приятнее
}