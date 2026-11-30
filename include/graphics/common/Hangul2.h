#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Korean input with the 2-set (두벌식) layout: consonant and vowel keys, composed into syllables as they are typed.
 * A final consonant moves to the next syllable when a vowel follows (갑 + ㅏ → 가바), two vowels make a compound one
 * (ㅗ + ㅏ → ㅘ) and two finals a compound final (ㄹ + ㄱ → ㄺ). Letters are Hangul Compatibility Jamo (U+3131..U+3163),
 * syllables U+AC00..U+D7A3. Plain C, no allocation.
 */

/** The syllable being composed: its letters as Compatibility Jamo, 0 when absent */
typedef struct {
    uint16_t initial;
    uint16_t vowel1, vowel2; // a compound vowel is typed as two (ㅗ ㅏ)
    uint16_t final1, final2; // a compound final too (ㄹ ㄱ)
} hangul2_state;

void hangul2_init(hangul2_state *s);

/** True for the letters hangul2_press takes */
bool hangul2_is_jamo(uint32_t cp);

/**
 * Types a letter. The syllable it finished, if any, goes to *finished (0 otherwise); the one being composed is
 * hangul2_composing()
 */
void hangul2_press(hangul2_state *s, uint32_t jamo, uint32_t *finished);

/** The text being composed: a syllable or a letter on its own, 0 when there's none */
uint32_t hangul2_composing(const hangul2_state *s);

/** Removes the letter typed last; false when nothing is being composed (the caller deletes text instead) */
bool hangul2_backspace(hangul2_state *s);

#ifdef __cplusplus
}
#endif
