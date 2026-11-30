#include "graphics/common/KeyboardLayouts.h"
#include "graphics/common/FontPackFont.h"
#include "graphics/common/Hangul2.h"
#include <cstring>

extern "C" const lv_font_t ui_font_montserrat_16;

namespace
{

// Button controls (widths and flags), as LVGL's keyboard has them
#define KB_CTRL(v) static_cast<lv_buttonmatrix_ctrl_t>(v)
#define KB_BTN(w) KB_CTRL(LV_BUTTONMATRIX_CTRL_POPOVER | (w))               // a letter
#define KB_MODE(w) KB_CTRL(LV_KEYBOARD_CTRL_BUTTON_FLAGS | (w))             // a mode or action key
#define KB_KEY(w) KB_CTRL(LV_BUTTONMATRIX_CTRL_CHECKED | (w))               // backspace, arrows, punctuation
#define KB_PUNCT(w) KB_CTRL(LV_BUTTONMATRIX_CTRL_CHECKED | LV_BUTTONMATRIX_CTRL_POPOVER | (w))

// The language key, labelled with the language shown
const char *const LANG_EN = "EN";
const char *const LANG_RU = "РУ";
const char *const LANG_KO = "한";
// Shift keys of the Cyrillic and Korean layouts (the Latin ones are LVGL's "ABC" and "abc")
const char *const RU_UPPER = "АБВ";
const char *const RU_LOWER = "абв";
const char *const KO_SHIFT = LV_SYMBOL_UP;
const char *const KO_UNSHIFT = LV_SYMBOL_DOWN;

enum Language { LATIN, CYRILLIC, KOREAN, LANGUAGE_COUNT };
Language language = LATIN;

#define BOTTOM_ROW(lang) LV_SYMBOL_KEYBOARD, lang, LV_SYMBOL_LEFT, " ", LV_SYMBOL_RIGHT, LV_SYMBOL_OK, ""

const char *const latinLower[] = {"1#", "q", "w", "e", "r", "t", "y", "u", "i", "o", "p", LV_SYMBOL_BACKSPACE, "\n",
                                  "ABC", "a", "s", "d", "f", "g", "h", "j", "k", "l", LV_SYMBOL_NEW_LINE, "\n",
                                  "_", "-", "z", "x", "c", "v", "b", "n", "m", ".", ",", ":", "\n",
                                  BOTTOM_ROW(LANG_EN)};
const char *const latinUpper[] = {"1#", "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", LV_SYMBOL_BACKSPACE, "\n",
                                  "abc", "A", "S", "D", "F", "G", "H", "J", "K", "L", LV_SYMBOL_NEW_LINE, "\n",
                                  "_", "-", "Z", "X", "C", "V", "B", "N", "M", ".", ",", ":", "\n",
                                  BOTTOM_ROW(LANG_EN)};
// 2-set (두벌식): the shifted keys double the consonants and give ㅒ ㅖ
const char *const koreanLower[] = {"1#", "ㅂ", "ㅈ", "ㄷ", "ㄱ", "ㅅ", "ㅛ", "ㅕ", "ㅑ", "ㅐ", "ㅔ", LV_SYMBOL_BACKSPACE, "\n",
                                   KO_SHIFT, "ㅁ", "ㄴ", "ㅇ", "ㄹ", "ㅎ", "ㅗ", "ㅓ", "ㅏ", "ㅣ", LV_SYMBOL_NEW_LINE, "\n",
                                   "_", "-", "ㅋ", "ㅌ", "ㅊ", "ㅍ", "ㅠ", "ㅜ", "ㅡ", ".", ",", "?", "\n",
                                   BOTTOM_ROW(LANG_KO)};
const char *const koreanShift[] = {"1#", "ㅃ", "ㅉ", "ㄸ", "ㄲ", "ㅆ", "ㅛ", "ㅕ", "ㅑ", "ㅒ", "ㅖ", LV_SYMBOL_BACKSPACE, "\n",
                                   KO_UNSHIFT, "ㅁ", "ㄴ", "ㅇ", "ㄹ", "ㅎ", "ㅗ", "ㅓ", "ㅏ", "ㅣ", LV_SYMBOL_NEW_LINE, "\n",
                                   "_", "-", "ㅋ", "ㅌ", "ㅊ", "ㅍ", "ㅠ", "ㅜ", "ㅡ", ".", ",", "?", "\n",
                                   BOTTOM_ROW(LANG_KO)};
// The shape of LVGL's Latin keyboard, with the language key in the bottom row
const lv_buttonmatrix_ctrl_t latinCtrl[] = {
    KB_MODE(5), KB_BTN(4), KB_BTN(4), KB_BTN(4), KB_BTN(4), KB_BTN(4), KB_BTN(4), KB_BTN(4), KB_BTN(4), KB_BTN(4),
    KB_BTN(4), KB_KEY(7),
    KB_MODE(6), KB_BTN(3), KB_BTN(3), KB_BTN(3), KB_BTN(3), KB_BTN(3), KB_BTN(3), KB_BTN(3), KB_BTN(3), KB_BTN(3),
    KB_KEY(7),
    KB_PUNCT(1), KB_PUNCT(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1),
    KB_BTN(1), KB_PUNCT(1), KB_PUNCT(1), KB_PUNCT(1),
    KB_MODE(2), KB_MODE(2), KB_KEY(2), KB_CTRL(6), KB_KEY(2), KB_MODE(2)};

// ЙЦУКЕН, with ё and the Ukrainian і ї є ґ in a row of their own
const char *const cyrillicLower[] = {"й", "ц", "у", "к", "е", "н", "г", "ш", "щ", "з", "х", "ъ", "\n",
                                     "ф", "ы", "в", "а", "п", "р", "о", "л", "д", "ж", "э", "\n",
                                     RU_UPPER, "я", "ч", "с", "м", "и", "т", "ь", "б", "ю", LV_SYMBOL_BACKSPACE, "\n",
                                     "1#", "ё", "і", "ї", "є", "ґ", ".", ",", LV_SYMBOL_NEW_LINE, "\n",
                                     BOTTOM_ROW(LANG_RU)};
const char *const cyrillicUpper[] = {"Й", "Ц", "У", "К", "Е", "Н", "Г", "Ш", "Щ", "З", "Х", "Ъ", "\n",
                                     "Ф", "Ы", "В", "А", "П", "Р", "О", "Л", "Д", "Ж", "Э", "\n",
                                     RU_LOWER, "Я", "Ч", "С", "М", "И", "Т", "Ь", "Б", "Ю", LV_SYMBOL_BACKSPACE, "\n",
                                     "1#", "Ё", "І", "Ї", "Є", "Ґ", ".", ",", LV_SYMBOL_NEW_LINE, "\n",
                                     BOTTOM_ROW(LANG_RU)};
const lv_buttonmatrix_ctrl_t cyrillicCtrl[] = {
    KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1),
    KB_BTN(1), KB_BTN(1),
    KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1), KB_BTN(1),
    KB_BTN(1),
    KB_MODE(3), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2),
    KB_KEY(3),
    KB_MODE(3), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_BTN(2), KB_PUNCT(2), KB_PUNCT(2),
    KB_KEY(3),
    KB_MODE(2), KB_MODE(2), KB_KEY(2), KB_CTRL(6), KB_KEY(2), KB_MODE(2)};

