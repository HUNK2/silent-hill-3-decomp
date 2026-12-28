/* map/map_cell_position: 0x0027f2f0 to 0x0027fc80. The grouping is likely. */

#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "game/map/map_cell_position.h"
#include "game/map/room_lookup.h"

extern int map_cell_from_position(float x,float y,float z);
extern int map_id_unpack(unsigned *arg0,unsigned *arg1,unsigned arg2);

#pragma optimization_level 2
/* The EE correction also applies to negative integer inputs and negative zero. */
int map_floor_to_int(float value)
{
    return sh3_fpu_trunc_minus_sign(value);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_is_split_stage(int area) { if (area) return map_is_area_12(area); return 0; }
#pragma optimization_level reset

#pragma optimization_level 0
#pragma divbyzerocheck on
int map_position_to_grid(float x,float y)
{
    int a=map_floor_to_int(x);
    int b=map_floor_to_int(y);
    int result;
    if(a<0) result=-((-a+b-1)/b);
    else result=a/b;
    return result;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset

#pragma optimization_level 1
int map_grid_to_position(int count, float fraction)
{
    float rounded, half, converted;
    converted = sh3_fpr_convert(sh3_fpr_bits(count));
    half = 0.5f;
    rounded = half + converted;
    return (int)(fraction * rounded);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_cell_pack(int x, int y)
{
    if (-8 <= x && x < 7 && -8 <= y && y < 7) {
        x += (x >= 0);
        y += (y >= 0);
        return (((unsigned)x << 4) & 0xf0) | (y & 15);
    }
    return 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
/* Decode two signed nonzero nibbles. Positive coordinates are one-based. */
int map_cell_unpack(int *x, int *y, int packed)
{
    int high, low;
    if (!(packed & 0xf0) || !(packed & 0xf) || (packed & ~0xff))
        return 0;
    if (x) {
        high = (int)((unsigned)packed << 24) >> 28;
        *x = high - (high > 0);
    }
    if (y) {
        low = (int)((unsigned)packed << 28) >> 28;
        *y = low - (low > 0);
    }
    return packed;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_cell_from_position(float x,float y,float z)
{
    int a=map_position_to_grid(x,z);
    int b=map_position_to_grid(y,z);
    return map_cell_pack(a,b);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_cell_get_center(float *x,float *y,int id,float scale)
{
    int a,b;
    int result=map_cell_unpack(&a,&b,id);
    if(x) *x=map_grid_to_position(a,scale);
    if(y) *y=map_grid_to_position(b,scale);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
float map_get_cell_size(int area)
{
    return map_is_split_stage(area) ? 20000.0f : 40000.0f;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_cell_get_split_number(int id)
{
    float x,y;
    int result;
    map_cell_get_center(&x,&y,id,20000.0f);
    result=map_find_split_number(x,y);
    return (((result/10)%10)<<4)+result%10;
}
#pragma optimization_level reset

#pragma optimization_level 0
void *map_cell_get_file_number(int type,void *p)
{
    void *result;
    if (!p) result=0;
    else {
        switch(type) {
        case 12: result=(void *)map_cell_get_split_number((int)p); break;
        default: result=p; break;
        }
    }
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_id_pack(int high, int low)
{
    if (high & ~0xff) return -1;
    if (low & ~0xff) return -1;
    return (high << 16) | low;
}
#pragma optimization_level reset

#pragma optimization_level 0
/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int map_id_unpack(unsigned *arg0,unsigned *arg1,unsigned arg2)
{
    if (arg0 != (unsigned *)0x0) {
        *arg0 = (int)arg2 >> 0x10 & 0xff;
    }
    if (arg1 != (unsigned *)0x0) {
        *arg1 = arg2 & 0xff;
    }
    return (arg2 & 0xff00ff00) == 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_find_room(int area,int value)
{
    if (!area) return 0;
    if (map_is_split_stage(area)) value=0;
    return map_find_room_by_cell(area,value);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_id_from_position(int area,float x,float y)
{
    float z=map_get_cell_size(area);
    int result=map_cell_from_position(x,y,z);
    return map_id_pack(area,result);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_find_room_at_position(int area,float x,float y)
{
    float z=map_get_cell_size(area);
    int result=map_cell_from_position(x,y,z);
    return map_find_room(area,result);
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_id_get_center(char *a, char *b, int id)
{
    extern int map_id_unpack(int*,int*,int);
    int first,second;
    if (map_id_unpack(&first,&second,id)) {
        float scale=map_get_cell_size(first);
        return map_cell_get_center((float *)a,(float *)b,second,scale);
    }
    return 0;
}
#pragma optimization_level reset

#pragma optimization_level 0
float map_distance_to_units(float x) { return 500.0f*x; }
#pragma optimization_level reset

#pragma optimization_level 0
float map_units_to_distance(float x) { return x/500.0f; }
#pragma optimization_level reset

#pragma optimization_level 1
float map_get_length_xz(float x, float y)
{
    volatile float axis[3];
    axis[0] = x;
    axis[2] = y;
    return sh3_length_xz((const float *)axis);
}
#pragma optimization_level reset

#pragma optimization_level 2
float map_get_distance(const float *a, const float *b)
{
    return sh3_distance3(a, b);
}
#pragma optimization_level reset

#pragma optimization_level 1
int map_get_distance_rate(float upper, float lower, float x)
{
    if (x <= upper) return 65536;
    if (x >= lower) return 0;
    x -= lower;
    upper -= lower;
    return (int)(65536.0f * (x / upper));
}
#pragma optimization_level reset

#pragma optimization_level 0
int map_get_current_stage(void)
{
    return map_get_area();
}
#pragma optimization_level reset
