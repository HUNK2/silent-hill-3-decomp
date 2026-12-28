/* graphics/room_draw_programs: 0x00253a60 to 0x00256e70. The grouping is likely. */

#include "vector.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/map/room_lookup.h"
#include "game/stage/scene_environment.h"

typedef struct Request Request;
typedef struct Entry Entry;

/* Shared graphics state, color and matrix layout inferred from the stores. */
typedef struct {
    unsigned char unknown, enabled, type, kind, part;
    signed char x, y;
    unsigned char unused, layer_0_program, spare[7];
    unsigned char packet[16];
    __int128 element;
    unsigned char remaining[16];
    unsigned long long value, reg;
    int red, green, blue, alpha;
    float extra[4], matrix[4][4];
} Settings;
/* Packet entry policies and table fields are provisional. */
/* Request fields select the VU entry to append. */
/* Append a VU entry according to the request type and flags. */
struct Request {
    char reserved[6];
    short flags;
    char pad08[15];
    unsigned char subtype;
    unsigned char modifier;
    unsigned char type;
};
struct Entry {
    unsigned char index;
    char pad01[175];
};
/* Preset byte fields and adjustment roles are provisional. */
typedef struct {
    char pad00[4];
    signed char first;
    char pad05;
    short flags;
    signed char modifier;
    char pad09[0xe];
    unsigned char subtype, extra, type;
} Request_253d10;
typedef struct {
    char pad00;
    unsigned char enabled, configured;
    char pad03;
    signed char modifier, first, second;
    char pad07;
    unsigned char override;
    char pad09[7];
    char payload[0x50];
    float firstOffset, secondOffset, scale;
    char pad6c[4];
    float step;
    char pad74[0x10];
    float secondaryStep;
    char pad88[0x10];
    float tertiaryStep;
    char pad9c[4];
    float minimum, center, maximum;
} Preset;
/* Construct a request-specific preset. Field meanings are provisional. */
typedef struct {
    char pad00[4];
    signed char first;
    char pad05;
    signed char second;
    char pad07[0x10];
    unsigned char subtype, modifier, type;
} Request_253ee0;
typedef struct {
    char pad00;
    unsigned char enabled, configured, subtype, modifier;
    signed char first, second;
    char pad07[9];
    char payload[0x30];
    unsigned long long command, mask;
    int limit, width, height;
    char pad5c[0xc];
    float scale;
} Preset_253ee0;
/* Append the VU program indices selected by the packet request. */
typedef struct {
    char pad00[0x17];
    unsigned char subtype, modifier, type;
} Request_253fe0;
/* Shared graphics state, color and matrix layout inferred from the stores. */
typedef struct {
    unsigned char unknown, enabled, type, kind, part;
    signed char x, y;
    unsigned char unused, active, spare[7];
    unsigned char packet[48];
    unsigned long long value, reg;
    int red, green, blue, alpha;
    float extra[4], matrix[4][4];
} Settings_254100;
/* Preset field meanings are provisional. */
typedef struct {
    char pad00;
    unsigned char enabled, configured;
    char pad03[0x3d];
    unsigned long long command, mask;
    int firstLimit, secondLimit, thirdLimit;
    char pad5c[4];
    float firstOffset, secondOffset, scale;
} Preset_254190;
typedef struct {
    unsigned char f00, f01, f02, pad03[5];
    unsigned char layer_0_program, pad09[7];
    char f10[0x30];
    unsigned long long f40, f48;
    int f50, f54, f58, pad5c[5];
    int f70; char pad74[0x10];
    int f84; char pad88[0x10];
    int f98; char pad9c[4];
    int fA0, fA4, fA8;
} St;
/* Provisional draw command fields. */
typedef struct {
    char data[4];
    signed char x, reserved;
    signed char y; char extra[16];
    unsigned char kind, part, type;
} Input;
/* Provisional draw command fields. */
typedef struct {
    char data[4];
    signed char x, reserved;
    union { short flags; signed char y; } pair;
    unsigned char extra[15];
    unsigned char kind, part, type;
} Input_254670;
/* Provisional draw command fields. */
typedef struct {
    char data[4];
    signed char x, reserved;
    short flags; char extra[15];
    unsigned char kind, part, type;
} Input_2547b0;
typedef struct { unsigned char program, data[0xaf]; } Selector;
/* Shared graphics state and color fields. Meanings are provisional. */
typedef struct {
    unsigned char unknown, enabled, type, data[13];
    unsigned char packet[48];
    unsigned long long value, reg;
    int red, green, blue, alpha;
    float extra[2], scale;
} Settings_255a70;
typedef struct { char a,b,c,pad[13]; char work[48]; unsigned long long x,y; } S;
typedef struct {
    float m[4][4];
} Mat;
typedef struct {
    unsigned char f0;
    unsigned char pad1[0xF];
    unsigned int f10, f14, f18, f1c;
    __int128 f20;
    unsigned long long f30;
    unsigned long long f38;
    unsigned long long f40;
    unsigned long long f48;
    int f50;
    int f54;
    int f58;
    int f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    unsigned char f70[0x40];
} Entry_255d00;
/* The record starts 0x30 bytes into each 0xb0-byte slot. The caller supplies the count. */
typedef struct { char prefix[0x30]; unsigned char entry[0x80]; } Slot;
typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char f2;
    unsigned char pad3[0xAD];
} Entry_255e90;
typedef struct {
    int room;
    int layer_count;
    unsigned char pad8[0x18];
    int f20;
    int f24;
    int f28;
    int f2c;
    Entry_255e90 layers[8];
} Pool;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
typedef struct {
    unsigned char pad0;
    unsigned char f1;
    unsigned char f2;
    char pad3[0x1D];
    Qw f20;
    char pad30[0x80];
} Item;
typedef struct {
    unsigned char pad0[0x30];
    Item items[1];
} Table;
/* Provisional dispatch state. Callbacks are only assigned here, so signatures are unknown. */
typedef int Callback();
typedef unsigned int quad __attribute__((mode(TI)));
/* Quadword fields are opaque and require 16-byte alignment. */

