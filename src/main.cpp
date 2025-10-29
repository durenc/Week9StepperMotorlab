// main.cpp
#include <Arduino.h>
#include "Stepper.h"

// ================== User hardware ==================
Stepper xAxis = Stepper(5, 4, 3, 2, 12);  // step, dir, min, max, enable
Stepper yAxis = Stepper(6, 7, 10, 9, 8);  // step, dir, min, max, enable

// ============ Bresenham low-level drawing ============
static void bresenhamLine(Stepper& x, Stepper& y,
                          long x0, long y0, long x1, long y1,
                          unsigned long stepDelayUs = 500)
{
  long dx = labs(x1 - x0);
  long dy = labs(y1 - y0);
  int sx = (x0 < x1) ? 1 : -1;
  int sy = (y0 < y1) ? 1 : -1;
  long err = dx - dy;

  long cx = x0;
  long cy = y0;

  // Move to starting point (blocking)
  x.moveToBlocking(cx);
  y.moveToBlocking(cy);

  while (true) {
    if (cx == x1 && cy == y1) break;

    long e2 = 2 * err;
    bool stepped = false;

    if (e2 > -dy) {
      err -= dy;
      cx += sx;
      x.setDirection(sx > 0);
      x.stepOnce();
      stepped = true;
    }
    if (e2 < dx) {
      err += dx;
      cy += sy;
      y.setDirection(sy > 0);
      y.stepOnce();
      stepped = true;
    }

    if (stepped) delayMicroseconds(stepDelayUs);
  }
}

// ================== Minimal stick font ==================
// Grid: x in [0..4], y in [0..6]. Sentinels:
// 127,127 = pen-up marker (ignored for cursive mode)
// 126,126 = end of glyph
// Coordinates stored as pairs: x,y,x,y,...
static const int8_t GLYPH_A[] = {
  0,0, 0,6, 127,127, 4,0, 4,6, 127,127, 0,3, 4,3, 126,126
};
static const int8_t GLYPH_B[] = {
  0,0, 0,6, 127,127, 0,6, 3,6, 4,5, 4,4, 3,3, 0,3,
  127,127, 0,3, 3,3, 4,2, 4,1, 3,0, 0,0, 126,126
};
static const int8_t GLYPH_C[] = {
  4,6, 1,6, 0,5, 0,1, 1,0, 4,0, 126,126
};
static const int8_t GLYPH_D[] = {
  0,0, 0,6, 127,127, 0,6, 3,6, 4,5, 4,1, 3,0, 0,0, 126,126
};
static const int8_t GLYPH_E[] = {
  4,6, 0,6, 0,0, 4,0, 127,127, 0,3, 3,3, 126,126
};
static const int8_t GLYPH_F[] = {
  0,6, 0,0, 127,127, 0,6, 4,6, 127,127, 0,3, 3,3, 126,126
};
static const int8_t GLYPH_G[] = {
  4,6, 1,6, 0,5, 0,1, 1,0, 4,0, 4,3, 2,3, 126,126
};
static const int8_t GLYPH_H[] = {
  0,6, 0,0, 127,127, 4,6, 4,0, 127,127, 0,3, 4,3, 126,126
};
static const int8_t GLYPH_I[] = {
  0,6, 4,6, 127,127, 2,6, 2,0, 127,127, 0,0, 4,0, 126,126
};
static const int8_t GLYPH_J[] = {
  4,6, 2,6, 2,1, 1,0, 0,0, 126,126
};
static const int8_t GLYPH_K[] = {
  0,6, 0,0, 127,127, 4,6, 0,3, 4,0, 126,126
};
static const int8_t GLYPH_L[] = {
  0,6, 0,0, 4,0, 126,126
};
static const int8_t GLYPH_M[] = {
  0,0, 0,6, 2,3, 4,6, 4,0, 126,126
};
static const int8_t GLYPH_N[] = {
  0,0, 0,6, 4,0, 4,6, 126,126
};
static const int8_t GLYPH_O[] = {
  1,0, 3,0, 4,1, 4,5, 3,6, 1,6, 0,5, 0,1, 1,0, 126,126
};
static const int8_t GLYPH_P[] = {
  0,0, 0,6, 127,127, 0,6, 3,6, 4,5, 4,4, 3,3, 0,3, 126,126
};
static const int8_t GLYPH_Q[] = {
  1,0, 3,0, 4,1, 4,5, 3,6, 1,6, 0,5, 0,1, 1,0, 127,127, 2,2, 4,0, 126,126
};
static const int8_t GLYPH_R[] = {
  0,0, 0,6, 127,127, 0,6, 3,6, 4,5, 4,4, 3,3, 0,3, 127,127, 0,3, 4,0, 126,126
};
static const int8_t GLYPH_S[] = {
  4,6, 1,6, 0,5, 1,4, 3,3, 4,2, 3,1, 1,0, 0,0, 126,126
};
static const int8_t GLYPH_T[] = {
  0,6, 4,6, 127,127, 2,6, 2,0, 126,126
};
static const int8_t GLYPH_U[] = {
  0,6, 0,1, 1,0, 3,0, 4,1, 4,6, 126,126
};
static const int8_t GLYPH_V[] = {
  0,6, 2,0, 4,6, 126,126
};
static const int8_t GLYPH_W[] = {
  0,6, 1,0, 2,3, 3,0, 4,6, 126,126
};
static const int8_t GLYPH_X[] = {
  0,6, 4,0, 127,127, 4,6, 0,0, 126,126
};
static const int8_t GLYPH_Y[] = {
  0,6, 2,3, 4,6, 127,127, 2,3, 2,0, 126,126
};
static const int8_t GLYPH_Z[] = {
  0,6, 4,6, 0,0, 4,0, 126,126
};
static const int8_t GLYPH_SPACE[] = { 126,126 };
static const int8_t GLYPH_DASH[]  = { 0,3, 4,3, 126,126 };
static const int8_t GLYPH_DOT[]   = { 2,0, 2,0, 126,126 };

