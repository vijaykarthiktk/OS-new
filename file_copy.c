#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER 1024

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }

    int src, dest;
    char buf[BUFFER];
    ssize_t bytes;

    src = open(argv[1], O_RDONLY);
    if (src < 0)
    {
        perror("Source file error");
        return 1;
    }

    dest = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (dest < 0)
    {
        perror("Destination file error");
        return 1;
    }

    while ((bytes = read(src, buf, BUFFER)) > 0)
    {
        write(dest, buf, bytes);
    }

    close(src);
    close(dest);

    printf("File copied successfully\n");
    return 0;
}
