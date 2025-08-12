/*
 * File:   NeoPixelArray.c
 * Author: C63402
 *
 * Created on May 10, 2025, 3:40 PM
 */

#include "NeoPixelArray.h"
#include "mcc_generated_files/system/pins.h"
#define WATER_DETECT DETECT_GetValue()

void NeoPixelArray(uint8_t r, uint8_t g, uint8_t b) {
    SPI1_ByteExchange(g);
    SPI1_ByteExchange(r);
    SPI1_ByteExchange(b);
}

void NeoPixel_Clear(void) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        NeoPixelArray(0, 0, 0);
    }
}

void NeoPixel_DiagonalGradientBlue(void) {
    uint8_t frameBuffer[3 * GRID_SIZE * GRID_SIZE];

    for (int step = 0; step < (GRID_SIZE * 2 + FADE_WIDTH); step++) {
        for (int row = 0; row < GRID_SIZE; row++) {
            for (int col = 0; col < GRID_SIZE; col++) {
                int diag = (GRID_SIZE - 1 - row) + (GRID_SIZE - 1 - col);
                int distance = abs(diag - step);
                uint8_t brightness = (distance < FADE_WIDTH)
                        ? MIN_BRIGHTNESS + ((FADE_WIDTH - distance) * (MAX_BRIGHTNESS - MIN_BRIGHTNESS)) / FADE_WIDTH
                        : MIN_BRIGHTNESS;

                uint8_t r = 0;
                uint8_t g = brightness / 4;
                uint8_t b = brightness;

                uint8_t actualCol = (row % 2 == 0) ? col : (GRID_SIZE - 1 - col);
                uint8_t linearIndex = row * GRID_SIZE + actualCol;

                frameBuffer[3 * linearIndex + 0] = g;
                frameBuffer[3 * linearIndex + 1] = r;
                frameBuffer[3 * linearIndex + 2] = b;
            }
        }

        SPI1_BufferWrite(frameBuffer, sizeof (frameBuffer));
        __delay_ms(STEP_DELAY_MS);
    }
}

void CheckAndRunRGBDemo(void) {
    if (WATER_DETECT) {
        NeoPixel_DiagonalGradientBlue();
    } else {
        NeoPixel_Clear();
    }
}

