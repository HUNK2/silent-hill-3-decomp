/* save/memory_card_server: 0x0023efc0 to 0x002412f0. The grouping is well supported. */

#include "game/save/memory_card_server.h"
#include "game/graphics/vblank_sync.h"
#include "game/main/callback_queue.h"
#include "game/main/command_queue.h"
#include "game/main/semaphore_thread_wrappers.h"
#include "game/save/memory_card.h"

typedef struct {
    int thread_is_started;
    int f4;
    int queue;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
} Sub;
typedef union {
    __int128 vectors[2];
    int words[8];
} Block;
struct Entry240 {
    char pad0[0x80];
    int f80;
    char pad84[0x10];
    unsigned short f94;
    char pad96[0xa];
    int fa0;
    char pada4[0x1c];
};
struct Obj240 {
    char pad0[0x200];
    struct Entry240 entries[1];
};
struct Sub240 {
    char pad0[0x50];
    unsigned int count;
};
typedef struct {
    char prefix[0x14];
    unsigned short flags;
    char reserved[0xa];
    char name[0x20];
} Entry;
typedef struct {
    char prefix[0x50];
    unsigned int count;
    char reserved[0x2c];
    Entry entries[1];
} Directory;
typedef struct {
    char prefix[0x9c];
    int group;
    char reserved[0x160];
    Directory dir;
} Object;
/* Selection and cell layouts are provisional. */
typedef struct {
    int has_selection, selected_port, selected_slot;
    char pad0c[8];
    int selected_card_number;
} Selection;
typedef struct {
    int occupied;
    char pad04[8];
    int key;
} Cell;
typedef struct { unsigned id,kind,flags,size; } Entry_240720;
typedef struct { int last_request_result; void (*last_request_function)(void); } Request;
typedef struct { float fields[8]; } Sample;
typedef struct { unsigned char reserved[0xfc]; Sample value; } SampleView;
/* Copies a 1472-byte aligned state block; fields and alignment contract are provisional. */
typedef struct { __int128 elements[92]; } Block_2412b0;

extern int memset(int, int, int);
extern int strcmp(const char *, const char *);
extern char *strcpy(char *,const char *);
extern int strstr(char *, char *);
extern int callback_queue_add(void *,int (*)(void *),void *,int);
extern int command_queue_start(void *, int, int, int, int, int, int);
extern int command_queue_begin(void *, int (*)(), int *);
typedef unsigned int quad __attribute__((mode(TI)));
extern void command_queue_add_argument(void *, quad);
extern int command_queue_end(void *, int *);
extern unsigned int command_queue_get_completed_number(unsigned int *);
extern int mc_init(void *);
extern void mc_set_unread_words(void *, int, int);
extern void mc_clear_port_slot(void *);
extern int mc_get_slot_max(void *);
extern int mc_get_info(void *);
extern int mc_set_file_info(void *, int, int, int);
extern int mc_get_entry_space(void *, int);
extern int mc_delete(void *, int);
extern int mc_get_dir(void *, int, int, int, int);
extern int mc_change_dir(void *, int, char *);
extern int mc_make_dir(void *, int);
extern int mc_open(void *, int, int);
extern int mc_close(void *, int);
extern int mc_read(void *, int, int, int);
extern int mc_write(void *, int, int, int);
extern int mc_seek(void *, int, int, int);
extern int mc_format(void *);
extern int mc_wait_request(void *);
extern int *mc_get_port_info(void *, int);
extern int *mc_get_slot_info(void *,int,int);
extern int mc_server_update_poll(unsigned char * object0);
extern int mc_server_format_alt;
static void mc_server_reset_slot(int *p);
static void mc_server_reset_port(char *p);
extern int mc_server_delete_dir(struct Obj240 *a0, void *a1);
extern int mc_server_write_file(Object *object, char *path, int a2, int a3, int t0, int flag);
extern unsigned mc_server_sum_file_clusters(void *unused,const Entry_240720 *entries,unsigned count);
extern char mc_server_root_path_alt[];
extern const char mc_server_all_files_pattern[];
extern char mc_server_current_dir_prefix[];
extern int mc_server_command_queue_alt;
extern int mc_server_state_alt;
extern int mc_server_sync_mode;
extern Block mc_server_thread_settings;
extern int mc_server_poll_semaphore;
extern int mc_server_poll_callback;
extern int mc_server_last_request_result_alt;
extern int mc_server_last_request_function;
extern void (*mc_server_last_request_function_alt)(void);