extern void memset(void *, int, int);
extern void sceVu0CopyMatrix(void *, Mat *);
extern void sceVu0UnitMatrix(void *);
extern void room_draw_fetch_layer_texture(Settings *s);
extern int *room_draw_room_205_add_program(int unused0, int unused1, const Request *request, int *out);
extern void *room_draw_room_205_set_layer(const Request_253d10 *request);
extern void *room_draw_room_208_set_layer(const Request_253ee0 *request);
extern int *room_draw_room_208_add_programs(int unused0, int unused1, const Request_253fe0 *request, int *out);
extern void *room_draw_room_200_set_layer(Input *in);
extern void *room_draw_room_210_set_layer(Input *in);
extern void *room_draw_room_137_set_layer(Input *in);
extern int *room_draw_room_137_add_program(void *arg0, void *arg1, Input *in, int *out);
extern int *room_draw_room_126_add_program(void *arg0, void *arg1, Input_2547b0 *in, int *out);
extern void *room_draw_room_131_set_layer(Input_254670 *in);
extern int *room_draw_room_131_add_program(void *arg0, void *arg1, Input *in, int *out);
extern int *room_draw_room_234_add_program(void *arg0, void *arg1, Input *in, int *out);
extern void *room_draw_room_234_set_layer(Input *in);
extern int *room_draw_room_243_add_program(void *arg0, void *arg1, Input *in, int *out);
extern void *room_draw_room_243_set_layer(Input_254670 *in);
extern int *room_draw_room_263_add_program(int unused0, int unused1, const Request_253fe0 *request, int *out);
extern void *room_draw_room_263_set_layer(Input_254670 *in);
extern int *room_draw_room_252_add_program(int unused0, int unused1, const Request *request, int *out);
extern void *room_draw_room_241_set_layer(Input_254670 *in);
extern int *room_draw_room_241_add_program(int unused0, int unused1, const Request *request, int *out);
extern void *room_draw_room_76_set_layer(Input_254670 *in);
extern int *room_draw_room_76_add_program(void *arg0, void *arg1, Input *in, int *out);
extern int *room_draw_room_197_add_program(void *arg0, void *arg1, Input *in, int *out);
extern void *room_draw_room_197_set_layer(Input_254670 *in);
extern Callback room_draw_room_197_set_strip_layer;
extern void room_draw_init_layer(Entry_255d00 *arg0, int arg1);
extern __int128 *noise_layer_get_target_texture(void);
extern void noise_layer_get_texture(void *);
extern Qw *noise_grain_get_texture(void);
extern void noise_layer_select(unsigned char);
extern void noise_layer_restore(void);
extern int noise_layer_get_draw_mode(void);
extern char VU_00342e80_00001c30[];
extern char VU_00342e80_00002150[];
extern unsigned char VU_00342e80_00002248[];
extern unsigned char VU_00342e80_00002428[];
extern unsigned char VU_00342e80_00002568[];
extern unsigned event_flags_0;
extern unsigned event_flags_704;
extern const Entry room_draw_layers_shifted_base[];
extern Entry_255e90 *room_draw_current_layer_alt;
extern struct { int layer_count; unsigned char layers_are_on, layer_0_program_is_added, fixed_programs_are_used, transparent_layer_is_used, special_transparent_layer_is_used; Callback *add_programs_function, *set_strip_layer_function, *background_function, *get_packet_function; } room_draw_layer_count;
extern unsigned int room_draw_layer_count_alt;
extern unsigned char room_draw_layers_are_on_alt;
extern unsigned char room_draw_layer_0_program_is_added;
extern unsigned char room_draw_fixed_programs_are_used;
extern unsigned char room_draw_transparent_layer_is_used;
extern unsigned char room_draw_special_transparent_layer_is_used;
extern unsigned char room_draw_layers_are_requested_alt;
extern int (*room_draw_add_programs_function)(int,int,int,int);
extern int (*room_draw_set_strip_layer_function)(void);
extern void (*room_draw_background_function)(void);
extern void *(*room_draw_get_packet_function)(void);
extern unsigned char room_draw_layer_1_program;
extern unsigned char room_draw_layer_2_program;
extern char room_draw_layer_4[];
extern unsigned char * room_draw_previous_layer;

void room_draw_fetch_layer_texture(Settings *s)
{
    noise_layer_select(s->enabled);
    if (s->type != 2)
        noise_layer_get_texture(&s->element);
    else
        s->element = *noise_layer_get_target_texture();
    noise_layer_restore();
}

int *room_draw_add_default_programs(int unused0, int unused1, int unused2, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (!room_draw_fixed_programs_are_used) {
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    } else {
        *out++ = (int)VU_00342e80_00002150 / 8;
        *out++ = (int)VU_00342e80_00001c30 / 8;
    }
    return out;
}

int *room_draw_room_203_add_program(int unused1,int unused2,int unused3,int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if(room_draw_layer_0_program_is_added) *out++=room_draw_layer_program_table[room_draw_layer_0_program]/8;
    return out;
}

int *room_draw_room_155_add_programs(int unused0, int unused1, int unused2, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (!room_draw_fixed_programs_are_used) {
        if (room_draw_layer_0_program_is_added)
            *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    } else {
        *out++ = (int)VU_00342e80_00002150 / 8;
        *out++ = (int)VU_00342e80_00001c30 / 8;
    }
    return out;
}

int *room_draw_room_205_add_program(int unused0, int unused1, const Request *request, int *out)
{
    extern const Entry room_draw_layer_0_program[];
    extern const int room_draw_layer_program_table[];
    int index = 0;
    int type;
    if (request->flags & 0xff00)
        index = 3;
    type = request->type;
    if (type == 2) {
        if (request->subtype == 4)
            index += 1;
        else if (request->subtype == 1)
            index += 2;
    }
    if (type == 1 || (type == 2 && request->subtype > 0 && request->subtype < 5))
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program[index].index] / 8;
    return out;
}

