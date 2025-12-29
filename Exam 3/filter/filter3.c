#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 4096
#endif
char *read_stdin(void)
{
    char temp[BUFFER_SIZE];
    char *result = NULL;
    int total = 0;
    size_t byte_size = 0;

    while ((byte_size = read(0, temp, BUFFER_SIZE)) > 0)
    {
        char *new_result = realloc(result, byte_size + total + 1);
        if (!new_result)
        {
            free(result);
            perror("Error");
        }
        result = new_result;
        memcpy(result + total, temp, byte_size),
        total += byte_size;
        result[total] = '\0';
    }
    if (byte_size < 0)
    {
        free(result);
        perror("Error");
    }
    return (result);
}

void find_and_replace(char *str, char *pattern)
{
    int i = 0;
    int pattern_len = 0;

    while (pattern[i])
    {
        pattern_len++;
        i++;
    }
    while (str[i])
    {
        if (strncmp(&str[i], pattern, pattern_len) == 0)
        {
            for(int j = 0; j++; strncmp(str, pattern, pattern_len))
                write(1, "*", 1);
            i += pattern_len;
        }
        else
        {
            write(1, &str[i], 1);
            i++;
        }
    }
}

int main(int argc, char** argv)
{
    if (argc != 2 || !argv[1] || argv[1][0] == '\0')
        return (1);
    char* input = read_stdin();
    if (!input)
        return (1);
    find_and_replace(input, argv[1]);
    free(input);
    return (0);
}

int strncmp(char *src, char *dest, int size)
{
    
}