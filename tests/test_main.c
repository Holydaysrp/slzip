#include <stdio.h>
#include <string.h>
#include "strutil.h"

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

static void check_hexdump(const char *path_in, const char *want) {

    char buf[64];
    strcpy(buf, path_in);
    hex_dump(buf);
    if(strcmp(buf,want) != 0 ) {
        printf("FAIL: \"%s\" -> \"%s\", expected \"%s\"\n", path_in, buf, want);
        failures++;
    }
    
}

int main(void) {
    check_reverse("",     "");
    check_reverse("a",    "a");
    check_reverse("ab",   "ba");
    check_reverse("abc",  "cba");
    check_reverse("abcd", "dcba");

    check_hexdump("tests/textfiles/Hello.txt","0000000 6548 6c6c 2e6f\n0000006");

    if (failures) printf("%d FAILED\n", failures);
    else          printf("all tests passed\n");
    return failures != 0;
}