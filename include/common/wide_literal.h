#ifndef CRUNCH_COMMON_WIDE_LITERAL_H
#define CRUNCH_COMMON_WIDE_LITERAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Converts an ASCII hexadecimal digit.
 * @param c Input byte.
 * @return The digit value or -1.
 */
static int wide_literal_hex(unsigned char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/**
 * @brief Decodes one element of a wide literal.
 * @param text Unquoted element spelling.
 * @param length Available bytes.
 * @param quote Enclosing quote character.
 * @param consumed Receives the number of bytes consumed.
 * @param value Receives the target value.
 * @return True when the element is valid and supported.
 */
static bool wide_literal_decode_element(const char *text, size_t length, char quote,
                                        size_t *consumed, int32_t *value)
{
    const unsigned char *s = (const unsigned char *)text;
    uint32_t v = 0;
    size_t i = 0, end = length;
    if (!s || !value || !consumed || !length || (quote != '\'' && quote != '"'))
        return false;
    if (s[i] == '\\') {
        unsigned char c;
        if (++i == end) return false;
        c = s[i++];
        if (c >= '0' && c <= '7') {
            v = c - '0';
            for (int j = 1; j < 3 && i < end && s[i] >= '0' && s[i] <= '7'; ++j)
                v = v * 8 + (s[i++] - '0');
        } else if (c == 'x') {
            size_t start = i;
            while (i < end && wide_literal_hex(s[i]) >= 0) {
                unsigned digit = (unsigned)wide_literal_hex(s[i++]);
                if (v > (UINT32_MAX - digit) / 16) return false;
                v = v * 16 + digit;
            }
            if (i == start) return false;
        } else if (c == 'u' || c == 'U') {
            size_t digits = c == 'u' ? 4 : 8;
            if (end - i < digits) return false;
            for (size_t j = 0; j < digits; ++j) {
                int digit = wide_literal_hex(s[i++]);
                if (digit < 0) return false;
                v = v * 16 + (unsigned)digit;
            }
            if (v > 0x10ffff || (v >= 0xd800 && v <= 0xdfff) ||
                (v < 0xa0 && v != 0x24 && v != 0x40 && v != 0x60))
                return false;
        } else {
            switch (c) {
            case 'a': v = 7; break; case 'b': v = 8; break;
            case 'f': v = 12; break; case 'n': v = 10; break;
            case 'r': v = 13; break; case 't': v = 9; break;
            case 'v': v = 11; break; case 'e': case 'E': v = 27; break;
            case '\\': case '\'': case '"': case '?': v = c; break;
            default: return false;
            }
        }
    } else {
        unsigned char c = s[i++];
        unsigned count;
        uint32_t minimum;
        if (c < 0x80) {
            if (!c || c == '\n' || c == (unsigned char)quote || c == '\\') return false;
            v = c;
            count = 0; minimum = 0;
        } else if (c >= 0xc2 && c <= 0xdf) {
            v = c & 0x1f; count = 1; minimum = 0x80;
        } else if (c >= 0xe0 && c <= 0xef) {
            v = c & 0x0f; count = 2; minimum = 0x800;
        } else if (c >= 0xf0 && c <= 0xf4) {
            v = c & 0x07; count = 3; minimum = 0x10000;
        } else return false;
        if (end - i < count) return false;
        while (count--) {
            unsigned char next = s[i++];
            if ((next & 0xc0) != 0x80) return false;
            v = (v << 6) | (next & 0x3f);
        }
        if (v < minimum || v > 0x10ffff || (v >= 0xd800 && v <= 0xdfff))
            return false;
    }
    *consumed = i;
    *value = v <= INT32_MAX ? (int32_t)v : (int32_t)((int64_t)v - INT64_C(4294967296));
    return true;
}

#endif