static void mc_server_reset_slot(int *p) { p[3]=0; p[2]=1; p[0]=0; }

static void mc_server_reset_port(char *p)
{
    unsigned i;
    for (i = 0; i < 4; ++i)
        mc_server_reset_slot((int *)(p + i * 32));
}

int mc_server_init(const Block *source)
{
    extern char mc_server_state[];
    extern char mc_server_command_queue;
    int result;
    char *state;
    unsigned i, offset;
    state = mc_server_state;
    result = 0;

    mc_init(state);
    mc_server_sync_mode = 1;
    mc_set_unread_words(state, -1, -1);
    mc_server_poll_callback = -1;
    mc_server_thread_settings = *source;
    mc_server_thread_settings.words[0] = 0;
    offset = i = 0;
    do {
        mc_server_reset_port(state + offset + 0xfc);
        offset += 0x80;
    } while (++i < 2);
    mc_server_reset_selection((int)(state + 0x200));
    if (*(char **)(state + 0xd8) == 0)
        *(char **)(state + 0xd8) = &mc_server_command_queue;
    if (mc_server_start_thread((unsigned char *)state) != 0)
        result = 1;
    return result;
}

int mc_server_start_thread(unsigned char *arg0) {
    int ret = 0;
    Sub *s = (Sub *)(arg0 + 0xD0);
    if (s->thread_is_started == 0 && command_queue_start((void *)s->queue, s->fc, s->f10, s->f14, s->f18, s->f1c, s->f4) != 0) {
        *(int *)(arg0 + 0xF0) = semaphore_create();
        ret = 1;
        s->thread_is_started = 1;
    }
    return ret;
}

int mc_server_update_poll(unsigned char * object0)
{
    int value0;
    int result1;
    int result3;

    value0 = *(int *)(object0 + 0xf8);
    result1 = mc_server_is_request_done(value0, 0);
    if (result1 != 0) {
        result3 = mc_server_request_check();
        *(int *)(object0 + 0xf8) = result3;
    }
    return 0;
}

int mc_server_update_slot_count(char *p)
{
    int *table;
    int *info;

    table = (int *)mc_get_target_slot(p);
    info = mc_get_port_info(p, table[0]);
    mc_get_slot_max(p);
    info[16] = table[4];
    return 1;
}

int mc_server_update_card(char *p)
{
    int result=0, status;
    int *table=(int *)mc_get_target_slot(p);
    int *dest=mc_get_slot_info(p,table[0],table[1]);
    int *item;
    mc_get_info(p);
    mc_wait_request(p);
    dest[0]=table[4];
    item=(int *)(p+table[0]*128+table[1]*32+0xfc);
    status=dest[0];
    switch (status) {
    case 0:
        result=1;
        item[0]=1;
        item[1]=1;
        break;
    case -2:
    case -1:
        item[0]=0;
        item[1]=2;
        item[3]=item[2]++;
        break;
    case -5:
        item[0]=0;
        goto clear;
    default:
        item[0]=0;
    clear:
        item[1]=0;
        item[3]=0;
        break;
    }
    item[5]=dest[1];
    item[6]=dest[3];
    item[7]=dest[2];
    return result;
}

int mc_server_change_dir(char *p,int id)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    char buff[48];
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0]) {
        int key=item[3];
        if (*(int *)(state+0x14)==key) {
            mc_change_dir(p, id, buff);
            mc_wait_request(p);
            status=table[4];
            switch (status) {
            case -2:
            case -6:
            case -4:
            case -5:
                break;
            default:
                if (status == 0) {
                    if (buff[0]) strcpy(state+0x2c,buff);
                    result=1;
                }
                break;
            }
        }
    }
    return result;
}

int mc_server_set_file_info(char *p, char *id, char *arg2, int arg3)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0] && *(int *)(state+0x14)==item[3]) {
        mc_set_file_info(p, (int)id, (int)arg2, arg3);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -4:
        case -5:
            break;
        default:
            if (status == 0) {
                result=1;
            }
            break;
        }
    }
    return result;
}

int mc_server_make_dir(char *p,int id)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if(item[0] && *(int *)(state+0x14)==item[3]){
        mc_make_dir(p, id);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -6:
        case -4:
        case -5:
            break;
        default:
            if (status==0) result=1;
            break;
        }
    }
    return result;
}

