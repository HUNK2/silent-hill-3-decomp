/* movie/movie_stream_file: 0x002b7910 to 0x002b7a20. The grouping is likely. */

#include "game/movie/movie_stream_file.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"

typedef struct {
    int pad0;
    int handle;
} File;

extern int movie_file_size;
extern int movie_file_read_position;
extern File *movie_file_current;

int movie_file_open(unsigned char * object0)
{
    int value0;
    int result1;

    movie_file_current = (File *)(object0);
    movie_file_read_position = 0;
    value0 = *(int *)(object0 + 4);
    result1 = fsserve_get_file_size((void *)value0);
    movie_file_size = result1;
    return 1;
}

int movie_file_get_size(void)
{
    unsigned char * value0;
    int value1;

    value0 = ((unsigned char *)movie_file_current);
    value1 = *(int *)(value0 + 4);
    return fsserve_get_file_size((void *)value1);
}

int movie_file_read(void *buffer, int size)
{
    int result;
    /* The native return is unspecified when the handle is zero. */
    if (movie_file_current->handle != 0) {
        int request;
        result = movie_file_size - movie_file_read_position;
        if (result <= 0)
            return -1;
        result = size;
        do {
            request = file_server_read_file_range(movie_file_current->handle, 0, movie_file_read_position,
                                   buffer, size);
        } while (request == 0);
        file_server_wait_request(request, 0);
        movie_file_read_position += size;
    }
    return result;
}

int movie_file_close(void) {
     movie_file_current = (File *)(0); return 1; }
