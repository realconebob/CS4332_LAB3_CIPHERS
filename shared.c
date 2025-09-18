/**
 * @file shared.c
 * @author Connor Walstrom (walst110@umn.edu)
 * @brief Functions and Structs shared across several files (implementation)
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

#ifndef ___CS4332_LAB3__SHARED_C__25171525730373__
#define ___CS4332_LAB3__SHARED_C__25171525730373__ 1

#define _GNU_SOURCE
// This was going to happen eventually

#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

#include <errno.h>
#include <error.h>


void gError(int status, int errnum, const char * const format, ...);
void* xcalloc(size_t nmemb, size_t size);
char* axstrncpy(const char * const src, size_t len);
char* axstrcat(const char * const str1, const char * const str2);
char* omitNonCapAlpha(const char * const text, size_t len);


#define ERRRET(errval, retval) do { \
    errno = (errval); \
    return retval; /* Intentionally not escaped in case this is used in a void function */ \
} while (0)

#define ERROR(status, errnum, msg, ...) do { \
    error((status), (errnum), (msg) __VA_ARGS__); \
    abort(); /* aborting makes gcc happy about non-local exits, as it doesn't recognize error() as a proper exit*/ \
} while (0)


void gError(int status, int errnum, const char * const format, ...) {
    // I guess I'm just reimplementing error now because gcc is annoying
    if(!format) ERRRET(EINVAL, );

    char *workingFmt, *tmp = axstrcat(program_invocation_short_name, ": "); // don't lose pointer, must be freed
    if(!workingFmt) ERROR(1, errno, "<gError> Error: could not make working string");
    tmp = axstrcat(workingFmt, format);
    if(!tmp) ERROR(1, errno, "<gError> Error: Could not append to working string");
    free(workingFmt); // First pointer freed
    workingFmt = tmp; // Must free later

    va_list ap;
    va_start(ap, format);

    fflush(stdout);
    vfprintf(stderr, workingFmt, ap);

    va_end(ap);
    free(workingFmt); // Second pointer freed. Everything is now good

    if(status == 0)
        return;
    exit(status);
    abort();
}

void* xcalloc(size_t nmemb, size_t size) {
    void *mem = calloc(nmemb, size);
    if(!mem) ERROR(1, errno, "<xcalloc> could not allocate memory. Quitting...", );
    return mem;
}

char* axstrncpy(const char * const src, size_t len) {
    if(!src || len < 1) ERRRET(EINVAL, NULL);

    char *res = xcalloc(len + 1, sizeof(res));
    strncpy(res, src, len); // fills @ 0 to len-1
    res[len] = '\0'; // fills @ len

    return res;
}

char* axstrcat(const char * const str1, const char * const str2) {
    if(!str1 || !str2) ERRRET(EINVAL, NULL);
    char *res = xcalloc(strlen(str1) + strlen(str2) + 1, sizeof(*res));
    strcat(res, str1);
    return strcat(res, str2);
}

char* omitNonCapAlpha(const char * const text, size_t len) {
    if(!text || len < 1) ERRRET(EINVAL, NULL);
    char temp[len]; int used = 0;

    for(int i = 0; i < len; i++) {
        if(text[i] < 'A' || text[i] > 'Z')
            continue;
        temp[used++] = text[i];
    }

    return axstrncpy(temp, used);
}

char* capitalizeString(const char * const text) {
    if(!text) ERRRET(EINVAL, NULL);

    char *res = axstrncpy(text, strlen(text));
    if(!res) ERRRET(EINVAL, NULL);

    for(int i = 0; i < strlen(res); i++) {
        if(res[i] >= 'a' && res[i] <= 'z')
            res[i] -= ('a' - 'A');
    }

    return res;
}

#endif