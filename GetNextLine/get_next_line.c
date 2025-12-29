#include "get_next_line.h"


char    *ft_get_next_line(int fd)
{

}


int     ft_buf_and_stash(int fd)
{
    char*   buf[BUFFER_SIZE + 1];
    static char*    stash;
    ssize_t 


}



char    *ft_find_line()
{
    char*   line;

    return (line);
}

char    *strjoin_realloc(char *stash, char *buf)
{

}
//read fd
//fill up read-buffer till either buffer is full or EOF reached
//place all data from read buffer inside stash
//check for newline delimiter or EOF
//if found --> place data in line (either all if EOF instead of newline, otherwise up until delimiter)
// --> return line
//if not found, call again and repeat

//malloc for stash and line (stash = sizeof(stash) + sizeof(read-buffer))