void *room_draw_room_205_set_layer(const Request_253d10 *request)
{
    extern char room_draw_layers[];
    extern char room_draw_layer_1[];
    extern char room_draw_layer_2[];
    extern char room_draw_layer_3[];
    Preset *preset;
    switch (request->flags & 0xff00) {
    case 0x100:
        if (request->type == 2 && request->subtype == 4) {
            preset = (Preset *)room_draw_layer_4;
            preset->enabled = 2;
            preset->firstOffset = -0.4375f;
            preset->secondOffset = 0.0375f;
            preset->scale = 1.6f;
        } else {
            preset = (Preset *)room_draw_layer_3;
            preset->enabled = 1;
            preset->firstOffset = -0.4875f;
            preset->secondOffset = -0.2625f;
            preset->scale = 2.0f;
        }
        preset->configured = 1;
        break;
    case 0:
    default:
        if (request->type == 2 && request->subtype == 4) {
            preset = (Preset *)room_draw_layer_1;
            preset->enabled = 0;
            preset->firstOffset = 0.425f;
            preset->secondOffset = 0.075f;
            preset->scale = 1.5125f;
        } else if (request->type == 1 || request->subtype != 1) {
            preset = (Preset *)room_draw_layers;
            preset->enabled = 4;
            preset->firstOffset = -0.0125f;
            preset->secondOffset = 0.175f;
            preset->scale = 1.3375f;
            preset->override = 1;
            preset->step = 0.000524f;
            preset->minimum = 0.505f;
            preset->maximum = 0.38f;
        } else {
            preset = (Preset *)room_draw_layer_2;
            preset->enabled = 4;
            preset->override = 1;
            preset->step = 0.000567f;
            preset->secondaryStep = 0.000567f;
            preset->tertiaryStep = 0.000567f;
            preset->center = 0.0f;
            preset->maximum = 0.3f;
        }
        preset->configured = 1;
        break;
    }
    preset->modifier = request->modifier;
    preset->first = request->first;
    preset->second = (signed char)request->flags;
    return preset->payload;
}

void *room_draw_room_208_set_layer(const Request_253ee0 *request)
{
    extern char room_draw_layer_1[];
    extern char room_draw_layer_2[];
    extern char room_draw_layer_0_packet[];
    Preset_253ee0 *preset;
    if (request->type == 2) {
    switch (request->subtype) {
    case 5:
        preset = (Preset_253ee0 *)room_draw_layer_1;
        preset->enabled = 1;
        preset->configured = 1;
        preset->mask = 0x42;
        preset->command = 0x2000000062ULL;
        break;
    case 6:
        preset = (Preset_253ee0 *)room_draw_layer_2;
        preset->enabled = 1;
        preset->configured = 1;
        preset->mask = 0x42;
        preset->command = 0x8000000062ULL;
        break;
    case 4:
    default:
        return room_draw_layer_0_packet;
    }

    preset->subtype = request->subtype;
    preset->modifier = request->modifier;
    preset->first = request->first;
    preset->second = request->second;
    preset->limit = 100;
    preset->height = 160;
    preset->width = 160;
    preset->scale = 2.0f;
    return preset->payload;
    }

    return room_draw_layer_0_packet;
}

int *room_draw_room_208_add_programs(int unused0, int unused1, const Request_253fe0 *request, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern const int room_draw_layer_program_table[];
    if (request->type == 2) {
        int subtype = request->subtype;
        switch (subtype) {
        case 5:
        case 6:
            if (!room_draw_fixed_programs_are_used) {
                *out++ = room_draw_layer_program_table[room_draw_layers_shifted_base[subtype].index] / 8;
            } else {
                *out++ = (int)VU_00342e80_00002150 / 8;
                *out++ = (int)VU_00342e80_00001c30 / 8;
            }
            break;
        default:
            if (room_draw_layer_0_program_is_added)
                *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
            break;
        }
    }
    return out;
}

int room_draw_room_208_set_strip_layer(int part, int x, int y)
{
    extern unsigned char room_draw_layer_3[];
    Settings_254100 *s;
    if (y == 2 || x == 6) return 0;
    s = (Settings_254100 *)room_draw_layer_3;
    s->enabled = 0;
    s->type = 1;
    s->part = part;
    s->x = x;
    s->y = y;
    s->red = 120;
    s->green = s->blue = 160;
    s->alpha = 180;
    s->extra[2] = 2.0f;
    s->reg = 0x42;
    s->value = 0x2000000061ULL;
    return 3;
}

int room_draw_room_155_set_strip_layer(int mode)
{
    extern char room_draw_layers[];
    extern char room_draw_layer_1[];
    int result;
    switch (mode) {
    case 0: {
        Preset_254190 *preset = (Preset_254190 *)room_draw_layer_1;
        result = 1;
        preset->enabled = result;
        preset->configured = result;
        preset->firstOffset = 0.0f;
        preset->secondOffset = 0.0f;
        preset->scale = 2.5f;
        preset->mask = 0x42;
        preset->command = 0x2400000068ULL;
        preset->thirdLimit = 0x55;
        preset->secondLimit = 0x55;
        preset->firstLimit = 0x55;
        break;
    }
    case 1:
    case 2:
    default: {
        Preset_254190 *preset = (Preset_254190 *)room_draw_layers;
        preset->enabled = 0;
        preset->configured = 1;
        preset->firstOffset = -0.777777f;
        preset->secondOffset = 0.05f;
        preset->scale = 1.777778f;
        preset->mask = 0x42;
        preset->command = 0x2400000068ULL;
        preset->thirdLimit = 0x55;
        preset->secondLimit = 0x55;
        preset->firstLimit = 0x55;
        result = 0;
        break;
    }
    }
    return result;
}

int *room_draw_room_194_add_program(int unused1,int unused2,int unused3,int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if(room_draw_layer_0_program_is_added) *out++=room_draw_layer_program_table[room_draw_layer_0_program]/8;
    return out;
}

void *room_draw_room_194_set_layer(void) {
    extern St room_draw_layers;
    extern char room_draw_layer_0_packet[];
    St *s = (St *)((char *)&room_draw_layers);
    s->f01 = 1;
    s->f02 = 1;
    sceVu0UnitMatrix(&s->f70);
    s->f70 = 0x3a83126f;
    s->f84 = 0x3a5d82fd;
    s->f98 = 0x3a83126f;
    s->fA8 = 0x3f000000;
    s->fA0 = 0x3f000000;
    s->fA4 = 0x3ba3d70a;
    s->layer_0_program = 1;
    s->f48 = 0x42ULL;
    s->f40 = 0x7800000061ULL;
    s->f50 = 0x64;
    s->f58 = 0xa0;
    s->f54 = 0xa0;
    return room_draw_layer_0_packet;
}

void *room_draw_room_200_set_layer(Input *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    Settings_254100 *s;
    if (in->type == 2 && in->kind == 6) s = (Settings_254100 *)room_draw_layer_1;
    else s = (Settings_254100 *)room_draw_layers;
    s->reg = 0x42;
    s->value = 0x7800000061ULL;
    s->red = 130;
    s->green = 190;
    s->blue = 160;
    s->enabled = 1;
    s->type = 1;
    s->extra[2] = 2.5f;
    return s->packet;
}

