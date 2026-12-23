// Makes a font's table for the typesetter out of an open font, with HarfBuzz: how far each letter moves the pen after each other one.
//   cc table.c -o table $(pkg-config --cflags --libs harfbuzz)
//   ./table Inter-Regular.ttf "every letter the text has" > inter.blood
// Letters and pairs are all it knows. A script whose letters join or change shape needs its words' widths given instead (Run.w).
#include <hb-ot.h>
#include <stdio.h>
#include <string.h>
enum { MOST = 512 };
static hb_font_t *font; static hb_buffer_t *buf; static int lacks;
static int wide(const uint32_t *s, int n) {
    // letters that change with what's further off (contextual alternates) are left out, as no table of pairs can hold them
    static const hb_feature_t plain[2] = { { HB_TAG('c','a','l','t'), 0, 0, (unsigned)-1 }, { HB_TAG('l','i','g','a'), 0, 0, (unsigned)-1 } };
    hb_buffer_clear_contents(buf); hb_buffer_add_utf32(buf, s, n, 0, n); hb_buffer_guess_segment_properties(buf); hb_shape(font, buf, plain, 2);
    unsigned c; hb_glyph_position_t *p = hb_buffer_get_glyph_positions(buf, &c); hb_glyph_info_t *g = hb_buffer_get_glyph_infos(buf, NULL);
    int w = 0; for (unsigned i = 0; i < c; i++) { w += p[i].x_advance; lacks |= !g[i].codepoint; }
    return w;
}
int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: table font.ttf \"letters\"\n"); return 2; }
    hb_blob_t *file = hb_blob_create_from_file(argv[1]); hb_face_t *face = hb_face_create(file, 0); font = hb_font_create(face); buf = hb_buffer_create();
    if (!hb_face_get_glyph_count(face)) { fprintf(stderr, "%s isn't a font\n", argv[1]); return 1; }
    uint32_t all[MOST]; int n = 0;
    for (const unsigned char *s = (const unsigned char *)argv[2]; *s; ) {
        int k = *s < 128 ? 1 : *s < 224 ? 2 : *s < 240 ? 3 : 4; uint32_t c = k == 1 ? *s : *s & 127 >> k; for (int i = 1; i < k; i++) c = c << 6 | (s[i] & 63);
        s += k; int had = 0; for (int i = 0; i < n; i++) had |= all[i] == c;
        lacks = 0; wide(&c, 1); if (lacks) { fprintf(stderr, "the font hasn't got U+%04X\n", c); return 1; }
        if (!had && n == MOST) { fprintf(stderr, "more than %d different letters\n", MOST); return 1; }
        if (!had) all[n++] = c;
    }
    printf("/// Made by table.c. Letters, and how far each moves the pen after none and after each other, in the font's own units.\nnamespace example\n\npub const UNITS: u32 = %u\npub const LETTERS: [u32; %d] = [", hb_face_get_upem(face), n);
    for (int i = 0; i < n; i++) printf("%s%u", i ? ", " : "", all[i]);
    printf("]\npub const ADVANCES: [i32; %d] = [\n", (n + 1) * (n + 1));
    for (int a = 0; a <= n; a++) {
        printf("    0"); 
        for (int b = 0; b < n; b++) { uint32_t two[2] = { a ? all[a - 1] : 0, all[b] }; printf(", %d", a ? wide(two, 2) - wide(two, 1) : wide(two + 1, 1)); }
        printf("\n");
    }
    printf("]\n");
}