int mc_server_delete(char *p,int id)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if(item[0] && *(int *)(state+0x14)==item[3]){
        mc_delete(p, id);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -6:
        case -4:
        case -5:
            break;
        default:
            if (status==0) result=1;
            break;
        }
    }
    return result;
}

int mc_server_list_files(char *p,const char *id,int arg2,int arg3,void *arg4)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0]) {
        int key=item[3];
        if (*(int *)(state+0x14)==key) {
            mc_get_dir(p, (int)id, arg2, arg3, (int)arg4);
            mc_wait_request(p);
            *(int *)(state+0x18)=0;
            status=table[4];
            switch (status) {
            case -2:
            case -6:
            case -4:
            case -5:
                break;
            default:
                if (status >= 0) {
                    *(int *)(state+0x18)=status;
                    result=1;
                }
                break;
            }
        }
    }
    return result;
}

int mc_server_count_files(int arg0, int arg1)
{
    return mc_server_list_files((char *)arg0, (const char *)arg1, 0, -1, 0);
}

int mc_server_update_entry_space(char *p, char *id)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0]) {
        int key=item[3];
        if (*(int *)(state+0x14)==key) {
            mc_get_entry_space(p, (int)id);
            mc_wait_request(p);
            *(int *)(state+0x580)=0;
            status=table[4];
            switch (status) {
            case -2:
            case -5:
                break;
            default:
                if (status >= 0) {
                    *(int *)(state+0x580)=status;
                    result=1;
                }
                break;
            }
        }
    }
    return result;
}

int mc_server_format(char *p)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0] && *(int *)(state+0x14)==item[3]) {
        mc_format(p);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -5:
            break;
        default:
            if (status == 0) {
                result=1;
            }
            break;
        }
    }
    return result;
}

int mc_server_open(char *p,int id,int arg2)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0] && *(int *)(state+0x14)==item[3]) {
        mc_open(p, id, arg2);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -3:
        case -4:
        case -5:
        case -7:
            break;
        default:
            if (status >= 0) {
                result=1;
            }
            break;
        }
    }
    return result;
}

int mc_server_close(char *p,int id)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if(item[0] && *(int *)(state+0x14)==item[3]){
        mc_close(p, id);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -3:
        case -4:
        case -5:
            break;
        default:
            if (status==0) result=1;
            break;
        }
    }
    return result;
}

int mc_server_read(char *p,int id,int arg2,int arg3)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0] && *(int *)(state+0x14)==item[3]) {
        mc_read(p, id, arg2, arg3);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -3:
        case -4:
        case -5:
            break;
        default:
            if (status == arg3) {
                result=1;
            }
            break;
        }
    }
    return result;
}

int mc_server_write(char *p,int id,int arg2,int arg3)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0] && *(int *)(state+0x14)==item[3]) {
        mc_write(p, id, arg2, arg3);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -3:
        case -4:
        case -5:
        case -8:
            break;
        default:
            if (status == arg3) {
                result=1;
            }
            break;
        }
    }
    return result;
}

int mc_server_seek(char *p,int id,int arg2)
{
    int result;
    char *state=p+0x200;
    int *table;
    int status;
    int *item=(int *)(p+*(int *)(p+0x204)*128+*(int *)(p+0x208)*32+0xfc);
    result=0;
    table=(int *)mc_get_target_slot(p);
    if (item[0] && *(int *)(state+0x14)==item[3]) {
        mc_seek(p, id, arg2, 0);
        mc_wait_request(p);
        status=table[4];
        switch (status) {
        case -2:
        case -4:
        case -5:
            break;
        default:
            if (status >= 0) {
                result=1;
            }
            break;
        }
    }
    return result;
}

int mc_server_check_cards(char *p)
{
    unsigned i;
    unsigned char *info;
    unsigned group=0;
    char *state;
    do {
        info=(unsigned char *)mc_get_port_info(p,group);
        mc_set_port_slot(p, group, 0);
        mc_server_update_slot_count(p);
        for (i=0;i<*(unsigned *)(info+0x40);++i) {
            mc_set_port_slot(p, group, i);
            mc_server_update_card(p);
        }
        ++group;
    } while (group<2);
    state=p+0x200;
    if (*(int *)state) {
        unsigned row=*(unsigned *)(state+4), col=*(unsigned *)(state+8);
        int *item=(int *)(p+row*128+col*32+0xfc);
        if (*item) {
            mc_set_port_slot(p, row, col);
            mc_server_copy_card_state((int *)state,item);
        } else {
            mc_clear_port_slot(p);
            mc_server_reset_selection((int)state);
        }
    }
    return 1;
}

