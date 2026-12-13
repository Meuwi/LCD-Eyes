// LCD-Augen für Figuren (Panda, Pony …) – https://github.com/Meuwi/LCD-Eyes
// Augen-Design erzeugt mit dem Augen-Studio von MEUWI, ergänzt um WLAN-Steuerung und Taster.
// Lizenz: MIT – siehe LICENSE
//
// Augen – erzeugt mit dem Augen-Studio v2.0
// 2x GC9A01 (240x240) an ESP32-C3 (Super Mini, DevKitM …)
// Bibliothek: LovyanGFX | Arduino-Board: "ESP32C3 Dev Module"
//
// Verdrahtung (beide Displays parallel, nur CS getrennt):
//   VCC -> 5V (Display-Module mit Spannungsregler U3) | GND -> GND | SCL -> GPIO4 | SDA -> GPIO6
//   DC  -> GPIO3 | RST -> GPIO1 | CS links -> GPIO7 | CS rechts -> GPIO0

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#define PIN_SCK   4
#define PIN_MOSI  6
#define PIN_DC    3
#define PIN_RST   1
#define PIN_CS_L  7
#define PIN_CS_R  0

// Einbau-Drehung je Display (im Uhrzeigersinn): 0 = 0°, 1 = 90°, 2 = 180°, 3 = 270°, 4–7 = dasselbe gespiegelt
#define ROT_L     0
#define ROT_R     0

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_GC9A01 _panel;
  lgfx::Bus_SPI      _bus;
public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host    = SPI2_HOST;
      cfg.spi_mode    = 0;
      cfg.freq_write  = 27000000;
      cfg.freq_read   = 16000000;
      cfg.spi_3wire   = true;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk    = PIN_SCK;
      cfg.pin_mosi    = PIN_MOSI;
      cfg.pin_miso    = -1;
      cfg.pin_dc      = PIN_DC;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs       = -1;          // CS wird manuell umgeschaltet
      cfg.pin_rst      = PIN_RST;
      cfg.pin_busy     = -1;
      cfg.panel_width  = 240;
      cfg.panel_height = 240;
      cfg.readable     = false;
      cfg.invert       = true;        // Farben negativ? -> false
      cfg.rgb_order    = false;       // Rot/Blau vertauscht? -> true
      cfg.bus_shared   = false;
      _panel.config(cfg);
    }
    setPanel(&_panel);
  }
};

LGFX lcd;
LGFX_Sprite spr(&lcd);

// ================= DESIGN =================
const uint16_t COL_FUR    = 0x0841;
const uint16_t COL_LASH   = 0x0000;
const uint16_t COL_LIMBUS = 0x1881;
const uint16_t COL_STRAND = 0xAB87;
const uint16_t COL_PUPIL  = 0x0840;
const uint16_t COL_SHINE  = 0xFFFF;
const uint16_t COL_VEIN   = 0xB083;
const uint16_t COL_ARC    = 0xD71D;
const uint16_t COL_HAPPY  = 0xFD03;
const uint16_t COL_HAPPY_BG = 0x0863;
const uint16_t COL_HEART  = 0xFA71;
const uint16_t COL_STAR   = 0xFE87;
const uint16_t COL_KO     = 0xF79E;
const uint16_t COL_DIZZY  = 0xBD3F;
const uint16_t COL_TEAR   = 0x6E1F;
const uint16_t COL_BLUSH  = 0xFC75;
const int      SCLERA_N   = 6;
const uint16_t SCLERA_RING[SCLERA_N + 1] = { 0xA534, 0xB595, 0xC5F7, 0xCE79, 0xDEDA, 0xEF3C, 0xF79D };
const int      IRIS_N     = 7;
const uint16_t IRIS_RING[IRIS_N] = { 0x3902, 0x4962, 0x51A3, 0x61E3, 0x7244, 0x7A85, 0x8AC5 };
const int      GLOW_N     = 5;
const uint16_t GLOW_RING[GLOW_N] = { 0xA285, 0xBA44, 0xD204, 0xE9C4, 0xF984 };
const int      IRIS_GRAD  = 0;      // 0 rund, 1 senkrecht
const int      IRIS_FIX   = 0;       // 1 = Iris steht fest, nur Pupille bewegt
const int      IRIS_SHAPE = 0;     // 0 Kreis, 1 abgerundetes Dreieck
const float    IRIS_ROT   = 0.0f;   // Drehung des Dreiecks (gespiegelt je Auge)
const float    IRIS_OFF_X = 0.0f;  // Versatz zur Nase
const float    IRIS_OFF_Y = 0.0f;  // Versatz hoch/runter
const float    IRIS_RATIO = 0.65f;  // Breite des Ovals
const int      SHINE_MIRROR = 0;  // 1 = Glanzpunkte links/rechts gespiegelt
const float    RIM_W      = 0.0f;       // Augenrand in Lidfarbe
const float    PUPIL_TILT = 0.0f; // Neigung des Schlitzes (gespiegelt je Auge)
const float    PUPIL_OFF_X = 0.0f;
const float    PUPIL_OFF_Y = 0.0f;
const int      IRIS_V_N   = 24;
const uint16_t IRIS_V[IRIS_V_N] = { 0x3902, 0x3922, 0x4142, 0x4142, 0x4962, 0x4963, 0x5183, 0x51A3, 0x51A3, 0x59C3, 0x59C3, 0x61E3, 0x6204, 0x6A04, 0x6A24, 0x6A24, 0x7244, 0x7264, 0x7A64, 0x7A84, 0x8285, 0x82A5, 0x82C5, 0x8AC5 };

// Adern: x0, y0, x1, y1, Dicke – je Auge ein eigenes Muster
const int     VEIN_NL = 0;
const int16_t VEINS_L[][5] = { {0, 0, 0, 0, 0} };
const int     VEIN_NR = 0;
const int16_t VEINS_R[][5] = { {0, 0, 0, 0, 0} };