int *room_draw_room_200_add_program(int unused1,int unused2,unsigned char *p,int *out)
{
    extern int room_draw_layer_program_table[];
    extern unsigned char room_draw_layer_0_program;
    if(p[0x19]==2 && p[0x17]==6) *out++=room_draw_layer_program_table[room_draw_layer_1_program]/8;
    else *out++=room_draw_layer_program_table[room_draw_layer_0_program]/8;
    return out;
}

void *room_draw_room_210_set_layer(Input *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_0_packet[];
    Settings_254100 *s;
    if (in->type == 1) {
        switch (in->kind) {
        case 2:
            if (!in->part) {
                s = (Settings_254100 *)room_draw_layers;
                s->enabled = 1;
                s->type = 1;
                break;
            }
            return room_draw_layer_0_packet;
        default:
            return room_draw_layer_0_packet;
        }
        s->kind = in->kind;
        s->part = in->part;
        s->x = in->x;
        s->y = in->y;
        return s->packet;
    }
    return room_draw_layer_0_packet;
}

int *room_draw_room_210_add_program(int unused1,int unused2,unsigned char *p,int *out)
{
    extern int room_draw_layer_program_table[];
    extern unsigned char room_draw_layer_0_program;
    if(p[0x19]==1 && p[0x17]==2 && !p[0x18]) *out++=room_draw_layer_program_table[room_draw_layer_0_program]/8;
    return out;
}

void *room_draw_room_137_set_layer(Input *in)
{
    extern unsigned char room_draw_layers[];
    Settings_254100 *s;
    s = (Settings_254100 *)room_draw_layers;
    s->enabled = 0;
    s->type = 1;
    s->active = 0;
    s->kind = in->kind;
    s->part = in->part;
    s->x = in->x;
    s->y = in->y;
    s->reg = 0x42;
    s->value = 0x8000000062ULL;
    s->red = 130;
    s->green = s->blue = 160;
    s->extra[2] = 4.0f;
    return s->packet;
}

int *room_draw_room_137_add_program(void *arg0, void *arg1, Input *in, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (in->type == 2 && (in->kind == 4 || in->kind == 5))
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    return out;
}

void *room_draw_room_126_set_layer(void *context)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    Input_254670 *in = context;
    Settings_254100 *s;
    if ((in->pair.flags & 0xff00) == 0x100 &&
        ((in->kind == 6 && in->type == 2) || (in->kind == 2 && in->type == 1))) {
        s = (Settings_254100 *)room_draw_layer_1;
        s->enabled = 0;
        s->type = 1;
        s->extra[2] = 4.0f;
        s->active = 1;
        s->red = 90;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] = 0.001f;
        s->matrix[1][1] = 0.001f;
        s->matrix[2][2] = 0.001f;
    } else {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 2;
        s->type = 1;
        s->extra[2] = 3.0f;
        s->active = 0;
        s->red = 160;
    }
    s->kind = in->kind;
    s->part = in->part;
    s->x = in->x;
    s->y = in->pair.y;
    s->reg = 0x42;
    s->value = 0x8000000062ULL;
    s->green = s->blue = 160;
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

int *room_draw_room_126_add_program(void *arg0, void *arg1, Input_2547b0 *in, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if ((in->flags & 0xff00) == 0x100) {
        if ((in->type == 2 && in->kind == 6) || (in->type == 1 && in->kind == 2))
            *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
        else
            *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    }
    return out;
}

void *room_draw_room_131_set_layer(Input_254670 *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    Settings_254100 *s;
    if (in->type == 2 && in->kind == 3 && in->part < 2) {
        s = (Settings_254100 *)room_draw_layer_1;
        s->enabled = 1;
        s->type = 1;
        s->active = 0;
        s->reg = 0x42;
        s->value = 0x6000000062ULL;
        s->red = 130;
        s->green = s->blue = 160;
        s->extra[2] = 4.0f;
    } else {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 0;
        s->type = 2;
        s->active = 0;
        s->reg = 0x42;
        s->value = 0x8000000062ULL;
        s->red = 130;
        s->green = s->blue = 160;
        s->extra[2] = 10.0f;
    }
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

int *room_draw_room_131_add_program(void *arg0, void *arg1, Input *in, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if ((event_flags_0 >> 19) & 1) {
        if (in->type == 2 && in->kind == 3 && in->part < 2)
            *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
    } else {
        if (in->type == 2 && in->kind == 3) return out;
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    }
    return out;
}

int *room_draw_room_234_add_program(void *arg0, void *arg1, Input *in, int *out)
{
    extern Selector room_draw_layer_0_program[];
    extern int room_draw_layer_program_table[];
    int index;
    if (in->type == 2) {
        switch (in->kind) {
        case 2: index = 0; break;
        case 5:
        case 6: index = 1; break;
        default: return out;
        }
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program[index].program] / 8;
    }
    return out;
}

void *room_draw_room_234_set_layer(Input *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    extern unsigned char room_draw_layer_0_packet[];
    Settings_254100 *s;
    if (in->type == 2) {
        switch (in->kind) {
        case 2:
            s = (Settings_254100 *)room_draw_layers;
            s->enabled = 0;
            s->type = 2;
            s->extra[0] = s->extra[1] = 0.0f;
            s->extra[2] = 1.0f;
            break;
        case 5:
        case 6:
            s = (Settings_254100 *)room_draw_layer_1;
            s->enabled = 0;
            s->type = 2;
            s->extra[0] = s->extra[1] = 0.0f;
            s->extra[2] = 4.0f;
            break;
        default:
            return room_draw_layer_0_packet;
        }
        s->kind = in->kind;
        s->part = in->part;
        s->x = in->x;
        s->y = in->y;
        s->reg = 0x42;
        s->value = 0x8000000062ULL;
        s->red = s->green = s->blue = 160;
        return s->packet;
    }
    return room_draw_layer_0_packet;
}

