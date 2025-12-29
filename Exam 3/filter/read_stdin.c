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
    ssize_t bytes;
    int total = 0;


    while (bytes = read(0, temp, BUFFER_SIZE))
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
        total = total + bytes;
        result[total] = '\0';
    }

    if (bytes < 0 )
    {
        perror("Error");
        free(result);
        return (NULL);
    }
    return (result);
}

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 4096
#endif

char *read_stdin(void)
{
    char temp[BUFFER_SIZE];
    int total = 0;
    ssize_t bytes;
    char *result = NULL;

    while (bytes = read(0, temp, BUFFER_SIZE))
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