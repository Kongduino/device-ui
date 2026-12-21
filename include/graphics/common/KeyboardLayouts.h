#pragma once

#include "lvgl.h"

/**
 * Cyrillic (ЙЦУКЕН, with Ukrainian і ї є ґ) and Korean (2-set, 두벌식) layouts for the on-screen keyboard, beside the
 * Latin ones. A language key cycles through them; Korean is offered when a font pack has Hangul (FontPackFont).
 * Korean letters are composed into syllables in the text area as they are typed (Hangul2).
 */
class KeyboardLayouts
{
  public:
    /// Once, after the keyboard is created: its maps, its font, and its key handler (in place of LVGL's)
    static void init(lv_obj_t *keyboard);

    /// A text area a physical keyboard types into: in the Korean layout its letters are composed too (2-set)
    static void attachTextArea(lv_obj_t *area);

    /// The text of the language key in every layout, so other handlers can tell it apart
    static bool isLanguageKey(const char *text);
};
