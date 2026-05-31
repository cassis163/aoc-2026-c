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
    int click_count = 0;
    int dial = 50;
    for (int i = 0; i < count; i++)
    {
        char *line = lines[i];

        int offset = 0;
        int k = 0;
        for (int j = strlen(line) - 1; j > 0; j--)
        {
            int x = line[j] - '0';
            offset += x * pow(10, k++);
        }

        char direction = line[0];
        if (direction == 'L')
        {
            offset *= -1;
        }
        else if (direction != 'R')
        {
            perror("Found invalid direction.");
            return 1;
        }

        if (offset == 0)
        {
            free(line);
            continue;
        }

        int initial_dial = dial;
        dial += offset;
        if (dial <= 0 && initial_dial != 0)
        {
            click_count++;
            printf("Dial clicked once on zero for step %d (%d + %d): %d\n", i, initial_dial, offset, dial);
        }

        int non_zero_clicks = floor(abs(dial) / 100);
        click_count += non_zero_clicks;
        if (non_zero_clicks > 0) {
            printf("Found non-zero clicks for step %d (%d + %d): %d\n", i, initial_dial, offset, non_zero_clicks);
        }

        dial = ((dial % 100) + 100) % 100;
        if (dial == 0)
            zero_count++;

        free(line);
    }

    printf("Dial is %d, landed at zero %d times with a click count of %d.\n", dial, zero_count, click_count);

    free(lines);
    return 0;
}
