/* sound/adx_thread_wrapper: 0x00281160 to 0x00281d80. The grouping is well supported. */

#include "game/sound/adx_thread_wrapper.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct State State;

typedef struct { int a,b,c,d,e,f,g,h; } S;
typedef struct { int x,a,b,c; void *d; int e; int unknown[6]; } S_281b60;
typedef struct { char pad[0x18]; int result; char rest[0x14]; } S_281ba0;
/* Start the worker thread and wait for its startup semaphore. */
struct State {
    int is_started;
    int thread;
    int idle_semaphore;
    int start_semaphore;
    int done_semaphore;
    void (*callback)(int, int);
    int result;
    int arguments;
};
/* Job fields and event names are provisional. The wait completes before the argument area can leave scope. */
/* EE register save area. Remaining arguments occupy 8-byte slots. */
typedef void (*Callback)(int *, unsigned char *);
typedef struct {
    int is_started, thread, idle_semaphore, start_semaphore, done_semaphore;
    Callback callback;
    int *result;
    unsigned char *arguments;
} Job;

extern int debug_printf(int, ...);
extern int semaphore_create_from_params(S *);
extern int thread_create(S_281b60 *);
extern int thread_start(int, State *);
extern int ADXF_LoadPartitionNw(int, int, int, int);
extern int ADXF_GetPtStat(int);
extern int adxf_open(int, int);
extern int adxf_open_afs(int, int);
extern int adxf_close(int);
extern int ADXF_ReadNw(int,int,int);
extern int ADXF_Stop(int);
extern int ADXF_Seek(int,int,int);
extern int ADXF_GetFsizeByte(int);
extern int ADXF_GetNumReadSct(int);
extern int ADXF_GetStat(int);
extern int adxt_init(int);
extern void adxm_set_error_callback(int,int);
extern int adxm_setup_threads(int);
extern int adxm_exec_vsync(int);
extern int adxm_run_main_server(void);
extern int adx_setup_dvd_fs(int);
extern int adx_load_dvd_dir_info(int);
extern int adx_setup_host_fs(int);
extern int adx_setup_memory_fs(int);
extern int ADXT_Create(int,int,int);
extern int ADXT_Stop(int);
extern int ADXT_GetStat(int);
extern void ADXT_GetTime(int,int,int);
extern void ADXT_SetOutVol(int,int);
extern void ADXT_SetReloadSct(int,int);
extern int ADXT_IsIbufSafety(int);
extern void ADXT_Pause(int,int);
extern int adxt_set_output_mono(int);
extern void ADXT_StartAfs(int,int,int);
extern int adx_mt_create_thread(void (*entry)(State *),int b,int c,int d);
extern void adx_mt_worker_wait_job(State *arg0);
extern void adx_mt_worker_main(State *p);
extern void adx_thread_call(Callback callback, int *out, ...);
extern unsigned char adx_mt_service_started_text[];
extern char program_global_pointer_base[];

 void adx_mt_job_setup_dvd_fs(int *unused1, unsigned char *args) { adx_setup_dvd_fs(*(int *)((args += 8) - 8)); }

 void adx_mt_setup_dvd_fs(int a0){
    adx_thread_call(adx_mt_job_setup_dvd_fs,0,a0);}

 void adx_mt_job_setup_host_fs(int *unused1, unsigned char *args) { adx_setup_host_fs(*(int *)((args += 8) - 8)); }

 void adx_mt_setup_host_fs(int a0){
    adx_thread_call(adx_mt_job_setup_host_fs,0,a0);}

 void adx_mt_job_setup_mfs(int *unused1, unsigned char *args) { adx_setup_memory_fs(*(int *)((args += 8) - 8)); }

 void adx_mt_setup_mfs(int a0){
    adx_thread_call(adx_mt_job_setup_mfs,0,a0);}

void adx_mt_job_load_dir_info(int *out, unsigned char *args) { *out=adx_load_dvd_dir_info(*(int *)((args += 8) - 8)); }

 int adx_mt_load_dir_info(char *a0){
    int out; adx_thread_call(adx_mt_job_load_dir_info,&out,a0); return out;}