constexpr lv_keyboard_mode_t CYRILLIC_LOWER = LV_KEYBOARD_MODE_USER_1;
constexpr lv_keyboard_mode_t CYRILLIC_UPPER = LV_KEYBOARD_MODE_USER_2;
constexpr lv_keyboard_mode_t KOREAN_LOWER = LV_KEYBOARD_MODE_USER_3;
constexpr lv_keyboard_mode_t KOREAN_SHIFT = LV_KEYBOARD_MODE_USER_4;

// The key labels: LVGL's 16 px font (the key symbols), then the MUI's (Cyrillic), then the packs (Hangul)
lv_font_t keyFont;

// The Korean syllable being composed, and where: the text area, its cursor and length after the last update. Any other
// change to the text area (a tap moving the cursor, a message sent) ends the composition
hangul2_state hangul;
lv_obj_t *composeArea = nullptr;
uint32_t composeCursor = 0;
size_t composeLength = 0;

// The keys are letters (Compatibility Jamo) and they make any of the 11172 syllables: a pack with only the 2350 common
// ones (KS X 1001) would leave the keys blank, so the first letter and the last syllable must both be there
bool koreanAvailable()
{
    lv_font_glyph_dsc_t dsc;
    auto has = [&](uint32_t cp) { return fontpack_font_16.get_glyph_dsc(&fontpack_font_16, &dsc, cp, 0); };
    return has(0x3131) && has(0xD7A3); // ㄱ 힣
}

lv_keyboard_mode_t lowerMode()
{
    return language == CYRILLIC ? CYRILLIC_LOWER : language == KOREAN ? KOREAN_LOWER : LV_KEYBOARD_MODE_TEXT_LOWER;
}

lv_keyboard_mode_t upperMode()
{
    return language == CYRILLIC ? CYRILLIC_UPPER : language == KOREAN ? KOREAN_SHIFT : LV_KEYBOARD_MODE_TEXT_UPPER;
}

uint32_t decodeUtf8(const char *s)
{
    const unsigned char *u = reinterpret_cast<const unsigned char *>(s);
    if (u[0] < 0x80)
        return u[0];
    if ((u[0] & 0xE0) == 0xC0 && u[1])
        return ((u[0] & 0x1F) << 6) | (u[1] & 0x3F);
    if ((u[0] & 0xF0) == 0xE0 && u[1] && u[2])
        return ((u[0] & 0x0F) << 12) | ((u[1] & 0x3F) << 6) | (u[2] & 0x3F);
    return 0;
}

