/*
 * RGB LED controller for Decent keyboards
 * 
 * Copyright (c) 2026 Bertrand Le Roy

 * This is free software under the MIT license; see the license.txt file for more information.
 */

#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include <Adafruit_NeoPixel.h>
#include <EEPROM.h>
#include <avr/pgmspace.h>

// Uncomment the line corresponding to the keyboard you want to compile for
#define DECENTXE       // DecentXE Rainbow
// #define DECENTXE_LP    // DecentXE low-profile
// #define DECENTXL       // DecentXL Rainbow

// #define DIAGNOSTICS_MODE // Uncomment to get diagnostics on some of the LEDs

#define PIXEL_PIN           4
#define EFFECT_BTN_PIN      1
#define HUE_BTN_PIN         3

#define LONG_PRESS_DELAY    90
#define LONG_PRESS_INTERVAL 4
#define DEBOUNCE            2

enum effect
{
  OFF = 0,
  WHITE = 1,
  SOLID = 2,
  RAINBOW_GLOBAL = 3,
  RAINBOW_LEFT = 4,
  RAINBOW_RIGHT = 5,
  RAINBOW_UP = 6,
  RAINBOW_DOWN = 7,
  RAINBOW_RADIAL = 8,
  BEACH_BALL = 9,
  GHOST_IN_THE_SHELL = 10,
  RANDOMIZED = 11
};
#define MAX_EFFECT 11

#define RED     0
#define YELLOW  6000
#define GREEN   12000
#define CYAN    18000
#define BLUE    24000
#define PURPLE  30000

#if defined DECENTXE
#define LED_COUNT 67
const uint8_t led_coords[LED_COUNT][2] PROGMEM = {
  { 255, 0 }, { 228, 0 }, { 201, 0 }, { 174, 0 }, { 148, 0 },
  { 0, 30 }, { 18, 30 }, { 36, 30 }, { 54, 30 }, { 72, 30 }, { 90, 30 }, { 107, 30 }, { 127, 30 }, { 143, 30 }, { 161, 30 }, { 179, 30 }, { 197, 30 }, { 215, 30 }, { 233, 30 }, { 251, 30 },
  { 246, 48 }, { 224, 48 }, { 206, 48 }, { 188, 48 }, { 170, 48 }, { 152, 48 }, { 134, 48 }, { 116, 48 }, { 99, 48 }, { 81, 48 }, { 63, 48 }, { 45, 48 }, { 27, 48 }, { 4, 48 },
  { 7, 66 }, { 31, 66 }, { 49, 66 }, { 67, 66 }, { 85, 66 }, { 103, 66 }, { 121, 66 }, { 139, 66 }, { 157, 66 }, { 175, 66 }, { 193, 66 }, { 210, 66 }, { 228, 66 }, { 249, 66 },
  { 251, 84 }, { 226, 84 }, { 202, 84 }, { 184, 84 }, { 166, 84 }, { 148, 84 }, { 130, 84 }, { 112, 84 }, { 94, 84 }, { 76, 84 }, { 58, 84 }, { 40, 84 }, { 16, 84 },
  { 76, 102 }, { 101, 102 }, { 125, 102 }, { 150, 102 }, { 175, 102 }, {180, 102}
};
#define CENTER_X 127
#define CENTER_Y 60
#define HEIGHT   102

#elif defined DECENTXE_LP
#define LED_COUNT 67
const uint8_t led_coords[LED_COUNT][2] PROGMEM = {
  { 255, 0 }, { 228, 0 }, { 201, 0 }, { 174, 0 }, { 148, 0 },
  { 0, 30 }, { 18, 30 }, { 36, 30 }, { 54, 30 }, { 72, 30 }, { 90, 30 }, { 107, 30 }, { 127, 30 }, { 143, 30 }, { 161, 30 }, { 179, 30 }, { 197, 30 }, { 215, 30 }, { 242, 30 },
  { 249, 57 }, {237, 46}, { 224, 48 }, { 206, 48 }, { 188, 48 }, { 170, 48 }, { 152, 48 }, { 134, 48 }, { 116, 48 }, { 99, 48 }, { 81, 48 }, { 63, 48 }, { 45, 48 }, { 27, 48 }, { 4, 48 },
  { 7, 66 }, { 31, 66 }, { 49, 66 }, { 67, 66 }, { 85, 66 }, { 103, 66 }, { 121, 66 }, { 139, 66 }, { 157, 66 }, { 175, 66 }, { 193, 66 }, { 210, 66 }, { 228, 66 },
  { 251, 84 }, { 226, 84 }, { 202, 84 }, { 184, 84 }, { 166, 84 }, { 148, 84 }, { 130, 84 }, { 112, 84 }, { 94, 84 }, { 76, 84 }, { 58, 84 }, { 40, 84 }, { 11, 84 },
  {57, 102}, {72, 102}, { 99, 102 }, { 125, 102 }, { 152, 102 }, { 178, 102 }, { 194, 102 }
};
#define CENTER_X 127
#define CENTER_Y 60
#define HEIGHT   102

