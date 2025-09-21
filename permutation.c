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
    for(size_t i = textlen + 1; i < tolength; i++)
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
    if(x <= 1 || y <= 1 || !plaintext || strlen(plaintext) != x * y) ERRRET(EINVAL, NULL);
    char *res = xcalloc(1, strlen(plaintext));
    size_t used = 0;

    // Init array
    char **chararr = xcalloc(x, sizeof(*chararr));
    for(int i = 0; i < x; i++)
        chararr[i] = xcalloc(y, sizeof(**chararr));

    // Fill array
    for(int a = 0, i = 0; a < x; a++) {
        for(int b = 0; b < y; b++)
            chararr[x][y] = plaintext[i++];
    }

    // Consume array
    for(int b = 0; b < y; b++) {
        for(int a = 0; a < x; a++)
            res[used++] = chararr[a][b];
    }

    // Free array & return
    for(int i = 0; i < x; i++)
        free(chararr[i]);
    free(chararr);
    return res;
}

char* railfenceEncrypt(int rails, const char * const plaintext, size_t ptlen) {
    // Railfence splits a sentence into 2 or more "rails", then appends them onto each other
    // For example, the sentence: "THIS IS A SUFFICIENTLY LONG SENTENCE" becomes:
        // THISISASUFFICIENTLYLONGSENTENCE
            // T   I   I   A   U   F   C   E   T   Y   O   G   E   T   N   E
            //   H   S   S   S   F   I   I   N   L   L   N   S   N   E   C
        // TIIAUFCETYOGETNEHSSSFIINLLNSNEC

    // Note: Because it's possible to only operate on a specified number of bytes instead of the entire string at once, I'm not
    // going to sanitize the string, meaning it should be already sanitized before being ran through this

    if(rails < 2 || !plaintext || ptlen < rails) ERRRET(EINVAL, NULL);
    char *res = xcalloc(ptlen + 1, sizeof(*res));

    char **railarrs;
    railarrs = xcalloc(rails, sizeof(*railarrs));
    for(int i = 0; i < rails; i++)
        railarrs[i] = xcalloc(ptlen/rails + 1, sizeof(**railarrs)); // +1 to deal with int division truncation shenanigans

    int *indicies = xcalloc(rails, sizeof(*indicies));

    for(size_t i = 0; i < ptlen; i++) {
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

#endif