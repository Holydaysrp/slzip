#include <string.h>
#include "strutil.h"

void str_reverse(char *s) {
    size_t len = strlen(s);
    if (len == 0)
        return;

    size_t i = 0, j = len - 1;
    while (i < j) {
        char tmp = s[i];
        s[i++] = s[j];
        s[j--] = tmp;
    }
}