void adx_mt_job_load_partition(int *out, unsigned char *args)
{
    int a = *(int *)((args += 8) - 8);
    int b = *(int *)((args += 8) - 8);
    int c = *(int *)((args += 8) - 8);
    int d = *(int *)((args += 8) - 8);
    *out = ADXF_LoadPartitionNw(a, b, c, d);
}

int adx_mt_load_partition(int arg0,int arg1,int arg2,int arg3)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_load_partition,&iStack_4,arg0,arg1,arg2,arg3);
    return (int)iStack_4;
}

void adx_mt_job_get_partition_status(int *dst, unsigned char *p)
{
    *dst = ADXF_GetPtStat(*(int *)((p += 8) - 8));
}

int adx_mt_get_partition_status(int arg0)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_get_partition_status,&iStack_4,arg0);
    return (int)iStack_4;
}

void adx_mt_job_file_open(int *dst, unsigned char *p)
{
    int a = *(int *)((p += 8) - 8);
    int b = *(int *)((p += 8) - 8);
    *dst = adxf_open(a, b);
}

void *adx_mt_file_open(char *arg0, int arg1)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_open,&iStack_4,arg0,arg1);
    return (void *)((int)iStack_4);
}

void adx_mt_job_file_open_afs(int *dst, unsigned char *p)
{
    int a = *(int *)((p += 8) - 8);
    int b = *(int *)((p += 8) - 8);
    *dst = adxf_open_afs(a, b);
}

int adx_mt_file_open_afs(int arg0,int arg1)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_open_afs,&iStack_4,arg0,arg1);
    return (int)iStack_4;
}

 void adx_mt_job_file_close(int *unused1, unsigned char *args) { adxf_close(*(int *)((args += 8) - 8)); }

 void adx_mt_file_close(int a0){
    adx_thread_call(adx_mt_job_file_close,0,a0);}

void adx_mt_job_file_read(int *out, unsigned char *args)
{
    int a=*(int *)((args += 8) - 8);
    int b=*(int *)((args += 8) - 8);
    int c=*(int *)((args += 8) - 8);
    *out=ADXF_ReadNw(a,b,c);
}

 int adx_mt_file_read(int a0, int a1, char *a2){
    int out; adx_thread_call(adx_mt_job_file_read,&out,a0,a1,a2); return out;}

void adx_mt_job_file_stop(int *dst, unsigned char *p) { *dst = ADXF_Stop(*(int *)((p += 8) - 8)); }

int adx_mt_file_stop(int arg0)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_stop,&iStack_4,arg0);
    return (int)iStack_4;
}

void adx_mt_job_file_seek(int *out, unsigned char *args)
{
    int a=*(int *)((args += 8) - 8);
    int b=*(int *)((args += 8) - 8);
    int c=*(int *)((args += 8) - 8);
    *out=ADXF_Seek(a,b,c);
}

int adx_mt_file_seek(int arg0,int arg1,int arg2)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_seek,&iStack_4,arg0,arg1,arg2);
    return (int)iStack_4;
}

void adx_mt_job_file_get_size(int *dst, unsigned char *p) { *dst = ADXF_GetFsizeByte(*(int *)((p += 8) - 8)); }

int adx_mt_file_get_size(char *arg0)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_get_size,&iStack_4,arg0);
    return (int)iStack_4;
}

void adx_mt_job_file_get_sectors_read(int *dst, unsigned char *p) { *dst = ADXF_GetNumReadSct(*(int *)((p += 8) - 8)); }

int adx_mt_file_get_sectors_read(int arg0)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_get_sectors_read,&iStack_4,arg0);
    return (int)iStack_4;
}

void adx_mt_job_file_get_status(int *dst, unsigned char *p) { *dst = ADXF_GetStat(*(int *)((p += 8) - 8)); }

