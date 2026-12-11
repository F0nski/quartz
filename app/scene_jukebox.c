/* JUKEBOX's record (spec 2026-12-11 JUKEBOX, the scene; docs/screens/jukebox.html): the record seen at an angle, one
 * groove a pad played (the lowest pad outermost), a block a hit along it (an accent tallest with a white top, a hit,
 * a ghost lowest), the arm on the step playing; behind, the crate of the 14 sleeves, the style's raised. The fill's
 * bar in orange, the step playing in pink. Drawn straight into the band (a block a hit is past p3d's budget). Part of
 * the unity build after scene_cipher.c (app_ui.c): ORANGE, KGREEN, PINK3, MB_WHITE, glo_text. */

#define JKV_CX 120.0f               /* the record's centre and radii in the scene area */
#define JKV_CY 114.0f
#define JKV_RX 96.0f
#define JKV_RY 42.0f
#define JKV_SEG 24                  /* an ellipse's sides */
#define JKV_MAX 256                 /* blocks: 8 grooves of 32 steps */
static const uint16_t JKV_CYAN[3] = {RGB(0xc8, 0xf4, 0xff), RGB(0x3e, 0xe6, 0xff), RGB(0x1d, 0x7f, 0xa8)};
static const uint16_t JKV_YEL[3] = {RGB(0xff, 0xf6, 0xb0), RGB(0xf2, 0xe1, 0x4c), RGB(0x8a, 0x7a, 0x10)};
static const uint16_t JKV_DIMS[3] = {RGB(0x50, 0x4a, 0x80), RGB(0x38, 0x33, 0x62), RGB(0x26, 0x22, 0x46)};
#define JKV_DISC RGB(0x0d, 0x0b, 0x18)
#define JKV_RIM RGB(0x1b, 0x16, 0x36)
#define JKV_GROOVE RGB(0x24, 0x1f, 0x45)
#define JKV_EDGE RGB(0x2c, 0x26, 0x52)
#define JKV_ARM RGB(0x8f, 0x86, 0xe0)
#define JKV_HEAD RGB(0xd7, 0xd2, 0xff)
#define JKV_LABEL RGB(0xa2, 0x9c, 0xba)
/* the sleeves' and labels' colours, a style each */
static const uint16_t JKV_TAG[JUKE_STYLES] = {
    RGB(0xff, 0x4f, 0xa8), RGB(0x3e, 0xe6, 0xff), RGB(0xff, 0x8a, 0x3d), RGB(0xf2, 0xe1, 0x4c), RGB(0xb4, 0x6c, 0xff),
    RGB(0x3f, 0xe0, 0x8a), RGB(0xff, 0x6b, 0x5a), RGB(0x6b, 0xd6, 0x5e), RGB(0x5c, 0x8c, 0xff), RGB(0xff, 0xb0, 0x40),
    RGB(0xff, 0x7a, 0xe0), RGB(0xe0, 0xa0, 0x50), RGB(0xd0, 0x50, 0x50), RGB(0x40, 0xd0, 0xd0)};

/* a block, small (256 of them): x, y in quarters of a pixel, h in eighths; lt: the level (bits 0-1), the tone (2-4:
   0-3 a role, 4 now, 5 fill, 6 dimmed) */
typedef struct { int16_t x4, y4; uint8_t h8, lt; } jkv_block;
static struct {
    jkv_block b[JKV_MAX];
    int nb, npad, cur, bar, fillbar;
    float r[16];                    /* the grooves' radii (of the record's), outermost first */
} jkv;

void jukebox_enter(void) { jkv.nb = 0; }

/* the step shown on cell (pad, s): the fill's on the fill's half (stopped: the second, as it will play), the groove's */
static int jkv_level(const q_jukeview *v, int pad, int s, int fillhalf)
{
    return fillhalf >= 0 && s / 16 == fillhalf ? gen_juke_fill_level(&v->j, pad, s, v->seed) : gen_juke_level(&v->j, pad, s, v->seed);
}

