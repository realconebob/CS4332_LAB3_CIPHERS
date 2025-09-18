/**
 * @file substitution.c
 * @author Connor Walstrom (walst110@umn.edu)
 * @brief Substitution cipher (S-Block) implementations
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

#ifndef ___CS4332_LAB3__SUBSTITUTION_C__15768262906096__
#define ___CS4332_LAB3__SUBSTITUTION_C__15768262906096__ 1

#define _GNU_SOURCE

#include "shared.c"

char* vigenereEncrypt(const char * const key, const char * const plaintext) {
    ERRRET(ENOTSUP, NULL); // TODO: Implement
}
char* vigenereDecrypt(const char * const key, const char * const ciphertext) {
    ERRRET(ENOTSUP, NULL); // TODO: Implement
}

char* doXOR(const char * const key, const char * const text) {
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