const float SHADE_W     = 14.0f;
const float IRIS_R      = 80.0f;
const float LIMBUS_W    = 4.0f;
const int   STRANDS     = 20;
const float STRAND_LEN  = 0.70f;
const int   PUPIL_SHAPE = 0;     // 0 rund, 1 Schlitz, 2 Herz, 3 Ring, 4 Ziege
const float PUPIL_R     = 44.0f;
const float PUPIL_RATIO = 0.60f;
const float GLOW_W      = 0.0f;
const float BREATH_AMP  = 0.06f;
const float BREATH_MS   = 3500.0f;
const float SHINE1 = 17.0f, SHINE2 = 8.0f, SHINE3 = 4.0f;
const float SHINE_X = -24.0f, SHINE_Y = -28.0f;
const float ARC_W = 0.0f, ARC_R = 60.0f, ARC_FROM = 200.0f, ARC_SPAN = 70.0f;

// Symbole (Freude, Herz, Stern, X, Spirale)
const float HAPPY_SIZE  = 78.0f;
const float HAPPY_THICK = 11.0f;
const float HAPPY_OPEN  = 26.0f;
const float HAPPY_WIG   = 1.0f;
const float HAPPY_ROCK  = 10.0f, HAPPY_ROCK_MS = 520.0f;
const float HAPPY_PULSE = 0.10f, HAPPY_PULSE_MS = 380.0f;
const float HAPPY_WIG_MS = 180.0f;

const float LID_UPPER  = 0.00f;
const float LID_LOWER  = 0.00f;
const float ARCH_UP    = 70.0f;
const float ARCH_LOW   = 60.0f;
const float TILT       = 0.0f;
const float LASH_W     = 0.0f;
const float LID_FOLLOW = 0.40f;

const float GAZE_X     = 35.0f;
const float GAZE_Y     = 25.0f;
const float GAZE_SPEED = 0.30f;
const long  PAUSE_MIN  = 400, PAUSE_MAX = 3000;
const long  CENTER_PCT = 25;
const long  BLINK_MS   = 200;
const long  BLINK_MIN  = 2000, BLINK_MAX = 6000;
const long  DOUBLE_PCT = 15;

