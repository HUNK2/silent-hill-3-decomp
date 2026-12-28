/* map/map_vu_program: 0x001b22f0 to 0x001b3c40. The grouping is likely. */

#include "game/map/map_vu_program.h"
#include "game/graphics/room_draw_programs.h"
#include "game/stage/scene_environment.h"

/* VU program byte offsets are divided by eight for instruction indices.
   The packet must hold the emitted words and a terminating halfword. */
typedef union { int word; short address; } Command;
typedef struct {
    int header;
    short mode;
    union { short value; unsigned char type; } kind;
    int fields[6];
    Command commands[];
} Packet;
typedef struct Node {
    int fields[3];
    struct Node *next;
    void (*callback)(struct Node *, int);
} Node;
typedef struct { Node *entries[16]; } Table;
/* Likely VIF packets containing VU1 MSCAL operations. Assumes a
   16-byte aligned packet with space for commands and a trailing DMA tag.
   Program addresses are byte offsets within the verified upload packet. */
typedef struct {
    int tag,header;
    unsigned short mode,flags;
    unsigned char type,settings[3];
    int data[];
} Packet_1b3290;
#define CALL(addr) ((int)(addr)/8 | 0x14000000)
/* Packet fields and the unused third parameter are inferred from the stores. */
typedef struct { unsigned word[14]; long long payload; } Packet_1b3560;
typedef struct { unsigned code, length; unsigned long long data; } Packet_1b35e0;
/* DMA tag fields and VIF command names follow the observed word layout. */
typedef struct {
    unsigned flags, address, cycle, unpack;
} Tag;
typedef struct {
    float m[4][4];
} Mat __attribute__((aligned(16)));
/* The call setup supplies eight float arguments and a third matrix-helper argument.
   Some arguments are unused by the linked callees. */
typedef struct { float rows[4][4]; } Matrix;
/* Mode and parameter meanings are inferred from the selections. */
typedef struct { char prefix[0x16]; short mode; } Mode;
typedef struct { char prefix[0x10]; int type; } Options;

