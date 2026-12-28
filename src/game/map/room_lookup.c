/* map/room_lookup: 0x00170490 to 0x00170f70. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/map/room_lookup.h"
#include "game/lighting/light_exposure.h"
#include "game/save/game_data.h"

/* Convert coordinates for the two special map modes. */

extern void *character_find(int, int);
extern signed char map_room_get_area(int arg0);
extern void player_get_position(float *);
extern unsigned char map_room_cell_table[];
extern short map_section_first_room_table[];
extern short map_area_first_room_table[];
extern short map_area_first_room_table_shifted_base[];
extern int map_area_name_table[];
extern unsigned int event_flags_192;
extern int map_player_is_lit;
extern int map_player_is_lit;
extern int map_player_room;

int map_section_get_area(int i) {
    extern signed char map_section_area_table[]; return map_section_area_table[i]; }

int map_find_room_at(int arg0,float arg1,float arg2)
{
    int iVar1;

    if (arg0 == 0) {
        arg0 = map_get_area();
    }
    if (arg0 == 0xc) {
        iVar1 = 0x9d;
    }
    else {
        iVar1 = map_room_cell_from_position(arg1,arg2);
        iVar1 = map_find_room_by_cell(arg0,iVar1);
    }
    return iVar1;
}

/* Each axis uses a 40000-unit cell and wraps the negative region. */
static inline int finishCell(int row, int col, float z)
{
    if (!(z < 0.0f))
        ++col;
    else
        col += 15;
    return row + col;
}
int map_room_cell_from_position(float x, float z)
{
    int row = (int)(x / 40000.0f) * 16;
    int col;
    if (!(x < 0.0f))
        row += 16;
    else
        row += 240;
    return finishCell(row, col = sh3_fpu_to_int(z / 40000.0f), z);
}

signed char map_room_get_area(int arg0)
{
    extern unsigned char map_section_area_table[];
    int result0;
    signed char value2;

    result0 = map_room_get_section(arg0);
    value2 = *(signed char *)((map_section_area_table + result0));
    return value2;
}

int map_room_get_section(int value)
{
    int index = 0;
    do {
        if (value < map_section_first_room_table[index + 1])
            return index;
    } while (++index <= 39);
    return 0;
}

void map_room_get_center(char *arg0, int arg1)
{
    int result0;

    result0 = map_room_get_cell(arg1);
    map_room_cell_get_center((float *)arg0, result0);
}

unsigned int map_room_get_cell(int i) { return map_room_cell_table[i]; }

/* Splits a packed cell index into two wrapped nibbles and returns the cell
 * centre on each axis. Cells are 40000 units wide; 9 to 15 are negative. */
void map_room_cell_get_center(float *position, int index)
{
    unsigned int cell;

    cell = index >> 4;
    if ((int)cell > 8)
        cell -= 15;
    position[0] = 40000.0f * (sh3_fpr_convert(sh3_fpr_bits(cell)) - 0.5f);

    cell = index & 15;
    if ((int)cell > 8)
        cell -= 15;
    position[2] = 40000.0f * (sh3_fpr_convert(sh3_fpr_bits(cell)) - 0.5f);
}

int map_find_room_by_cell(int a0, int a1) {
    int end;
    int i;

    if (a0 == 0) {
        a0 = map_get_area();
    }
    i = map_area_first_room_table[a0];
    end = map_area_first_room_table_shifted_base[a0];
    for (; i < end; i++) {
        if (map_room_get_cell(i) == a1) {
            return i;
        }
    }
    return 0;
}

void map_update_room_from_player(void) { float v[4]; int id; player_get_position(v); id=map_get_area(); map_player_room=map_find_room_at(id,v[0],v[2]); }

int map_get_area(void)
{
    int result0;

    result0 = game_data_get_section();
    return map_section_get_area((result0 & 0xff));
}

/* Signature and global addresses provisional. */ int map_get_room(void) { return *(int *)0x1d41ef0; }

int map_get_room_cell(void)
{
    int value0;

    value0 = map_player_room;
    return map_room_get_cell(value0);
}

void *map_get_area_name(int i) { if (!i) i=map_get_area(); return (void *)(map_area_name_table[i]); }

int map_is_area_12(int arg0)
{
    if (arg0 == 0) {
        arg0 = map_get_area();
    }
    return arg0 == 0xc;
}

