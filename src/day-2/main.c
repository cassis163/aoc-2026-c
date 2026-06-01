#include <math.h>
#include <stdio.h>

#include "../lib/read.c"
#include "../lib/string_utils.c"

typedef struct
{
    int start;
    int end;
} idRange;

typedef struct
{
    int* invalidIDs;
    int count;
} invalidIDGroup;

idRange *getIDRanges(char *line, int *out_count)
{
    int count;
    char **range_strs = split_string(line, ",", &count);

    idRange *idRanges = malloc(count * sizeof(idRange));
    for (int i = 0; i < count; i++)
    {
        char *range_str = range_strs[i];
        int r_count;
        char **range_lims = split_string(range_str, "-", &r_count);
        if (r_count != 2)
        {
            printf("Found range limit count of %d, but 2 was expected. Skipping line %s.\n", r_count, range_str);
            continue;
        }

        char *endptr;
        char *start_str = range_lims[0];
        int start = strtol(start_str, &endptr, 10);
        if (endptr == start_str)
        {
            printf("Failed to convert convert %s to int. Skipping range.\n", start_str);
            continue;
        }

        char *end_str = range_lims[1];
        int end = strtol(end_str, &endptr, 10);
        if (endptr == start_str)
        {
            printf("Failed to convert convert %s to int. Skipping range.\n", end_str);
            continue;
        }

        idRange range;
        range.start = start;
        range.end = end;

        idRanges[i] = range;
    }

    free(range_strs);

    *out_count = count;
    return idRanges;
}

int *getInvalidIDs(idRange range, int *out_count)
{
    int* invalid_ids = malloc(255 * sizeof(int));

    char start[255];
    char end[255];

    snprintf(start, sizeof(start), "%d", range.start);
    snprintf(end, sizeof(end), "%d", range.end);

    int k = 0;
    int end_len = sizeof(end) / sizeof(char);
    for (int i = 1; i < end_len; i++) {
        for (int j = 0; j < end_len - i; j++) {
            char substr[255];
            strncpy(substr, end + i, j);
            substr[j - i] = '\0';

            char* repeated = substr;
            while (1) {
                char* endptr;
                int x = strtol(repeated, &endptr, 10);
                if (endptr == NULL) {
                    printf("Failed to convert string %s to an int.\n", repeated);
                    break;
                }

                if (x > range.end) {
                    break;
                }

                invalid_ids[k++] = x;
                repeated = strcat(repeated, substr);
                printf("%s\n", repeated);
            }

            
        }
    }

    *out_count = k;
    return invalid_ids;
}

invalidIDGroup *getInvalidIDsFromGroup(idRange *ranges, int count)
{
    invalidIDGroup *invalid_id_groups = malloc(count * sizeof(invalidIDGroup));
    for (int i = 0; i < count; i++)
    {
        int ids_count;
        int* invalid_ids = getInvalidIDs(ranges[i], &ids_count);

        invalidIDGroup group;
        group.count = ids_count;
        group.invalidIDs = invalid_ids;
        invalid_id_groups[i] = group;
    }
    return invalid_id_groups;
}

int main()
{
    int count;
    char **lines = read_lines_from_file("./test_input.txt", &count);
    if (count != 1)
    {
        printf("Expected one line, but found %d\n", count);
        return 1;
    }

    idRange *idRanges = getIDRanges(lines[0], &count);
    invalidIDGroup* invalid_id_groups = getInvalidIDsFromGroup(idRanges, count);

    int total = 0;
    for (int i = 0; i < count; i++) {
        invalidIDGroup group = invalid_id_groups[i];
        for (int j = 0; j < group.count; j++) {
            total += group.invalidIDs[j];
        }
    }

    printf("Total is %d.\n", total);

    free(invalid_id_groups);
    free(lines);
    free(idRanges);

    return 0;
}
