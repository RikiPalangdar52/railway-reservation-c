#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';          /* remove trailing newline */
}

int readInt(const char *prompt) {
    char line[64], *end;
    long v;
    while (1) {
        readLine(prompt, line, sizeof line);
        if (feof(stdin) && line[0] == '\0') return 0;   /* input ended: leave menus */
        v = strtol(line, &end, 10);
        if (end != line && *end == '\0') return (int)v;
        printf("Please enter a whole number.\n");
    }
}

float readFloat(const char *prompt) {
    char line[64], *end;
    float v;
    while (1) {
        readLine(prompt, line, sizeof line);
        if (feof(stdin) && line[0] == '\0') return 0;
        v = strtof(line, &end);
        if (end != line && *end == '\0') return v;
        printf("Please enter a number.\n");
    }
}