void *room_draw_room_252_set_layer(void *context)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    extern unsigned char room_draw_layer_2[];
    Input_254670 *in = context;
    Settings_254100 *s;
    int flags = in->pair.flags & 0xff00;
    if (in->type == 1 && in->kind == 1 && !in->part) {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 0;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] = 0.0013f;
        s->matrix[1][1] = 0.0013f;
        s->matrix[2][2] = 0.0013f;
        s->reg = 0x42;
        s->value = 0x6000000061ULL;
    } else {
        if (!flags) {
            s = (Settings_254100 *)room_draw_layer_1;
            s->reg = 0x42;
            s->value = 0x6000000061ULL;
        } else {
            s = (Settings_254100 *)room_draw_layer_2;
            s->reg = 0x42;
            s->value = 0x0a00000061ULL;
            s->alpha = 110;
        }
        s->matrix[3][2] = 0.5f;
        s->matrix[3][0] = 0.5f;
        s->matrix[3][1] = 0.0f;
        s->matrix[0][0] = 0.0008f;
        s->matrix[1][1] = 0.0008f;
        s->matrix[2][2] = 0.0008f;
        s->enabled = 0;
    }
    s->extra[0] = s->extra[1] = 0.0f;
    s->extra[2] = 2.0f;
    s->type = 1;
    s->red = 110;
    s->green = s->blue = 140;
    s->active = 1;
    s->kind = in->kind;
    s->part = in->part;
    s->x = in->x;
    s->y = in->pair.y;
    return s->packet;
}

int *room_draw_room_243_add_program(void *arg0, void *arg1, Input *in, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (in->type == 2 && ((0 <= in->kind && in->kind <= 2) ||
        (in->kind == 3 && in->part == 0) || in->kind == 4))
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    else
        *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
    return out;
}

void *room_draw_room_243_set_layer(Input_254670 *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    Settings_254100 *s;
    if (in->type == 2 && ((0 <= in->kind && in->kind <= 2) ||
        (in->kind == 3 && !in->part) || in->kind == 4)) {
        s = (Settings_254100 *)room_draw_layers;
        s->active = 1;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] = 0.0008f;
        s->matrix[1][1] = 0.0008f;
        s->matrix[2][2] = 0.0008f;
        s->matrix[3][2] = 0.5f;
        s->matrix[3][1] = 0.5f;
        s->matrix[3][0] = 0.5f;
    } else {
        s = (Settings_254100 *)room_draw_layer_1;
    }
    s->enabled = 0;
    noise_layer_select(s->enabled);
    if (noise_layer_get_draw_mode()) s->type = 2;
    else s->type = 1;
    noise_layer_restore();
    s->red = 140;
    s->green = s->blue = 160;
    s->reg = 0x42;
    s->value = 0x6400000062ULL;
    return s->packet;
}

int *room_draw_room_263_add_program(int unused0, int unused1, const Request_253fe0 *request, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (request->type == 2 && request->subtype == 6) {
        if (!request->modifier)
            *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    } else if (request->type == 2 && request->subtype == 4) {
        *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
    } else {
        *out++ = room_draw_layer_program_table[room_draw_layer_2_program] / 8;
    }
    return out;
}

void *room_draw_room_263_set_layer(Input_254670 *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    extern unsigned char room_draw_layer_2[];
    Settings_254100 *s;
    if (in->type == 2 && in->kind == 6) {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 1;
        s->reg = 0x42;
        s->value = 0x8000000061ULL;
    } else if (in->type == 2 && in->kind == 4) {
        s = (Settings_254100 *)room_draw_layer_1;
        s->active = 0;
        s->enabled = 0;
        s->extra[2] = 4.0f;
        s->reg = 0x42;
        s->value = 0x6000000062ULL;
    } else {
        s = (Settings_254100 *)room_draw_layer_2;
        s->active = 1;
        s->enabled = 0;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] = 0.0018f;
        s->matrix[1][1] = 0.0018f;
        s->matrix[2][2] = 0.0018f;
        s->matrix[3][2] = 0.5f;
        s->matrix[3][1] = 0.5f;
        s->matrix[3][0] = 0.5f;
        s->reg = 0x42;
        s->value = 0x8000000062ULL;
    }
    s->red = 108;
    s->green = s->blue = 128;
    noise_layer_select(s->enabled);
    if (noise_layer_get_draw_mode()) s->type = 2;
    else s->type = 1;
    noise_layer_restore();
    return s->packet;
}

int *room_draw_room_252_add_program(int unused0, int unused1, const Request *request, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (request->type == 1) {
        if (request->subtype == 1) {
            if (!request->modifier)
                *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
            else
                return out;
        } else {
            if (!(request->flags & 0xff00))
                *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
            else
                *out++ = room_draw_layer_program_table[room_draw_layer_2_program] / 8;
        }
    } else {
        *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
    }
    return out;
}

int *room_draw_room_255_add_program(int channel,int mode,int unused,int *out)
{
    extern int room_draw_layer_program_table[];
    extern unsigned char room_draw_layer_0_program;
    if(channel==8 && mode!=1 && mode!=3) *out++=room_draw_layer_program_table[room_draw_layer_0_program]/8;
    return out;
}

void *room_draw_room_241_set_layer(Input_254670 *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    Settings_254100 *s;
    if (!(in->pair.flags & 0xff00) && in->type == 2 && in->kind == 5 && in->part < 2) {
        s = (Settings_254100 *)room_draw_layer_1;
        s->enabled = 2;
        s->type = 2;
        s->active = 1;
        s->matrix[0][0] = 0.001f;
        s->matrix[1][1] = 0.001f;
        s->matrix[2][2] = 0.001f;
        s->alpha = 91;
    } else {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 1;
        s->type = 1;
        s->active = 1;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] = 0.0007f;
        s->matrix[2][2] = 0.0007f;
        s->matrix[1][1] = 0.00041f;
        s->matrix[3][2] = 0.5f;
        s->matrix[3][0] = 0.5f;
        s->matrix[3][1] = 0.025f;
    }
    s->reg = 0x42;
    s->value = 0x7800000061ULL;
    s->red = 120;
    s->green = s->blue = 160;
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

int *room_draw_room_241_add_program(int unused0, int unused1, const Request *request, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    int flags = request->flags & 0xff00;
    if (request->type == 2) {
        int subtype = request->subtype;
        if (subtype == 5 && request->modifier == 0) {
            *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
        } else if ((subtype >= 2 && subtype <= 4) ||
                   (subtype == 6 && request->modifier == 0) ||
                   (subtype == 0 && request->modifier == 2)) {
            *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
        } else {
            if (flags == 0x100)
                *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
        }
        goto finish;
    }
    if (flags == 0x100)
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
finish:
    return out;
}