void jukebox_frame(const q_jukeview *v, uint32_t ms)
{
    const q_jukebox *j = &v->j;
    int N = 1 << j->fill, s, p, i;
    uint32_t n = v->playing && v->n ? v->n - 1 : 0;
    jkv.cur = v->playing ? (int)(n % JUKE_STEPS) : -1;
    jkv.bar = (int)(n / 16);
    jkv.fillbar = v->playing ? v->held || (j->fill && jkv.bar % N == N - 1) : j->fill != 0;
    int fillhalf = !jkv.fillbar ? -1 : v->playing ? jkv.cur / 16 : 1;
    uint8_t lv[16][JUKE_STEPS];
    uint32_t used = 0;
    for (p = 0; p < 16; p++)
        for (s = 0; s < JUKE_STEPS; s++) {
            lv[p][s] = (uint8_t)jkv_level(v, p, s, fillhalf);
            if (lv[p][s]) used |= 1u << p;
        }
    jkv.npad = __builtin_popcount(used);
    /* the record turns a step a step: playing, the step playing at the arm (in front); stopped, at the same speed */
    float phase = v->playing ? (float)jkv.cur + (float)(ms - v->at) / (float)(v->step_ms ? v->step_ms : 1)
                             : (float)ms / (float)(v->step_ms ? v->step_ms : 1);
    if (v->playing && phase > jkv.cur + 1.0f) phase = jkv.cur + 1.0f;
    float rot = phase / JUKE_STEPS * 6.2831853f, shake = j->chaos * (1.2f / 127.0f);
    q_jukebox calm = *j;
    calm.chaos = 0;
    jkv.nb = 0;
    for (p = 0, i = 0; p < 16; p++) {
        if (!(used >> p & 1)) continue;
        float r = 0.92f - (float)i * (0.55f / (float)(jkv.npad > 1 ? jkv.npad : 1));
        jkv.r[i++] = r;
        int dim = !v->kit && JUKE_PART[p] != j->part;
        for (s = 0; s < JUKE_STEPS && jkv.nb < JKV_MAX; s++) {
            if (!lv[p][s]) continue;
            float a = (float)s / JUKE_STEPS * 6.2831853f - rot + 1.5707963f;
            jkv_block *b = &jkv.b[jkv.nb++];
            float x, y, h;
            int moved = j->chaos && lv[p][s] != (fillhalf >= 0 && s / 16 == fillhalf ? gen_juke_fill_level(&calm, p, s, v->seed)
                                                                                     : gen_juke_level(&calm, p, s, v->seed));
            float jit = shake * fm_sinf((float)ms * 0.031f + (float)(p * 32 + s) * 1.7f) * (moved ? 2.5f : 1.0f);
            x = JKV_CX + fm_cosf(a) * JKV_RX * r + jit, y = JKV_CY + fm_sinf(a) * JKV_RY * r;
            h = (lv[p][s] == 3 ? 12.0f : lv[p][s] == 2 ? 8.0f : 3.0f) * (0.7f + 0.3f * (y - JKV_CY + JKV_RY) / (2.0f * JKV_RY));
            int tone = s == jkv.cur && v->playing ? 4 : fillhalf >= 0 && s / 16 == fillhalf ? 5 : dim ? 6 : JUKE_PART[p];
            if (tone == 4) h += 4.0f;
            b->x4 = (int16_t)(x * 4.0f), b->y4 = (int16_t)(y * 4.0f), b->h8 = (uint8_t)(h * 8.0f);
            b->lt = (uint8_t)(lv[p][s] | tone << 2);
        }
    }
    for (i = 1; i < jkv.nb; i++) {              /* far (high on the screen) first */
        jkv_block t = jkv.b[i];
        int k = i;
        while (k && jkv.b[k - 1].y4 > t.y4) jkv.b[k] = jkv.b[k - 1], k--;
        jkv.b[k] = t;
    }
}

static void jkv_quad(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, uint16_t c)
{
    p3d_fill(x0, y0, x1, y1, x2, y2, c);
    p3d_fill(x0, y0, x2, y2, x3, y3, c);
}

static void jkv_ellipse(float rx, float ry, float dy, int32_t oy, uint16_t fill, uint16_t edge)
{
    float px = JKV_CX + rx, py = JKV_CY + dy + (float)oy;
    for (int i = 1; i <= JKV_SEG; i++) {
        float a = (float)i * (6.2831853f / JKV_SEG), x = JKV_CX + fm_cosf(a) * rx, y = JKV_CY + dy + (float)oy + fm_sinf(a) * ry;
        if (fill) p3d_fill(JKV_CX, JKV_CY + dy + (float)oy, px, py, x, y, fill);
        if (edge) cv_line((int32_t)px, (int32_t)py, (int32_t)x, (int32_t)y, edge);
        px = x, py = y;
    }
}