extern int sceVu0CopyVector(void *, int);
extern void sceVu0CopyMatrix(Mat *, Mat *);
extern void sceVu0CopyMatrix(Mat *, Mat *);
extern void sceVu0UnitMatrix(Mat *);
extern void background_transparent_record_set_ramp(Packet_1b3290 *);
extern int light_count_local_fog(void);
extern int light_fog_affects_unlit_map(int);
extern int light_fog_affects_lit_map(void);
extern Command *room_draw_add_part_programs(int, int, Packet *, Command *);
extern void room_draw_get_layer_texture(void *);
extern void room_draw_get_layer_blend(void *);
extern void room_draw_get_layer_rgba(void *);
extern void room_draw_get_layer_offset_scale(void *);
extern unsigned char map_vu_program_packet[];
extern char VU_00342e80_00000008[];
extern char VU_00342e80_00000120[];
extern char VU_00342e80_00000130[];
extern char VU_00342e80_00000380[];
extern char VU_00342e80_000005d0[];
extern char VU_00342e80_00000800[];
extern char VU_00342e80_00000948[];
extern char VU_00342e80_00000a98[];
extern char VU_00342e80_00000ad0[];
extern char VU_00342e80_00000c38[];
extern char VU_00342e80_00000c70[];
extern char VU_00342e80_00000dd8[];
extern char VU_00342e80_00000f48[];
extern char VU_00342e80_000010b8[];
extern char VU_00342e80_00001228[];
extern char VU_00342e80_00001408[];
extern char VU_00342e80_00001568[];
extern char VU_00342e80_00001590[];
extern char VU_00342e80_000015b8[];
extern char VU_00342e80_00001898[];
extern char VU_00342e80_00001b90[];
extern char VU_00342e80_00001ec8[];
extern char VU_00342e80_00001ef0[];
extern char VU_00342e80_00001f20[];
extern unsigned char map_vu_transparent_program_packet[];
extern char VU_00345560_00000000[];
extern char VU_00345560_00000010[];
extern char VU_00345560_00000278[];
extern char VU_00345560_00000390[];
extern char VU_00345560_000004d8[];
extern char VU_00345560_00000620[];
extern char VU_00345560_00000780[];
extern char VU_00345560_00000a10[];
extern char VU_00345560_00000c58[];
extern unsigned char map_vu_list_builder_table[];
extern signed char map_vu_layer_is_on;
extern int map_vu_spot_light_count;
extern int map_vu_point_light_count;
extern int map_vu_flashlight_is_on;
extern int map_vu_strip_vertex_limit;
extern int map_vu_strip_output_address;
extern int map_vu_strip_second_output_address;
extern int map_vu_selected_batch_type;
extern int map_vu_selected_part_mode;
extern unsigned char map_vu_view_constants[];
extern Mat map_vu_view_constants_alt;
extern unsigned char map_vu_world_clip_matrix[];
extern Mat map_vu_world_clip_matrix_alt;
extern float map_vu_fog_terms;
extern float map_vu_fog_offset;
extern float map_vu_fog_offset_copy;
extern float map_vu_fog_scale;
extern char map_vu_color_limit;
extern float map_vu_color_limit_alt;
extern float map_vu_color_limit_green;
extern float map_vu_color_limit_blue;
extern float map_vu_color_limit_alpha;
extern unsigned char map_vu_gif_constants[];
extern int map_vu_gif_constants_alt;
extern int map_vu_fog_color_tag_format;
extern int map_vu_fog_color_tag_registers;
extern int map_vu_fog_color_tag_registers_high;
extern unsigned long long map_vu_fog_color_setting;
extern unsigned long long map_vu_fog_color_register;
extern int map_vu_single_register_tag;
extern int map_vu_single_register_tag_format;
extern int map_vu_single_register_tag_registers;
extern int map_vu_single_register_tag_registers_high;
extern float map_vu_local_fog_unlit_color_scale;
extern float map_vu_local_fog_unlit_color_scale_green;
extern float map_vu_local_fog_unlit_color_scale_blue;
extern float map_vu_local_fog_unlit_color_scale_alpha;
extern int map_vu_layer_register_tag;
extern int map_vu_layer_register_tag_format;
extern int map_vu_layer_register_tag_registers;
extern int map_vu_layer_register_tag_registers_high;
extern unsigned char map_vu_layer_texture_register[];
extern unsigned char map_vu_layer_blend_register[];
extern unsigned long long map_vu_layer_clamp_setting;
extern unsigned long long map_vu_layer_clamp_register;
extern unsigned char map_vu_layer_rgba[];
extern unsigned char map_vu_layer_offset_scale[];
extern int map_vu_layer_offset_scale_alt;
extern int map_vu_layer_offset_scale_y;
extern int map_vu_layer_offset_scale_z;
extern int map_vu_layer_offset_scale_w;
extern int map_vu_clamp_tag;
extern int map_vu_clamp_tag_format;
extern int map_vu_clamp_tag_registers;
extern int map_vu_clamp_tag_registers_high;
extern unsigned long long map_vu_clamp_setting;
extern unsigned long long map_vu_clamp_register;

void map_vu_save_layer_flag(void)
{
    int result0;

    result0 = room_draw_is_layer_on();
    map_vu_layer_is_on = result0;
}

void map_vu_set_light_counts(int arg0, int arg1, int arg2)
{
    map_vu_spot_light_count = arg0;
    map_vu_point_light_count = arg1;
    map_vu_flashlight_is_on = arg2;
    map_vu_save_layer_flag();
}

