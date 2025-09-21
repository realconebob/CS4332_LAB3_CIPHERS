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
#include <argp.h>

#include <sodium.h>

struct opts {
    char *keypath;
    char *inputpath;
    char *outputpath;
};

const char *argp_program_version = "0.00.01";
const char *argp_program_bug_address = "<walst110@umn.edu>";


error_t optparser(int key, char *arg, struct argp_state *state) {
    /*  Key: For each option that is parsed, parser is called with a value of key from that option’s key field in the option vector
        Arg: If key is an option, arg is its given value. This defaults to zero if no value is specified. Only options that have a
                non-zero arg field can ever have a value. These must always have a value unless the OPTION_ARG_OPTIONAL flag is
                specified. If the input being parsed specifies a value for an option that doesn’t allow one, an error results
                before parser ever gets called.

            If key is ARGP_KEY_ARG, arg is a non-option argument. Other special keys always have a zero arg.

        State: state points to a struct argp_state, containing useful information about the current parsing state for use by parser
    */

    struct opts *useropts = state->input;
    switch(key) {
        // Dealing with key specifier
        case 'k':

        break;

        // Dealing with input file specifier
        case 'i':

        break;

        // Dealing with output file specifier
        case 'o':

        break;

        case ARGP_KEY_NO_ARGS:
        break; // TODO: Find out if bothering with this is useful. Also: https://sourceware.org/glibc/manual/latest/html_node/Argp-Helper-Functions.html

        default:
            return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

const struct argp_option options[] = {
    {.name = "output",  .arg = "output",    .key = 'o'},
    {.name = "input",   .arg = "input",     .key = 'i'},
    {.name = "key",     .arg = "key",       .key = 'k'},
    {0} // this swear word caused me an irl headache
};

const struct argp args = {
    .options = options,
    .parser = optparser,
    .args_doc = "lol",
    .doc = "lmao"
};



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

int main(int argc, char *argv[]) {
    if(sodium_init() < 0) ERROR(1, ENOTSUP, "<main> Error: Could not initialize libsodium", );

    struct opts useroptions = {NULL, NULL, NULL};
    argp_parse(&args, argc, argv, 0, NULL, &useroptions);

    int retval = 0;
    #if defined HARDMODE
        retval = hardmode();
    #else
        retval = easymode();
    #endif

    return retval;
}
