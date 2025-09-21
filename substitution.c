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
    /* This is the golang code I wrote a while ago: https://github.com/realconebob/ciphers/blob/master/polyalphabetic.go
    for i := 0; i < len(plaintext); i++ {
        res += string(((([]rune(plaintext)[i] - 'A') + ([]rune(keytext)[i%len(keytext)] - 'A') + 1) % ('Z' - 'A' + 1)) + 'A')
    }
    */

    error(1, ENOTSUP, "<vigenereEncrypt> Error: Function not implemented");

    if(!key || !plaintext) ERRRET(EINVAL, NULL);
    char *res = axstrncpy(plaintext, strlen(plaintext));
    if(!res) ERRRET(errno, NULL);

    size_t ktlen = strlen(key);
    for(size_t i = 0; i < strlen(res); i++) {
        res[i] = (((plaintext[i] - 'A') + (key[i % ktlen] - 'A') + 1) % ('Z' - 'A' + 1)) + 'A';
    }

    return res;
}
char* vigenereDecrypt(const char * const key, const char * const ciphertext) {
    /* Again, the code I originally wrote for golang:
    var res string

    for i, inter := 0, rune(0); i < len(ciphertext); i++ {
        inter = ([]rune(ciphertext)[i] - 'A') - ([]rune(keytext)[i%len(keytext)] - 'A') - 1
        if inter < 0 {inter += rune(ROMANWIDTH)}
        res += string(inter + 'A')
    }

    return res, ni
    */

    error(1, ENOTSUP, "<vigenereDecrypt> Error: Function not implemented");

    if(!key || !ciphertext) ERRRET(EINVAL, NULL);
    char *res = axstrncpy(ciphertext, strlen(ciphertext));
    if(!res) ERRRET(errno, NULL);

    int inter = 0;
    for(size_t i = 0; i < strlen(res); i++) {
        inter = (ciphertext[i] - 'A') - (key[i % strlen(key)] - 'A') - 1;
        if (inter < 0) inter += ('Z' - 'A' + 1);
        res[i] = inter + 'A';
    }

    return res;
}

char* doXOR(const char * const key, const char * const text) {
    char *res = axstrncpy(text, strlen(text));
    for(size_t i = 0; i < strlen(res); i++) {
        res[i] ^= key[i % strlen(key)];
    }

    return res;
}

char* runAtbash(const char * const text, size_t len) {
    // Atbash swaps the first letter of an alphabet with its last, the second for the second last, and so on. Example:
        // Plaintext Alphabet:      ABCDEFGHIJKLMNOPQRSTUVWXYZ
        // Ciphertext Alphabet:     ZXYWVUTSRQPONMLKJIHJFEDCBA
        // atbashEncrypt(THIS IS A STRING) -> JSRHRHZHJIRMT

    ERROR(1, ENOTSUP, "<runAtbash> Error: Function not implemented (need to retool as b64 (or just do more testing))", );

    char *working = NULL; // sanitizeString(text, len);
    if(!working) ERRRET(EINVAL, NULL);
    for(size_t i = 0; i < strlen(working); i++) {
        working[i] = (('Z' - 'A') - (working[i] - 'A')) + 'A';
    }
    return working;
}

#endif