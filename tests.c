/**
 * @file tests.c
 * @author Connor Walstrom (walst110@umn.edu)
 * @brief Test various functions for sanity
 * @version 0.1
 * @date 09-18-2025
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

#define _GNU_SOURCE

#include "shared.c"
#include "substitution.c"
#include "permutation.c"

#include <stdio.h>

void test_axstrncpy(void) {
    const char * const TESTSTR = "This is a string";
    char *res = axstrncpy(TESTSTR, strlen(TESTSTR));
    if(strcmp(TESTSTR, res) != 0) error(1, EINVAL, "<test_axstrncpy> FAIL: test string \"%s\" and copied string \"%s\" do not match", TESTSTR, res);
    free(res);

    return;
}

void test_axstrcat(void) {
    error(1, ENOTSUP, "<test_axstrcat> FAIL: Test not implemented");
}

void test_omitNonCapAlpha(void) {
    const char
        * const TESTSTR1 = "STRING WITH NON-ALPHA CHARS IN IT",
        * const TESTSTR2 = "a STRING WITH some nonCAPITALIZED LETTERS",
        * const RESSTR1 = "STRINGWITHNONALPHACHARSINIT",
        * const RESSTR2 = "STRINGWITHCAPITALIZEDLETTERS";

    char *res1 = omitNonCapAlpha(TESTSTR1, strlen(TESTSTR1));
    char *res2 = omitNonCapAlpha(TESTSTR2, strlen(TESTSTR2));

    if(!res1 || !res2) ERROR(1, EINVAL, "<test_omitNonCapAlpha> FAIL: one or more result strings null: %s%s", ,
        (!res1) ? "res1 "   : "",
        (!res2) ? "res2"    : ""
    );

    if(strcmp(RESSTR1, res1) != 0) error(1, EINVAL, "<test_omitNonCapAlpha> FAIL: res1 string \"%s\" does not match expected string \"%s\"", res1, RESSTR1);
    if(strcmp(RESSTR2, res2) != 0) error(1, EINVAL, "<test_omitNonCapAlpha> FAIL: res2 string \"%s\" does not match expected string \"%s\"", res2, RESSTR2);


    free(res1);
    free(res2);
    return;
}

void test_capitalizeString(void) {
    error(1, ENOTSUP, "<test_capitalizeString> FAIL: Test not implemented");
}

void test_sanitizeString(void) {
    error(1, ENOTSUP, "<test_sanitizeString> FAIL: Test not implemented");
}




void test_enpad(void) {
    const char * const TESTINGSTR = "This is a test string";
    const int NEWLENGTH = 50;
    char *padded = enpad(TESTINGSTR, strlen(TESTINGSTR), NEWLENGTH);

    if(!padded) error(1, errno, "<test_enpad> FAIL: Could not create padded string");
    if(strlen(padded) != NEWLENGTH) error(1, EINVAL, "<test_enpad> FAIL: padded string length incorrect. Expected: 100. Got: %ld", strlen(padded));

printf("<test_enpad> unpadded string: \"%s\"\n<test_enpad> padded string: \"%s\"\n\n", TESTINGSTR, padded);
    free(padded);

    // Do it again, but at the edge of the bound
    padded = enpad(TESTINGSTR, strlen(TESTINGSTR), strlen(TESTINGSTR) + 1);

    if(!padded) error(1, errno, "<test_enpad> FAIL: Could not create padded string");
    if(strlen(padded) != (strlen(TESTINGSTR) + 1)) error(1, EINVAL, "<test_enpad> FAIL: padded string length incorrect. Expected: 100. Got: %ld", strlen(padded));

    printf("<test_enpad> unpadded string: \"%s\"\n<test_enpad> padded string: \"%s\"\n\n", TESTINGSTR, padded);
    free(padded);

    padded = enpad(TESTINGSTR, strlen(TESTINGSTR), 0);
    if(padded) error(1, EINVAL, "<test_enpad> FAIL: managed to get padded string that shouldn't have been possible");

    padded = enpad(TESTINGSTR, strlen(TESTINGSTR), strlen(TESTINGSTR));
    if(padded) error(1, EINVAL, "<test_enpad> FAIL: managed to get padded string that shouldn't have been possible");

    return;
}

void test_unpad(void) {
    const char * const PADDEDSTR = "This is a test stringXYYYYYYYYYYYYYYYYYYYYYYYYYYYY";
    const char * const UNPADDED = "This is a test string";

    char *depadded = unpad(PADDEDSTR, strlen(PADDEDSTR));
    if(!depadded) ERROR(1, EINVAL, "<test_unpad> FAIL: unpad returned null string", );

    printf("<test_unpad> unpadded string: \"%s\"\n<test_unpad> padded string: \"%s\"\n\n", PADDEDSTR, depadded);

    if(strcmp(depadded, UNPADDED) != 0) error(1, EINVAL, "<test_unpad> FAIL: depadded and unpadded strings are not equal");

    free(depadded);
    return;
}

void test_railfence(void) {
    error(1, ENOTSUP, "<test_railfenceEncrypt> FAIL: Test not implemented");
    return;
}




void test_runAtbash(void) {
    const char * const TESTSTR = "THIS IS A STRING";
    const char * const RESSTR = "JSRHRHZHJIRMT";
    const char * const DECSTR = "THISISASTRING";

    char *atbash = runAtbash(TESTSTR, strlen(TESTSTR));
    if(!atbash) ERROR(1, errno, "<test_runAtbash> FAIL: Got null string from runAtbash()");
    if(strcmp(RESSTR, atbash) != 0) error(1, EINVAL, "<test_runAtbash> FAIL: res string \"%s\" does not match expected result string \"%s\"", atbash, RESSTR);

    char *decat = runAtbash(atbash, strlen(atbash));
    if(!decat) ERROR(1, errno, "<test_runAtbash> FAIL: Got null string from runAtbash() (while decrypting)");
    if(strcmp(DECSTR, decat) != 0) error(1, EINVAL, "<test_runAtbash> FAIL: res string \"%s\" does not match expected result string \"%s\"", decat, DECSTR);

    free(atbash);
    free(decat);
    return;
}

void test_vigenere(void) {
    error(1, ENOTSUP, "<test_vigenere> FAIL: Test not implemented");
}

int main(void) {
    // General / shared string functions
    test_axstrncpy();
    test_axstrcat();

    // Input specific string functions
    test_omitNonCapAlpha();
    test_capitalizeString();
    test_sanitizeString();

    // Crypto functions
        // Permutation ciphers
    test_enpad();
    test_unpad();
    test_railfence();

        // Substitution ciphers
    test_runAtbash();
    test_vigenere();

    return 0;
}