void map_vu_list_lit(Packet *packet)
{
    int i;
    Command *p = packet->commands;
    p++->address = (int)VU_00342e80_00000120 / 8;
    for (i = 0; i < map_vu_point_light_count; ++i)
        p++->address = (int)VU_00342e80_000015b8 / 8;
    for (i = 0; i < map_vu_spot_light_count; ++i)
        p++->address = (int)VU_00342e80_00001898 / 8;
    if (map_vu_flashlight_is_on)
        p++->address = (int)VU_00342e80_00001898 / 8;
    switch (packet->mode) {
    case 0: case 6: default:
        p++->word = map_vu_entry_lit();
        p = room_draw_add_part_programs(packet->kind.value, packet->mode, packet, p);
        break;
    case 1: case 3:
        p++->word = map_vu_entry_lit_fixed_alpha();
        break;
    }
    p->address = 0;
}

void map_vu_list_lit_view_alpha(Packet *packet)
{
    int i;
    Command *p = packet->commands;
    if (packet->kind.type == 9)
        p++->address = (int)VU_00342e80_00000130 / 8;
    else if (packet->kind.type == 10)
        p++->address = (int)VU_00342e80_00000380 / 8;
    else
        p++->address = (int)VU_00342e80_00000120 / 8;
    for (i = 0; i < map_vu_point_light_count; ++i)
        p++->address = (int)VU_00342e80_000015b8 / 8;
    for (i = 0; i < map_vu_spot_light_count; ++i)
        p++->address = (int)VU_00342e80_00001898 / 8;
    if (map_vu_flashlight_is_on)
        p++->address = (int)VU_00342e80_00001898 / 8;
    p->word = (int)VU_00342e80_00001228 / 8;
    p = room_draw_add_part_programs(packet->kind.value, packet->mode, packet, p + 1);
    p->address = 0;
}

void map_vu_list_lit_fog(Packet *packet)
{
    int other=0;
    Command *p=packet->commands;
    int i;
    if(packet->kind.type==9) p++->address=(int)VU_00342e80_00000130/8;
    else if(packet->kind.type==10){
        p++->address=(int)VU_00342e80_00000380/8;
        other=1;
    }
    for(i=0;i<map_vu_point_light_count;i++) p++->address=(int)VU_00342e80_000015b8/8;
    for(i=0;i<map_vu_spot_light_count;i++) p++->address=(int)VU_00342e80_00001898/8;
    if(map_vu_flashlight_is_on) p++->address=(int)VU_00342e80_00001898/8;
    if(light_count_local_fog() && light_fog_affects_lit_map()) p++->word=(int)VU_00342e80_000005d0/8;
    switch(packet->mode){
    case 0: case 6: default:
        if(!other) p++->word=map_vu_entry_baked_light();
        else p++->word=(int)VU_00342e80_00000a98/8;
        p=room_draw_add_part_programs(packet->kind.value,packet->mode,packet,p);
        break;
    case 1: case 3:
        if(!other) p++->word=map_vu_entry_baked_fixed_alpha();
        else p++->word=(int)VU_00342e80_00000c38/8;
        break;
    }
    p->address=0;
}

void map_vu_list_unlit(Packet *packet)
{
    Command *p = packet->commands;
    if (packet->kind.type == 9)
        p++->address = (int)VU_00342e80_00000130 / 8;
    else if (packet->kind.type == 10)
        p++->address = (int)VU_00342e80_00000380 / 8;
    else
        p++->address = (int)VU_00342e80_00000120 / 8;
    if (light_count_local_fog() && light_fog_affects_unlit_map(packet->mode)) {
        p[0].word = (int)VU_00342e80_000005d0 / 8;
        p[1].word = (int)VU_00342e80_000010b8 / 8;
        p += 2;
    } else if (packet->mode == 1 || packet->mode == 3 || packet->mode == 8) {
        p++->word = (int)VU_00342e80_00000f48 / 8;
    } else {
        p++->word = map_vu_entry_unlit();
    }
    p = room_draw_add_part_programs(packet->kind.value, packet->mode, packet, p);
    p->address = 0;
}

