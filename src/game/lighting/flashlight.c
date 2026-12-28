/* lighting/flashlight: 0x00239350 to 0x00239810. The grouping is likely. */

#include "vector.h"
#include "game/lighting/flashlight.h"
#include "game/graphics/room_draw_programs.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/unknown/unknown_001d9a90.h"

typedef struct {
    unsigned char pad0[2];
    short f2;
    unsigned char pad4[0xC];
    float f10;
    unsigned char pad14[0xC];
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    float f34;
    float f38;
    float f3c;
    unsigned char pad40[0x40];
} Cam;
typedef struct Mat {
    float m[4][4];
} Mat;
typedef struct Src {
    short f00;
    short f02;
    char pad0[0xc];
    float f10;
    char pad1[0xc];
    Mat f20;
} Src;
/* Quadword layout and helper parameter meanings are provisional. */

typedef struct { short room_is_dark; short is_switched_on; unsigned char p0[0x0c]; float level; unsigned char p1[0x0c]; Vector color; } S;
typedef struct {
    short unknown, active;
    char fields[12];
    float level;
} State;
/* The two bank pointers are exchanged each call. The flag reload is observed. */
typedef struct { unsigned char cells[128]; } Bank;

extern void memset(void *, int, int);
extern float sceVu0InnerProduct(Vector *, void *);
extern void sceVu0ScaleVector(Mat *, Mat *, float);
extern void sceVu0CopyVector(int, int);
extern float cosf(float);
extern void flashlight_get_light(void *, void *);
extern void flashlight_get_lamp(void *, void *);
extern float math_cos(float);
extern Vector flashlight_color_luminance_weights;
extern Vector flashlight_brightness_weights;
extern Bank flashlight_state_alt[2];
extern Cam flashlight_state[2];
extern volatile unsigned int flashlight_read_light_index;
extern int flashlight_read_light_index_alt;
extern Cam *flashlight_write_light_alt;
extern Cam *flashlight_read_light_alt;
extern State *volatile flashlight_write_light;
extern Src *flashlight_read_light;

void flashlight_init(void) {
    Cam *c;
    int i;
    memset(flashlight_state, 0, 0x110);
    for (i = 0; i < 2; i++) {
        c = &flashlight_state[i];
        c->f28 = 2.0f;
        c->f24 = 2.0f;
        c->f20 = 2.0f;
        c->f2c = 0.1f;
        c->f30 = 1500.0f;
        c->f34 = cosf(0.717f);
        c->f38 = 4000.0f;
        c->f3c = cosf(0.0f);
        c->f10 = 1.0f;
        c->f2 = 1;
    }
    flashlight_read_light_alt = &flashlight_state[flashlight_read_light_index_alt];
    flashlight_write_light_alt = &flashlight_state[flashlight_read_light_index_alt ^ 1];
}

int flashlight_is_on(void) {
     return ((short *)flashlight_read_light)[0] * ((short *)flashlight_read_light)[1]; }

int flashlight_get_scaled_light(Mat *out)
{
    Src *source = flashlight_read_light;
    int active = source->f00 * source->f02;
    if (active != 0) {
        *out = source->f20;
        out->m[2][3] = 1.0f;
        out->m[3][3] = 0.0f;
        sceVu0ScaleVector(out, out, flashlight_read_light->f10);
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

float flashlight_get_color_luminance(void)
{
    Vector q = flashlight_color_luminance_weights;
    return sceVu0InnerProduct(&q, ((unsigned char *)flashlight_read_light) + 0x20);
}

float flashlight_get_brightness(void) {
    Vector v = flashlight_brightness_weights;
    S *s = ((S *)flashlight_read_light);
    return (float)s->is_switched_on * ((float)s->room_is_dark * (s->level * sceVu0InnerProduct(&v, &s->color)));
}

void flashlight_set_level(float level)
{
    if (level < 0.0f)
        level = 0.0f;
    if (level < 0.00001f)
        flashlight_write_light->active = 0;
    else
        flashlight_write_light->active = 1;
    flashlight_write_light->level = level;
}

void flashlight_set_wide_cone(void)
{
    int iVar1;
    int iVar2;
    float fVar3;

    iVar1 = ((int)flashlight_write_light);
    iVar2 = global_flag_is_set(5);
    if (iVar2 == 0) {
        fVar3 = math_cos(1.0471967f);
        *(float *)(iVar1 + 0x34) = fVar3;
        fVar3 = math_cos(0.717f);
        *(float *)(iVar1 + 0x3c) = fVar3;
    }
}

void flashlight_set_cone(float scale0, float scale1)
{
    unsigned char * value0;
    float result2;
    float result4;

    value0 = ((unsigned char *)flashlight_write_light);
    result2 = math_cos(scale0);
    *(float *)(value0 + 0x34) = result2;
    result4 = math_cos(scale1);
    *(float *)(value0 + 0x3c) = result4;
}

void flashlight_refresh(void)
{
    unsigned char *value0;
    unsigned char *value3;
    int result6;

    value0 = ((unsigned char *)flashlight_write_light);
    flashlight_get_light((value0 + 0x40), (value0 + 0x50));
    value3 = ((unsigned char *)flashlight_write_light);
    flashlight_get_lamp((value3 + 0x60), (value3 + 0x70));
    result6 = room_draw_get_room();
    switch (result6) {
    case 0x2d:
        flashlight_set_wide_cone();
        break;
    case 0xc7:
        flashlight_set_cone(1.0472f, 0.0f);
        break;
    default:
        flashlight_set_cone(0.717f, 0.0f);
        break;
    }
}

void flashlight_swap_buffers(void)
{
    unsigned int next;
    flashlight_read_light_index ^= 1;
    next = flashlight_read_light_index;
    flashlight_read_light = (Src *)(&flashlight_state_alt[next]);
    flashlight_write_light = (State *)(&flashlight_state_alt[next ^ 1]);
}

void flashlight_get_shown_lamp(char *arg0, char *arg1)
{
    int value0;
    int value3;

    value0 = ((int)flashlight_read_light);
    sceVu0CopyVector((int)arg0, (value0 + 0x60));
    value3 = ((int)flashlight_read_light);
    sceVu0CopyVector((int)arg1, (value3 + 0x70));
}

void flashlight_set_by_room(void) {
    int a = map_get_area();
    int b = map_get_room_cell();
    graphics_record_current_room(a, b);
    if (map_room_is_dark(0) != 0) {
        *((short *)flashlight_write_light_alt) = 1;
        *((short *)flashlight_read_light_alt) = 1;
    } else {
        *((short *)flashlight_read_light_alt) = 0;
        *((short *)flashlight_write_light_alt) = 0;
    }
}
