#include <string.h>
#include <stdlib.h>

char** split_string(char* s, char* delim, int *out_count) {
    char** tokens = malloc(strlen(s) * sizeof(char *));
    char* token = strtok(s, delim);

    int i = 0;
    while (token != NULL) {
        tokens[i++] = token;
        token = strtok(NULL, delim);
    }

    *out_count = i;
    return tokens;
}