void addCodePoint(lv_obj_t *area, uint32_t cp)
{
    char buf[4] = {0};
    if (cp < 0x80) {
        buf[0] = (char)cp;
    } else if (cp < 0x800) {
        buf[0] = (char)(0xC0 | (cp >> 6));
        buf[1] = (char)(0x80 | (cp & 0x3F));
    } else {
        buf[0] = (char)(0xE0 | (cp >> 12));
        buf[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        buf[2] = (char)(0x80 | (cp & 0x3F));
    }
    lv_textarea_add_text(area, buf);
}

void endComposition()
{
    hangul2_init(&hangul);
    composeArea = nullptr;
}

// The text area still ends where the last composition left it, so its last letter is the syllable being composed
bool compositionInPlace(lv_obj_t *area)
{
    return area == composeArea && lv_textarea_get_cursor_pos(area) == composeCursor &&
           strlen(lv_textarea_get_text(area)) == composeLength && hangul2_composing(&hangul) != 0;
}

// Replaces the syllable being composed in the text area with what the composition has become
void updateComposition(lv_obj_t *area, bool replace, uint32_t finished)
{
    if (replace)
        lv_textarea_delete_char(area);
    if (finished)
        addCodePoint(area, finished);
    const uint32_t composing = hangul2_composing(&hangul);
    if (composing)
        addCodePoint(area, composing);
    composeArea = area;
    composeCursor = lv_textarea_get_cursor_pos(area);
    composeLength = strlen(lv_textarea_get_text(area));
}

void onKey(lv_event_t *e)
{
    lv_obj_t *kb = static_cast<lv_obj_t *>(lv_event_get_current_target(e));
    const uint32_t id = lv_buttonmatrix_get_selected_button(kb);
    if (id == LV_BUTTONMATRIX_BUTTON_NONE)
        return;
    const char *text = lv_buttonmatrix_get_button_text(kb, id);
    if (!text)
        return;
    lv_obj_t *area = lv_keyboard_get_textarea(kb);

    if (KeyboardLayouts::isLanguageKey(text)) {
        endComposition();
        do
            language = static_cast<Language>((language + 1) % LANGUAGE_COUNT);
        while (language == KOREAN && !koreanAvailable());
        lv_keyboard_set_mode(kb, lowerMode());
        return;
    }
    if (!strcmp(text, "abc") || !strcmp(text, RU_LOWER) || !strcmp(text, KO_UNSHIFT)) {
        lv_keyboard_set_mode(kb, lowerMode());
        return;
    }
    if (!strcmp(text, "ABC") || !strcmp(text, RU_UPPER) || !strcmp(text, KO_SHIFT)) {
        lv_keyboard_set_mode(kb, upperMode());
        return;
    }

    const lv_keyboard_mode_t mode = lv_keyboard_get_mode(kb);
    if (area && (mode == KOREAN_LOWER || mode == KOREAN_SHIFT)) {
        const uint32_t cp = decodeUtf8(text);
        if (hangul2_is_jamo(cp)) {
            const bool inPlace = compositionInPlace(area);
            if (!inPlace)
                hangul2_init(&hangul);
            uint32_t finished;
            hangul2_press(&hangul, cp, &finished);
            updateComposition(area, inPlace, finished);
            if (mode == KOREAN_SHIFT)
                lv_keyboard_set_mode(kb, KOREAN_LOWER); // one letter, as on a phone
            return;
        }
        if (!strcmp(text, LV_SYMBOL_BACKSPACE) && compositionInPlace(area)) {
            hangul2_backspace(&hangul);
            updateComposition(area, true, 0);
            return;
        }
    }
    endComposition();
    lv_keyboard_def_event_cb(e); // everything else: LVGL's own keys and letters
}

} // namespace

bool KeyboardLayouts::isLanguageKey(const char *text)
{
    return text && (!strcmp(text, LANG_EN) || !strcmp(text, LANG_RU) || !strcmp(text, LANG_KO));
}

void KeyboardLayouts::init(lv_obj_t *keyboard)
{
    if (!keyboard)
        return;
    keyFont = lv_font_montserrat_16;
    keyFont.fallback = &ui_font_montserrat_16;
    lv_obj_set_style_text_font(keyboard, &keyFont, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_keyboard_set_map(keyboard, LV_KEYBOARD_MODE_TEXT_LOWER, latinLower, latinCtrl);
    lv_keyboard_set_map(keyboard, LV_KEYBOARD_MODE_TEXT_UPPER, latinUpper, latinCtrl);
    lv_keyboard_set_map(keyboard, CYRILLIC_LOWER, cyrillicLower, cyrillicCtrl);
    lv_keyboard_set_map(keyboard, CYRILLIC_UPPER, cyrillicUpper, cyrillicCtrl);
    lv_keyboard_set_map(keyboard, KOREAN_LOWER, koreanLower, latinCtrl);
    lv_keyboard_set_map(keyboard, KOREAN_SHIFT, koreanShift, latinCtrl);
    lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_TEXT_LOWER);

    hangul2_init(&hangul);
    lv_obj_remove_event_cb(keyboard, lv_keyboard_def_event_cb);
    lv_obj_add_event_cb(keyboard, onKey, LV_EVENT_VALUE_CHANGED, nullptr);
}