int adx_mt_file_get_status(int arg0)
{
    int iStack_4;

    adx_thread_call(adx_mt_job_file_get_status,&iStack_4,arg0);
    return (int)iStack_4;
}

 void adx_mt_job_init(int *out, unsigned char *unused2) { adxt_init((int)out); }

 void adx_mt_init(void){
    adx_thread_call(adx_mt_job_init,0);}

void adx_mt_job_stream_create(int *out, unsigned char *args)
{
    int a=*(int *)((args += 8) - 8);
    int b=*(int *)((args += 8) - 8);
    int c=*(int *)((args += 8) - 8);
    *out=ADXT_Create(a,b,c);
}

 void *adx_mt_stream_create(int a0, char *a1, int a2){
    int out; adx_thread_call(adx_mt_job_stream_create,&out,a0,a1,a2); return (void *)out;}

 void adx_mt_job_stream_start_afs(int *unused1, unsigned char *args) { int a=*(int *)((args += 8) - 8); int b=*(int *)((args += 8) - 8); int c=*(int *)((args += 8) - 8); ADXT_StartAfs(a,b,c); }

 void adx_mt_stream_start_afs(int a0,int a1,int a2){
    adx_thread_call(adx_mt_job_stream_start_afs,0,a0,a1,a2);}

 void adx_mt_job_stream_stop(int *unused1, unsigned char *args) { ADXT_Stop(*(int *)((args += 8) - 8)); }

 void adx_mt_stream_stop(int a0){
    adx_thread_call(adx_mt_job_stream_stop,0,a0);}

 void adx_mt_job_stream_get_status(int *out, unsigned char *args) { *out=ADXT_GetStat(*(int *)((args += 8) - 8)); }

 int adx_mt_stream_get_status(int a0){
    int out; adx_thread_call(adx_mt_job_stream_get_status,&out,a0); return out;}

 void adx_mt_job_stream_get_time(int *unused1, unsigned char *args) { int a=*(int *)((args += 8) - 8); int b=*(int *)((args += 8) - 8); int c=*(int *)((args += 8) - 8); ADXT_GetTime(a,b,c); }

 void adx_mt_stream_get_time(int a0,int a1,int a2){
    adx_thread_call(adx_mt_job_stream_get_time,0,a0,a1,a2);}

 void adx_mt_job_stream_set_volume(int *unused1, unsigned char *args) { int a=*(int *)((args += 8) - 8); int b=*(int *)((args += 8) - 8); ADXT_SetOutVol(a,b); }

 void adx_mt_stream_set_volume(int a0,int a1){
    adx_thread_call(adx_mt_job_stream_set_volume,0,a0,a1);}

 void adx_mt_job_stream_set_reload_sectors(int *unused1, unsigned char *args) { int a=*(int *)((args += 8) - 8); int b=*(int *)((args += 8) - 8); ADXT_SetReloadSct(a,b); }

 void adx_mt_stream_set_reload_sectors(int a0,int a1){
    adx_thread_call(adx_mt_job_stream_set_reload_sectors,0,a0,a1);}

 void adx_mt_job_stream_is_buffer_safe(int *out, unsigned char *args) { *out=ADXT_IsIbufSafety(*(int *)((args += 8) - 8)); }

 int adx_mt_stream_is_buffer_safe(int a0){
    int out; adx_thread_call(adx_mt_job_stream_is_buffer_safe,&out,a0); return out;}

 void adx_mt_job_stream_pause(int *unused1, unsigned char *args) { int a=*(int *)((args += 8) - 8); int b=*(int *)((args += 8) - 8); ADXT_Pause(a,b); }

 void adx_mt_stream_pause(int a0,int a1){
    adx_thread_call(adx_mt_job_stream_pause,0,a0,a1);}

 void adx_mt_job_set_mono(int *unused1, unsigned char *args) { adxt_set_output_mono(*(int *)((args += 8) - 8)); }

 void adx_mt_set_mono(int a0){
    adx_thread_call(adx_mt_job_set_mono,0,a0);}

 void adx_mt_job_setup_threads(int *unused1, unsigned char *args) { adxm_setup_threads(*(int *)((args += 8) - 8)); }

 void adx_mt_setup_threads(char *a0){
    adx_thread_call(adx_mt_job_setup_threads,0,a0);}

 void adx_mt_job_set_error_callback(int *unused1, unsigned char *args) { int a=*(int *)((args += 8) - 8); int b=*(int *)((args += 8) - 8); adxm_set_error_callback(a,b); }

 void adx_mt_set_error_callback(void (*a0)(void),int a1){
    adx_thread_call(adx_mt_job_set_error_callback,0,a0,a1);}

 void adx_mt_job_run_vsync_server(int *out, unsigned char *args) { *out=adxm_exec_vsync(*(int *)((args += 8) - 8)); }

 int adx_mt_run_vsync_server(int a0){
    int out; adx_thread_call(adx_mt_job_run_vsync_server,&out,a0); return out;}