int mc_server_select_card(char *p,int row,int col)
{
    extern const char mc_server_root_path[];
    int result;
    int *item;
    char *state;
    result=0;
    item=(int *)(p+row*128+col*32+0xfc);
    state=p+0x200;
    if (*(int *)state==0) {
        *(int *)state=1;
        *(int *)(state+4)=row;
        *(int *)(state+8)=col;
        *(int *)(state+0x14)=item[3];
        mc_server_copy_card_state((int *)state,item);
        mc_set_port_slot(p, row, col);
        if (item[5]==2 && item[6]) {
            if (mc_server_open_dir(p,mc_server_root_path)) result=1;
        } else {
            result=1;
        }
    }
    return result;
}

int mc_server_deselect_card(unsigned char *p)
{
    int active=0;
    int *slot=(int *)(p+0x200);
    if(*slot) {
        *slot=0;
        mc_server_reset_selection((int)slot);
        mc_clear_port_slot(p);
        active=1;
    }
    return active;
}

int mc_server_refresh_dir(char *p)
{
    extern const char mc_server_root_path[];
    int result;
    char *state;
    state=p+0x200;
    result=0;
    if (mc_server_count_files((int)p,(int)mc_server_all_files_pattern)) {
        *(int *)(state+0x50)=*(int *)(state+0x18);
        if (strcmp(state+0x2c,mc_server_root_path)) {
            mc_server_list_files(p,mc_server_all_files_pattern,0,0x14,state+0x80);
        }
        mc_server_update_entry_space(p,state+0x2c);
        result=1;
    }
    return result;
}

int mc_server_open_dir(char *p,const char *path)
{
    int lVar1;
    int uVar2;

    uVar2 = 0;
    lVar1 = mc_server_change_dir(p,(int)path);
    if ((lVar1 != 0) && (lVar1 = mc_server_refresh_dir(p), lVar1 != 0)) {
        uVar2 = 1;
    }
    return uVar2;
}

int mc_server_create_dir(char *p,const char *path)
{
    extern unsigned char mc_server_root_path[];
    int lVar1;
    int uVar2;

    uVar2 = 0;
    lVar1 = mc_server_change_dir(p,(int)mc_server_root_path);
    if (((lVar1 != 0) && (lVar1 = mc_server_make_dir(p,(int)path), lVar1 != 0)) &&
          (lVar1 = mc_server_refresh_dir(p), lVar1 != 0)) {
        uVar2 = 1;
    }
    return uVar2;
}

int mc_server_delete_and_refresh(int arg0,int arg1)
{
    int lVar1;
    int uVar2;

    uVar2 = 0;
    lVar1 = mc_server_delete((char *)arg0,arg1);
    if ((lVar1 != 0) && (lVar1 = mc_server_refresh_dir((char *)arg0), lVar1 != 0)) {
        uVar2 = 1;
    }
    return uVar2;
}

int mc_server_delete_dir(struct Obj240 *a0, void *a1) {
    int s7 = 0;
    int s0 = 1;
    struct Sub240 *s1 = (struct Sub240 *)((char *)a0 + 0x200);
    if (mc_server_open_dir((char *)a0, a1) != 0) {
        while (s1->count >= 3) {
            unsigned int i, offset;
            for (i = 0, offset = 0; i < s1->count; offset += 0x40, i++) {
                struct Entry240 *e = (struct Entry240 *)((char *)s1 + offset);
                unsigned short *flags = &e->f94;
                if (*flags & 0x20) {
                    continue;
                }
                if (!(*flags & 0x2)) {
                    *flags |= 2;
                    if (mc_server_set_file_info((void *)a0, (void *)(&e->fa0), (void *)(&e->f80), 4) == 0) {
                        s0 = 0;
                        break;
                    }
                }
                if (mc_server_delete((char *)a0, (int)&e->fa0) == 0) {
                    s0 = 0;
                    break;
                }
            }
            if (!s0) {
                break;
            }
            if (mc_server_refresh_dir((char *)a0) == 0) {
                s0 = 0;
                break;
            }
        }
    }
    if (s0) {
        if (mc_server_open_dir((char *)a0, mc_server_root_path_alt) != 0 && mc_server_delete_and_refresh((int)a0, (int)a1) != 0) {
            s7 = 1;
        }
    }
    return s7;
}

