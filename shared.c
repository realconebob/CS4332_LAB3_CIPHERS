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

#include <sodium/utils.h>
#ifndef ___CS4332_LAB3__SHARED_C__25171525730373__
#define ___CS4332_LAB3__SHARED_C__25171525730373__ 1

#define _GNU_SOURCE
// This was going to happen eventually

#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include <errno.h>
#include <error.h>

#include <sodium.h>


#define ERRRET(errval, retval) do { \
    errno = (errval); \
    return retval; /* Intentionally not escaped in case this is used in a void function */ \
} while (0)

#define ERROR(status, errnum, format, ...) do {error((status), (errnum), (format)__VA_ARGS__); exit((status));} while (0)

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

// Frustrating that I spent time writing useless functions because I didn't realize I couldn't arbitrarily clamp input to only include
// alphanumeric characters, but at least I found it now instead of after turning it in

unsigned char* readIntoBuf(const char * const filepath) {
    ERROR(1, ENOTSUP, "<readIntoBuf> Error: Function not implemented", );
    ERRRET(ENOTSUP, NULL);
}

char* readInB64(const char * const filepath) {
    if(!filepath) ERRRET(EINVAL, NULL);
    const int VARIANT = sodium_base64_VARIANT_ORIGINAL;

    int fd = open(filepath, O_RDONLY); // close when done
    if(!fd) ERRRET(errno, NULL);

    struct stat sb;
    if(fstat(fd, &sb)) {close(fd); ERRRET(errno, NULL);}
    unsigned char *bin = readIntoBuf(filepath);

    size_t minlen = sodium_base64_encoded_len(sb.st_size, VARIANT);
    char *res = xcalloc(minlen, 1);

    sodium_bin2base64(res, minlen, bin, sb.st_size, VARIANT);

    free(bin);
    close(fd);
    return res;
}

#endif