void adx_mt_job_run_main_server(int *out, unsigned char *unused2)
{
    *out = adxm_run_main_server();
}

int adx_mt_run_main_server(void)
{
    int uStack_4;

    adx_thread_call(adx_mt_job_run_main_server,&uStack_4);
    return uStack_4;
}

int adx_mt_create_semaphore(int a,int b,int c) { S s; s.b=a; s.c=b; s.f=c; return semaphore_create_from_params(&s); }

int adx_mt_create_thread(void (*entry)(State *),int b,int c,int d) { S_281b60 s; s.a=(int)entry; s.b=b; s.c=c; s.d=program_global_pointer_base; s.e=d; return thread_create(&s); }

int adx_mt_get_thread_priority(int x) { S_281ba0 local; thread_get_status(x, &local); return local.result; }

void adx_mt_worker_wait_job(State *arg0) {
    int a = arg0->done_semaphore;
    int b = arg0->idle_semaphore;
    int c = arg0->start_semaphore;
    thread_change_priority(arg0->thread, 1);
    arg0->done_semaphore = -1;
    semaphore_signal(b);
    if (a >= 0) {
        semaphore_signal(a);
    }
    semaphore_wait_event(c);
}

void adx_mt_worker_main(State *p) { for (;;) { p->callback(p->result,p->arguments); adx_mt_worker_wait_job(p); } }

void adx_thread_call(Callback callback, int *out, ...)
{
    extern Job adx_mt_worker;
    Job *job;
    unsigned char *args = (unsigned char *)__builtin_next_arg(out) -
           (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    job = &adx_mt_worker;
    if (job->is_started) {
        int event;
            semaphore_wait_event(job->idle_semaphore);
        job->callback = callback;
        job->result = out;
        job->arguments = args;
        event = job->done_semaphore = adx_mt_create_semaphore(1, 0, 0);
        thread_change_priority(job->thread, adx_mt_get_thread_priority(thread_get_id()));
        semaphore_signal(job->start_semaphore);
        semaphore_wait_event(event);
        semaphore_delete(event);
    } else {
        callback(out, args);
    }
}

void adx_mt_job_startup(int unused1, int unused2)
{
    debug_printf((int)adx_mt_service_started_text);
}

/* v0 and the started flag are both set to 1. Return type is inferred. */
int adx_mt_start(int a, int b)
{
    extern State adx_mt_worker;
    int ready;
    adx_mt_worker.idle_semaphore = adx_mt_create_semaphore(1, 0, 0);
    adx_mt_worker.done_semaphore = ready = adx_mt_create_semaphore(1, 0, 0);
    adx_mt_worker.start_semaphore = adx_mt_create_semaphore(1, 0, 0);
    adx_mt_worker.thread = adx_mt_create_thread(adx_mt_worker_main, a, b, 1);
    adx_mt_worker.callback = adx_mt_job_startup;
    thread_start(adx_mt_worker.thread, &adx_mt_worker);
    semaphore_wait_event(ready);
    semaphore_delete(ready);
    return adx_mt_worker.is_started = 1;
}