int mc_server_read_file(char *p,int key,int a,int id,int c)
{
    int result=0;
    if (mc_server_open(p,key,1)) {
        int lookup=*(int *)(p+0x9c);
        if (mc_server_seek(p,lookup,id) && mc_server_read(p,lookup,a,c)) result=1;
        if (!mc_server_close(p,lookup)) result=0;
    }
    return result;
}

int mc_server_write_file(Object *object, char *path, int a2, int a3, int t0, int flag)
{
    int found = 0;
    int result = 0;
    int mode = 2;
    int group;

    if (flag != 0)
        mode |= 0x200;
    if (mc_server_open((char *)object, (int)path, mode)) {
        group = object->group;
        if (mc_server_seek((char *)object, group, a3)) {
            if (mc_server_write((char *)object, group, a2, t0))
                found = 1;
        }
        if (mc_server_close((char *)object, group)) {
            if (found && mc_server_refresh_dir((char *)object)) {
                int skip = 0;
                int prefix;
                unsigned int i;
                Entry *entry;
                register Directory *dir;
                unsigned int offset;
                prefix = strstr(path, mc_server_current_dir_prefix);
                dir = &object->dir;
                if (prefix)
                    skip = 2;
                entry = 0;
                for (i = 0, offset = 0; i < dir->count; offset += 0x40, i++) {
                    if (strcmp(path + skip, (char *)dir + offset + 0xa0) == 0) {
                        entry = &dir->entries[i];
                        break;
                    }
                }
                if (entry && (entry->flags & 0x80))
                    result = 1;
            }
        }
    }
    return result;
}

void mc_server_copy_card_state(int *p, int *q) { p[3]=q[0]; p[4]=q[1]; }

void mc_server_reset_selection(int arg0)
{
    *(int *)(arg0 + 4) = 0xffffffff;
    *(int *)(arg0 + 8) = 0xffffffff;
    *(int *)(arg0 + 0xc) = 0;
    *(int *)(arg0 + 0x10) = 0xffffffff;
    *(int *)(arg0 + 0x14) = 0;
    *(int *)(arg0 + 0x18) = 0;
    *(unsigned char *)(arg0 + 0x2c) = 0;
    *(int *)(arg0 + 0x50) = 0;
    memset(arg0 + 0x80,0,0x500);
    *(int *)(arg0 + 0x580) = 0;
}

int mc_server_is_selection_valid(void)
{
    extern char mc_server_selection[];
    extern char mc_server_state[];
    int result = 0;
    char *base = mc_server_state;
    Selection *selection = (Selection *)mc_server_selection;
    if (selection->has_selection && selection->selected_port != -1 && selection->selected_slot != -1) {
        Cell *cell = (Cell *)(base + selection->selected_port * 128 + selection->selected_slot * 32 + 0xfc);
        if (cell->occupied && selection->selected_card_number == cell->key)
            result = 1;
    }
    return result;
}

unsigned mc_server_sum_file_clusters(void *unused,const Entry_240720 *entries,unsigned count)
{
    unsigned blocks,i,files,offset;
    unsigned flags;
    const Entry_240720 *e;
    files=0;
    blocks=0;
    i=0;
    offset=0;
    goto check;
loop:
    flags=e->flags;
    if (flags&0x800) goto next;
    if (flags&0x1000) goto next;
    if (flags&0x20) {
        blocks+=2;
        goto next;
    }
    ++files;
    blocks+=(e->size+1023)>>10;
next:
    offset+=0x10;
    ++i;
check:
    e=(const Entry_240720 *)((const char *)entries+offset);
    if (i<count) goto loop;
    blocks+=(files+1)>>1;
    return blocks;
}

int mc_server_start_poll(void)
{
    extern char mc_server_state[];
    extern int mc_server_update_poll(void *);
    int result;
    char *state;
    result=0;
    state=mc_server_state;
    semaphore_lock(mc_server_poll_semaphore);
    if (mc_server_poll_callback==-1) {
        *(int *)(state+0xf4)=callback_queue_add(vblank_get_callback_queue(0),mc_server_update_poll,state,1);
        result=1;
    }
    semaphore_unlock(*(int *)(state+0xf0));
    return result;
}