int map_is_mirror_room(int arg0)
{
    if (arg0 == 0) {
        arg0 = map_get_room();
    }
    return arg0 == 3 || arg0 == 0xcd;
}

void map_mirror_position(Vector *out, const Vector *source)
{
    sh3_copy_quad(out, source);
    if (map_get_room() == 3)
        out->v[0] = -122000.0f - out->v[0];
    else if (map_get_room() == 205)
        out->v[2] = 122800.0f - out->v[2];
}

/* Coordinate axes and cell semantics provisional. */
int map_find_split_number(float x, float z)
{
    int cell = (int)(x / 20000.0f) * 16;
    int col;
    float quotient;
    if (x >= 0) cell += 16;
    else cell += 240;
    quotient = z / 20000.0f;
    col = sh3_fpu_to_int(quotient);
    if (z < 0.0f)
        goto negative_z;
    ++col;
    goto select_cell;
negative_z:
    col += 15;
select_cell:
    switch (cell + col) {
    case 0x14: return 9;
    case 0x13: return 10;
    case 0xf4: return 19;
    case 0xf3: return 20;
    case 0xe4: return 29;
    case 0xe3: return 30;
    case 0xd4: return 35;
    case 0xd3: return 36;
    case 0xc4: return 41;
    case 0xc3: return 42;
    case 0xc2: return 43;
    case 0xc1: return 44;
    case 0xcf: return 45;
    case 0xce: return 46;
    case 0xb5: return 48;
    case 0xb4: return 49;
    case 0xb3: return 50;
    case 0xb2: return 51;
    case 0xb1: return 52;
    case 0xbf: return 53;
    case 0xbe: return 54;
    case 0xa5: return 56;
    case 0xa4: return 57;
    default: return 0;
    }
}

/* Reports whether the given item (0 selects the current one) is allowed. */
int map_room_is_dark(int id)
{
    extern int map_room_get_area(int);
    if (id == 0)
        id = map_get_room();
    switch (map_room_get_area(id)) {
    case 1:
        if ((unsigned int)(id - 0x12) <= 1)
            break;
        if (((event_flags_192 >> 5) & 1) && id == 0x0e)
            break;
        /* Every other item of this class is rejected. */
    case 0x0a:
    case 0x0b:
    case 0x0c:
    case 0x12:
        return 0;
    }
    switch (id) {
    case 0x14:
    case 0x100:
        return 0;
    default:
        return 1;
    }
}

int map_is_player_lit(void) {
    if (map_player_is_lit != 0) {
        return 1;
    }
    if (map_room_is_dark(0) == 0) {
        return 1;
    }
    switch (map_get_room()) {
    case 0x9E:
        return 1;
    }
    return 0;
}

int map_update_player_lit(void)
{
    int iVar1;

    iVar1 = (int)character_find(0x100, -1);
    map_player_is_lit = light_exposure_is_lit(iVar1 + 0x20,0);
    return map_player_is_lit;
}

int map_room_get_area_class(int a0) {
    extern int map_room_get_area(int);
    if (a0 == 0) {
        a0 = map_get_room();
    }
    switch (map_room_get_area(a0)) {
        case 0x0B:
        case 0x0C:
        case 0x0D:
            return 0;
        case 0x0E:
        case 0x0F:
        case 0x10:
            return 1;
        case 0x01:
        case 0x12:
            return 2;
        default:
            return 3;
    }
}

int map_room_is_in_lit_check_list(int id)
{
    extern int map_room_get_area(int);
    if (id == 0)
        id = map_get_room();
    switch (map_room_get_area(id)) {
    case 0x0c:
    case 0x08:
        return 1;
    case 0x11:
        switch (id) {
        case 0xd4:
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xdc:
        case 0xdd:
        case 0xde:
        case 0xdf:
        case 0xe5:
        case 0xe6:
        case 0xe7:
        case 0xec:
        case 0xef:
        case 0xeb:
            return 0;
        default:
            return 1;
        }
    default:
        if (id == 4)
            return 1;
        if (id == 0x63)
            return 1;
        if (id == 0x67)
            return 1;
        if (id == 0x97)
            return 1;
        if (id == 0x9a)
            return 1;
        return id == 0xb7;
    }
}

int map_room_is_town(int room)
{
    extern int map_room_get_area(int);
    if (!room) room = map_get_room();
    if (map_room_get_area(room) == 12) return 1;
    return 0;
}
