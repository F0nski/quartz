/* FOLLOW's scene (spec 2026-12-11 FOLLOW, the interface): the four tracks as low-poly blocks in a row, the followed
 * track's in cyan with its last chord high over it (the root big), the following track's in pink with the note it played on its face,
 * its top lit at each note; an orange beam arching from the one to the other; none on OFF. A KIT's block dim. Drawn
 * straight into the band. Part of the unity build after scene_jukebox.c (app_ui.c): jkv_quad, JKV_CYAN, JKV_DIMS,
 * ORANGE, PINK3, MB_WHITE. */

#define FV_BG RGB(0x07, 0x05, 0x1a)
#define FV_Y 128.0f                     /* the blocks' base */
static float fv_hot;                    /* the follower's top, lit at a note, fading */

static float fv_x(int t) { return 30.0f + 60.0f * (float)t; }

void follow_frame(const q_followview *v, uint32_t ms)
{
    uint32_t dt = ms - v->at;
    fv_hot = v->note[0] && dt < 200u ? 1.0f - (float)dt / 200.0f : 0.0f;
}

/* a block: front, side, top; h its height */
static void fv_block(float x, float y, float h, const uint16_t *c, uint16_t top)
{
    float w = 18.0f, d = 7.0f;
    jkv_quad(x - w, y - h, x + w - d, y - h, x + w - d, y, x - w, y, c[1]);
    jkv_quad(x + w - d, y - h, x + w, y - h - d, x + w, y - d, x + w - d, y, c[2]);
    jkv_quad(x - w, y - h, x - w + d, y - h - d, x + w, y - h - d, x + w - d, y - h, top);
}

void follow_band(const q_followview *v, int32_t oy)
{
    float o = (float)oy;
    int lead = v->follow ? v->follow - 1 : -1, i;
    cv_rect(0, oy, 240, 166, FV_BG);
    for (i = 0; i < 4; i++) {
        int k = v->kit >> i & 1;
        float h = i == lead || i == v->track ? 34.0f : 24.0f;
        const uint16_t *c = i == lead && !k ? JKV_CYAN : i == v->track ? PINK3 : JKV_DIMS;
        uint16_t top = c[0];
        if (k) top = p3d_mix(c[0], FV_BG, 0.6f);
        if (i == v->track && fv_hot > 0.0f) top = p3d_mix(MB_WHITE[0], c[0], 1.0f - fv_hot);
        fv_block(fv_x(i), o + FV_Y, h, c, top);
        const char *n = i == 0 ? "T1" : i == 1 ? "T2" : i == 2 ? "T3" : "T4";
        cv_text((int32_t)fv_x(i) - text_w(&FONT_S, n) / 2, oy + (int32_t)FV_Y + 8, &FONT_S, n, i == v->track ? PINK3[1] : JKV_DIMS[0]);
    }
    if (lead >= 0) {                    /* the beam: an arch of flat segments, from the followed block's top */
        float x0 = fv_x(lead), x1 = fv_x(v->track), y = o + FV_Y - 44.0f, lift = 20.0f + 6.0f * (float)(lead > v->track ? lead - v->track : v->track - lead);
        float px = x0, py = y;
        for (i = 1; i <= 8; i++) {
            float f = (float)i / 8.0f, x = x0 + (x1 - x0) * f, yy = y - lift * 4.0f * f * (1.0f - f);
            jkv_quad(px, py - 1.5f, x, yy - 1.5f, x, yy + 1.5f, px, py + 1.5f, ORANGE[i & 1]);
            px = x, py = yy;
        }
        if (v->root[0]) {               /* its chord over the followed block: the root big, the quality beside */
            int32_t w = text_w(&FONT_B, v->root) + text_w(&FONT_S, v->qual), x = (int32_t)x0 - w / 2;
            x = cv_text(x, oy + (int32_t)FV_Y - 112, &FONT_B, v->root, JKV_CYAN[0]);
            cv_text(x, oy + (int32_t)FV_Y - 108, &FONT_S, v->qual, JKV_CYAN[1]);
        }
    }
    if (v->note[0])                     /* the note the following track played, on its block's face */
        cv_text((int32_t)fv_x(v->track) - 3 - text_w(&FONT_B, v->note) / 2, oy + (int32_t)FV_Y - 26, &FONT_B, v->note, MB_WHITE[0]);
}
