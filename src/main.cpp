#include <Arduino.h>
#include "consts.h"
#include "arduino_gfx.h"
#include "buttons.h"

#include "ui_main_screen.h"

#define GFX_BL 1






void setBacklight(int state)
{  
  digitalWrite(GFX_BL, state);
}

void setup() {
  
  Serial.begin(115200);
  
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

  setBacklight(HIGH);
  initButtons();

  g_uiController = new UIController;
}

void dvd_loop();

extern void drawScrollingText(
    const char* text,
    int x, int y, int w, int h,
    int charW, int charH,   // ширина и высота символа (например 18x24)
    uint16_t textColor = WHITE,
    uint16_t bgColor = BLACK
);


void loop() 
{  
  pollButtons();

  g_uiController->render();

  gfx->flush();      
}
