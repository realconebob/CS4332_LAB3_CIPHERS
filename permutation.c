/**
 * @file permutation.c
 * @author Connor Walstrom (walst110@umn.edu)
 * @brief Permutation cipher (P-Block) implementations
 * @version 0.1
 * @date 09-17-2025
 *
 * @copyright <code>Copyright (c) 2025 Connor Walstrom<br>
    <br>
    This program is free software: you can redistribute it and/or modify<br>
    it under the terms of the GNU General Public License as published by<br>
    the Free Software Foundation, either version 3 of the License, or <br>
    (at your option) any later version.<br>
    <br>
    This program is distributed in the hope that it will be useful,<br>
    but WITHOUT ANY WARRANTY; without even the implied warranty of<br>
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the<br>
    GNU General Public License for more details.<br>
    <br>
    You should have received a copy of the GNU General Public License<br>
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
    </code>
 *
 */

#include <stddef.h>
#ifndef ___CS4332_LAB3__PERMUTATION_C__17762959412321__
#define ___CS4332_LAB3__PERMUTATION_C__17762959412321__ 1

#define _GNU_SOURCE

#include "shared.c"

char* enpad(const char * const text, size_t textlen, size_t tolength) {
    // To pad string of n to N, assuming N >= n+1:
        // Add a trailing X
        // Add trailing Ys to reach N

    if(!text || tolength < textlen + 1) ERRRET(EINVAL, NULL);

    char *res = xcalloc(tolength + 1, sizeof(*res)); // +1 for null terminator
    strncpy(res, text, textlen);
    res[textlen] = 'X';
    for(int i = textlen + 1; i < tolength; i++)
        res[i] = 'Y';
    res[tolength] = '\0';
    return res;
}

char* unpad(const char * const padded, size_t paddedlen) {
    // To unpad a string, find the last 'X' character, and consider that the end of the string
    if(!padded || paddedlen < 1) ERRRET(EINVAL, NULL);

    int index = paddedlen - 1;
    for(; index >= 0; index--)
        if(padded[index] == 'X')
            break;

    return axstrncpy(padded, index); // Strange off by 1 error here. Probably because of the -- placement
}

char* doColumnar(int x, int y, const char * const plaintext) {
    // Create a multidimensional array of char[x][y]
    // Read y characters one at a time and insert into char[0][0->y-1]
    // Repeat, incrementing char[x] by 1 each y characters, until array is full
    // Read characters char[0][0], char[1][0], ..., char[x-1][0] into new string
    // Repeat, incrementing char[][y] by 1 each x characters, until array is exhausted
    // Return resultant string

    ERRRET(ENOTSUP, NULL); // TODO: Implement

    // Probably shouldn't let a 1x1 cipher be accepted, but it could be useful for testing
    if(x <= 0 || y <= 0 || !plaintext) ERRRET(EINVAL, NULL);
}

char* railfenceEncrypt(int rails, const char * const plaintext, size_t ptlen) {
    // Railfence splits a sentence into 2 or more "rails", then appends them onto each other
    // For example, the sentence: "THIS IS A SUFFICIENTLY LONG SENTENCE" becomes:
        // THISISASUFFICIENTLYLONGSENTENCE
            // T   I   I   A   U   F   C   E   T   Y   O   G   E   T   N   E
            //   H   S   S   S   F   I   I   N   L   L   N   S   N   E   C
        // TIIAUFCETYOGETNEHSSSFIINLLNSNEC

    if(rails < 2 || !plaintext || ptlen < 2) ERRRET(EINVAL, NULL);
    char *res = xcalloc(ptlen + 1, sizeof(*res));

    char **railarrs;
    railarrs = xcalloc(rails, sizeof(*railarrs));
    for(int i = 0; i < rails; i++)
        railarrs[i] = xcalloc(ptlen/rails + 1, sizeof(**railarrs)); // +1 to deal with int division truncation shenanigans

    int *indicies = xcalloc(rails, sizeof(*indicies));

    for(int i = 0; i < ptlen; i++) {
        railarrs[i % rails][indicies[i % rails]++] = plaintext[i];
    }

    int resind = 0;
    for(int i = 0; i < rails; i++) {
        for(int j = 0; j < indicies[i]; j++) {
            res[resind++] = railarrs[i][j];
        }
    }
    res[ptlen] = '\0';

    // Now I have to free that 2d array
    for(int i = 0; i < rails; i++) {
        free(railarrs[i]);
    }
    free(railarrs);
    free(indicies);

    return res;
}
char* railfenceDecrypt(const char * const ciphertext) {
    ERRRET(ENOTSUP, NULL); // TODO: Implement
}

char* atbashEncrypt(const char * const plaintext, size_t len) {
    // Atbash swaps the first letter of an alphabet with its last, the second for the second last, and so on. Example:
        // Plaintext Alphabet:      ABCDEFGHIJKLMNOPQRSTUVWXYZ
        // Ciphertext Alphabet:     ZXYWVUTSRQPONMLKJIHJFEDCBA
        // atbashEncrypt(THIS IS A STRING) -> JSRH RH Z HJIRMT

    char *sanitized = omitNonCapAlpha(plaintext, len);
    if(!sanitized) ERRRET(EINVAL, NULL);
    for(int i = 0; i < strlen(sanitized); i++) {
        sanitized[i] = (('Z' - 'A') - (sanitized[i] - 'A')) + 'A';
    }
    return sanitized;
}

char* atbashDecrypt(const char * const ciphertext) {

    ERRRET(ENOTSUP, NULL); // TODO: Implement
}

#endif