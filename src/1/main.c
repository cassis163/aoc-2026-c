#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../lib/read.c"

int main()
{
    int count;
    char **lines = read_lines_from_file("input.txt", &count);
    if (lines == NULL)
    {
        perror("Failed to read input file.\n");
        return 1;
    }

    int zero_count = 0;
    int dial = 50;
    for (int i = 0; i < count; i++) {
        char *line = lines[i];

        int offset = 0;
        int k = 0;
        for (int j = strlen(line) - 1; j > 0; j--) {
            int x = line[j] - '0';
            offset += x * pow(10, k++);
        }

        char direction = line[0];
        if (direction == 'L') {
            dial -= offset;
        } else if (direction == 'R') {
            dial += offset;
        } else {
            perror("Found invalid direction.");
            return 1;
        }

        dial = ((dial % 100) + 100) % 100;
        if (dial == 0)
            zero_count++;
        free(line);
    }

    printf("Dial is %d", zero_count);

    free(lines);
    return 0;
}
