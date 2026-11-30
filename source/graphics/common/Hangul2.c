#include "graphics/common/Hangul2.h"

#include <stddef.h>

// The initials, vowels and finals of a syllable, in their Unicode order, as Compatibility Jamo
static const uint16_t INITIALS[19] = {0x3131, 0x3132, 0x3134, 0x3137, 0x3138, 0x3139, 0x3141, 0x3142, 0x3143, 0x3145,
                                      0x3146, 0x3147, 0x3148, 0x3149, 0x314A, 0x314B, 0x314C, 0x314D, 0x314E};
static const uint16_t FINALS[28] = {0,      0x3131, 0x3132, 0x3133, 0x3134, 0x3135, 0x3136, 0x3137, 0x3139, 0x313A,
                                    0x313B, 0x313C, 0x313D, 0x313E, 0x313F, 0x3140, 0x3141, 0x3142, 0x3144, 0x3145,
                                    0x3146, 0x3147, 0x3148, 0x314A, 0x314B, 0x314C, 0x314D, 0x314E};
#define VOWEL_FIRST 0x314F // ㅏ; the 21 vowels follow in order, to ㅣ (0x3163)
#define VOWEL_LAST 0x3163

// Two letters typed one after the other that make one: vowels, then finals
static const uint16_t COMPOUNDS[][3] = {
    {0x3157, 0x314F, 0x3158}, // ㅗ ㅏ ㅘ
    {0x3157, 0x3150, 0x3159}, // ㅗ ㅐ ㅙ
    {0x3157, 0x3163, 0x315A}, // ㅗ ㅣ ㅚ
    {0x315C, 0x3153, 0x315D}, // ㅜ ㅓ ㅝ
    {0x315C, 0x3154, 0x315E}, // ㅜ ㅔ ㅞ
    {0x315C, 0x3163, 0x315F}, // ㅜ ㅣ ㅟ
    {0x3161, 0x3163, 0x3162}, // ㅡ ㅣ ㅢ
    {0x3131, 0x3145, 0x3133}, // ㄱ ㅅ ㄳ
    {0x3134, 0x3148, 0x3135}, // ㄴ ㅈ ㄵ
    {0x3134, 0x314E, 0x3136}, // ㄴ ㅎ ㄶ
    {0x3139, 0x3131, 0x313A}, // ㄹ ㄱ ㄺ
    {0x3139, 0x3141, 0x313B}, // ㄹ ㅁ ㄻ
    {0x3139, 0x3142, 0x313C}, // ㄹ ㅂ ㄼ
    {0x3139, 0x3145, 0x313D}, // ㄹ ㅅ ㄽ
    {0x3139, 0x314C, 0x313E}, // ㄹ ㅌ ㄾ
    {0x3139, 0x314D, 0x313F}, // ㄹ ㅍ ㄿ
    {0x3139, 0x314E, 0x3140}, // ㄹ ㅎ ㅀ
    {0x3142, 0x3145, 0x3144}, // ㅂ ㅅ ㅄ
};

static int indexOf(const uint16_t *list, int count, uint32_t cp)
{
    for (int i = 0; i < count; i++)
        if (list[i] == cp)
            return i;
    return -1;
}

static uint16_t compound(uint16_t a, uint16_t b)
{
    for (size_t i = 0; i < sizeof(COMPOUNDS) / sizeof(COMPOUNDS[0]); i++)
        if (COMPOUNDS[i][0] == a && COMPOUNDS[i][1] == b)
            return COMPOUNDS[i][2];
    return 0;
}

static bool isVowel(uint32_t cp)
{
    return cp >= VOWEL_FIRST && cp <= VOWEL_LAST;
}

static uint16_t vowelOf(const hangul2_state *s)
{
    return s->vowel2 ? compound(s->vowel1, s->vowel2) : s->vowel1;
}

static uint16_t finalOf(const hangul2_state *s)
{
    return s->final2 ? compound(s->final1, s->final2) : s->final1;
}

void hangul2_init(hangul2_state *s)
{
    s->initial = s->vowel1 = s->vowel2 = s->final1 = s->final2 = 0;
}

bool hangul2_is_jamo(uint32_t cp)
{
    return isVowel(cp) || indexOf(INITIALS, 19, cp) >= 0;
}

uint32_t hangul2_composing(const hangul2_state *s)
{
    const uint16_t v = vowelOf(s);
    if (s->initial && v) {
        const int l = indexOf(INITIALS, 19, s->initial), t = indexOf(FINALS, 28, finalOf(s));
        return 0xAC00 + ((uint32_t)l * 21 + (v - VOWEL_FIRST)) * 28 + (uint32_t)(t < 0 ? 0 : t);
    }
    return s->initial ? s->initial : v;
}

// Finishes the syllable being composed and starts a new one
static void finish(hangul2_state *s, uint32_t *finished)
{
    *finished = hangul2_composing(s);
    hangul2_init(s);
}

void hangul2_press(hangul2_state *s, uint32_t jamo, uint32_t *finished)
{
    *finished = 0;
    if (isVowel(jamo)) {
        if (s->final1) {
            // the last final starts the next syllable: 갑 + ㅏ → 가 바, 값 + ㅏ → 갑 사
            uint16_t moved;
            if (s->final2) {
                moved = s->final2;
                s->final2 = 0;
            } else {
                moved = s->final1;
                s->final1 = 0;
            }
            finish(s, finished);
            s->initial = moved;
            s->vowel1 = (uint16_t)jamo;
        } else if (s->vowel1 && !s->vowel2 && compound(s->vowel1, (uint16_t)jamo)) {
            s->vowel2 = (uint16_t)jamo;
        } else if (s->vowel1) {
            finish(s, finished);
            s->vowel1 = (uint16_t)jamo;
        } else {
            s->vowel1 = (uint16_t)jamo; // after an initial, or on its own
        }
        return;
    }
    // a consonant
    if (!s->initial && !s->vowel1) {
        s->initial = (uint16_t)jamo;
    } else if (!s->initial || !s->vowel1) {
        finish(s, finished); // a consonant, or a vowel, on its own
        s->initial = (uint16_t)jamo;
    } else if (!s->final1) {
        if (indexOf(FINALS, 28, jamo) > 0) {
            s->final1 = (uint16_t)jamo;
        } else { // ㄸ ㅃ ㅉ are never finals
            finish(s, finished);
            s->initial = (uint16_t)jamo;
        }
    } else if (!s->final2 && compound(s->final1, (uint16_t)jamo)) {
        s->final2 = (uint16_t)jamo;
    } else {
        finish(s, finished);
        s->initial = (uint16_t)jamo;
    }
}

bool hangul2_backspace(hangul2_state *s)
{
    if (s->final2)
        s->final2 = 0;
    else if (s->final1)
        s->final1 = 0;
    else if (s->vowel2)
        s->vowel2 = 0;
    else if (s->vowel1)
        s->vowel1 = 0;
    else if (s->initial)
        s->initial = 0;
    else
        return false;
    return true;
}
