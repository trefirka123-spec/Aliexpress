#include <limits.h>
#include "products.h"


int read_line(FILE *file, char *text, int size) {
    int ch = fgetc(file);
    if (ch == EOF) {
        return 0;
    }

    int i = 0;
    int result = 1;
    while (ch != '\n' && ch != EOF) {
        if (ch != '\r') {
            if (i == size - 1 || ch == '\0') {
                result = -1;
            } else {
                text[i] = (char)ch;
                i++;
            }
        }
        ch = fgetc(file);
    }

    text[i] = '\0';
    return result;
}

int has_text(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return 1;
        }
    }
    return 0;
}

int read_number(FILE *file, int *number) {
    char text[64];
    if (read_line(file, text, sizeof(text)) != 1) {
        return 0;
    }

    long long value;
    char extra;
   
    if (sscanf(text, "%18lld %c", &value, &extra) != 1) {
        return 0;
    }
    if (value < 0 || value > INT_MAX) {
        return 0;
    }

    *number = (int)value;
    return 1;
}
