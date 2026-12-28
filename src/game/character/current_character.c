/* character/current_character: 0x001cc4f0 to 0x001cc6f0. The grouping is likely. */

#include "game/character/current_character.h"
#include "game/character/character_packet_buffers.h"
#include "game/main/global_flags.h"

/* Provisional object layout and aligned matrix returned by the lookup. */
typedef struct {
    char reserved0[0xc];
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    char f20;
} Object;
typedef union {
    float row[4][4];
    __int128 align[4];
} Matrix;

extern int sceVu0CopyVector(void *, const void *);
extern void character_get_joint_matrix(Matrix *, int, int, int);
extern void texture_layer_select(int, int);
extern int current_character_kind_1004_query_count;
extern Object *current_character;

void current_character_set(Object *object)
{
    extern char current_character_position;
    Matrix mat;
    Object *current;

    current_character = object;
    current = *(Object *volatile *)&current_character;
    texture_layer_select(current->kind, current->id);
    if (global_flag_is_set(5) != 0 || (current = current_character)->kind == 0x212) {
        current = current_character;
        character_get_joint_matrix(&mat, (short)current->kind, (short)current->id, 0);
        sceVu0CopyVector(&current_character_position, mat.row[3]);
        character_packet_select_pool(current_character->kind);
    } else {
        sceVu0CopyVector(&current_character_position, &current->f20);
        character_packet_use_main_pool();
    }
}

/* Signature and global addresses provisional. */  Object *current_character_get(void) { return *(Object **)0x1ed4fa0; }

 unsigned short current_character_get_kind(void) {
     if (*(unsigned short *)(((int)current_character)+12)==0x1004) current_character_kind_1004_query_count++; return *(unsigned short *)(((int)current_character)+12); }

/* Global type and signature provisional. */ unsigned short current_character_get_id(void) { return (*(unsigned short **)0x1ed4fa0)[7]; }

 int current_character_get_position(void *p) {
    extern char current_character_position;
     return sceVu0CopyVector(p, &current_character_position); }

int current_character_get_light_origin(void *arg0)
{
    extern unsigned char current_character_position[];
    unsigned char * value2;
    unsigned short value3;

    sceVu0CopyVector(arg0, current_character_position);
    value2 = ((unsigned char *)current_character);
    value3 = *(unsigned short *)(value2 + 12);
    switch (value3) {
    case 0x1009:
    case 0x1024:
    case 0x104e:
        return 0;
    default:
        return 1;
    }
}

/* Global type and signature provisional. */ void *current_character_get_cluster_table(void) { return (*(void ***)0x1ed4fa0)[188]; }

/* Global type and signature provisional. */ int current_character_get_cluster_animation(void) { return (*(int **)0x1ed4fa0)[196]; }

int current_character_is_101_103_or_103a(void)
{
    unsigned char * value0;
    unsigned short value1;

    value0 = ((unsigned char *)current_character);
    value1 = *(unsigned short *)(value0 + 12);
    switch (value1) {
    case 0x101:
    case 0x181:
    case 0x103:
    case 0x183:
    case 0x103a:
        return 1;
    default:
        return 0;
    }
}

int current_character_is_not_mry(void) {
     return (((unsigned short *)current_character)[6] == 0x209) ^ 1; }
