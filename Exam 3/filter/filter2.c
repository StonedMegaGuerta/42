#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 4096
#endif

char *read_stdin(void)
{
    char temp[BUFFER_SIZE];
    char *result = NULL;
    int total = 0;
    ssize_t bytes;

    while ((bytes = read(0, temp, BUFFER_SIZE)) > 0)
    {
        char *new_result = realloc(result, total + bytes + 1);
        if (!new_result)
        {
            perror("Error");
            free(result);
            return (NULL);
        }
        result = new_result;
        memcpy(result + total, temp, bytes);
        total += bytes;
        result[total] = '\0';
    }
    if (bytes < 0)
    {
        perror("Error");
        free(result);
        return (NULL);
    }
    return (result);
}

void filter_and_write(char *str, char *pattern)
{
    int i = 0;
    int pattern_len = strlen(pattern);

    while (str[i])
    {
        if ((strncmp(&str[i], pattern, pattern_len)) == 0)
        {
            for (int j = 0; j < pattern_len; j++)
            {
                write (1, "*", 1);
            }
            i += pattern_len;
        }
        else
        {
            write(1, &str[i], 1);
            i++;
        }
    }
}

int main(int argc, char **argv)
{
    if (argc != 2 || !argv[1] || argv[1][0] == '\0')
        return (1);
    char* input = read_stdin();
    if (!input)
        return (1);
    filter_and_write(input, argv[1]);
    free(input);
    return (0);
}