#elif defined DECENTXL
#define LED_COUNT 67
const uint8_t led_coords[LED_COUNT][2] PROGMEM = {
  { 255, 0 }, { 255, 16 }, { 255, 16 }, { 255, 47 }, { 255, 62 },
  { 0, 0 }, { 16, 0 }, { 32, 0 }, { 48, 0 }, { 63, 0 }, { 79, 0 }, { 95, 0 }, { 111, 0 }, { 127, 0 }, { 143, 0 }, { 159, 0 }, { 175, 0 }, { 190, 0 }, { 214, 0 },
  { 220, 23 }, { 210, 15 }, { 198, 16 }, {182, 16}, { 166, 16 }, { 151, 16 }, { 135, 16 }, { 119, 16 }, { 103, 16 }, { 87, 16 }, { 71, 16 }, { 55, 16 }, { 40, 16 }, { 24, 16 }, { 4, 16 },
  { 6, 31 }, { 28, 31 }, { 43, 31 }, { 59, 31 }, { 75, 31 }, { 91, 31 }, { 107, 31 }, { 123, 31 }, { 139, 31 }, { 155, 31 }, { 170, 31 }, { 186, 31 }, { 202, 31 },
  { 222, 47 }, { 200, 47 }, { 178, 47 }, { 162, 47 }, { 146, 47 }, { 131, 47 }, { 115, 47 }, { 99, 47 }, { 83, 47 }, { 67, 47 }, { 51, 47 }, { 35, 47 }, { 10, 47 },
  { 50, 62 }, { 63, 62 }, { 85, 62 }, { 109, 62 }, { 133, 62 }, { 155, 62 }, { 168, 62 }
};
#define CENTER_X 127
#define CENTER_Y 31
#define HEIGHT   62
#endif

uint8_t  base_wheel = 0;
uint32_t base_color = 0;
uint32_t frame = UINT16_MAX - 100; // Start high so a bug in cycling back to the origin shows early when debugging
int effect_btn_pressed = -1;
int hue_btn_pressed = -1;

#define MAX_HUE         36000
#define MAX_SPEED       5
#define MAX_BRIGHTNESS  255

// Initial settings; these can be changed at runtime through the buttons and will be saved to EEPROM on change
struct Settings {
  uint16_t checksum;
  enum effect effect;
  uint8_t speed; // 1-8
  uint8_t brightness;
  uint16_t hue;
};

uint16_t settingsChecksum(Settings settings)
{
  return settings.hue + settings.brightness + settings.speed + settings.effect;
}

Settings settings = {0, RAINBOW_RADIAL, 1, MAX_BRIGHTNESS >> 4, PURPLE};

unsigned long lastSettingsUpdate = 0; // never
#define SETTINGS_PERISTENCE_DELAY 3000 // ms

Adafruit_NeoPixel pixels = Adafruit_NeoPixel(LED_COUNT, PIXEL_PIN);

// Converts a hue in hundredths of degrees (0-36000)) to an RGB pixel color
uint32_t hue(uint32_t hue) 
{
  // The library expects a hue from 0 to 65535, we use hundredths of degrees, so 0-36000
  // This multiplies by 65536 then divides by 36000, so 0 -> 0 and 35999 -> 65535, approximately
  // No overflow check is done, make sure upstream to keep the hue within [0, 36000[
  return pixels.ColorHSV((uint16_t)(((hue << 16) / MAX_HUE) & 0xFFFF), 255, 255);
}

// Temporally and spatially cycles hues
uint32_t cycleHue(uint16_t t, uint8_t d) {
  // Add space and time, normalize to 16 bits
  return pixels.ColorHSV((uint16_t)(((uint32_t)t + ((uint32_t)d) << 8) & 0xFFFF), 255, 255);
}

// Converts RGB components into a pixel color
uint32_t rgb(uint8_t r, uint8_t g, uint8_t b)
{
  return pixels.Color(r, g, b);
}

