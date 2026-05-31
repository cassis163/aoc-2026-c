#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **read_lines_from_file(char *filename, int *out_count)
{
    // Read file lines at once

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *buffer = malloc(file_size + 1);
    fread(buffer, 1, file_size, file);
    buffer[file_size] = '\0';
    fclose(file);

    int count = 0;
    for (char *p = buffer; *p; p++)
    {
        if (*p == '\n')
            count++;
    }
    char **lines = malloc((count + 2) * sizeof(char *));

    int i = 0;
    char *start = buffer;
    for (char *p = buffer; *p; p++)
    {
        if (*p == '\n')
        {
            *p = '\0';
            lines[i++] = strdup(start);
            start = p + 1;
        }
    }

    if (start < buffer + file_size)
    {
        lines[i++] = strdup(start);
    }

    lines[i] = NULL;
    *out_count = i;
    free(buffer);
    return lines;
}