int mc_server_stop_poll(void)
{
    extern char mc_server_state[];
    int result;
    char *state;
    result=0;
    state=mc_server_state;
    semaphore_lock(mc_server_poll_semaphore);
    if (callback_queue_mark_removal(vblank_get_callback_queue(0),mc_server_poll_callback)) {
        *(int *)(state+0xf4)=-1;
        result=1;
    }
    semaphore_unlock(*(int *)(state+0xf0));
    return result;
}

int mc_server_request_check(void)
{
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    int result;
    command_queue_begin(mc_server_command_queue,mc_server_check_cards,0);
    command_queue_add_argument(mc_server_command_queue,(unsigned int)mc_server_state);
    command_queue_end(mc_server_command_queue,&result);
    return result;
}

int mc_server_request_select(int left,int right)
{
    extern Request mc_server_last_request_result;
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    int result;
    mc_server_last_request_result.last_request_result=0;
    mc_server_last_request_result.last_request_function=(void (*)(void))mc_server_select_card;
    command_queue_begin(mc_server_command_queue,mc_server_select_card,&mc_server_last_request_result.last_request_result);
    command_queue_add_argument(mc_server_command_queue,(unsigned int)mc_server_state);
    command_queue_add_argument(mc_server_command_queue,left);
    command_queue_add_argument(mc_server_command_queue,right);
    command_queue_end(mc_server_command_queue,&result);
    return result;
}

int mc_server_request_deselect(int left,int right)
{
    extern Request mc_server_last_request_result;
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    int result;
    mc_server_last_request_result.last_request_result=0;
    mc_server_last_request_result.last_request_function=(void (*)(void))mc_server_deselect_card;
    command_queue_begin(mc_server_command_queue,mc_server_deselect_card,&mc_server_last_request_result.last_request_result);
    command_queue_add_argument(mc_server_command_queue,(unsigned int)mc_server_state);
    command_queue_add_argument(mc_server_command_queue,left);
    command_queue_add_argument(mc_server_command_queue,right);
    command_queue_end(mc_server_command_queue,&result);
    return result;
}

int mc_server_request_open_dir(const char *path)
{
    extern int mc_server_last_request_result;
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    int result=0;
    if(mc_server_is_selection_valid()){
        mc_server_last_request_result=0;
        mc_server_last_request_function_alt=(void (*)(void))mc_server_open_dir;
        command_queue_begin(mc_server_command_queue,mc_server_open_dir,&mc_server_last_request_result);
        command_queue_add_argument(mc_server_command_queue,(unsigned)mc_server_state);
        command_queue_add_argument(mc_server_command_queue,(unsigned)path);
        command_queue_end(mc_server_command_queue,&result);
    }
    return result;
}

int mc_server_request_list_files(const char *path, unsigned int first, int count, void *entries) {
    int ret = 0;
    if (mc_server_is_selection_valid() != 0) {
        mc_server_last_request_result_alt = 0;
        mc_server_last_request_function = (int)mc_server_list_files;
        command_queue_begin(&mc_server_command_queue_alt, mc_server_list_files, &mc_server_last_request_result_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)&mc_server_state_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)path);
        command_queue_add_argument(&mc_server_command_queue_alt, first);
        command_queue_add_argument(&mc_server_command_queue_alt, count);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)entries);
        command_queue_end(&mc_server_command_queue_alt, &ret);
    }
    return ret;
}

int mc_server_request_create_dir(const char *path)
{
    extern int mc_server_last_request_result;
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    int result=0;
    if(mc_server_is_selection_valid()){
        mc_server_last_request_result=0;
        mc_server_last_request_function_alt=(void (*)(void))mc_server_create_dir;
        command_queue_begin(mc_server_command_queue,mc_server_create_dir,&mc_server_last_request_result);
        command_queue_add_argument(mc_server_command_queue,(unsigned)mc_server_state);
        command_queue_add_argument(mc_server_command_queue,(unsigned)path);
        command_queue_end(mc_server_command_queue,&result);
    }
    return result;
}

