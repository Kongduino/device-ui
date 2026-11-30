#include "graphics/common/FontPackFont.h"

static fontpack_glyph_fn provider = NULL;

// The bitmap of the last glyph read: a raw request returns it, valid until the next glyph (static_bitmap is 0)
static uint8_t bits[FONTPACK_MAX_GLYPH_BYTES];

void fontpack_set_provider(fontpack_glyph_fn fn)
{
    provider = fn;
}

static uint8_t lineHeightOf(const lv_font_t *font)
{
    return (uint8_t)font->line_height;
}

static bool getGlyphDsc(const lv_font_t *font, lv_font_glyph_dsc_t *dsc, uint32_t letter, uint32_t letter_next)
{
    LV_UNUSED(letter_next);
    fontpack_glyph_t g;
    if (!provider || letter == 0 || !provider(letter, lineHeightOf(font), &g, NULL, 0))
        return false;
    dsc->adv_w = g.advance;
    dsc->box_w = g.width;
    dsc->box_h = g.height;
    dsc->ofs_x = g.x_offset;
    // LVGL: the bottom of the box above the baseline
    dsc->ofs_y = (int16_t)(g.baseline - (g.y_offset + g.height));
    dsc->stride = 0;
    dsc->format = LV_FONT_GLYPH_FORMAT_A1;
    dsc->is_placeholder = false;
    dsc->gid.index = letter; // read again by getGlyphBitmap
    return true;
}

static const void *getGlyphBitmap(lv_font_glyph_dsc_t *dsc, lv_draw_buf_t *draw_buf)
{
    const lv_font_t *font = dsc->resolved_font;
    fontpack_glyph_t g;
    if (!provider || !font || !provider(dsc->gid.index, lineHeightOf(font), &g, bits, sizeof(bits)) || g.width == 0 ||
        g.width != dsc->box_w || g.height != dsc->box_h)
        return NULL;
    if (dsc->req_raw_bitmap)
        return bits; // A1, rows not padded: the packs' own layout

    // A8, in the draw unit's buffer
    uint8_t *out = draw_buf->data;
    const uint32_t stride = lv_draw_buf_width_to_stride(g.width, LV_COLOR_FORMAT_A8);
    uint32_t n = 0;
    for (int y = 0; y < g.height; y++, out += stride)
        for (int x = 0; x < g.width; x++, n++)
            out[x] = (bits[n >> 3] & (0x80 >> (n & 7))) ? 0xFF : 0x00;
    lv_draw_buf_flush_cache(draw_buf, NULL);
    return draw_buf;
}

// The line box of the font each one is the fallback of (ui_font_montserrat_*): the provider picks the pack that fits it
#define FONTPACK_FONT(px, lh, base)                                                                                          \
    lv_font_t fontpack_font_##px = {                                                                                         \
        .get_glyph_dsc = getGlyphDsc,                                                                                        \
        .get_glyph_bitmap = getGlyphBitmap,                                                                                  \
        .line_height = (lh),                                                                                                 \
        .base_line = (base),                                                                                                 \
    }

FONTPACK_FONT(12, 17, 4);
FONTPACK_FONT(14, 19, 4);
FONTPACK_FONT(16, 22, 5);
FONTPACK_FONT(20, 26, 6);