void map_vu_list_lit_highlight(Packet *packet)
{
    Command *p=packet->commands;
    int i;
    if(packet->kind.type==9) p++->address=(int)VU_00342e80_00000130/8;
    else if(packet->kind.type==10) p++->address=(int)VU_00342e80_00000380/8;
    else p++->address=(int)VU_00342e80_00000120/8;
    for(i=0;i<map_vu_point_light_count;i++) p++->address=(int)VU_00342e80_000015b8/8;
    for(i=0;i<map_vu_spot_light_count;i++) p++->address=(int)VU_00342e80_00001898/8;
    if(map_vu_flashlight_is_on) p++->address=(int)VU_00342e80_00001898/8;
    switch(packet->mode){
    case 0: case 6: default:
        p++->word=(int)VU_00342e80_00001568/8;
        p->word=map_vu_entry_lit();
        break;
    case 1: case 3:
        p++->word=(int)VU_00342e80_00001590/8;
        p->word=map_vu_entry_lit_fixed_alpha();
        break;
    }
    p++;
    if(map_vu_flashlight_is_on+map_vu_spot_light_count) p++->word=(int)VU_00342e80_00001b90/8;
    p->address=0;
}

void map_vu_list_lit_bump(Packet *packet)
{
    Command *p = packet->commands;
    int last;
    int i;

    if (packet->kind.type == 9) {
        p++->address = (int)VU_00342e80_00000130 / 8;
        last = map_vu_entry_baked_light();
    } else if (packet->kind.type == 10) {
        p++->address = (int)VU_00342e80_00000380 / 8;
        last = (int)VU_00342e80_00000a98 / 8;
    } else {
        p++->address = (int)VU_00342e80_00000120 / 8;
        last = map_vu_entry_lit();
    }
    for (i = 0; i < map_vu_point_light_count; ++i)
        p++->address = (int)VU_00342e80_000015b8 / 8;
    for (i = 0; i < map_vu_spot_light_count; ++i)
        p++->address = (int)VU_00342e80_00001898 / 8;
    if (map_vu_flashlight_is_on || map_vu_spot_light_count)
        p++->address = (int)VU_00342e80_00001898 / 8;
    p[0].word = (int)VU_00342e80_00001ec8 / 8;
    p[1].word = last;
    p += 2;
    if (map_vu_flashlight_is_on)
        p++->word = (int)VU_00342e80_00001ef0 / 8;
    p->address = 0;
}

void map_vu_list_lit_bump_highlight(Packet *packet)
{
    Command *p = packet->commands;
    int last;
    int i;

    if (packet->kind.type == 9) {
        p++->address = (int)VU_00342e80_00000130 / 8;
        last = map_vu_entry_baked_light();
    } else if (packet->kind.type == 10) {
        p++->address = (int)VU_00342e80_00000380 / 8;
        last = (int)VU_00342e80_00000a98 / 8;
    } else {
        p++->address = (int)VU_00342e80_00000120 / 8;
        last = map_vu_entry_lit();
    }
    for (i = 0; i < map_vu_point_light_count; ++i)
        p++->address = (int)VU_00342e80_000015b8 / 8;
    for (i = 0; i < map_vu_spot_light_count; ++i)
        p++->address = (int)VU_00342e80_00001898 / 8;
    if (map_vu_flashlight_is_on)
        p++->address = (int)VU_00342e80_00001898 / 8;
    p[0].word = (int)VU_00342e80_00001ec8 / 8;
    p[1].word = last;
    p += 2;
    if (map_vu_flashlight_is_on || map_vu_spot_light_count) {
        p[0].word = (int)VU_00342e80_00001b90 / 8;
        p[1].word = (int)VU_00342e80_00001f20 / 8;
        p += 2;
    }
    p->address = 0;
}

void * map_vu_get_program(void)
{
    return map_vu_program_packet;
}

