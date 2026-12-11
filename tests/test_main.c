#include <stdio.h>
#include <string.h>
#include "../tools/strutil.h"

static int failures = 0;

static void check_reverse(const char *in, const char *want) {
    char buf[64];
    strcpy(buf, in);            /* copy: a string literal must not be modified */
    str_reverse(buf);
    if (strcmp(buf, want) != 0) {
        printf("FAIL: \"%s\" -> \"%s\", expected \"%s\"\n", in, buf, want);
        failures++;
    }
}



static void check_hexdump(const char *path_in, const bool debug) {

    char buf[64];
    strcpy(buf, path_in);
    hex_dump(buf, debug);
    
}


int main(void) {
    check_reverse("",     "");
    check_reverse("a",    "a");
    check_reverse("ab",   "ba");
    check_reverse("abc",  "cba");
    check_reverse("abcd", "dcba");

    check_hexdump("tests/textfiles/Hello.txt", true);
    check_hexdump("/usr/bin/ls", false);
    check_hexdump("tests/imagefiles/bp.png", false);
    

    if (failures) printf("%d FAILED\n", failures);
    else          printf("all tests passed\n");
    return failures != 0;
}