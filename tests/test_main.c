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

static void check_hexdump() {

    
}

int main(void) {
    check_reverse("",     "");
    check_reverse("a",    "a");
    check_reverse("ab",   "ba");
    check_reverse("abc",  "cba");
    check_reverse("abcd", "dcba");

    if (failures) printf("%d FAILED\n", failures);
    else          printf("all tests passed\n");
    return failures != 0;
}