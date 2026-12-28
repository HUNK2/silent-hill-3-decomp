/* main/fs_thread_calls: 0x00155300 to 0x00155370. The grouping is a guess. */

#include "game/main/fs_thread_calls.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct { int x,a,b,c; void *d; int e; char pad[16]; } S;
typedef struct { int a,b,c,d,e,f,g,h; } S_155340;
typedef struct Info {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
} Info;

extern int semaphore_create_from_params(S_155340 *);
extern int thread_create(S *);
extern char program_global_pointer_base[];

int fs_thread_create(int a,int b,int c,int d) { S s; s.a=a; s.b=b; s.c=c; s.e=d; s.d=program_global_pointer_base; return thread_create(&s); }

int fs_semaphore_create(int a,int b,int c) { S_155340 s; s.b=a; s.c=b; s.f=c; return semaphore_create_from_params(&s); }

/* SH3_RODATA 0x003be310 */
int fs_thread_get_status_field(int a0, int a1, int *a2) {
    Info info;
    int ret = thread_get_status(a0, &info);
    switch (a1) {
    case 0:
        *a2 = info.f00;
        break;
    case 1:
        *a2 = info.f04;
        break;
    case 2:
        *a2 = info.f08;
        break;
    case 3:
        *a2 = info.f0c;
        break;
    case 4:
        *a2 = info.f10;
        break;
    case 5:
        *a2 = info.f14;
        break;
    case 6:
        *a2 = info.f18;
        break;
    case 7:
        *a2 = info.f1c;
        break;
    case 8:
        *a2 = info.f24;
        break;
    case 9:
        *a2 = info.f28;
        break;
    case 10:
        *a2 = info.f2c;
        break;
    default:
        return -1;
    }
    return ret;
}
