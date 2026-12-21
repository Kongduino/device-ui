#pragma once

#include "lvgl.h"

inline constexpr uint32_t LV_KEY_CUSTOM_DIACRITIC = 0x110;

namespace DiacriticRotation
{
/// Turns the letter before the cursor into its next accented form (a ä à ...); false when it has none
bool rotatePreviousCharacter(lv_obj_t *textarea);
/// What the key does where there's no letter to accent (at the start, after a space or a letter without accents)
void setIdleHandler(void (*handler)(lv_obj_t *textarea));
void attach(lv_obj_t *root);
} // namespace DiacriticRotation