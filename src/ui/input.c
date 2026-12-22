#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "input.h"

static void trim(char *s)
{
    int len = (int)strlen(s), start = 0, i;
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' ||
                       s[len-1] == ' '  || s[len-1] == '\t'))
        s[--len] = '\0';
    while (s[start] == ' ' || s[start] == '\t') start++;
    if (start > 0)
        for (i = 0; i <= len - start; i++) s[i] = s[i + start];
}

void bacaBaris(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput berakhir. Program selesai.\n");
        exit(0);
    }
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    trim(buf);
}

int bacaInt(const char *prompt, int *nilai)
{
    char line[LEN_INPUT], *end;
    long v;
    bacaBaris(prompt, line, sizeof(line));
    if (line[0] == '\0') return 0;
    v = strtol(line, &end, 10);
    if (*end != '\0') return 0;
    *nilai = (int)v;
    return 1;
}