void *room_draw_room_255_set_layer(void) {
    extern St room_draw_layers;
    St *s = (St *)((char *)&room_draw_layers);
    s->f01 = 0;
    s->f02 = 1;
    sceVu0UnitMatrix(&s->f70);
    s->f70 = 0x39ffda40;
    s->f84 = 0x39bd449a;
    s->f98 = 0x39ffda40;
    s->fA8 = 0x3f000000;
    s->fA0 = 0x3f000000;
    s->fA4 = 0;
    s->f48 = 0x42ULL;
    s->f40 = 0x6000000061ULL;
    s->f50 = 0x6e;
    s->f54 = 0x82;
    s->f58 = 0x8c;
    s->layer_0_program = 1;
    return s->f10;
}

void *room_draw_room_76_set_layer(Input_254670 *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_1[];
    Settings_254100 *s;
    if (in->type == 2 && (in->kind == 2 || in->kind == 3)) {
        s = (Settings_254100 *)room_draw_layer_1;
        s->enabled = 1;
        s->type = 1;
        s->active = 0;
        s->extra[2] = 5.0f;
        s->red = 100;
        s->green = 140;
        s->blue = 140;
        s->alpha = 128;
    } else {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 0;
        s->type = 2;
        s->active = 1;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] = 0.00175f;
        s->matrix[1][1] = 0.00175f;
        s->matrix[2][2] = 0.00175f;
        s->matrix[3][2] = 0.5f;
        s->matrix[3][0] = 0.5f;
        s->matrix[3][1] = 0.5f;
        s->red = 120;
        s->green = 180;
        s->blue = 180;
    }
    s->reg = 0x42;
    s->value = 0x8000000061ULL;
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

int *room_draw_room_76_add_program(void *arg0, void *arg1, Input *in, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (in->type == 2 && (in->kind == 2 || in->kind == 3))
        *out++ = room_draw_layer_program_table[room_draw_layer_1_program] / 8;
    else
        *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
    return out;
}

int *room_draw_room_197_add_program(void *arg0, void *arg1, Input *in, int *out)
{
    extern unsigned char room_draw_layer_0_program;
    extern int room_draw_layer_program_table[];
    if (in->type == 2 && room_draw_layer_0_program_is_added) {
        switch (in->kind) {
        default:
            return out;
        case 4:
        case 5:
            *out++ = room_draw_layer_program_table[room_draw_layer_0_program] / 8;
            break;
        }
    }
    return out;
}

void *room_draw_room_197_set_layer(Input_254670 *in)
{
    extern unsigned char room_draw_layers[];
    extern unsigned char room_draw_layer_0_packet[];
    Settings_254100 *s;
    if (in->type == 2 && (in->kind == 4 || in->kind == 5)) {
        s = (Settings_254100 *)room_draw_layers;
        s->enabled = 2;
        s->type = 1;
        s->kind = in->kind;
        s->part = in->part;
        s->x = in->x;
        s->y = in->pair.y;
        s->reg = 0x42;
        s->value = 0x8000000061ULL;
        s->active = 1;
        s->red = s->green = s->blue = 135;
        sceVu0UnitMatrix(s->matrix);
        s->matrix[0][0] *= 0.00153f;
        s->matrix[3][0] = 0.5f;
        s->matrix[1][1] *= 0.00153f;
        s->matrix[3][1] = 0.5f;
        s->matrix[2][2] *= 0.00153f;
        s->matrix[3][2] = 0.5f;
    }
    return room_draw_layer_0_packet;
}

