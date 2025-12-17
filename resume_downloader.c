#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

#define CHUNK 8192
#define DELAY_US 200000

// Create maps/ directory if not exists
void ensure_maps_dir()
{
    struct stat st = {0};
    if (stat("maps", &st) == -1)
    {
        mkdir("maps", 0755);
    }
}

// Build map filename: maps/<source>.map
void build_map_path(const char *src, char *map_path)
{
    const char *filename = strrchr(src, '/');
    filename = filename ? filename + 1 : src;
    sprintf(map_path, "maps/%s.map", filename);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }

    ensure_maps_dir();

    char map_path[512];
    build_map_path(argv[1], map_path);

    int src = open(argv[1], O_RDONLY);
    int dest = open(argv[2], O_CREAT | O_RDWR, 0644);
    int map = open(map_path, O_CREAT | O_RDWR, 0644);

    if (src < 0 || dest < 0 || map < 0)
    {
        perror("File open error");
        return 1;
    }

    struct stat st;
    fstat(src, &st);
    off_t total_size = st.st_size;

    off_t offset = 0;
    ssize_t r = read(map, &offset, sizeof(offset));
    if (r != sizeof(offset) || offset > total_size)
    {
        offset = 0;
        ftruncate(dest, 0);
        ftruncate(map, 0);
        write(map, &offset, sizeof(offset));
    }

    lseek(src, offset, SEEK_SET);
    lseek(dest, offset, SEEK_SET);

    char buffer[CHUNK];
    ssize_t bytes_read;

    printf("Map file: %s\n", map_path);
    printf("Press Ctrl+C to stop, rerun to resume\n");

    while ((bytes_read = read(src, buffer, CHUNK)) > 0)
    {
        ssize_t written = 0;
        while (written < bytes_read)
        {
            ssize_t w = write(dest, buffer + written, bytes_read - written);
            if (w < 0)
            {
                perror("Write");
                return 1;
            }
            written += w;
        }

        offset += bytes_read;
        lseek(map, 0, SEEK_SET);
        write(map, &offset, sizeof(offset));
        fsync(dest);

        double percent = ((double)offset / total_size) * 100;
        printf("\rProgress: %.2f%%", percent);
        fflush(stdout);

        usleep(DELAY_US); // simulation delay
    }

    printf("\n✅ Copy completed successfully\n");

    close(src);
    close(dest);
    close(map);
    return 0;
}
