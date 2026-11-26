#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gen.c"
#include "seq.c"
#include "../../app/app.h"
#include "store.c"

/* store.c's platform, unused here: only its clamp_project is tested against */
int audio_playing(void) { return 0; }
int plat_store_size(uint32_t obj) { (void)obj; return -1; }
int plat_store_load(uint32_t obj, void *dst, uint32_t max) { (void)obj, (void)dst, (void)max; return -1; }
int plat_store_save(uint32_t obj, const void *src, uint32_t len) { (void)obj, (void)src, (void)len; return -1; }

static q_project p, q;

static int filled(int m)
{
    int n = 0;
    for (int i = 0; i < PRESET_N; i++) n += preset_get(m, i) != 0;
    return n;
}

static void test_every_model_has_a_preset(void)
{
    for (int m = 0; m <= M_KIT; m++) {
        if (!preset_get(m, 0)) { fprintf(stderr, "model %d: no preset\n", m); exit(1); }
        for (int i = 0; i < filled(m); i++) assert(preset_get(m, i));   /* filled from the first case */
        if (filled(m) != 4) { fprintf(stderr, "model %d: %d presets, not 4\n", m, filled(m)); exit(1); }
    }
}

/* a kit's pad k keeps the default kit's engine: a pattern keeps a kick on pad 1, a snare on pad 2... */
static void test_kit_roles(void)
{
    for (int i = 0; i < 4; i++) {
        const q_preset *r = preset_get(M_KIT, i);
        assert(r && r->pads);
        for (int k = 0; k < Q_PADS; k++) assert(r->pads[k].engine == KIT_DEFAULT[k].engine);
    }
}

static void test_empty_slots(void)
{
    for (int m = 0; m <= M_KIT; m++)
        for (int i = 4; i < PRESET_N; i++) assert(!preset_get(m, i));
}

/* every preset loaded, then the load's clamp: it changes nothing; LEVEL, PAN and the model kept */
static void test_in_range_level_pan_kept(void)
{
    for (int m = 0; m <= M_KIT; m++)
        for (int i = 0; i < PRESET_N; i++) {
            if (!preset_get(m, i)) continue;
            project_defaults(&p);
            p.sound[0].model = (uint8_t)m;
            p.sound[0].level = 77, p.sound[0].pan = -5;
            preset_apply(&p.sound[0], p.kit[0], m, i);
            q = p;
            clamp_project(&q);
            if (memcmp(&q.sound[0], &p.sound[0], sizeof p.sound[0]) || memcmp(q.kit[0], p.kit[0], sizeof p.kit[0])) {
                fprintf(stderr, "model %d preset %d: out of range\n", m, i + 1);
                exit(1);
            }
            assert(p.sound[0].level == 77 && p.sound[0].pan == -5 && p.sound[0].model == m);
        }
}

static void test_diff_offsets(void)
{
    for (int m = 0; m <= M_KIT; m++)
        for (int i = 0; i < PRESET_N; i++) {
            const q_preset *r = preset_get(m, i);
            if (!r) continue;
            uint8_t seen[sizeof(q_sound)] = {0};
            for (const uint8_t *d = r->diff; *d != 0xFF; d += 2) {
                assert(*d < sizeof(q_sound));
                assert(*d != offsetof(q_sound, level) && *d != offsetof(q_sound, pan) && *d != offsetof(q_sound, model));
                assert(!seen[*d]);
                seen[*d] = 1;
            }
        }
}

/* the names: 1..10 of A-Z 0-9 space -, each with its line in the screen reader's words */
static void test_names(void)
{
    static char words[64 * 1024];
    FILE *f = fopen("app/words.tsv", "r");
    assert(f);
    size_t n = fread(words + 1, 1, sizeof words - 2, f);
    fclose(f);
    words[0] = '\n', words[n + 1] = 0;
    for (int m = 0; m <= M_KIT; m++)
        for (int i = 0; i < PRESET_N; i++) {
            const q_preset *r = preset_get(m, i);
            if (!r) continue;
            size_t len = strlen(r->name);
            assert(len >= 1 && len <= 10);
            for (const char *c = r->name; *c; c++)
                assert((*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || *c == ' ' || *c == '-');
            char line[16];
            snprintf(line, sizeof line, "\n%s\t", r->name);
            if (!strstr(words, line)) { fprintf(stderr, "%s: not in words.tsv\n", r->name); exit(1); }
        }
}

int main(void)
{
    test_every_model_has_a_preset();
    test_kit_roles();
    test_empty_slots();
    test_in_range_level_pan_kept();
    test_diff_offsets();
    test_names();
    puts("presets ok");
    return 0;
}