void *room_draw_room_258_set_layer(void)
{
    extern unsigned char room_draw_layers[];
    Settings_255a70 *s = (Settings_255a70 *)room_draw_layers;
    s->enabled = 1;
    s->type = 1;
    s->reg = 0x42;
    s->value = 0xa000000062ULL;
    s->scale = 1.1f;
    s->red = 110;
    s->green = 130;
    s->blue = 205;
    s->alpha = 127;
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

void *room_draw_room_254_set_layer(void)
{
    extern unsigned char room_draw_layers[];
    Settings_255a70 *s = (Settings_255a70 *)room_draw_layers;
    s->enabled = 0;
    s->type = 2;
    s->reg = 0x42;
    s->value = 0xa000000062ULL;
    s->scale = 2.0f;
    s->red = 110;
    s->green = 130;
    s->blue = 205;
    s->alpha = 128;
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

void *room_draw_room_73_set_layer(void)
{
    extern unsigned char room_draw_layers[];
    Settings_255a70 *s = (Settings_255a70 *)room_draw_layers;
    s->enabled = 1;
    s->type = 1;
    s->reg = 0x42;
    s->value = 0x8000000061ULL;
    s->scale = 5.0f;
    s->red = 140;
    s->green = 140;
    s->blue = 140;
    s->alpha = 128;
    room_draw_fetch_layer_texture((Settings *)s);
    return s->packet;
}

 void *room_draw_room_29_get_packet(void) {
    extern char room_draw_layer_0_packet; return &room_draw_layer_0_packet; }

int *room_draw_room_29_add_program(int unused1,int unused2,unsigned char *p,int *out)
{
    extern int room_draw_layer_program_table[];
    extern unsigned char room_draw_layer_0_program;
    if(p[0x19]==2 && !p[0x17] && !p[0x18]) *out++=room_draw_layer_program_table[room_draw_layer_0_program]/8;
    return out;
}

void *room_draw_room_203_set_layer(void) {
    extern unsigned char room_draw_layers[]; S *p=(S *)room_draw_layers; p->b=0; p->c=1; p->y=0x42; p->x=0x1700000068ULL; return p->work; }

int room_draw_has_transparent_layer(int arg0,int arg1,int arg2)
{
    extern unsigned char room_draw_layers_are_on;
    int iVar1;

    iVar1 = (unsigned)room_draw_layers_are_on * (unsigned)room_draw_transparent_layer_is_used;
    if ((arg1 == 6) || (arg2 == 2)) {
        iVar1 = iVar1 * (unsigned)room_draw_special_transparent_layer_is_used;
    }
    return iVar1;
}

void room_draw_init_layer(Entry_255d00 *arg0, int arg1) {
    Mat m;
    sceVu0UnitMatrix(&m);
    m.m[0][0] *= 0.00048828125f;
    m.m[3][0] = 0.5f;
    m.m[3][1] = 0.5f;
    m.m[1][1] *= 0.00048828125f;
    m.m[3][2] = 0.5f;
    m.m[2][2] *= 0.00048828125f;
    memset(arg0, 0, 0xB0);
    noise_layer_select(0);
    arg0->f0 = arg1;
    arg0->f1c = 0;
    arg0->f18 = 0xe;
    arg0->f14 = 0x10000000;
    arg0->f10 = 0x8003;
    arg0->f20 = *noise_layer_get_target_texture();
    arg0->f38 = 8;
    arg0->f30 = 0;
    arg0->f48 = 0x42;
    arg0->f40 = 0x8000000062ULL;
    arg0->f64 = 0.0f;
    arg0->f60 = 0.0f;
    arg0->f68 = 2.0f;
    arg0->f58 = 0xa0;
    arg0->f54 = 0xa0;
    arg0->f50 = 0xa0;
    arg0->f5c = 0x7F;
    sceVu0CopyMatrix(arg0->f70, &m);
    noise_layer_restore();
}

void room_draw_init_layers(int count)
{
    extern Slot room_draw_state[];
    int i;
    for(i=0; i<count; ++i) room_draw_init_layer((Entry_255d00 *)room_draw_state[i].entry, i);
}

void room_draw_reset_state(void) {
    extern Pool room_draw_state;
    Mat m;
    int i;
    sceVu0UnitMatrix(&m);
    m.m[0][0] *= 0.00048828125f;
    m.m[3][0] = 0.5f;
    m.m[3][1] = 0.5f;
    m.m[1][1] *= 0.00048828125f;
    m.m[3][2] = 0.5f;
    m.m[2][2] *= 0.00048828125f;
    memset(&room_draw_state, 0, 0x5B0);
    room_draw_state.layer_count = 1;
    for (i = 0; i < 8; i++) {
        room_draw_init_layer((Entry_255d00 *)&room_draw_state.layers[i], i);
    }
    {
        Entry_255e90 *first = room_draw_state.layers;
        first->f1 = 0;
        first->f2 = 2;
        room_draw_current_layer_alt = first;
    }
    room_draw_state.f20 = (int)VU_00342e80_00002428;
    room_draw_state.f24 = (int)VU_00342e80_00002248;
    room_draw_state.f28 = (int)VU_00342e80_00002568;
}

void *room_draw_get_part_packet(void *unused1) {
    extern char room_draw_layer_0_packet[];
    if (room_draw_get_packet_function == 0) {
        return room_draw_layer_0_packet;
    }
    return room_draw_get_packet_function();
}

int room_draw_set_strip_layer(int unused1, int unused2, int unused3) {
    if (room_draw_set_strip_layer_function == 0) {
        return 0;
    }
    return room_draw_set_strip_layer_function();
}

void room_draw_update_layer_textures(void) {
    extern Table room_draw_state;
    extern Qw *noise_layer_get_target_texture(void);
    unsigned int i;
    Item *it;

    room_draw_layers_are_on_alt = room_draw_layers_are_requested_alt;
    if (room_draw_layers_are_on_alt != 0) {
        for (i = 0; i < room_draw_layer_count_alt; i++) {
            it = &room_draw_state.items[i];
            noise_layer_select(it->f1);
            switch (it->f2) {
                case 0:
                    it->f20 = *noise_grain_get_texture();
                    break;
                case 1:
                    noise_layer_get_texture(&it->f20);
                    break;
                case 2:
                default:
                    it->f20 = *noise_layer_get_target_texture();
                    break;
            }
            noise_layer_restore();
        }
    }
}

void *room_draw_add_part_programs(int a, int b, char *c, char *d) {
    extern unsigned char room_draw_layers_are_on; if (room_draw_layers_are_on) return (void *)(room_draw_add_programs_function(a,b,(int)c,(int)d)); return (void *)(int)d; }

void room_draw_setup_room(unsigned packed, void *unused2)
{
    extern int room_draw_state;
    extern Callback room_draw_add_default_programs;
    extern Callback room_draw_room_29_add_program;
    extern Callback room_draw_room_29_get_packet;
    extern Callback room_draw_room_73_set_layer;
    extern Callback room_draw_room_76_add_program;
    extern Callback room_draw_room_76_set_layer;
    extern Callback room_draw_room_131_add_program;
    extern Callback room_draw_room_131_set_layer;
    extern Callback room_draw_room_137_add_program;
    extern Callback room_draw_room_137_set_layer;
    extern Callback room_draw_room_126_add_program;
    extern Callback room_draw_room_126_set_layer;
    extern Callback room_draw_room_203_add_program;
    extern Callback room_draw_room_203_set_layer;
    extern Callback room_draw_room_205_add_program;
    extern Callback room_draw_room_205_set_layer;
    extern Callback room_draw_room_155_add_programs;
    extern Callback room_draw_room_155_set_strip_layer;
    extern Callback room_draw_room_234_add_program;
    extern Callback room_draw_room_234_set_layer;
    extern Callback room_draw_room_210_add_program;
    extern Callback room_draw_room_210_set_layer;
    extern Callback room_draw_room_208_add_programs;
    extern Callback room_draw_room_208_set_strip_layer;
    extern Callback room_draw_room_208_set_layer;
    extern Callback room_draw_room_197_add_program;
    extern Callback room_draw_room_197_set_layer;
    extern Callback room_draw_room_194_add_program;
    extern Callback room_draw_room_194_set_layer;
    extern Callback room_draw_room_200_add_program;
    extern Callback room_draw_room_200_set_layer;
    extern Callback room_draw_room_243_add_program;
    extern Callback room_draw_room_243_set_layer;
    extern Callback room_draw_room_263_add_program;
    extern Callback room_draw_room_263_set_layer;
    extern Callback room_draw_room_252_add_program;
    extern Callback room_draw_room_252_set_layer;
    extern Callback room_draw_room_258_set_layer;
    extern Callback room_draw_room_254_set_layer;
    extern Callback room_draw_room_241_add_program;
    extern Callback room_draw_room_241_set_layer;
    extern Callback room_draw_room_255_add_program;
    extern Callback room_draw_room_255_set_layer;
    int id = map_find_room_by_cell(packed >> 16, packed & 0xffff);
    int saved = room_draw_state = id;
    switch (id) {
    case 0:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_add_default_programs;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.get_packet_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_init_layers(1);
        break;
    case 29:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_29_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_29_get_packet;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_init_layers(1);
        break;
    case 73:
    case 72:
    case 75:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_add_default_programs;
        room_draw_layer_count.get_packet_function = room_draw_room_73_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_init_layers(1);
        break;
    case 76:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_76_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_76_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 108:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_add_default_programs;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.get_packet_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_init_layers(1);
        break;
    case 131:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_131_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_131_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 137:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_137_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_137_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_init_layers(1);
        break;
    case 126:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_126_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_126_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 203:
        room_draw_layer_count.layer_0_program_is_added = 0;
        room_draw_layer_count.add_programs_function = room_draw_room_203_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_203_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_init_layers(1);
        break;
    case 205:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_205_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_205_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 5;
        room_draw_init_layers(5);
        break;
    case 155:
        room_draw_layer_count.layer_0_program_is_added = 0;
        room_draw_layer_count.transparent_layer_is_used = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_155_add_programs;
        room_draw_layer_count.set_strip_layer_function = room_draw_room_155_set_strip_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.get_packet_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 234:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_234_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_234_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 214:
    case 210:
    case 213:
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_210_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_210_set_layer;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.layer_count = 1;
        room_draw_init_layers(1);
        break;
    case 208:
        room_draw_layer_count.layer_0_program_is_added = 0;
        room_draw_layer_count.transparent_layer_is_used = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_208_add_programs;
        room_draw_layer_count.set_strip_layer_function = room_draw_room_208_set_strip_layer;
        room_draw_layer_count.get_packet_function = room_draw_room_208_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 4;
        room_draw_init_layers(4);
        break;
    case 197:
        if ((event_flags_704 >> 1) & 1) {
            room_draw_layer_count.layer_0_program_is_added = 1;
            room_draw_layer_count.transparent_layer_is_used = 1;
        } else {
            room_draw_layer_count.layer_0_program_is_added = 0;
            room_draw_layer_count.transparent_layer_is_used = 1;
        }
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.add_programs_function = room_draw_room_197_add_program;
        room_draw_layer_count.set_strip_layer_function = room_draw_room_197_set_strip_layer;
        room_draw_layer_count.get_packet_function = room_draw_room_197_set_layer;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 200:
    case 194:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        if (id == 194) {
            room_draw_layer_count.layer_count = 1;
            room_draw_layer_count.add_programs_function = room_draw_room_194_add_program;
            room_draw_layer_count.get_packet_function = room_draw_room_194_set_layer;
            room_draw_init_layers(1);
        } else {
            room_draw_layer_count.add_programs_function = room_draw_room_200_add_program;
            room_draw_layer_count.get_packet_function = room_draw_room_200_set_layer;
            room_draw_layer_count.layer_count = 2;
            room_draw_init_layers(2);
        }
        room_draw_layer_count.background_function = 0;
        break;
    case 243:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_243_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_243_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 263:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_263_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_263_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 3;
        room_draw_init_layers(3);
        break;
    case 252:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_252_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_252_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 3;
        room_draw_init_layers(3);
        break;
    case 254:
    case 258:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_add_default_programs;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        if (id == 258) room_draw_layer_count.get_packet_function = room_draw_room_258_set_layer;
        else room_draw_layer_count.get_packet_function = room_draw_room_254_set_layer;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 1;
        room_draw_init_layers(1);
        break;
    case 241:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_241_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_241_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 2;
        room_draw_init_layers(2);
        break;
    case 259:
    case 255:
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_room_255_add_program;
        room_draw_layer_count.get_packet_function = room_draw_room_255_set_layer;
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        room_draw_layer_count.background_function = 0;
        room_draw_layer_count.layer_count = 1;
        room_draw_init_layers(1);
        break;
    default:
        room_draw_init_layers(1);
        room_draw_reset_state();
        room_draw_layer_count.fixed_programs_are_used = 0;
        room_draw_layer_count.layer_0_program_is_added = 1;
        room_draw_layer_count.add_programs_function = room_draw_add_default_programs;
        room_draw_layer_count.transparent_layer_is_used = 0;
        room_draw_layer_count.special_transparent_layer_is_used = 0;
        room_draw_layer_count.get_packet_function = 0;
        room_draw_layer_count.set_strip_layer_function = 0;
        break;
    }
    room_draw_state = saved;
    screen_tile_set_strength(scene_get_noise_data());
}

void room_draw_run_background_hook(void) { if (room_draw_background_function) room_draw_background_function(); }

void room_draw_select_layer(int arg0)
{
    extern unsigned char * room_draw_current_layer;
    extern unsigned char room_draw_state[];
    unsigned char * value0;

    value0 = room_draw_current_layer;
    room_draw_previous_layer = value0;
    room_draw_current_layer = ((room_draw_state + ((unsigned)arg0 * 0xb0)) + 0x30);
}

void room_draw_restore_layer(void) {
    extern int room_draw_current_layer; room_draw_current_layer=((int)room_draw_previous_layer); }

void room_draw_get_layer_texture(quad *p) {
    extern quad *room_draw_current_layer; *p = room_draw_current_layer[2]; }

void room_draw_get_layer_blend(quad *p) {
    extern quad *room_draw_current_layer; *p = room_draw_current_layer[4]; }

void room_draw_set_layer_blend(const Vector *src) {
    extern Vector *room_draw_current_layer; room_draw_current_layer[4]=*src; }

/* Global type and signature provisional. */ void room_draw_set_layer_blend_alpha(char x) { (*(char **)0x1f312e0)[0x44] = x; }

void room_draw_get_layer_rgba(quad *p) {
    extern quad *room_draw_current_layer; *p = room_draw_current_layer[5]; }

void room_draw_set_layer_rgba(const Vector *src) {
    extern Vector *room_draw_current_layer; room_draw_current_layer[5]=*src; }

void room_draw_get_layer_offset_scale(quad *p) {
    extern quad *room_draw_current_layer; *p = room_draw_current_layer[6]; }

void room_draw_set_layer_offset_scale(const Vector *src) {
    extern Vector *room_draw_current_layer; room_draw_current_layer[6]=*src; }

/* Global type and signature provisional. */ void room_draw_set_layer_noise(char x) { (*(char **)0x1f312e0)[1] = x; }

/* Global type and signature provisional. */ void room_draw_set_layer_source(char x) { (*(char **)0x1f312e0)[2] = x; }

/* Signature and global addresses provisional. */  unsigned char room_draw_is_layer_on(void) { return *(unsigned char *)0x1f312f8; }

void room_draw_enable_layers(void) {
    extern unsigned char room_draw_layers_are_requested; room_draw_layers_are_requested = 1; }

void room_draw_disable_layers(void) {
    extern char room_draw_layers_are_on;
    extern char room_draw_layers_are_requested; room_draw_layers_are_on=0; room_draw_layers_are_requested=0; }

/* Signature and global addresses provisional. */  int room_draw_get_room(void) { return *(int *)0x1f312f0; }
