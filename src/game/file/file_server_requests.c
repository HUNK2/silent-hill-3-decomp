/* file/file_server_requests: 0x001510d0 to 0x001514b0. The grouping is well supported. */

#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"

typedef unsigned int quad __attribute__((mode(TI)));
extern int command_queue_start(void *, int, int, int, int, int, int);
extern int command_queue_begin(void *, int (*)(), int *);
extern void command_queue_add_argument(void *, quad);
extern int command_queue_end(void *, int *);
extern int command_queue_wait(void *, int, int);
extern int command_queue_get_last_number(void *);
extern int command_queue_get_completed_number(void *);

void file_server_init(char *arg0)
{
    extern unsigned char file_server_command_queue[];
    command_queue_start((void *)file_server_command_queue, (int)(int)((int *)arg0)[3], (int)(int)((int *)arg0)[4], (int)(int)((int *)arg0)[5], (int)(int)((int *)arg0)[6], (int)(int)((int *)arg0)[7], (int)(int)((int *)arg0)[1]);
    *(int *)arg0 = 1;
    fsserve_init(0);
}

void file_server_wait_request(int arg0, int arg1)
{
    extern unsigned char file_server_command_queue[];
    command_queue_wait(file_server_command_queue, arg0, arg1);
}

int file_server_is_request_done(unsigned int minimum, int requireComplete)
{
    extern unsigned int file_server_command_queue[];
    if (requireComplete == 0)
        return command_queue_get_completed_number(file_server_command_queue) >= minimum;

    return command_queue_get_completed_number(file_server_command_queue) == command_queue_get_last_number(file_server_command_queue);
}

int file_server_get_pending_count(void)
{
    extern unsigned char file_server_command_queue[];
    int result0;
    int result2;

    result0 = command_queue_get_last_number(file_server_command_queue);
    result2 = command_queue_get_completed_number(file_server_command_queue);
    return (result0 - result2);
}

int file_server_read_file_range(unsigned int a0, int a1, int a2, char *a3, int t0) {
    extern char file_server_command_queue[];
    int ret;
    command_queue_begin(file_server_command_queue, fsserve_load_file_range, 0);
    command_queue_add_argument(file_server_command_queue, (quad)a0);
    command_queue_add_argument(file_server_command_queue, (quad)a1);
    command_queue_add_argument(file_server_command_queue, (quad)a2);
    command_queue_add_argument(file_server_command_queue, (quad)(unsigned int)a3);
    command_queue_add_argument(file_server_command_queue, (quad)t0);
    command_queue_end(file_server_command_queue, &ret);
    return ret;
}

int file_server_read_file(const char *path, int arg1, void *dest)
{
    extern char file_server_command_queue[];
    int result;
    command_queue_begin(file_server_command_queue,fsserve_load_file,0);
    command_queue_add_argument(file_server_command_queue,(quad)(unsigned int)path);
    command_queue_add_argument(file_server_command_queue,(quad)arg1);
    command_queue_add_argument(file_server_command_queue,(quad)(unsigned int)dest);
    command_queue_end(file_server_command_queue,&result);
    return result;
}

int file_server_load_module(const char *path, int arg1, const char *arg2)
{
    extern char file_server_command_queue[];
    int result;
    command_queue_begin(file_server_command_queue,fsserve_load_module,0);
    command_queue_add_argument(file_server_command_queue,(quad)(unsigned int)path);
    command_queue_add_argument(file_server_command_queue,(quad)arg1);
    command_queue_add_argument(file_server_command_queue,(quad)(unsigned int)arg2);
    command_queue_end(file_server_command_queue,&result);
    return result;
}

int file_server_read_file_to_iop(const char *path, int arg1, void *dest)
{
    extern char file_server_command_queue[];
    int result;
    command_queue_begin(file_server_command_queue,fsserve_load_file_to_iop,0);
    command_queue_add_argument(file_server_command_queue,(quad)(unsigned int)path);
    command_queue_add_argument(file_server_command_queue,(quad)arg1);
    command_queue_add_argument(file_server_command_queue,(quad)(unsigned int)dest);
    command_queue_end(file_server_command_queue,&result);
    return result;
}

int file_server_load_archive(const char *path)
{
    extern char file_server_command_queue[];
    int result;
    command_queue_begin(file_server_command_queue, fsserve_load_archive, 0);
    command_queue_add_argument(file_server_command_queue, (quad)(unsigned int)path);
    command_queue_end(file_server_command_queue, &result);
    return result;
}