void jukebox_band(const q_jukeview *v, int32_t oy)
{
    const q_jukebox *j = &v->j;
    char b[16];
    int i;
    float o = (float)oy;
    cv_rect(0, oy, 240, 166, RGB(0x07, 0x05, 0x1a));
    for (i = 0; i < 30; i++)                    /* the stars */
        cv_rect((int32_t)(p3d_hash((uint32_t)i * 2u) * 240.0f), oy + (int32_t)(p3d_hash((uint32_t)i * 2u + 1u) * 70.0f), 1, 1, JKV_DIMS[0]);
    for (i = 0; i < JUKE_STYLES; i++) {         /* the crate: the style's sleeve raised, in its colour */
        float x = 16.0f + (float)i * 15.0f, up = i == j->style ? 8.0f : 0.0f;
        uint16_t c = i == j->style ? JKV_TAG[i] : p3d_mix(JKV_TAG[i], RGB(0x07, 0x05, 0x1a), 0.7f);
        jkv_quad(x, o + 34.0f - up, x + 12.0f, o + 30.0f - up, x + 12.0f, o + 52.0f, x, o + 56.0f, c);
    }
    jkv_ellipse(JKV_RX + 6.0f, JKV_RY + 4.0f, 6.0f, oy, JKV_RIM, 0);
    jkv_ellipse(JKV_RX, JKV_RY, 0.0f, oy, JKV_DISC, JKV_EDGE);
    for (i = 0; i < jkv.npad; i++)
        jkv_ellipse(JKV_RX * jkv.r[i], JKV_RY * jkv.r[i], 0.0f, oy, 0, JKV_GROOVE);
    for (i = 0; i < jkv.nb; i++) {              /* the blocks: an isometric column, its top lit */
        const jkv_block *k = &jkv.b[i];
        int tone = k->lt >> 2, lv = k->lt & 3;
        const uint16_t *t = tone == 0 ? ORANGE : tone == 1 ? JKV_CYAN : tone == 2 ? JKV_YEL : tone == 3 ? KGREEN
                          : tone == 4 ? PINK3 : tone == 5 ? ORANGE : JKV_DIMS;
        float x = (float)k->x4 * 0.25f, y = (float)k->y4 * 0.25f + o, w = 3.5f, d = 1.8f, h = (float)k->h8 * 0.125f;
        if (tone == 5) t = lv == 1 ? JKV_DIMS : ORANGE;   /* the fill: orange, its ghosts dim */
        jkv_quad(x - w, y - h, x, y - h + d, x, y + d, x - w, y, t[1]);
        jkv_quad(x, y - h + d, x + w, y - h, x + w, y, x, y + d, t[2]);
        jkv_quad(x - w, y - h, x, y - h - d, x + w, y - h, x, y - h + d, lv == 3 ? MB_WHITE[0] : t[0]);
    }
    /* the label, in the style's colour: its name (a synth: and the NOTE played); the arm on the step in front */
    jkv_ellipse(32.0f, 13.0f, 0.0f, oy, JKV_TAG[j->style], 0);
    glo_text((int32_t)JKV_CX, oy + (int32_t)JKV_CY - (v->kit ? 0 : 4), &FONT_XS, JUKE_NAME[j->style], RGB(0, 0, 0), 0);
    if (!v->kit)
        glo_text((int32_t)JKV_CX, oy + (int32_t)JKV_CY + 6, &FONT_XS, v->note, RGB(0, 0, 0), 0);
    float ay = JKV_CY + JKV_RY * 0.85f + o;
    jkv_quad(214.0f, o + 64.0f, 220.0f, o + 68.0f, 128.0f, ay + 2.0f, 124.0f, ay - 2.0f, JKV_ARM);
    jkv_quad(118.0f, ay - 4.0f, 130.0f, ay - 4.0f, 130.0f, ay + 3.0f, 118.0f, ay + 3.0f, JKV_HEAD);
    /* the corners: the bar (the fill's in orange), the groove on its notch, FILL's period */
    int N = j->fill ? 1 << j->fill : 2;
    if (v->playing && jkv.fillbar)
        glo_text(8, oy + 12, &FONT_S, "FILL", ORANGE[1], 2);
    else {
        b[0] = 'B', b[1] = 'A', b[2] = 'R', b[3] = ' ';
        int bar = v->playing ? jkv.bar % N + 1 : 1;
        if (bar >= 10) b[4] = (char)('0' + bar / 10), b[5] = (char)('0' + bar % 10), b[6] = 0;
        else b[4] = (char)('0' + bar), b[5] = 0;
        glo_text(8, oy + 12, &FONT_S, b, JKV_LABEL, 2);
    }
    for (i = 0; i < JUKE_GROOVES && JUKE_NOTCH[i] != j->var; i++) {}
    if (i < JUKE_GROOVES) {
        b[0] = (char)('1' + i), b[1] = '/', b[2] = '8', b[3] = 0;
        glo_text(232, oy + 12, &FONT_S, b, C_WHITE, 1);
    }
    if (j->fill) {
        static const char *const FN[5] = {"", "FILL /2", "FILL /4", "FILL /8", "FILL /16"};
        glo_text(8, oy + 156, &FONT_XS, FN[j->fill], ORANGE[1], 2);
    }
}