int mc_server_request_delete_dir(unsigned param)
{
    extern int mc_server_last_request_result;
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    int result=0;
    if(mc_server_is_selection_valid()){
        mc_server_last_request_result=0;
        mc_server_last_request_function_alt=(void (*)(void))mc_server_delete_dir;
        command_queue_begin(mc_server_command_queue,mc_server_delete_dir,&mc_server_last_request_result);
        command_queue_add_argument(mc_server_command_queue,(unsigned)mc_server_state);
        command_queue_add_argument(mc_server_command_queue,param);
        command_queue_end(mc_server_command_queue,&result);
    }
    return result;
}

int mc_server_request_read_file(const char *path, void *buffer, int arg2, int arg3) {
    int ret = 0;
    if (mc_server_is_selection_valid() != 0) {
        mc_server_last_request_result_alt = 0;
        mc_server_last_request_function = (int)mc_server_read_file;
        command_queue_begin(&mc_server_command_queue_alt, mc_server_read_file, &mc_server_last_request_result_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)&mc_server_state_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)path);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)buffer);
        command_queue_add_argument(&mc_server_command_queue_alt, arg2);
        command_queue_add_argument(&mc_server_command_queue_alt, arg3);
        command_queue_end(&mc_server_command_queue_alt, &ret);
    }
    return ret;
}

int mc_server_request_create_file(const char *path, void *buffer, int arg2, int arg3) {
    int ret = 0;
    if (mc_server_is_selection_valid() != 0) {
        mc_server_last_request_result_alt = 0;
        mc_server_last_request_function = (int)mc_server_write_file;
        command_queue_begin(&mc_server_command_queue_alt, mc_server_write_file, &mc_server_last_request_result_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)&mc_server_state_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)path);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)buffer);
        command_queue_add_argument(&mc_server_command_queue_alt, arg2);
        command_queue_add_argument(&mc_server_command_queue_alt, arg3);
        command_queue_add_argument(&mc_server_command_queue_alt, 1);
        command_queue_end(&mc_server_command_queue_alt, &ret);
    }
    return ret;
}

int mc_server_request_write_file(const char *path, void *buffer, int arg2, int arg3, unsigned int arg4) {
    int ret = 0;
    if (mc_server_is_selection_valid() != 0) {
        mc_server_last_request_result_alt = 0;
        mc_server_last_request_function = (int)mc_server_write_file;
        command_queue_begin(&mc_server_command_queue_alt, mc_server_write_file, &mc_server_last_request_result_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)&mc_server_state_alt);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)path);
        command_queue_add_argument(&mc_server_command_queue_alt, (unsigned int)buffer);
        command_queue_add_argument(&mc_server_command_queue_alt, arg2);
        command_queue_add_argument(&mc_server_command_queue_alt, arg3);
        command_queue_add_argument(&mc_server_command_queue_alt, arg4);
        command_queue_end(&mc_server_command_queue_alt, &ret);
    }
    return ret;
}

int mc_server_request_format(void){
    extern char mc_server_command_queue[];
    extern char mc_server_state[];
    extern int mc_server_last_request_result;
    int ret=0;if(mc_server_is_selection_valid()!=0){mc_server_last_request_result=0;mc_server_last_request_function_alt=(void (*)(void))(&mc_server_format_alt);command_queue_begin(mc_server_command_queue,(int (*)())&mc_server_format_alt,&mc_server_last_request_result);command_queue_add_argument(mc_server_command_queue,(unsigned long long)(unsigned int)mc_server_state);command_queue_end(mc_server_command_queue,&ret);}return ret;}

int mc_server_is_request_done(unsigned int minimum, int requireComplete)
{
    extern unsigned int mc_server_command_queue[];
    if (requireComplete == 0)
        return command_queue_get_completed_number(mc_server_command_queue) >= minimum;

    return command_queue_get_completed_number(mc_server_command_queue) == command_queue_get_last_number(mc_server_command_queue);
}

void mc_server_get_card_state(int bank, int index, Sample *out)
{
    extern SampleView mc_server_state;
    const unsigned char *base = (const unsigned char *)&mc_server_state + bank * 128;
    const SampleView *view = (const SampleView *)(base + index * 32);
    *out = view->value;
}

void mc_server_get_selection(Block_2412b0 *dst)
{
    extern Block_2412b0 mc_server_selection;
    *dst = mc_server_selection;
}

int mc_server_get_file_clusters(char *arg0, int arg1)
{
    extern unsigned char mc_server_state[];
    return mc_server_sum_file_clusters(mc_server_state, (Entry_240720 *)arg0, arg1);
}