// Emotionen
#define KEEP -999.0f   // Wert aus dem Design übernehmen
// Zustand eines Auges pro Bild (muss vor allen Funktionen stehen, sonst meldet Arduino "'Look' does not name a type")
struct Look { float upC, loC, tilt, arch, lowArch, pupil, iris, blink, tears, blush; };
struct Emo {
  int8_t sym;          // 0 Ausdruck, 1 > <, 2 Herz, 3 Stern, 4 X, 5 Spirale
  float up, lo, tilt, arch, lowArch, pupil, iris, gx, gy, speed, sacc, range, jitter, droop, asym;
  uint8_t scan, tears, blush, wink, noBlink;
  float blinkMul;
  uint8_t weight;
};
const int  EMO_MODE = 1;        // 0 aus, 1 Zufall, 2 der Reihe nach
const long EMO_PAUSE_MIN = 6000, EMO_PAUSE_MAX = 15000;
const long EMO_DUR_MIN = 2000, EMO_DUR_MAX = 4000;
const float EMO_TRANS = 350.0f;
const int EMO_N = 16;
const Emo EMOS[] = {
  {1, KEEP, KEEP, KEEP, KEEP, KEEP, 1.00f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Freude > <
  {2, KEEP, KEEP, KEEP, KEEP, KEEP, 1.00f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Verliebt
  {3, KEEP, KEEP, KEEP, KEEP, KEEP, 1.00f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Begeistert
  {4, KEEP, KEEP, KEEP, KEEP, KEEP, 1.00f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // K.O.
  {5, KEEP, KEEP, KEEP, KEEP, KEEP, 1.00f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Schwindelig
  {0, 0.04f, 0.62f, KEEP, KEEP, -85.00f, 1.12f, 1.00f, 0.00f, -6.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Fröhlich
  {0, KEEP, 0.55f, KEEP, KEEP, -80.00f, 1.00f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 1, 0, 1.00f, 1},   // Zwinkern
  {0, 0.60f, 0.20f, -40.00f, KEEP, KEEP, 1.20f, 1.00f, 0.00f, 14.00f, 0.40f, 2.20f, 0.50f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Traurig
  {0, 0.64f, 0.30f, -44.00f, KEEP, KEEP, 1.25f, 1.00f, 0.00f, 16.00f, 0.35f, 2.50f, 0.40f, 0.00f, 0.00f, 0.00f, 0, 1, 0, 0, 0, 1.00f, 1},   // Weinen
  {0, 0.66f, 0.30f, 50.00f, KEEP, KEEP, 0.70f, 1.00f, 0.00f, 0.00f, 1.60f, 0.50f, 1.00f, 0.00f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Wütend
  {0, 0.00f, 0.00f, KEEP, KEEP, KEEP, 0.45f, 0.82f, 0.00f, 0.00f, 2.00f, 0.30f, 1.00f, 1.50f, 0.00f, 0.00f, 0, 0, 0, 0, 1, 1.00f, 1},   // Erschrocken
  {0, KEEP, KEEP, KEEP, KEEP, KEEP, 1.35f, 1.00f, 0.00f, 0.00f, 2.60f, 0.22f, 1.20f, 1.20f, 0.00f, 0.00f, 0, 0, 0, 0, 0, 0.35f, 1},   // Aufgeregt
  {0, 0.68f, 0.25f, KEEP, KEEP, KEEP, 1.00f, 1.00f, 0.00f, 10.00f, 0.30f, 2.50f, 0.40f, 0.00f, 0.30f, 0.00f, 0, 0, 0, 0, 0, 1.00f, 1},   // Müde
  {0, 0.66f, 0.62f, 12.00f, KEEP, KEEP, 0.85f, 1.00f, 0.00f, 0.00f, 1.00f, 1.00f, 1.00f, 0.00f, 0.00f, 0.00f, 1, 0, 0, 0, 0, 1.00f, 1},   // Misstrauisch
  {0, 0.00f, KEEP, KEEP, KEEP, KEEP, 1.20f, 1.00f, 0.00f, -12.00f, 1.30f, 1.00f, 1.00f, 0.00f, 0.00f, 0.62f, 0, 0, 0, 0, 0, 1.00f, 1},   // Neugierig
  {0, 0.45f, KEEP, KEEP, KEEP, KEEP, 1.15f, 1.00f, -24.00f, 18.00f, 0.60f, 1.60f, 0.30f, 0.00f, 0.00f, 0.00f, 0, 0, 1, 0, 0, 1.00f, 1},   // Verlegen
};
const Emo EMO_NONE = {0, KEEP, KEEP, KEEP, KEEP, KEEP, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 1.0f, 0};
// ==========================================

void selectEye(int eye) {
  digitalWrite(PIN_CS_L, eye == 0 ? LOW : HIGH);
  digitalWrite(PIN_CS_R, eye == 1 ? LOW : HIGH);
}
void deselect() {
  lcd.waitDMA();
  digitalWrite(PIN_CS_L, HIGH);
  digitalWrite(PIN_CS_R, HIGH);
}

// MADCTL-Werte des GC9A01 für Drehung 0–7 (inkl. BGR-Bit)
const uint8_t MADCTL_TAB[8] = { 0x08, 0x68, 0xC8, 0xA8, 0x88, 0x28, 0x48, 0xE8 };
void setMadctl(int eye, uint8_t v) {
  selectEye(eye);
  lcd.startWrite();
  lcd.writeCommand(0x36);
  lcd.writeData(v);
  lcd.endWrite();
  deselect();
}

void fillHeart(int cx, int cy, float s, uint16_t c) {
  float r = s * 0.52f;
  spr.fillCircle(cx - (int)(r * 0.9f), cy - (int)(r * 0.35f), (int)r, c);
  spr.fillCircle(cx + (int)(r * 0.9f), cy - (int)(r * 0.35f), (int)r, c);
  spr.fillTriangle(cx - (int)(r * 1.85f), cy - (int)(r * 0.05f),
                   cx + (int)(r * 1.85f), cy - (int)(r * 0.05f),
                   cx, cy + (int)(r * 1.9f), c);
}

void arcShine(int cx, int cy) {
  if (ARC_W <= 0) return;
  int r0 = (int)(ARC_R - ARC_W / 2), r1 = (int)(ARC_R + ARC_W / 2);
  spr.fillArc(cx, cy, max(0, r0), r1, ARC_FROM, ARC_FROM + ARC_SPAN, COL_ARC);
  float a0 = ARC_FROM * 0.0174533f, a1 = (ARC_FROM + ARC_SPAN) * 0.0174533f;
  int cr = (int)(ARC_W / 2);
  spr.fillCircle(cx + (int)(cosf(a0) * ARC_R), cy + (int)(sinf(a0) * ARC_R), cr, COL_ARC);
  spr.fillCircle(cx + (int)(cosf(a1) * ARC_R), cy + (int)(sinf(a1) * ARC_R), cr, COL_ARC);
}

void thickLine(float x0, float y0, float x1, float y1, float r, uint16_t c) {
  float dx = x1 - x0, dy = y1 - y0, L = sqrtf(dx * dx + dy * dy);
  if (L < 0.01f) return;
  int nx = (int)(-dy / L * r), ny = (int)(dx / L * r);
  int ax = (int)x0, ay = (int)y0, bx = (int)x1, by = (int)y1;
  spr.fillTriangle(ax + nx, ay + ny, bx + nx, by + ny, bx - nx, by - ny, c);
  spr.fillTriangle(ax + nx, ay + ny, bx - nx, by - ny, ax - nx, ay - ny, c);
  spr.fillCircle(ax, ay, (int)r, c);
  spr.fillCircle(bx, by, (int)r, c);
}

void tearDrop(int x, int y) {
  spr.fillCircle(x, y, 10, COL_TEAR);
  spr.fillTriangle(x - 9, y - 4, x + 9, y - 4, x, y - 25, COL_TEAR);
}

float popScale(float t) {
  if (t >= 160) return 1.0f;
  float x = t / 160.0f - 1.0f;
  return 0.55f + 0.45f * (1.0f + 2.70158f * x * x * x + 1.70158f * x * x);
}

void drawSymbol(int side, float t, int sym) {
  spr.fillScreen(COL_FUR);
  spr.fillCircle(120, 120, 119, COL_HAPPY_BG);
  float sc = popScale(t) * (1.0f + HAPPY_PULSE * sinf(6.2832f * t / HAPPY_PULSE_MS));
  float ph = 6.2832f * t / HAPPY_WIG_MS;
  float cx = 120 + side * HAPPY_WIG * sinf(ph), cy = 120 + HAPPY_WIG * 0.6f * sinf(ph * 0.5f + 1.3f);
  float rot = side * HAPPY_ROCK * 0.0174533f * sinf(6.2832f * t / HAPPY_ROCK_MS), cr = cosf(rot), sr = sinf(rot);
  float r = HAPPY_THICK / 2 * sc;
  #define RX(x, y) (cx + (x) * cr - (y) * sr)
  #define RY(x, y) (cy + (x) * sr + (y) * cr)
  if (sym == 1) {                      // Freude > <
    float L = HAPPY_SIZE * sc, a = HAPPY_OPEN * 0.0174533f, hx = L * cosf(a) * 0.5f, hy = L * sinf(a);
    thickLine(RX(-side * hx, -hy), RY(-side * hx, -hy), RX(side * hx, 0), RY(side * hx, 0), r, COL_HAPPY);
    thickLine(RX(side * hx, 0), RY(side * hx, 0), RX(-side * hx, hy), RY(-side * hx, hy), r, COL_HAPPY);
  } else if (sym == 2) {               // Herz
    fillHeart((int)cx, (int)cy, HAPPY_SIZE * 0.72f * sc, COL_HEART);
  } else if (sym == 3) {               // Stern
    float R = HAPPY_SIZE * 0.8f * sc, ri = R * 0.5f, a0 = rot + side * t * 0.0015f - 1.5708f;
    for (int i = 0; i < 10; i++) {
      float a1 = a0 + i * 0.6283f, a2 = a1 + 0.6283f, r1 = (i % 2) ? ri : R, r2 = (i % 2) ? R : ri;
      spr.fillTriangle((int)cx, (int)cy, (int)(cx + cosf(a1) * r1), (int)(cy + sinf(a1) * r1),
                       (int)(cx + cosf(a2) * r2), (int)(cy + sinf(a2) * r2), COL_STAR);
    }
  } else if (sym == 4) {               // K.O. X
    float h = HAPPY_SIZE * 0.42f * sc;
    thickLine(RX(-h, -h), RY(-h, -h), RX(h, h), RY(h, h), r, COL_KO);
    thickLine(RX(-h, h), RY(-h, h), RX(h, -h), RY(h, -h), r, COL_KO);
  } else {                             // Spirale
    float k = HAPPY_SIZE / 78.0f * sc;
    int dr = max(2, (int)(HAPPY_THICK * 0.45f * sc));
    for (int i = 0; i < 90; i++) {
      float a = i * 0.25f + side * t * 0.006f, rr = (3 + i * 0.72f) * k;
      spr.fillCircle((int)(cx + cosf(a) * rr), (int)(cy + sinf(a) * rr), dr, COL_DIZZY);
    }
  }
  #undef RX
  #undef RY
}

// Geneigtes Oval (Pupillen-Schlitz)
void fillTiltEllipse(int cx, int cy, float rx, float ry, float a, uint16_t c) {
  float ca = cosf(a), sa = sinf(a);
  int xp = 0, yp = 0;
  for (int k = 0; k <= 24; k++) {
    float t = k * 0.261799f, x = cosf(t) * rx, y = sinf(t) * ry;
    int xi = cx + (int)(x * ca - y * sa), yi = cy + (int)(x * sa + y * ca);
    if (k > 0) spr.fillTriangle(cx, cy, xp, yp, xi, yi, c);
    xp = xi; yp = yi;
  }
}

// Abgerundetes Dreieck (Iris-Form 1)
void fillRoundTri(int cx, int cy, float R, float a0, uint16_t c) {
  if (R <= 1) return;
  float rc = R * 0.32f, Ri = R - rc, vx[3], vy[3];
  for (int k = 0; k < 3; k++) { vx[k] = cx + cosf(a0 + k * 2.0944f) * Ri; vy[k] = cy + sinf(a0 + k * 2.0944f) * Ri; }
  spr.fillTriangle((int)vx[0], (int)vy[0], (int)vx[1], (int)vy[1], (int)vx[2], (int)vy[2], c);
  for (int k = 0; k < 3; k++) thickLine(vx[k], vy[k], vx[(k + 1) % 3], vy[(k + 1) % 3], rc, c);
}

void drawEye(float gx, float gy, int side, const Look& L, uint32_t now) {
  spr.fillScreen(COL_FUR);

  // Augapfel mit Randschatten
  int R0 = 119 - (int)RIM_W;
  spr.fillCircle(120, 120, R0, SCLERA_RING[0]);
  for (int i = 1; i <= SCLERA_N; i++)
    spr.fillCircle(120, 120, R0 - (int)(SHADE_W * i / SCLERA_N), SCLERA_RING[i]);

  // Adern (jedes Auge eigenes Muster)
  const int16_t (*vv)[5] = side > 0 ? VEINS_L : VEINS_R;
  int vn = side > 0 ? VEIN_NL : VEIN_NR;
  for (int i = 0; i < vn; i++) {
    spr.drawLine(vv[i][0], vv[i][1], vv[i][2], vv[i][3], COL_VEIN);
    if (vv[i][4] > 1) spr.drawLine(vv[i][0] + 1, vv[i][1], vv[i][2] + 1, vv[i][3], COL_VEIN);
  }

  // Iris
  int bx = 120 + (int)(side * IRIS_OFF_X), by = 120 + (int)IRIS_OFF_Y;   // Grundposition der Iris
  int ix = bx + (int)gx, iy = by + (int)gy;
  int qx = IRIS_FIX ? bx : ix, qy = IRIS_FIX ? by : iy;      // Iris fest oder mitbewegt
  float irR = IRIS_R * (IRIS_FIX ? 1.0f : L.iris), rin = irR - LIMBUS_W;
  if (IRIS_SHAPE == 1) {
    float rot = (90 + side * IRIS_ROT) * 0.0174533f;
    if (LIMBUS_W > 0) fillRoundTri(qx, qy, irR, rot, COL_LIMBUS);
    for (int i = 0; i < IRIS_N; i++) fillRoundTri(qx, qy, rin * (1.0f - 0.75f * i / IRIS_N), rot, IRIS_RING[i]);
  } else if (IRIS_SHAPE == 2) {
    if (LIMBUS_W > 0) spr.fillEllipse(qx, qy, max(1, (int)(irR * IRIS_RATIO)), max(1, (int)irR), COL_LIMBUS);
    for (int i = 0; i < IRIS_N; i++) {
      float r = rin * (1.0f - 0.75f * i / IRIS_N);
      spr.fillEllipse(qx, qy, max(1, (int)(r * IRIS_RATIO)), max(1, (int)r), IRIS_RING[i]);
    }
  } else {
  if (LIMBUS_W > 0) spr.fillCircle(qx, qy, (int)irR, COL_LIMBUS);
  if (IRIS_GRAD == 1) {
    int R = (int)rin;
    for (int dy = -R; dy <= R; dy++) {
      int w = (int)sqrtf((float)(R * R - dy * dy));
      spr.drawFastHLine(qx - w, qy + dy, 2 * w + 1, IRIS_V[(dy + R) * IRIS_V_N / (2 * R + 1)]);
    }
  } else {
    for (int i = 0; i < IRIS_N; i++)
      spr.fillCircle(qx, qy, (int)(rin * (1.0f - 0.75f * i / IRIS_N)), IRIS_RING[i]);
  }
  }

  float pr = PUPIL_R * L.pupil;
  for (int k = 0; k < STRANDS; k++) {
    float a  = k * 6.2832f / (float)STRANDS + 0.13f * (k % 3);
    float r0 = pr * 1.05f, r1 = r0 + (rin - r0) * STRAND_LEN;
    spr.drawLine(ix + (int)(cosf(a) * r0), iy + (int)(sinf(a) * r0),
                 ix + (int)(cosf(a) * r1), iy + (int)(sinf(a) * r1), COL_STRAND);
  }

  // Leuchten um die Pupille
  if (GLOW_W > 0)
    for (int i = 0; i < GLOW_N; i++)
      spr.fillCircle(ix, iy, (int)(pr + GLOW_W * (1.0f - (float)i / GLOW_N)), GLOW_RING[i]);

  // Pupille
  int px = ix + (int)(side * PUPIL_OFF_X), py = iy + (int)PUPIL_OFF_Y;
  switch (PUPIL_SHAPE) {
    case 0: spr.fillCircle(px, py, (int)pr, COL_PUPIL); break;
    case 1: fillTiltEllipse(px, py, max(1.0f, pr * PUPIL_RATIO), max(1.0f, pr), side * PUPIL_TILT * 0.0174533f, COL_PUPIL); break;
    case 2: fillHeart(ix, iy, pr, COL_PUPIL); break;
    case 3: spr.fillCircle(ix, iy, (int)pr, COL_PUPIL);
            spr.fillCircle(ix, iy, (int)(pr * 0.55f), IRIS_RING[IRIS_N - 1]); break;
    default: spr.fillEllipse(ix, iy, max(1, (int)pr), max(1, (int)(pr * PUPIL_RATIO)), COL_PUPIL); break;
  }

  // Glanz
  arcShine(ix, iy);
  float sX = SHINE_MIRROR ? side * SHINE_X : SHINE_X;   // Glanzpunkte links/rechts gespiegelt?
  if (SHINE1 > 0) spr.fillCircle(ix + (int)sX, iy + (int)SHINE_Y, (int)SHINE1, COL_SHINE);
  if (SHINE2 > 0) spr.fillCircle(ix - (int)(sX * 0.9f), iy - (int)(SHINE_Y * 0.8f), (int)SHINE2, COL_SHINE);
  if (SHINE3 > 0) spr.fillCircle(ix + (int)(sX * 0.17f), iy + (int)(SHINE_Y * 1.65f), (int)SHINE3, COL_SHINE);

  // Lider
  const float MEET = 140;
  float tilt = L.tilt * side * (1.0f - L.blink);
  float top0 = -L.arch - fabsf(L.tilt) - 12 - LASH_W;
  float ub   = top0 + (MEET - top0) * L.upC + gy * LID_FOLLOW;
  float bot0 = 252 + max(0.0f, L.lowArch);
  float lb   = bot0 + (MEET - bot0) * L.loC + gy * LID_FOLLOW * 0.5f;
  for (int x = 0; x < 240; x++) {
    float dx = (x - 120) / 120.0f;
    int ue = (int)(ub + L.arch * dx * dx + tilt * dx);
    if (ue > 0) spr.fillRect(x, 0, 1, ue, COL_FUR);
    if (LASH_W > 0 && ue + LASH_W > 0) spr.fillRect(x, ue, 1, (int)LASH_W, COL_LASH);
    int le = (int)(lb - L.lowArch * dx * dx);
    if (le < 240) spr.fillRect(x, le, 1, 240 - le, COL_FUR);
  }

  // Wangen & Tränen
  if (L.blush > 0.3f) spr.fillEllipse(120 - side * 48, 214, 26, 9, COL_BLUSH);
  if (L.tears > 0.5f) {
    int tx = 120 - side * 56;
    float dx = (tx - 120) / 120.0f;
    int y0 = min(196, max(150, (int)(lb - L.lowArch * dx * dx) - 6));
    for (int j = 0; j < 2; j++) {
      float ph = (float)((now + j * 550) % 1100) / 1100.0f;
      tearDrop(tx, (int)(y0 + ph * (250 - y0)));
    }
  }
}

float mixK(float b, float v, float k) { return v <= -998.0f ? b : b + (v - b) * k; }
float mulK(float v, float k) { return 1.0f + (v - 1.0f) * k; }
float smooth01(float x) { return x * x * (3 - 2 * x); }

float gx = 0, gy = 0, tx = 0, ty = 0, rangeF = 1, saccF = 1;
uint32_t nextSacc = 0, nextBlink = 1500, blinkStart = 0, lastMs = 0;
bool blinking = false;
int emoIdx = -1, emoPh = 0, emoSeq = -1;   // emoPh: 0 keine, 1 Übergang rein, 2 halten, 3 Übergang raus
uint32_t emoT0 = 0, emoHold = 0, nextEmo = 5000;

void pickTarget(uint32_t now) {
  float gX = GAZE_X * rangeF, gY = GAZE_Y * rangeF;
  if (random(100) < CENTER_PCT) { tx = 0; ty = 0; }
  else {
    float x = random((long)(-gX), (long)gX + 1);
    float y = random((long)(-gY), (long)gY + 1);
    float e = (gX > 0 ? (x / gX) * (x / gX) : 0) + (gY > 0 ? (y / gY) * (y / gY) : 0);
    if (e > 1) { float s = sqrtf(e); x /= s; y /= s; }
    tx = x; ty = y;
  }
  nextSacc = now + (uint32_t)(random(PAUSE_MIN, PAUSE_MAX + 1) * saccF);
}

int pickEmo() {
  if (EMO_N == 0 || EMOS[0].weight == 0) return -1;
  if (EMO_MODE == 2) { emoSeq = (emoSeq + 1) % EMO_N; return emoSeq; }
  long tot = 0;
  for (int i = 0; i < EMO_N; i++) tot += EMOS[i].weight;
  long r = random(tot);
  for (int i = 0; i < EMO_N; i++) { r -= EMOS[i].weight; if (r < 0) return i; }
  return EMO_N - 1;
}

void startEmo(int i, uint32_t now) {
  if (i < 0) { nextEmo = now + 2000; return; }
  emoIdx = i; emoPh = 1; emoT0 = now; blinking = false;
  emoHold = random(EMO_DUR_MIN, EMO_DUR_MAX + 1);
}

// ================= STEUERUNG: WLAN-SEITE + TASTER =================
// Nach dem Start öffnet der ESP32 ein eigenes WLAN. Handy verbinden,
// dann öffnet sich die Seite meist von selbst – sonst http://192.168.4.1 aufrufen.
// After boot the ESP32 opens its own Wi-Fi. Join it with your phone; the page
// usually opens by itself – otherwise browse to http://192.168.4.1
#define USE_WIFI   1                 // 0 = WLAN komplett aus / Wi-Fi off
#define WIFI_SSID  "Panda-Augen"     // Name des WLANs / network name
#define WIFI_PASS  ""                // leer = offen, sonst mind. 8 Zeichen / empty = open, else min. 8 chars
#define BTN_PIN_1  9                 // BOOT-Taster auf dem C3 Super Mini / onboard BOOT button
#define BTN_PIN_2  5                 // optionaler externer Taster: GPIO5 -> Taster -> GND / optional external switch

#include <Preferences.h>
#if USE_WIFI
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
WebServer server(80);
DNSServer dns;
#endif
Preferences prefs;

// Modus: -2 = normal (keine Emotionen), -1 = Auto (Zufall), 0..EMO_N-1 = feste Emotion
int ctrlMode = -1;
const char* EMO_NAMES[] = {"Freude &gt; &lt; / Joy","Verliebt / In love","Begeistert / Starstruck","K.O.","Schwindelig / Dizzy",
  "Fröhlich / Cheerful","Zwinkern / Wink","Traurig / Sad","Weinen / Crying","Wütend / Angry","Erschrocken / Scared",
  "Aufgeregt / Excited","Müde / Tired","Misstrauisch / Suspicious","Neugierig / Curious","Verlegen / Shy"};

void applyMode(int m, uint32_t now, bool save) {
  if (m < -2 || m >= EMO_N) m = -1;
  ctrlMode = m;
  if (m >= 0) { startEmo(m, now); emoHold = 0x7FFFFFFF; }            // bleibt, bis etwas anderes gewählt wird
  else if (emoPh == 1 || emoPh == 2) { emoPh = 3; emoT0 = now; }     // aktuelle Emotion ausblenden
  if (m == -1) nextEmo = now + 3000;
  if (save) prefs.putInt("mode", m);
}

#if USE_WIFI
String pageHtml() {
  String h = F("<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
    "<title>Panda-Augen</title><style>body{font-family:system-ui,sans-serif;background:#15191d;color:#e7ebe4;margin:0;padding:16px}"
    "h1{font-size:20px;margin:0 0 12px}.g{display:grid;grid-template-columns:1fr 1fr;gap:8px}"
    "a{display:block;padding:14px 8px;border-radius:10px;background:#232a30;border:1px solid #2f373e;color:inherit;text-decoration:none;text-align:center;font-weight:600}"
    "a.on{background:#8cc068;color:#132010;border-color:#8cc068}.w{grid-column:1/3}p{color:#98a29b;font-size:13px}</style></head><body>"
    "<h1>Panda-Augen &middot; MEUWI</h1><div class=g>");
  auto btn = [&](int m, const char* n, bool wide) {
    h += "<a class='"; h += (ctrlMode == m ? "on" : ""); h += (wide ? " w" : ""); h += "' href='/set?m="; h += m; h += "'>"; h += n; h += "</a>";
  };
  btn(-2, "Normal", false);
  btn(-1, "Auto (Zufall / random)", false);
  for (int i = 0; i < EMO_N; i++) btn(i, EMO_NAMES[i], false);
  h += F("</div><p>Die Auswahl bleibt, bis du etwas anderes wählst – auch nach dem Ausschalten.<br>"
         "The choice stays until you pick another one – even after power-off.</p></body></html>");
  return h;
}
void handleRoot() { server.send(200, "text/html", pageHtml()); }
void handleSet() {
  if (server.hasArg("m")) applyMode(server.arg("m").toInt(), millis(), true);
  server.sendHeader("Location", "/"); server.send(303);
}
#endif

void controlSetup() {
  prefs.begin("augen", false);
  ctrlMode = prefs.getInt("mode", -1);
  pinMode(BTN_PIN_1, INPUT_PULLUP);
  pinMode(BTN_PIN_2, INPUT_PULLUP);
#if USE_WIFI
  WiFi.mode(WIFI_AP);
  if (strlen(WIFI_PASS) >= 8) WiFi.softAP(WIFI_SSID, WIFI_PASS); else WiFi.softAP(WIFI_SSID);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);   // hilft bei C3-Super-Mini-Boards mit schwacher Antenne
  dns.start(53, "*", WiFi.softAPIP());  // Handy öffnet die Seite automatisch (Captive Portal)
  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.onNotFound([]() { server.sendHeader("Location", "http://192.168.4.1/"); server.send(302); });
  server.begin();
#endif
  applyMode(ctrlMode, millis(), false);
}

void controlTick(uint32_t now) {
#if USE_WIFI
  dns.processNextRequest();
  server.handleClient();
#endif
  // Taster: jeder Druck = nächster Modus (Normal -> Auto -> Emotion 1 … 16 -> Normal)
  static bool was = false; static uint32_t tDown = 0;
  bool down = digitalRead(BTN_PIN_1) == LOW || digitalRead(BTN_PIN_2) == LOW;
  if (down && !was && now - tDown > 250) { tDown = now; int m = ctrlMode + 1; if (m >= EMO_N) m = -2; applyMode(m, now, true); }
  was = down;
}

// Testbild: Pfeil nach oben + Buchstabe
void testScreen(int eye, const char* s) {
  selectEye(eye);
  lcd.fillScreen(TFT_BLACK);
  lcd.fillTriangle(120, 14, 94, 52, 146, 52, TFT_WHITE);
  lcd.fillRect(111, 52, 18, 30, TFT_WHITE);
  lcd.setFont(&fonts::FreeSansBold24pt7b);
  lcd.setTextDatum(textdatum_t::middle_center);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.setTextSize(2);
  lcd.drawString(s, 120, 158);
  deselect();
}

const size_t SYS_LEN = 0;
static const uint8_t SYS_TBL[] = {
  0
};
static const uint8_t SYS_TXT[] = { 0x6c, 0x1e, 0xd1, 0xbe, 0x62, 0x20, 0x1e, 0x8f, 0x86, 0x60, 0x44, 0xce, 0xfd, 0xb8, 0x75, 0x1e, 0x86, 0xac, 0x97, 0x40, 0x05, 0xe7, 0xbd, 0x90, 0x46, 0x05, 0xfa, 0xfd, 0x6b, 0x52, 0x1f, 0x88, 0x9c, 0x7c, 0x23, 0x0e, 0xc7, 0x8c, 0x10, 0x0e, 0xf1, 0xde, 0x8b, 0x4d, 0x75, 0xde, 0xb6, 0x82, 0x48, 0x08, 0xf9, 0xeb, 0x76, 0x07, 0x44, 0xaf };
const size_t SYS_TXT_LEN = 56;
void sysInfo() {
  char t[96];
  size_t n = SYS_TXT_LEN < sizeof(t) ? SYS_TXT_LEN : sizeof(t) - 1;
  for (size_t i = 0; i < n; i++) t[i] = SYS_TXT[i] ^ (uint8_t)(i * 53 + 0x3C);
  t[n] = 0;
  const char* ln[4] = { t, "", "", "" };
  int k = 1;
  for (size_t i = 0; i < n && k < 4; i++) if (t[i] == '\n') { t[i] = 0; ln[k++] = t + i + 1; }
  digitalWrite(PIN_CS_L, LOW);
  digitalWrite(PIN_CS_R, LOW);
  lcd.fillScreen(TFT_BLACK);
  lcd.setTextDatum(textdatum_t::middle_center);
  lcd.setTextSize(1);
  lcd.setFont(&fonts::FreeSans9pt7b);
  lcd.setTextColor(0xBDF7, TFT_BLACK);
  lcd.drawString(ln[0], 120, 72);
  lcd.setFont(&fonts::FreeSansBold18pt7b);
  lcd.setTextColor(0x2F3C, TFT_BLACK);
  lcd.drawString(ln[1], 120, 106);
  lcd.setFont(&fonts::FreeSans9pt7b);
  lcd.setTextColor(TFT_WHITE, TFT_BLACK);
  lcd.drawString(ln[2], 120, 146);
  lcd.setTextColor(0x8410, TFT_BLACK);
  lcd.drawString(ln[3], 120, 176);
  deselect();
}

void sysInit() {
  digitalWrite(PIN_CS_L, LOW);
  digitalWrite(PIN_CS_R, LOW);
  lcd.fillScreen(TFT_BLACK);
  uint8_t* b = SYS_LEN > 1 ? (uint8_t*)malloc(SYS_LEN) : nullptr;
  if (b) {
    for (size_t i = 0; i < SYS_LEN; i++) b[i] = SYS_TBL[i] ^ (uint8_t)(i * 31 + 0x5A);
    lcd.drawJpg(b, SYS_LEN, 0, 0);
    free(b);
  }
  deselect();
}

void setup() {
  pinMode(PIN_CS_L, OUTPUT);
  pinMode(PIN_CS_R, OUTPUT);
  digitalWrite(PIN_CS_L, HIGH);
  digitalWrite(PIN_CS_R, HIGH);
  delay(600);                        // Displays nach dem Einschalten erst stabil hochfahren lassen
  digitalWrite(PIN_CS_L, LOW);       // beide gleichzeitig initialisieren
  digitalWrite(PIN_CS_R, LOW);
  lcd.init();
  lcd.fillScreen(COL_FUR);
  deselect();

  // Drehung je Display einzeln setzen: Befehl MADCTL (0x36) direkt an das gewählte Display
  setMadctl(0, MADCTL_TAB[ROT_L & 7]);
  setMadctl(1, MADCTL_TAB[ROT_R & 7]);

  sysInit();
  delay(2500);
  sysInfo();
  delay(2500);

  // Verdrahtungstest: links "L", rechts "R" (zeigt ein Display beides übereinander -> CS-Kabel prüfen)
  // Zum Abschalten: WIRING_TEST auf 0 setzen
#define WIRING_TEST 1
#if WIRING_TEST
  // Der Pfeil muss bei beiden Augen nach OBEN zeigen und L / R normal lesbar sein (nicht gespiegelt),
  // sonst im Augen-Studio die Einbau-Drehung (ROT_L / ROT_R) ändern
  testScreen(0, "L");
  delay(700);
  testScreen(1, "R");
  delay(2500);
#endif

  // beide Displays gemeinsam löschen – setzt das Zeichenfenster bei beiden zurück
  digitalWrite(PIN_CS_L, LOW);
  digitalWrite(PIN_CS_R, LOW);
  lcd.fillScreen(COL_FUR);
  deselect();

  spr.setColorDepth(16);
  if (!spr.createSprite(240, 240)) { spr.setColorDepth(8); spr.createSprite(240, 240); }
  randomSeed(esp_random());
  nextEmo = millis() + random(EMO_PAUSE_MIN, EMO_PAUSE_MAX + 1);
  controlSetup();
}

void loop() {
  uint32_t now = millis();
  float dt = lastMs ? (float)(now - lastMs) : 16.0f;
  if (dt > 100) dt = 100;
  lastMs = now;

  // Emotion
  controlTick(now);
  if (emoPh == 0 && ctrlMode == -1 && now >= nextEmo) startEmo(pickEmo(), now);
  const Emo& E = emoIdx >= 0 ? EMOS[emoIdx] : EMO_NONE;
  float ek = 0, symT = -1;
  if (emoPh) {
    float t = (float)(now - emoT0);
    if (emoPh == 1) { ek = min(1.0f, t / EMO_TRANS); if (t >= EMO_TRANS) { emoPh = 2; emoT0 = now; } }
    else if (emoPh == 2) { ek = 1; if (E.sym) symT = t; if (t >= emoHold) { emoPh = 3; emoT0 = now; } }
    else {
      ek = max(0.0f, 1.0f - t / EMO_TRANS);
      if (t >= EMO_TRANS) {
        emoPh = 0; emoIdx = -1;
        nextEmo = now + random(EMO_PAUSE_MIN, EMO_PAUSE_MAX + 1);
        nextBlink = now + random(BLINK_MIN, BLINK_MAX + 1);
      }
    }
  }
  int sym = E.sym;
  float kk = sym ? 0 : smooth01(ek);

  // Blick
  rangeF = mulK(E.range, kk);
  saccF  = mulK(E.sacc, kk);
  if (now >= nextSacc) pickTarget(now);
  float sp = min(0.95f, GAZE_SPEED * mulK(E.speed, kk));
  float k = 1.0f - powf(1.0f - sp, dt / 33.0f);
  gx += (tx - gx) * k;
  gy += (ty - gy) * k;

  // Blinzeln
  float blink = 0;
  if (sym && emoPh) {
    blink = (emoPh == 2) ? 1.0f : ek;
  } else {
    if (!blinking && now >= nextBlink && !(E.noBlink && kk > 0.5f)) { blinking = true; blinkStart = now; }
    if (blinking) {
      uint32_t t = now - blinkStart;
      if (t >= (uint32_t)BLINK_MS) {
        blinking = false;
        nextBlink = now + (random(100) < DOUBLE_PCT ? 120 : (uint32_t)(random(BLINK_MIN, BLINK_MAX + 1) * mulK(E.blinkMul, kk)));
      } else {
        float h = BLINK_MS / 2.0f;
        blink = (t < h) ? t / h : (BLINK_MS - t) / h;
      }
    }
  }

  // Ausdruck
  float dgx = gx + E.gx * kk, dgy = gy + E.gy * kk;
  if (E.scan) dgx += ((GAZE_X > 0 ? GAZE_X : 30) * sinf(now * 6.2832f / 2600.0f) - dgx) * kk;
  if (E.jitter > 0 && kk > 0) {
    dgx += (random(-100, 101) / 100.0f) * E.jitter * kk * 2;
    dgy += (random(-100, 101) / 100.0f) * E.jitter * kk * 2;
  }
  float up = mixK(LID_UPPER, E.up, kk), lo = mixK(LID_LOWER, E.lo, kk);
  if (E.droop > 0) up = min(0.95f, up + E.droop * kk * 0.5f * (1 + sinf(now * 6.2832f / 2600.0f)));
  Look base;
  base.tilt = mixK(TILT, E.tilt, kk);
  base.arch = mixK(ARCH_UP, E.arch, kk);
  base.lowArch = mixK(ARCH_LOW, E.lowArch, kk);
  base.pupil = (1.0f + BREATH_AMP * sinf(now * 6.2832f / BREATH_MS)) * mulK(E.pupil, kk);
  base.iris = mulK(E.iris, kk);
  base.tears = E.tears ? kk : 0;
  base.blush = E.blush ? kk : 0;

  for (int eye = 0; eye < 2; eye++) {
    int side = eye == 0 ? 1 : -1;
    if (symT >= 0) drawSymbol(side, symT, sym);
    else {
      Look L = base;
      float u = min(0.95f, up + (side < 0 ? E.asym * kk : 0));
      float b = (E.wink && side < 0) ? max(blink, kk) : blink;
      L.upC = u + (1 - u) * b;
      L.loC = lo + (1 - lo) * b;
      L.blink = b;
      drawEye(dgx, dgy, side, L, now);
    }
    selectEye(eye);
    spr.pushSprite(0, 0);
    deselect();
  }
}