struct Glyph { char c; const int8_t* data; };
static const Glyph FONT[] = {
  {'A',GLYPH_A},{'B',GLYPH_B},{'C',GLYPH_C},{'D',GLYPH_D},{'E',GLYPH_E},
  {'F',GLYPH_F},{'G',GLYPH_G},{'H',GLYPH_H},{'I',GLYPH_I},{'J',GLYPH_J},
  {'K',GLYPH_K},{'L',GLYPH_L},{'M',GLYPH_M},{'N',GLYPH_N},{'O',GLYPH_O},
  {'P',GLYPH_P},{'Q',GLYPH_Q},{'R',GLYPH_R},{'S',GLYPH_S},{'T',GLYPH_T},
  {'U',GLYPH_U},{'V',GLYPH_V},{'W',GLYPH_W},{'X',GLYPH_X},{'Y',GLYPH_Y},
  {'Z',GLYPH_Z},{' ',GLYPH_SPACE},{'-',GLYPH_DASH},{'.',GLYPH_DOT},
};
static const uint8_t FONT_COUNT = sizeof(FONT)/sizeof(FONT[0]);

static const int8_t* glyphData(char c) {
  if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
  for (uint8_t i = 0; i < FONT_COUNT; ++i) {
    if (FONT[i].c == c) return FONT[i].data;
  }
  return GLYPH_SPACE;
}

// ============ Cursive-style glyph drawing (no pen lifts) ============
static int drawGlyph(Stepper& x, Stepper& y, long ox, long oy,
                     char ch, int scaleSteps, int letterSpacingSteps,
                     unsigned long stepDelayUs)
{
  const int8_t* p = glyphData(ch);
  int8_t x0, y0;
  bool firstPoint = true;
  long prevX = 0, prevY = 0;
  const int maxX = 4; // glyph width in grid units

  while (true) {
    x0 = *p++; y0 = *p++;
    if (x0 == 126 && y0 == 126) break;       // end glyph
    if (x0 == 127 && y0 == 127) continue;    // ignore pen-up markers

    long gx = ox + (long)x0 * scaleSteps;
    long gy = oy + (long)y0 * scaleSteps;

    if (firstPoint) {
      x.moveToBlocking(gx);
      y.moveToBlocking(gy);
      firstPoint = false;
    } else {
      bresenhamLine(x, y, prevX, prevY, gx, gy, stepDelayUs);
    }
    prevX = gx;
    prevY = gy;
  }
  return (maxX + 1) * scaleSteps + letterSpacingSteps; // advance cursor
}

// ================== Public API: drawText ==================
void drawText(const char* text,
              long startX, long startY,
              int scaleSteps = 20,
              int letterSpacingSteps = 3,       // small spacing for cursive joining
              unsigned long stepDelayUs = 400)  // speed
{
  long cursorX = startX;
  long cursorY = startY;

  for (const char* p = text; *p; ++p) {
    if (*p == '\n') {
      cursorY -= (7 * scaleSteps + 3 * scaleSteps); // simple newline
      cursorX  = startX;
      continue;
    }
    int adv = drawGlyph(xAxis, yAxis, cursorX, cursorY, *p,
                        scaleSteps, letterSpacingSteps, stepDelayUs);
    cursorX += adv;
  }
}

// ================== Arduino setup/loop ==================
void setup() {
  xAxis.begin();
  yAxis.begin();

  xAxis.enable();
  yAxis.enable();

  xAxis.homeBlocking();
  yAxis.homeBlocking();

  // Optional: move to a start position
  xAxis.moveToBlocking(200);
  yAxis.moveToBlocking(200);

  // Draw once during setup. Adjust parameters to your mechanics.
  // scaleSteps: glyph size in steps per grid unit
  // letterSpacingSteps: keep small so letters connect
  // stepDelayUs: smaller is faster
  drawText("HELLO WORLD", 200, 200, 20, 2, 300);

  // Park after drawing
  // xAxis.moveToBlocking(0);
  // yAxis.moveToBlocking(0);
}

void loop() {
  // If you later use non-blocking motion, keep update calls.
  unsigned long nowMicros = micros();
  xAxis.update(nowMicros);
  nowMicros = micros();
  yAxis.update(nowMicros);
}