// Some global state used by animations
#define SPRITE_COUNT 8
uint16_t sprites_x[SPRITE_COUNT];
uint16_t sprites_y[SPRITE_COUNT];
uint32_t diag_state = hue(CYAN);

void setup() 
{
  srand(millis());
  // Set the pin modes and pullups
  pinMode(PIXEL_PIN, OUTPUT);
  pinMode(EFFECT_BTN_PIN, INPUT_PULLUP);
  pinMode(HUE_BTN_PIN, INPUT_PULLUP);

  // Start up the NeoPixels
  pixels.begin();
  pixels.setBrightness(settings.brightness);

  // Init the sprites;
  for (int i=0; i < SPRITE_COUNT; i++)
  {
    sprites_x[i] = INT_MIN;
    sprites_y[i] = INT_MIN;
  }

  // Read settings from EEPROM if the checksum is correct
  Settings epromSettings;
  EEPROM.get(0, epromSettings);
  if (epromSettings.checksum == settingsChecksum(epromSettings))
  {
    settings = epromSettings;
  }
  else
  {
    diag_state = hue(RED);
  }
}

void loop() 
{
  uint32_t moment = frame << settings.speed;
  switch(settings.effect)
  {
    case OFF:
      paintSolid(rgb(0, 0, 0));
      break;
    case WHITE:
      paintSolid(rgb(255, 255, 255));
      break;
    case SOLID:
      paintSolid(hue(settings.hue));
      break;
    case RANDOMIZED:
      if (frame % (1 << (MAX_SPEED - settings.speed + 1)) == 0)
      {
        pixels.setPixelColor(rand() % LED_COUNT, hue(rand() % MAX_HUE));
      }
      break;
    case RAINBOW_GLOBAL:
      for(int i=0; i < LED_COUNT; i++) 
      {
        pixels.setPixelColor(i, cycleHue(moment >> 3, 0));
      }
      break;
    case RAINBOW_LEFT:
      for(int i=0; i < LED_COUNT; i++)
      {
        uint16_t x = fetchCoord(i, 0);
        pixels.setPixelColor(i, cycleHue(moment >> 2, x));
      }
      break;
    case RAINBOW_RIGHT:
      for(int i=0; i < LED_COUNT; i++)
      {
        uint8_t x = fetchCoord(i, 0);
        pixels.setPixelColor(i, cycleHue(moment >> 2, 255 - x));
      }
      break;
    case RAINBOW_UP:
      for(int i=0; i < LED_COUNT; i++)
      {
        uint8_t y = fetchCoord(i, 1);
        pixels.setPixelColor(i, cycleHue(moment >> 2, y));
      }
      break;
    case RAINBOW_DOWN:
      for(int i=0; i < LED_COUNT; i++)
      {
        uint8_t y = fetchCoord(i, 1);
        pixels.setPixelColor(i, cycleHue(moment >> 2, 255 - y));
      }
      break;
    case RAINBOW_RADIAL:
      for(int i=0; i < LED_COUNT; i++)
      {
        float x = fetchCoord(i, 0) - CENTER_X;
        float y = fetchCoord(i, 1) - CENTER_Y;
        uint8_t distFromCenter = sqrt(x*x + y*y);
        pixels.setPixelColor(i, cycleHue(moment >> 2, 255 - distFromCenter));
      }
      break;
    case BEACH_BALL:
      for(int i=0; i < LED_COUNT; i++)
      {
        float x = 0.0 + fetchCoord(i, 0) - CENTER_X;
        float y = 0.0 + fetchCoord(i, 1) - CENTER_Y;
        uint8_t angle = atan2f(y, x) * 127 / M_PI;
        pixels.setPixelColor(i, cycleHue(moment >> 2, angle));
      }
      break;
    case GHOST_IN_THE_SHELL:
      // Look for a droplet that is not already falling every 5 cycles, move the others down
      bool foundEmpty = false;
      for (int i=0; i < SPRITE_COUNT; i++)
      {
        int sprite_x = sprites_x[i];
        int sprite_y = sprites_y[i];
        if (frame % 5 == 0 && !foundEmpty && sprite_x == INT_MIN)
        {
          sprite_x = sprites_x[i] = rand() % 2040;
          sprite_y = sprites_y[i] = -(rand() % 800);
          foundEmpty = true;
        }
        if (sprite_x != INT_MIN)
        {
          sprite_y = sprites_y[i] = sprite_y + (1 << settings.speed);
          if (sprite_y > (HEIGHT << 3) + 300)
          {
            sprites_x[i] = INT_MIN;
            sprites_y[i] = INT_MIN;
          }
        }
      }
      // Scan the LEDs and light them up depending on droplet proximity
      for(int i=0; i < LED_COUNT; i++)
      {
        int intensity = 10;
        int x = fetchCoord(i, 0) << 3;
        int y = fetchCoord(i, 1) << 3;
        for (int j=0; j < SPRITE_COUNT; j++)
        {
          int sprite_x = sprites_x[j];
          int sprite_y = sprites_y[j];
          if (abs(sprite_x - x) < 72 && y < sprite_y && y + 720 > sprite_y)
          {
            intensity += ((y - sprite_y) >> 1) + 240;
          }
        }
        pixels.setPixelColor(i, rgb(0, (uint8_t)(intensity > 255 ? 255 : intensity), 0));
      }
      break;
    default:
      paintSolid(rgb(0, 0, 0));
      break;
  }

  // Read the buttons
  int effect_btn_state = digitalRead(EFFECT_BTN_PIN);
  if (effect_btn_state == LOW)
  {
    effect_btn_pressed++;
    if (effect_btn_pressed > LONG_PRESS_DELAY)
    {
      // Long press -> cycle brightness
      if (effect_btn_pressed % LONG_PRESS_INTERVAL == 0)
      {
        settings.brightness = (settings.brightness + 1) % MAX_BRIGHTNESS;
        pixels.setBrightness(settings.brightness);
        lastSettingsUpdate = millis();
      }
    }
  }
  else
  {
    if (effect_btn_pressed > DEBOUNCE && effect_btn_pressed < LONG_PRESS_DELAY)
    {
      // Short press -> cycle effects
      settings.effect = settings.effect == MAX_EFFECT ? OFF : settings.effect + 1;
      lastSettingsUpdate = millis();
    }
    effect_btn_pressed = -1;
  }
  
  int hue_btn_state = digitalRead(HUE_BTN_PIN);
  if (hue_btn_state == LOW)
  {
    hue_btn_pressed++;
    if (hue_btn_pressed > LONG_PRESS_DELAY)
    {
      // Long press -> cycle hue one degree at a time
      if (hue_btn_pressed % LONG_PRESS_INTERVAL == 0)
      {
        settings.hue = (settings.hue + MAX_HUE / 360) % MAX_HUE;
        lastSettingsUpdate = millis();
      }
    }
  }
  else
  {
    if (hue_btn_pressed > DEBOUNCE && hue_btn_pressed < LONG_PRESS_DELAY)
    {
      // Short press -> cycle speed
      settings.speed = (settings.speed + 1) % MAX_SPEED;
      lastSettingsUpdate = millis();
    }
    hue_btn_pressed = -1;
  }

  if (lastSettingsUpdate != 0)
  {
    diag_state = hue(YELLOW);
  }
  // Persist settings if there's been a change, after a delay, to avoid writing to the EEPROM too frequently
  if (lastSettingsUpdate != 0 && millis() - lastSettingsUpdate > SETTINGS_PERISTENCE_DELAY) {
    settings.checksum = settingsChecksum(settings);
    EEPROM.put(0, settings);
    lastSettingsUpdate = 0;
    diag_state = hue(GREEN);
  }

  #ifdef DIAGNOSTICS_MODE]
  pixels.setPixelColor(0, diag_state);
  pixels.setPixelColor(1, hue(MAX_HUE * settings.effect / MAX_EFFECT));
  pixels.setPixelColor(2, hue(MAX_HUE * settings.brightness / MAX_BRIGHTNESS));
  pixels.setPixelColor(3, hue(settings.hue));
  pixels.setPixelColor(4, hue(MAX_HUE * settings.speed / MAX_SPEED));

  // Color refs on the top row
  pixels.setPixelColor(5, hue(RED));
  pixels.setPixelColor(6, hue(YELLOW));
  pixels.setPixelColor(7, hue(GREEN));
  pixels.setPixelColor(8, hue(CYAN));
  pixels.setPixelColor(9, hue(BLUE));
  pixels.setPixelColor(10, hue(PURPLE));
  #endif

  // Display the frame and advance it
  pixels.show();
  frame = (frame + 1) % UINT16_MAX;
}


void paintSolid(uint32_t c) 
{
  for(int i=0; i < LED_COUNT; i++) 
  {
      pixels.setPixelColor(i, c);
  }
}

uint8_t fetchCoord(int led, int coord) {
  return pgm_read_byte(&(led_coords[led][coord]));
}
