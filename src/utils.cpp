#include <Arduino.h>
#include "consts.h"
#include "arduino_gfx.h"

// --- ПАРАМЕТРЫ СКРОЛЛА (можешь менять под вкус) ---
const int SCROLL_DELAY = 20;        // задержка между кадрами
const int SCROLL_PAUSE = 40;        // пауза в начале/конце
const int SPACE_BETWEEN = 32;       // пробелы после конца строки перед повтором

// --- ВНУТРЕННЕЕ СОСТОЯНИЕ ---
unsigned long lastScrollMs = 0;
int scrollOffset = 0;
int scrollPause = 0;

void drawScrollingText(
    const char* text,
    int x, int y, int w, int h,
    int charW, int charH,   // ширина и высота символа (например 18x24)
    uint16_t textColor = WHITE,
    uint16_t bgColor = BLACK
) {
   int textLen = strlen(text);
    int textWidth = textLen * charW;

    // Окно
    gfx->fillRect(x, y, w, h, bgColor);

    // Если текст помещается — просто вывести
    if (textWidth <= w) {
        gfx->setCursor(x, y);
        gfx->setTextColor(textColor);
        gfx->print(text);
        return;
    }

    // Полная ширина цикла (текст + пробелы)
    int cycleWidth = textWidth + SPACE_BETWEEN;

    // Обновление скролла
    unsigned long now = millis();
    if (now - lastScrollMs >= SCROLL_DELAY) {
        lastScrollMs = now;

        if (scrollOffset == 0 && scrollPause < SCROLL_PAUSE) {
            scrollPause++;
        } else {
            scrollPause = 0;
            scrollOffset++;
            if (scrollOffset > cycleWidth) scrollOffset = 0;
        }
    }

    // --- РИСОВАНИЕ СИМВОЛОВ ПОСИМВОЛЬНО ---
    gfx->setTextColor(textColor);

    bool clippedLeft = (scrollOffset > 0);
    bool clippedRight = false;

    int drawX = x - scrollOffset;  // координата начала текста в окне

    // Выводим текст + пробелы + текст
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < textLen; i++) {
            int cx = drawX + i * charW;

            // если полностью справа — даже не проверяем, это конец и ставим ">"
            if (cx >= x + w) {
                clippedRight = true;
                break;
            }

            // если символ видим хотя бы частично
            if (cx + charW >= x && cx < x + w) {
                gfx->setCursor(cx, y);
                gfx->print(text[i]);
            }
        }

        // после первого прохода рисуем разрыв
        drawX += textWidth + SPACE_BETWEEN;
    }

    // --- СИМВОЛЫ "<" и ">" ---
    gfx->setTextColor(textColor);

    // if (clippedLeft) {
    //     gfx->setCursor(x, y);
    //     gfx->print("<");
    // }
    // if (clippedRight) {
    //     gfx->setCursor(x + w - charW, y);
    //     gfx->print(">");
    // }
}