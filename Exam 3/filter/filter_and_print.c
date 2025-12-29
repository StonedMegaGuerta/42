void filter_and_print(char *str, char *pattern)
{
    int i = 0;
    int pattern_len = strlen(pattern);

    while (str[i])
    {
        if (strncmp(&str[i], pattern, pattern_len) == 0)
        {
            for (int j = 0; j < pattern_len; j++)
            {
                write(1, "*", 1);
            }
            i = i + pattern_len;
        }
        else
        {
            write(1, &str[i], 1);
            i++;
        }
    }
}

void    filter_and_print(char *str, char *pattern)
{
    int i = 0;
    int pattern_len = strlen(pattern);

    while (str[i])
    {
        if (strncmp(&str[i], pattern, pattern_len) == 0)
        {
            for (int j = 0; j < pattern_len; j++)
            {
                write(1, "*", 1);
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