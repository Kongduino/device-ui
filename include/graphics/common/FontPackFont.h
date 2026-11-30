#pragma once

#include "lvgl.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Glyphs from font packs installed at run time (https://github.com/Kongduino/MeshtasticFontPacks), as LVGL fallback
 * fonts of the built-in ones: the characters those don't have (CJK, Hangul...) are drawn from the packs. The packs live
 * in the firmware, which registers a provider; without one these fonts have no glyphs.
 */

typedef struct {
    uint8_t advance;     /**< pixels from this pen position to the next */
    uint8_t width;       /**< the bitmap, 0 x 0 for a blank (a space) */
    uint8_t height;
    int8_t x_offset;     /**< the bitmap's left from the pen */
    int8_t y_offset;     /**< the bitmap's top from the top of the pack's line box */
    uint8_t line_height; /**< the pack's line box */
    uint8_t baseline;    /**< the baseline from the top of the line box */
} fontpack_glyph_t;

/**
 * The glyph of a code point for text whose lines are line_height pixels (the provider picks the pack that fits), and its
 * bitmap in bits (1 bit per pixel, MSB first, rows not padded), at most bits_size bytes (bits NULL: the glyph only).
 * False when no pack has it. Called from the LVGL thread.
 */
typedef bool (*fontpack_glyph_fn)(uint32_t cp, uint8_t line_height, fontpack_glyph_t *glyph, uint8_t *bits,
                                  size_t bits_size);

/** Registers the provider of the glyphs (NULL: none) */
void fontpack_set_provider(fontpack_glyph_fn fn);

/** The largest glyph bitmap the provider is asked for, in bytes (a 48 x 48 glyph) */
#define FONTPACK_MAX_GLYPH_BYTES 288

/** The fallbacks of the built-in fonts (ui_font_montserrat_*), one per size */
extern lv_font_t fontpack_font_12;
extern lv_font_t fontpack_font_14;
extern lv_font_t fontpack_font_16;
extern lv_font_t fontpack_font_20;

#ifdef __cplusplus
}
#endif