/* Signature provisional. */ int map_vu_entry_stop(void) { return 0; }

 int map_vu_entry_material(void) { return (int)VU_00342e80_00000008 / 8; }

 int map_vu_entry_lit_fixed_alpha(void) { return (int)VU_00342e80_00000948 / 8; }

 int map_vu_entry_unlit(void) { return (int)VU_00342e80_00000dd8 / 8; }

 int map_vu_entry_lit(void) { return (int)VU_00342e80_00000800 / 8; }

 int map_vu_entry_baked_light(void) { return (int)VU_00342e80_00000ad0 / 8; }

 int map_vu_entry_baked_fixed_alpha(void) { return (int)VU_00342e80_00000c70 / 8; }

 int map_vu_entry_node(void) { return (int)VU_00342e80_00001408 / 8; }

void map_vu_build_lists(void *input)
{
    int i = 0;
    Table *table = input;
    int offset = 0;
    do {
        Node *node = ((Table *)((unsigned char *)table + offset))->entries[0];
        if (node == 0)
            break;
        while (node != 0) {
            node->callback(node, 0);
            node = node->next;
        }
        ++i;
        offset += sizeof(Node *);
    } while (i < 16);
}

void map_vu_set_list_builder(unsigned char * object0)
{
    unsigned char value0;
    short value1;
    int value2;

    value0 = *(object0 + 6);
    value1 = *(short *)(object0 + 4);
    value2 = *(int *)((((unsigned)value1 * 4) + (map_vu_list_builder_table + ((unsigned)value0 * 0x28))));
    *(int *)(object0 + 16) = value2;
}

