/**
 * @file main.c
 * @author Connor Walstrom (walst110@umn.edu)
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

#define _GNU_SOURCE

#include "shared.c"
#include "permutation.c"
#include "substitution.c"

#include <stdio.h>

// Simple product cipher
int easymode() {
    printf("Easy mode\n");
    ERRRET(ENOTSUP, 1);
}

// Multi-round product cipher
int hardmode() {
    printf("Hard mode\n");
    ERRRET(ENOTSUP, 1);
}

int main(void /* This will be replaced eventually */) {
    int retval = 0;
    #if defined HARDMODE
        retval = hardmode();
    #else
        retval = easymode();
    #endif

    return retval;
}