void * map_vu_get_transparent_program(void)
{
    return map_vu_transparent_program_packet;
}

 int map_vu_entry_transparent_matrices(void) { return (int)VU_00345560_00000620 / 8; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void map_vu_get_transparent_offsets(int arg0,int arg1,int *arg2,int *arg3)
{
    if (((arg1 == 2) || (arg0 == 6)) || (arg0 == 5)) {
        *arg2 = 0x8c;
        *arg3 = 200;
    }
    else {
        *arg2 = 0xaa;
        *arg3 = 0;
    }
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */

int map_vu_get_transparent_strip_limit(int arg0,int arg1)
{
    int iVar1;

    if ((((arg1 & 0xffU) == 2) || (arg0 == 6)) || (arg0 == 5)) {
        iVar1 = 0x12;
    }
    else {
        iVar1 = 0x1c;
    }
    return iVar1;
}

void map_vu_list_transparent(void *arg, int unused2)
{
    Packet_1b3290 *packet=(Packet_1b3290 *)arg;
    int *p=packet->data;
    int *start=p;
    int first,last,i,n;
    switch(packet->type){
    case 10: case 0: default:
        first=CALL(VU_00345560_00000000);
        last=CALL(VU_00345560_00000278);
        break;
    case 8:
        first=CALL(VU_00345560_00000000);
        last=CALL(VU_00345560_000004d8);
        break;
    case 9:
        first=CALL(VU_00345560_00000010);
        last=CALL(VU_00345560_00000390);
        break;
    }
    *p++=first;
    for(i=0;i<map_vu_point_light_count;i++) *p++=CALL(VU_00345560_00000a10);
    for(i=0;i<map_vu_spot_light_count;i++) *p++=CALL(VU_00345560_00000780);
    if(map_vu_flashlight_is_on) *p++=CALL(VU_00345560_00000780);
    *p++=last;
    if(map_vu_spot_light_count||map_vu_flashlight_is_on){
        if(packet->type==2 || packet->mode==6){
            *p++=CALL(VU_00345560_00000c58);
            background_transparent_record_set_ramp(packet);
        }
    }
    *p=0x10000000;
    n=((p-start)>>2)+1;
    packet->tag=n|0x10000000;
    ((__int128 *)packet->data)[n]=0;
    packet->data[n*4]=0x70000000;
    p++;
    while(p<packet->data+n*4) *p++=0;
}

void map_vu_write_group_link(Packet_1b3560 **cursor, unsigned address, unsigned reserved, unsigned short count)
{
    Packet_1b3560 *packet = *cursor;
    packet->word[0] = 0x20000000;
    packet->word[1] = address;
    packet->word[2] = count | 0x07000000u;
    packet->word[3] = 0;
    packet->word[4] = 0x10000002;
    packet->word[5] = 0;
    packet->word[6] = 0x11000000;
    packet->word[7] = 0x50000002;
    packet->word[11] = 0;
    packet->word[10] = 14;
    packet->word[9] = 0x10000000;
    packet->word[8] = 0x8001;
    packet->payload = 15;
    *cursor = packet + 1;
}

void map_vu_write_end_tag(Packet_1b35e0 **out) { Packet_1b35e0 *p=*out; p->code=0x70000000; p->length=0; p->data=0; *out=++p; }

void map_vu_write_program_upload(unsigned **cursor)
{
    unsigned *p = *cursor;
    unsigned address = (unsigned)map_vu_get_program();

    p[0] = 0x50000000;
    p[1] = address;
    p[2] = 0x03000000;
    p[3] = 0x02000000;
    p[4] = 0x10000000;
    p[5] = 0;
    p[6] = 0x04000000;
    p[7] = map_vu_entry_stop() | 0x14000000u;
    *cursor = p + 8;
}

void map_vu_write_matrices(Tag **cursor)
{
    Tag *tag = *cursor;
    tag->flags = 0x30000000u | 0xa;
    tag->address = (unsigned)map_vu_get_matrices() & 0x7fffffffu;
    tag->cycle = 0;
    tag->unpack = 0;
    tag->cycle = 0x01000101;
    tag->unpack = 0x6c0a0004;
    *cursor = tag + 1;
}

void map_vu_write_constants(Tag **cursor)
{
    Tag *tag = *cursor;
    tag->flags = 0x30000000u | 0xc;
    tag->address = (unsigned)map_vu_get_constants() & 0x7fffffffu;
    tag->cycle = 0;
    tag->unpack = 0;
    tag->cycle = 0x01000101;
    tag->unpack = 0x6c0c0049;
    *cursor = tag + 1;
}

void * map_vu_get_matrices(void)
{
    return map_vu_view_constants;
}

void * map_vu_get_constants(void)
{
    return map_vu_gif_constants;
}

 int map_vu_set_color_limit(char *x) { return sceVu0CopyVector(&map_vu_color_limit, (int)x); }

void map_vu_set_fog_terms(float arg0, float arg1, float arg2, float arg3, float unused5, float unused6, float unused7, float unused8)
{
    map_vu_fog_scale = (arg0 * arg1 * (arg3 - arg2)) / (arg0 - arg1);
    map_vu_fog_offset = map_vu_fog_offset_copy = (arg0 * arg2 - arg1 * arg3) / (arg0 - arg1);
    map_vu_fog_terms = map_vu_fog_scale;
}

 int map_vu_get_node_entry(void) { return map_vu_entry_node(); }

void map_vu_init(void) {
    Mat b;
    Mat a;
    sceVu0UnitMatrix(&a);
    a.m[0][0] = 0.0f;
    a.m[1][1] = 0.0f;
    a.m[2][2] = 0.0f;
    a.m[3][3] = 0.0f;
    sceVu0UnitMatrix(&b);
    sceVu0CopyMatrix(&map_vu_view_constants_alt, &b);
    sceVu0CopyMatrix(&map_vu_world_clip_matrix_alt, &b);
    map_vu_color_limit_alt = 160.0f;
    map_vu_color_limit_green = 160.0f;
    map_vu_color_limit_blue = 160.0f;
    map_vu_color_limit_alpha = 250.0f;
    map_vu_fog_color_tag_registers_high = 0;
    map_vu_fog_color_tag_registers = 14;
    map_vu_fog_color_tag_format = 0x10000000;
    map_vu_gif_constants_alt = 0x8001;
    map_vu_fog_color_setting = 0;
    map_vu_fog_color_register = 0x3D;
    map_vu_single_register_tag_registers_high = 0;
    map_vu_single_register_tag_registers = 14;
    map_vu_single_register_tag_format = 0x10000000;
    map_vu_single_register_tag = 0x8001;
    map_vu_local_fog_unlit_color_scale = 8.0f;
    map_vu_local_fog_unlit_color_scale_green = 5.0f;
    map_vu_local_fog_unlit_color_scale_blue = 3.0f;
    map_vu_local_fog_unlit_color_scale_alpha = 127.0f;
    map_vu_layer_register_tag = 0x8003;
    map_vu_layer_register_tag_registers_high = 0;
    map_vu_layer_register_tag_registers = 14;
    map_vu_layer_register_tag_format = 0x10000000;
    map_vu_layer_clamp_register = 8;
    map_vu_layer_clamp_setting = 0x7F0007FF;
    map_vu_clamp_setting = 5;
    map_vu_clamp_register = 8;
    map_vu_clamp_tag_registers_high = 0;
    map_vu_clamp_tag_registers = 14;
    map_vu_clamp_tag_format = 0x10000000;
    map_vu_clamp_tag = 0x8001;
    map_vu_layer_offset_scale_z = 4;
    map_vu_layer_offset_scale_y = 0;
    map_vu_layer_offset_scale_alt = 0;
    map_vu_layer_offset_scale_w = 0;
}

void map_vu_load_layer_constants(void)
{
    room_draw_get_layer_texture(map_vu_layer_texture_register);
    room_draw_get_layer_blend(map_vu_layer_blend_register);
    room_draw_get_layer_rgba(map_vu_layer_rgba);
    room_draw_get_layer_offset_scale(map_vu_layer_offset_scale);
}

void map_vu_set_matrices(char *arg0, char *arg1, const void *unused3)
{
    sceVu0CopyMatrix((Mat *)map_vu_view_constants, (Mat *)arg0);
    sceVu0CopyMatrix((Mat *)map_vu_world_clip_matrix, (Mat *)arg1);
}

void map_vu_update_view(const Matrix *first, const Matrix *second, const Matrix *third)
{
    map_vu_set_fog_terms(scene_get_fog_far(), scene_get_fog_near(), scene_get_fog_amount_min(), scene_get_fog_amount_max(),
                  scene_get_fog_far(), scene_get_fog_near(), scene_get_fog_amount_min(), scene_get_fog_amount_max());
    map_vu_load_layer_constants();
    map_vu_set_matrices((void *)first, (void *)second, third);
}

int map_vu_select_strip_layout(Mode *m, Options *options)
{
    map_vu_selected_batch_type = options->type;
    map_vu_selected_part_mode = m->mode;
    switch (m->mode) {
    case 2: case 4:
        map_vu_strip_vertex_limit = 0x22;
        map_vu_strip_output_address = 0xd9;
        map_vu_strip_second_output_address = 0x146;
        break;
    case 6:
        map_vu_strip_vertex_limit = 0x2e;
        map_vu_strip_output_address = 0x96;
        map_vu_strip_second_output_address = 0x127;
        break;
    default:
        if (options->type == 2) {
            map_vu_strip_vertex_limit = 0x2e;
            map_vu_strip_output_address = 0x96;
            map_vu_strip_second_output_address = 0x127;
        } else {
            map_vu_strip_vertex_limit = 0x46;
            map_vu_strip_output_address = 0xe5;
            map_vu_strip_second_output_address = 5;
        }
        break;
    }
    return 1;
}

/* Signature and global addresses provisional. */ int map_vu_get_strip_limit(void) { return *(int *)0x1e543c0; }

/* Signature and global addresses provisional. */ int map_vu_get_strip_output_start(void) { return *(int *)0x1e543c4; }

/* Signature and global addresses provisional. */ int map_vu_get_strip_output_second(void) { return *(int *)0x1e543c8; }
