/* combat/battle_attack_queue: 0x001de680 to 0x001e0cb0. The grouping is well supported. */

#include "character.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/combat/player_weapon.h"
#include "game/effect/hit_impact_effect.h"
#include "game/effect/muzzle_flash.h"
#include "game/enemy/enemy_ded1.h"
#include "game/enemy/enemy_manager.h"
#include "game/inventory/inventory.h"

typedef struct Rule Rule;
typedef struct ShortSlot ShortSlot;

typedef struct Result Result;

typedef struct {
    float first, second;
    char fields[16];
} ScalePair;
typedef struct {
    char prefix[0x1a8];
    float scale;
} Common;
typedef struct {
    char prefix[0x32];
    unsigned char index;
    char fields[5];
    Common *common;
} Descriptor;
typedef __int128 VectorView;
typedef struct {
    char before_id[8];
    int id;
    unsigned short kind;
    VectorView row[4];
} Data;
struct Result {
    Data *actor;
    int mode;
    int id;
    __int128 position;
    __int128 row[4];
    char reserved60[0xf0];
    __int128 hit_position;
    __int128 hit_direction;
    unsigned short hit_attack;
    unsigned short hit_type;
    char dead_seconds[4];
    float damage_amount;
    float hit_force;
    char before_flags[4];
    signed char attack_hit_states[4];
    short hit_state;
    unsigned short hit_count;
    char before_actor[12];
    Character *attacker;
    char reserved19c[0x10];
    float damage_taken_scale;
    char reserved1b0[0x17];
    unsigned char code;
};
typedef struct {
    int type;
    short unknown;
    unsigned short key;
    char pad[8];
    VectorView position;
    VectorView direction;
} BankEntry;
/* Two banks of 50 entries. The selector names the bank being written. */
typedef struct {
    char has_entries;
    signed char write_bank;
    char pad[0x3e];
    BankEntry entries[2][50];
} BankTable;
typedef struct {
    char pad0[0x14];
    unsigned char start_frame;
    unsigned char end_frame;
    char pad16[2];
} Table;
typedef struct {
    char *base;
    short pad4;
    unsigned short idx;
    int off;
} Obj;
/* Provisional geometry and event fields. The mode-1 frame call may
   ignore an additional argument forwarded in a2 by other callers. */
typedef unsigned short U;
typedef union { __int128 q; float f[4]; } V;
/* Provisional object header and action callback parameters. */

typedef struct { Character *actor; U flags,id; short group; V start,end; } State;
typedef struct { U test_kind,attack_key; Character *owner; V start,end; } Event;
struct Rule {
    unsigned short index;
    unsigned short type;
    float damage;
    char reserved08[0x4];
    float ray_near_distance;
    float ray_far_distance;
    unsigned char start_frame;
    unsigned char end_frame;
    unsigned char other[2];
};
typedef union Vector_1dee60 {
    __int128 packed;
    float lane[4];
} Vector_1dee60;
typedef struct Input {
    Character *object;
    short unused;
    unsigned short key;
    int flag;
    int padding;
    Vector_1dee60 start, end;
} Input;
typedef struct ByteSlot { unsigned char value; char gap[23]; } ByteSlot;
typedef struct FloatSlot { float value; char gap[20]; } FloatSlot;
struct ShortSlot {
    unsigned short key;
    char other[22];
};
typedef union Request {
    __int128 alignment;
    struct {
        unsigned short kind, key;
        Character *object;
    } fields;
} Request;
typedef struct Input_1df470 {
    Character *object;
    short unknown;
    unsigned short key;
    int flag;
} Input_1df470;
typedef struct Request_1df470 {
    unsigned short test_kind, attack_key;
    Character *owner;
    Vector_1dee60 start, end;
    char reserved[32];
} Request_1df470;
typedef struct {
    int mode;
    char gap[2];
    unsigned short index;
    short code;
    char pad[6];
    VectorView first, second;
} Item;
typedef struct {
    unsigned short test_kind;
    short attack_key;
    int owner;
    char pad[8];
    VectorView first, second, third, fourth;
} Record;
typedef struct {
    char prefix[6];
    unsigned short index;
    short code;
    char pad[6];
    VectorView first, second;
} Item_1dfe00;
typedef struct {
    int mode;
    unsigned short kind, flags;
    int data;
    char reserved[36];
} Entry_1dfe70;
typedef struct { __int128 vector; } Vector_1dfff0;
typedef struct { char unknown[16]; Vector_1dfff0 position, direction; } Entry_1dfff0;
typedef struct { Entry_1dfff0 entries[50]; } Bank;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: battle_attack_clear @ 0x001e00e0 (36 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 2601b2a70823db2412c4a7ebeea917ba52494bdaa34373c42a635ad4ad373fdb
 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef unsigned char byte;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef __int128 Quadword;

typedef struct {
    char before_mode[8];
    union { int word; signed char byte; short half; } mode;
    VectorView position, direction;
    unsigned short hit;
    unsigned short packed;
    unsigned char code;
    Character *actor;
} Slot;
typedef struct {
    char before_mode[8];
    volatile union { int word; signed char byte; short half; } mode;
    VectorView position, direction;
    volatile unsigned short hit;
    unsigned short packed;
    unsigned char code;
    Character *actor;
} Slot_1e0380;

typedef struct {
    char before_mode[8];
    volatile int mode;
    VectorView position;
    char before_data[0x18];
    Data *data;
} Slot_1e05e0;
typedef void (*Callback)(void *);
typedef struct {
    unsigned short unk0;
    unsigned short idx;
    char pad[0x14];
} TableEntry;
typedef struct {
    int active;
    unsigned short unk4;
    unsigned short type;
    char pad[0x28];
} Slot_1e07d0;
typedef struct {
    char pad[0x40];
    Slot_1e07d0 slots[49];
} Group;

extern void debug_printf(const char *, ...);
extern void sceVu0ApplyMatrix(Vector_1dee60 *, const Vector_1dee60 *, const Vector_1dee60 *);
extern int sound_se_play_at(int,void *,int,int,float,float);
extern void result_add_hit_score(unsigned int, int);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern void math_matrix_rotate_x(Vector_1dee60 *, const Vector_1dee60 *, float);
extern void math_matrix_rotate_y(Vector_1dee60 *, const Vector_1dee60 *, float);
extern void math_matrix_rotate_z(Vector_1dee60 *, const Vector_1dee60 *, float);
extern float math_random_float(void);
extern int memory_clear(void *, int);
extern void *collision_attack_queue_add(const void *);
extern void *collision_attack_get_next_hit(const void *, const void *);
extern void player_weapon_get_point(void *, void *, int);
extern unsigned short character_get_animation_frame(Character *);
extern unsigned short character_get_slot_animation_frame(Character *, int);
static void battle_get_hit_damage(float *width, float *height, const Result *effect, const Descriptor *descriptor);
extern void battle_get_last_attack_segment(int type, unsigned short key, const VectorView *position, const VectorView *direction, VectorView *out_position, VectorView *out_direction);
extern void battle_attack_step_sweep(Input *input);
extern void battle_attack_step_single_hit(Input *input);
extern void battle_attack_step_shot(Input_1df470 *input);
extern void *battle_attack_step_directed(const Item *item);
extern int battle_attack_queue_push_directed(const void *desc, const Vector_1dfff0 *position, const Vector_1dfff0 *direction, unsigned short options);
extern int battle_queue_attack_directed(char *mode, const Vector_1dfff0 *position, const Vector_1dfff0 *direction, unsigned short options);
extern void battle_get_muzzle_ray(Character *object, unsigned short unused2, Vector_1dee60 *position, Vector_1dee60 *direction);
extern void one_get_attack_ray(void *, void *, Character *, int);
extern void smb_get_attack_ray(void *, void *, Character *, int);
extern void aid_get_attack_source(void *, void *, Character *, int);
extern void effect_add_gunshot_light(void *,void *,int);
extern void effect_add_fading_gunshot_light(Vector_1dee60 *, Vector_1dee60 *, float);
extern void ckn_get_attack_origin(void *, void *, Character *, int);
extern void nse_get_attack_point(void *, void *, Character *, int);
extern void deb_get_attack_source(void *, void *, Character *, int);
extern void apb_get_attack_source(void *, void *, Character *, int);
extern void fly_get_attack_ray(void *, void *, Character *, int);
extern void ap2_get_attack_source(void *, void *, Character *, int);
extern void hpb_get_attack_ray(void *, void *, Character *, int);
extern void shb_get_attack_ray(void *, void *, Character *, int);
extern void bhr_get_attack_ray(void *, void *, Character *, int);
extern void lie_get_attack_origin(void *, void *, Character *, int);
extern void lix_get_attack_origin(void *, void *, Character *, int);
extern const char battle_queue_empty_text[];
extern Callback battle_attack_step_table[];
extern ScalePair battle_attack_damage[];
extern FloatSlot battle_attack_ray_near_distance[];
extern FloatSlot battle_attack_ray_far_distance[];
extern ByteSlot battle_attack_start_frame[];
extern ByteSlot battle_attack_end_frame[];
extern signed char battle_attack_movement_is_allowed[];
extern Character *player_character;
extern int player_seconds_since_attack_hit;
extern float player_weapon_beam_extension;
extern short player_weapon_loaded_rounds;
extern short player_weapon_loaded_rounds;
extern unsigned char player_weapon_type;
extern unsigned char player_weapon_type;
extern unsigned char player_is_damage_immune;
extern Vector_1dee60 battle_spread_shot_initial_angles;
extern Vector_1dee60 battle_spread_shot_direction;
extern Vector_1dee60 battle_spread_shot_origin;
extern volatile signed char battle_attack_queue_write_bank;
extern signed char battle_attack_queue_write_bank_alt;
extern signed char battle_shot_count;
extern unsigned char battle_stage_attack_id;
extern unsigned char battle_stage_attack_id;
extern Quadword battle_stage_attack_position;
extern unsigned char battle_stage_attack_position_alt[];
extern Quadword battle_stage_attack_direction;
extern unsigned char battle_stage_attack_direction_alt[];
extern float battle_dealt_damage;
extern int battle_attack_queue_free_count;
extern int battle_attack_queue_free_count;
extern Entry_1dfe70 battle_attack_queue_entries[][50];
extern Rule battle_attack_table[];

void battle_play_attack_effects(int unused,void *a,void *b,unsigned short type)
{
    int mode,id;
    float gain;
    switch(type){
    case 1: case 2: case 0x91: case 0xbd: mode=0; break;
    case 4: mode=2; break;
    case 6: case 0x4b: case 0xbf: mode=4; break;
    }
    switch(type){
    case 6: case 0x4b:
        muzzle_flash_request(a,b,mode);
        player_weapon_start_muzzle_flash();
        break;
    case 1: case 2: case 4:
        muzzle_flash_request(a,b,mode);
        effect_add_gunshot_light(a,b,mode);
        break;
    case 0x25: case 0x27:
        hit_impact_request(a,b,0);
        effect_add_gunshot_light(a,b,0);
        break;
    case 0x91: case 0xbd: case 0xbf:
        muzzle_flash_request(a,b,mode);
        break;
    }
    gain=1.0f;
    id=0;
    switch(type){
    case 1: case 2: id=0x2b14; break;
    case 3: case 0x48: id=0x2b15; gain=0.5f; break;
    case 4: id=0x2b28; break;
    case 5: id=0x2b29; gain=0.5f; break;
    case 6: case 0x4b: id=0x2b3f; break;
    case 7: case 0x4a: id=0x2b40; gain=0.5f; break;
    case 0x46: case 0x47: id=0x2b36; break;
    case 0x49: case 0x4c: id=0x2b37; break;
    }
    if(id){
        switch(id){
        case 0x2b14: case 0x2b28: case 0x2b3f:
            enemy_play_heard_sound(id,a,0,gain);
            break;
        default:
            sound_se_play_at(id,a,0,0,gain,10000.0f);
            break;
        }
    }
}

static void battle_get_hit_damage(float *width, float *height, const Result *effect, const Descriptor *descriptor)
{
    *width = battle_attack_damage[descriptor->index].first;
    *height = battle_attack_damage[descriptor->index].second;
    if (descriptor->common) {
        *width *= descriptor->common->scale;
        *height *= descriptor->common->scale;
    }
    {
        float factor = effect->damage_taken_scale;
        float current;
        current = *(const volatile float *)width;
        *width = current * factor;
    }
    if (effect->hit_type == 2) {
        int i;
        for (i = 0; i < effect->hit_count; ++i) {
            *width *= 0.5f;
            *height *= 0.5f;
        }
    }
}

void battle_get_last_attack_segment(int type, unsigned short key, const VectorView *position,
                  const VectorView *direction, VectorView *out_position, VectorView *out_direction)
{
    extern BankTable battle_attack_queue;
    int i;

    for (i = 0; i < 50; i++) {
        if (battle_attack_queue.entries[1 - battle_attack_queue.write_bank][i].type == type &&
            battle_attack_queue.entries[1 - battle_attack_queue.write_bank][i].key == key) {
            sh3_transfer_quad(&battle_attack_queue.entries[1 - battle_attack_queue.write_bank][i].position, out_position);
            sh3_transfer_quad(&battle_attack_queue.entries[1 - battle_attack_queue.write_bank][i].direction, out_direction);
            return;
        }
    }
    sh3_transfer_quad(position, out_position);
    sh3_transfer_quad(direction, out_direction);
}

void battle_attack_step_reload(Obj *o) {
    extern Table battle_attack_table_alt[];
    unsigned short r;

    r = character_get_slot_animation_frame((Character *)o->base, 1);
    if (r >= battle_attack_table_alt[o->idx].start_frame && r <= battle_attack_table_alt[o->idx].end_frame && (unsigned char)o->base[o->off + 0x184] == 0) {
        inventory_reload_weapon(player_weapon_get_item_id(player_weapon_type));
        player_weapon_loaded_rounds = inventory_get_reserve_ammo();
        battle_play_attack_effects((int)o->base, o->base + 0x90, 0, o->idx);
        o->base[o->off + 0x184] = 2;
    }
}

void battle_attack_step_segment(State *s)
{
    V pos,dir;
    struct { Event event; V start, end; } work;
    U frame,low,high;
    if(s->actor->kind==256) frame=character_get_slot_animation_frame(s->actor,1);
    else frame=character_get_animation_frame(s->actor);
    low=battle_attack_table[s->id].start_frame;
    high=battle_attack_table[s->id].end_frame;
    battle_get_attack_ray(s->actor,s->id,&pos,&dir);
    work.end.f[0] = pos.f[0] + dir.f[0] * battle_attack_table[s->id].ray_far_distance;
    work.end.f[1] = pos.f[1] + dir.f[1] * battle_attack_table[s->id].ray_far_distance;
    work.end.f[2] = pos.f[2] + dir.f[2] * battle_attack_table[s->id].ray_far_distance;
    work.start.f[0] = pos.f[0] + dir.f[0] * battle_attack_table[s->id].ray_near_distance;
    work.start.f[1] = pos.f[1] + dir.f[1] * battle_attack_table[s->id].ray_near_distance;
    work.start.f[2] = pos.f[2] + dir.f[2] * battle_attack_table[s->id].ray_near_distance;
    work.event.start.f[3] = work.event.end.f[3] = work.start.f[3] = work.end.f[3] = 1.0f;
    if(frame>=low && frame<=high) {
        battle_get_last_attack_segment((int)s->actor,s->id,(__int128 *)&work.start,(__int128 *)&work.end,(__int128 *)&work.event.start,(__int128 *)&work.event.end);
        work.event.attack_key=(s->group<<8)+(short)s->id;
        work.event.test_kind=battle_attack_table[s->id].type;
        work.event.owner=s->actor;
        collision_attack_queue_add(&work.event);
    }
    sh3_copy_quad(&s->start, &work.start);
    sh3_copy_quad(&s->end, &work.end);
}

/* Current animation frame of the object; special objects have their own table. */
static inline unsigned short currentFrame(Character *object)
{
    if (object->kind == 0x100)
        return character_get_slot_animation_frame(object, 1);
    return character_get_animation_frame(object);
}
static inline void addScaled(Vector_1dee60 *out, const Vector_1dee60 *base, const Vector_1dee60 *direction, float distance)
{
    out->lane[0] = base->lane[0] + direction->lane[0] * distance;
    out->lane[1] = base->lane[1] + direction->lane[1] * distance;
    out->lane[2] = base->lane[2] + direction->lane[2] * distance;
}
void battle_attack_step_sweep(Input *input)
{
    extern ShortSlot battle_attack_type[];
    Vector_1dee60 position, delta;
    Request request;
    Vector_1dee60 previous_start, previous_end, start, end;
    Vector_1dee60 *start_vector;
    unsigned short current, lower, upper, key;
    float factor, x, y, z, product;

    if (input->object->kind == 0x100)
        current = character_get_slot_animation_frame(input->object, 1);
    else
        current = character_get_animation_frame(input->object);
    key = input->key;
    lower = battle_attack_start_frame[key].value;
    upper = battle_attack_end_frame[key].value;
    battle_get_attack_ray(input->object, key, &position, &delta);

    if (input->object->kind == 0x100 && player_weapon_type == 9) {
        addScaled(&end, &position, &delta, 500.0f * (.8f * player_weapon_beam_extension));
    } else {
        product = delta.lane[0] * battle_attack_ray_far_distance[input->key].value;
        end.lane[0] = position.lane[0] + product;
        product = delta.lane[1] * battle_attack_ray_far_distance[input->key].value;
        end.lane[1] = position.lane[1] + product;
        product = delta.lane[2] * battle_attack_ray_far_distance[input->key].value;
        end.lane[2] = position.lane[2] + product;
    }

    product = delta.lane[0] * battle_attack_ray_near_distance[input->key].value;
    (start_vector = &start)->lane[0] = position.lane[0] + product;
    product = delta.lane[1] * battle_attack_ray_near_distance[input->key].value;
    start.lane[1] = position.lane[1] + product;
    product = delta.lane[2] * battle_attack_ray_near_distance[input->key].value;
    start.lane[2] = position.lane[2] + product;

    end.lane[3] = 1.0f;
    start.lane[3] = 1.0f;
    previous_end.lane[3] = 1.0f;
    previous_start.lane[3] = 1.0f;

    if (current >= lower && current <= upper) {
        battle_get_last_attack_segment((int)input->object, input->key, (__int128 *)start_vector, (__int128 *)&end,
                    (__int128 *)&previous_start, (__int128 *)&previous_end);
        request.fields.key = (*(short *)&input->flag << 8) + *(volatile short *)&input->key;
        request.fields.kind = battle_attack_type[input->key].key;
        request.fields.object = input->object;
        collision_attack_queue_add(&request);
    } else {
        ((unsigned char *)&input->object->damage.attack_hit_states)[input->flag] = 0;
    }
    sh3_copy_quad(&input->start, start_vector);
    sh3_copy_quad(&input->end, &end);
}

void battle_attack_step_single_hit(Input *input)
{
    extern ShortSlot battle_attack_type[];
    Vector_1dee60 position, delta;
    Request request;
    Vector_1dee60 previous_start, previous_end, start, end;
    Vector_1dee60 *start_vector, *end_vector;
    unsigned short current, lower, upper, key;
    float dx, x, dy, y, dz, z, product;
    void *output;
    const void *source;

    current = currentFrame(input->object);
    key = input->key;
    lower = battle_attack_start_frame[key].value;
    upper = battle_attack_end_frame[key].value;
    battle_get_attack_ray(input->object, key, &position, &delta);

    (end_vector = &end)->lane[0] = (x = position.lane[0]) + (dx = delta.lane[0]) * battle_attack_ray_far_distance[input->key].value;
    dy = delta.lane[1];
    y = position.lane[1];
    dz = delta.lane[2];
    z = position.lane[2];
    product = dy * battle_attack_ray_far_distance[input->key].value;
    end.lane[1] = y + product;
    product = dz * battle_attack_ray_far_distance[input->key].value;
    end.lane[2] = z + product;

    product = dx * battle_attack_ray_near_distance[input->key].value;
    (start_vector = &start)->lane[0] = x + product;
    product = dy * battle_attack_ray_near_distance[input->key].value;
    start.lane[1] = y + product;
    product = dz * battle_attack_ray_near_distance[input->key].value;
    start.lane[2] = z + product;

    end.lane[3] = 1.0f;
    start.lane[3] = 1.0f;
    previous_end.lane[3] = 1.0f;
    previous_start.lane[3] = 1.0f;

    if (current >= lower && current <= upper) {
        if (!((unsigned char *)&input->object->damage.attack_hit_states)[input->flag]) {
            battle_get_last_attack_segment((int)input->object, input->key, (__int128 *)start_vector, (__int128 *)end_vector,
                        (__int128 *)&previous_start, (__int128 *)&previous_end);
            request.fields.key = (*(short *)&input->flag << 8) + *(volatile short *)&input->key;
            request.fields.kind = battle_attack_type[input->key].key;
            request.fields.object = input->object;
            collision_attack_queue_add(&request);
        }
        if (input->key == 0x25 || input->key == 0x27) {
            battle_get_muzzle_ray(input->object, input->key, &position, &delta);
            battle_play_attack_effects((int)input->object, &position, &delta, input->key);
            if (!battle_shot_count)
                player_weapon_loaded_rounds = inventory_spend_round(player_weapon_get_item_id(player_weapon_type));
            ++battle_shot_count;
        }
    } else {
        ((unsigned char *)&input->object->damage.attack_hit_states)[input->flag] = 0;
    }
    /* Untyped pointers for each copy: they only decide which saved
       register holds each endpoint pointer. */
    output = &input->start;
    source = start_vector;
    sh3_copy_quad(output, source);
    output = &input->end;
    source = end_vector;
    sh3_copy_quad(output, source);
}

static inline void set_endpoints(Request_1df470 *request, Input_1df470 *input,
                                 const Vector_1dee60 *position, const Vector_1dee60 *direction)
{
    extern ShortSlot battle_attack_type[];
    float product;

    product = direction->lane[0] * battle_attack_ray_near_distance[input->key].value;
    request->start.lane[0] = position->lane[0] + product;
    product = direction->lane[1] * battle_attack_ray_near_distance[input->key].value;
    request->start.lane[1] = position->lane[1] + product;
    product = direction->lane[2] * battle_attack_ray_near_distance[input->key].value;
    request->start.lane[2] = position->lane[2] + product;
    request->start.lane[3] = 1.0f;
    product = direction->lane[0] * battle_attack_ray_far_distance[input->key].value;
    request->end.lane[0] = position->lane[0] + product;
    product = direction->lane[1] * battle_attack_ray_far_distance[input->key].value;
    request->end.lane[1] = position->lane[1] + product;
    product = direction->lane[2] * battle_attack_ray_far_distance[input->key].value;
    request->end.lane[2] = position->lane[2] + product;
    request->end.lane[3] = 1.0f;
    request->attack_key = (*(short *)&input->flag << 8) + (short)input->key;
    request->test_kind = battle_attack_type[input->key].key;
    request->owner = input->object;
}
static inline void set_random_endpoints(Request_1df470 *request, Input_1df470 *input,
                                 const Vector_1dee60 *position, const Vector_1dee60 *direction)
{
    float product;

    product = direction->lane[0] * battle_attack_table[input->key].ray_near_distance;
    request->start.lane[0] = position->lane[0] + product;
    product = direction->lane[1] * battle_attack_table[input->key].ray_near_distance;
    request->start.lane[1] = position->lane[1] + product;
    product = direction->lane[2] * battle_attack_table[input->key].ray_near_distance;
    request->start.lane[2] = position->lane[2] + product;
    request->start.lane[3] = 1.0f;
    product = direction->lane[0] * battle_attack_table[input->key].ray_far_distance;
    request->end.lane[0] = position->lane[0] + product;
    product = direction->lane[1] * battle_attack_table[input->key].ray_far_distance;
    request->end.lane[1] = position->lane[1] + product;
    product = direction->lane[2] * battle_attack_table[input->key].ray_far_distance;
    request->end.lane[2] = position->lane[2] + product;
    request->end.lane[3] = 1.0f;
    request->attack_key = (*(short *)&input->flag << 8) + (short)input->key;
    request->test_kind = battle_attack_table[input->key].type;
    request->owner = input->object;
}
/* The active actor kind has its own animation frame query. */
static inline unsigned short animation_frame(Character *object)
{
    return object->kind == 0x100 ? character_get_slot_animation_frame(object, 1) : character_get_animation_frame(object);
}
void battle_attack_step_shot(Input_1df470 *input)
{
    Vector_1dee60 position, direction;
    Request_1df470 request;
    Vector_1dee60 angles, identity[4], transform[4];
    unsigned short frame, lower, upper;

    frame = animation_frame(input->object);
    lower = battle_attack_start_frame[input->key].value;
    upper = battle_attack_end_frame[input->key].value;

    if (input->object->kind == 0x100) {
        if (frame >= lower && frame <= upper &&
            (!((unsigned char *)&input->object->damage.attack_hit_states)[input->flag] || player_weapon_type == 2)) {
            switch (player_weapon_type) {
            case 2:
                angles = battle_spread_shot_initial_angles;
                if (battle_shot_count < 18) {
                    int i;

                    if (!battle_shot_count) {
                        battle_get_muzzle_ray(input->object, input->key, &position, &direction);
                        sh3_transfer_quad(&position, &battle_spread_shot_origin);
                        sh3_transfer_quad(&direction, &battle_spread_shot_direction);
                    } else {
                        sh3_transfer_quad(&battle_spread_shot_origin, &position);
                        sh3_transfer_quad(&battle_spread_shot_direction, &direction);
                    }

                    angles.lane[1] = math_atan2_xy(direction.lane[2], direction.lane[0]);
                    angles.lane[0] = -math_atan2_xy(sh3_length_xz(direction.lane), direction.lane[1]);
                    sh3_vu_identity4(identity);
                    math_matrix_rotate_z(transform, identity, angles.lane[2]);
                    math_matrix_rotate_x(transform, transform, angles.lane[0]);
                    math_matrix_rotate_y(transform, transform, angles.lane[1]);

                    for (i = 0; i < 3; ++i) {
                        float inclination, rotation;

                        inclination = 0.5235987901687622f * math_random_float();
                        rotation = 3.1415927410125732f * (2.0f * math_random_float() - 1.0f);
                        direction.lane[2] = math_cos(inclination);
                        direction.lane[0] = math_sin(inclination) * math_sin(rotation);
                        direction.lane[1] = 0.2f + math_sin(inclination) * math_cos(rotation);
                        sceVu0ApplyMatrix(&direction, transform, &direction);
                        set_random_endpoints(&request, input, &position, &direction);
                        collision_attack_queue_add(&request);
                    }
                    if (!battle_shot_count) {
                        battle_play_attack_effects((int)input->object, &position, &direction, input->key);
                        player_weapon_loaded_rounds = inventory_spend_round(player_weapon_get_item_id(player_weapon_type));
                    }
                    battle_shot_count += 3;
                }
                break;
            default:
                battle_get_muzzle_ray(input->object, input->key, &position, &direction);
                set_endpoints(&request, input, &position, &direction);
                collision_attack_queue_add(&request);
                player_weapon_start_muzzle_flash();
                battle_play_attack_effects((int)input->object, &position, &direction, input->key);
                player_weapon_loaded_rounds = inventory_spend_round(player_weapon_get_item_id(player_weapon_type));
                break;
            }
            ((unsigned char *)&input->object->damage.attack_hit_states)[input->flag] = 2;
        }
        switch (input->key) {
        case 6:
        case 0x4b:
            battle_get_muzzle_ray(input->object, input->key, &position, &direction);
            effect_add_fading_gunshot_light(&position, &direction, player_weapon_get_muzzle_flash());
            player_weapon_fade_muzzle_flash();
            break;
        }
    } else if (frame >= lower && frame <= upper && !((unsigned char *)&input->object->damage.attack_hit_states)[input->flag]) {
        battle_get_attack_ray(input->object, input->key, &position, &direction);
        set_endpoints(&request, input, &position, &direction);
        collision_attack_queue_add(&request);
        if (input->key == 0x91 || input->key == 0xbd)
            battle_play_attack_effects((int)input->object, &position, &direction, 0x91);
        else if (input->key == 0xbf)
            battle_play_attack_effects((int)input->object, &position, &direction, 0xbf);
        ((unsigned char *)&input->object->damage.attack_hit_states)[input->flag] = 2;
    }
}

void battle_attack_step_none(void) {}

 void battle_attack_step_single_hit_alt(Input *input) { battle_attack_step_single_hit(input); }

 void battle_attack_step_sweep_alt(Input *input) { battle_attack_step_sweep(input); }

 void battle_attack_step_shot_alt(Input_1df470 *input) { battle_attack_step_shot(input); }

void *battle_attack_step_directed(const Item *item)
{
    extern const ShortSlot battle_attack_type[];
    Record record;
    int code = item->code;
    int index = (short)item->index;
    index = (code *= 256) + index;
    record.attack_key = index;
    record.test_kind = battle_attack_type[item->index].key;
    if (item->mode == 1)
        record.owner = 0;
    else
        record.owner = item->mode;
    sh3_copy_quad(&record.first, &item->second);
    sh3_copy_quad(&record.second, &item->first);
    sh3_copy_quad(&record.third, &item->second);
    return collision_attack_queue_add(&record);
}

 int battle_attack_step_directed_alt(int x) {
     return (int)battle_attack_step_directed((Item *)x); }

void *battle_attack_step_hazard(const Item_1dfe00 *item)
{
    extern const ShortSlot battle_attack_type[];
    Record record;
    int code = item->code;
    int index = (short)item->index;
    index = (code *= 256) + index;
    record.attack_key = index;
    record.test_kind = battle_attack_type[item->index].key;
    record.owner = 0;
    sh3_copy_quad(&record.first, &item->first);
    sh3_copy_quad(&record.second, &item->second);
    return collision_attack_queue_add(&record);
}

int battle_attack_queue_push(const void *object, unsigned char kind, unsigned short flags, int data)
{
    int index;
    if (battle_attack_queue_free_count == 0) {
        debug_printf(battle_queue_empty_text);
        return -1;
    }
    index = 50 - battle_attack_queue_free_count;
    if (object != 0)
        battle_attack_queue_entries[battle_attack_queue_write_bank][index].mode = (int)object;
    else
        battle_attack_queue_entries[battle_attack_queue_write_bank][index].mode = 1;
    battle_attack_queue_entries[battle_attack_queue_write_bank][index].kind = kind;
    battle_attack_queue_entries[battle_attack_queue_write_bank][index].flags = flags;
    battle_attack_queue_entries[battle_attack_queue_write_bank][index].data = data;
    --battle_attack_queue_free_count;
    return index;
}

int battle_attack_queue_push_directed(const void *desc, const Vector_1dfff0 *position,
                const Vector_1dfff0 *direction, unsigned short options)
{
    extern Bank battle_attack_queue[];
    int id = battle_attack_queue_push(desc, 0, options, 0);
    if (id != -1) {
        unsigned offset = (unsigned)id * sizeof(Entry_1dfff0);
        Entry_1dfff0 *entry;
        entry = (Entry_1dfff0 *)((char *)&battle_attack_queue[battle_attack_queue_write_bank] + offset + 0x40);
        sh3_copy_quad(&entry->position, position);
        entry = (Entry_1dfff0 *)((char *)&battle_attack_queue[battle_attack_queue_write_bank] + offset + 0x40);
        sh3_copy_quad(&entry->direction, direction);
    }
    return id;
}

 void battle_clear_hit(char *p) {
    extern signed char player_attack_hit_scenery; *(unsigned char *)(p+0x1c6)=0; *(int *)(p+0x198)=0; *(unsigned short *)(p+0x172)=0; *(unsigned short *)(p+0x170)=0; *(unsigned char *)(p+0x184)=0; *(unsigned char *)(p+0x185)=0; *(unsigned char *)(p+0x186)=0; *(unsigned char *)(p+0x187)=0; if (*(unsigned short *)(p+0xc)==0x100) player_attack_hit_scenery=0; }

#define true 1
#define false 0
void battle_attack_clear(u8 *a0, s32 a1) {
    if (a0[a1 + 0x184] != 1) {
        a0[a1 + 0x184] = 0;
    }
}
#undef true
#undef false

int battle_queue_attack(void *object, unsigned char kind, unsigned short flags, int data)
{
    return battle_attack_queue_push(object, kind, flags, data);
}

int battle_queue_attack_directed(char *mode, const Vector_1dfff0 *position, const Vector_1dfff0 *direction, unsigned short options)
{
    return battle_attack_queue_push_directed((const void *)mode, position, direction, options);
}

void battle_request_stage_attack(int unused, const Quadword *first, const Quadword *second,
                  unsigned char mode)
{
    battle_stage_attack_id = mode;
    sh3_copy_quad(&battle_stage_attack_position, first);
    sh3_copy_quad(&battle_stage_attack_direction, second);
}

void battle_collect_hits(Result *result)
{
    Slot *slot = 0;
    int count = 0;
    float amount, weight;

    while ((slot = collision_attack_get_next_hit(result, slot))->mode.word) {
        switch (slot->mode.word) {
        case 1:
            result->attacker = player_character;
            if ((*(Result **)&player_character->damage.attacker) == result && player_character->damage.attack == (slot->packed & 0xff))
                result->attack_hit_states[(slot->packed & 0xff00) >> 8] = slot->mode.byte;
            break;
        case 2:
        case 3:
            result->attack_hit_states[(slot->packed & 0xff00) >> 8] = slot->mode.word;
            break;
        case 4:
            result->hit_type = slot->hit;
            result->code = slot->code;
            ++count;
            if ((unsigned char)slot->packed < 0x53)
                slot->actor = player_character;
            if (slot->actor != player_character)
                break;
            battle_get_hit_damage(&amount, &weight, result, (Descriptor *)slot);
            if (!(amount <= 0.0f)) {
                result->damage_amount += amount;
                result->hit_force += weight;
                sh3_copy_quad(&result->hit_position, &slot->position);
                sh3_spatial_normalize3(&slot->direction, &result->hit_direction);
                result->hit_attack = (unsigned char)slot->packed;
                result->attacker = player_character;
                if (!result->hit_count && slot->actor == player_character) {
                    int value = battle_attack_get_weapon_class(result->hit_attack);
                    result_add_hit_score(result->hit_attack, value);
                }
                ++result->hit_count;
            }
            result->hit_state = slot->mode.half;
            break;
        }
    }
    if (!count) {
        result->hit_state = 0;
        result->hit_attack = 0;
        result->hit_count = 0;
    }
}

void battle_collect_player_hits(Character *result)
{
    extern unsigned char player_attack_hit_scenery;
    Slot_1e0380 *slot = 0;
    int count = 0, mode, apply;
    unsigned short hit;
    float amount, weight;
    Character *previous;

    result->damage.type = 0;
    goto advance;
process:
    mode = slot->mode.word;
    switch (mode) {
    case 1:
        result->damage.attacker = slot->actor;
        player_seconds_since_attack_hit = 0;
    case 2:
    case 3:
        (*(signed char *)&result->damage.attack_hit_states) = slot->mode.byte;
        if ((*(unsigned short *)&slot->actor->unk02) != 0 && player_attack_hit_scenery == 0)
            battle_dealt_damage = battle_attack_table[(unsigned char)slot->packed].damage;
        else
            battle_dealt_damage = 0.0f;
        break;
    case 4:
        apply = 1;
        ++count;
        if (result->damage.type != 0)
            apply = 0;
        if (result->damage.hit_count) {
            previous = result->damage.attacker;
            if (previous != slot->actor || !previous ||
                result->damage.attack != (unsigned char)slot->packed)
                apply = 0;
            else if (slot->hit != 2)
                apply = 0;
        }
        if (player_is_damage_immune)
            apply = 0;
        hit = slot->hit;
        if (hit == 8)
            apply = 1;
        if (!apply)
            break;
        result->damage.type = hit;
        battle_get_hit_damage(&amount, &weight, (const Result *)result,
                     (const Descriptor *)slot);
        result->damage.amount += amount;
        result->damage.unk40[0] = 0;
        result->damage.force = weight;
        sh3_copy_quad(&result->damage.position.quad, &slot->position);
        sh3_spatial_normalize3(&slot->direction, &result->damage.direction.quad);
        result->damage.attack = (unsigned char)slot->packed;
        result->damage.attacker = slot->actor;
        ++result->damage.hit_count;
        (*(short *)&result->damage.hit_state) = slot->mode.half;
        break;
    }
advance:
    slot = collision_attack_get_next_hit(result, slot);
    if (slot->mode.word)
        goto process;
    if (!count && result->damage.amount == 0.0f) {
        (*(short *)&result->damage.hit_state) = 0;
        result->damage.attack = 0;
        result->damage.hit_count = 0;
    }
}

void battle_collect_effect_hits(Result *result)
{
    Slot_1e05e0 *slot = 0;
    int count = 0, i, mode;

    goto advance;
process:
    mode = slot->mode;
    ++count;
    switch (mode) {
    case 1:
        result->actor = slot->data;
        result->mode = slot->mode;
        sh3_copy_quad(&result->position, &slot->position);
        if (result->actor->kind != 0x100)
            player_seconds_since_attack_hit = 0;
        break;
    case 2:
    case 3:
        result->mode = mode;
        switch (mode) {
        case 2:
            result->id = slot->data->id;
            for (i = 0; i < 4; ++i)
                sh3_copy_quad(&result->row[i], &slot->data->row[i]);
            break;
        case 3:
            result->id = slot->data->id;
            break;
        }
        sh3_copy_quad(&result->position, &slot->position);
        break;
    }
advance:
    slot = collision_attack_get_next_hit(result, slot);
    if (slot->mode)
        goto process;
    if (!count) {
        result->actor = 0;
        result->mode = 0;
    }
}

 int battle_init_attack_queue(void) {
    extern char battle_attack_queue; return memory_clear(&battle_attack_queue, 0x1300); }

void battle_swap_attack_queue(void) {
    extern unsigned char battle_attack_queue[];
    signed char prev = battle_attack_queue_write_bank_alt;
    unsigned char cnt;
    battle_attack_queue_write_bank_alt = (prev != 0) ? 0 : 1;
    memory_clear(battle_attack_queue + 0x40 + battle_attack_queue_write_bank_alt * 0x960, 0x960);
    battle_attack_queue_free_count = 0x32;
    cnt = battle_stage_attack_id;
    if (cnt) {
        battle_queue_attack_directed((void *)1, (const Vector_1dfff0 *)battle_stage_attack_position_alt, (const Vector_1dfff0 *)battle_stage_attack_direction_alt, cnt);
        battle_stage_attack_id = 0;
    }
}

void battle_run_attack_queue(void) {
    extern char battle_attack_queue;
    extern TableEntry battle_attack_table_alt[];
    int offset;
    Group *current;

    if (battle_attack_queue_free_count == 0x32) {
        battle_attack_queue = 0;
    } else {
        battle_attack_queue = 1;
    }

    offset = 0;
    while ((current = (Group *)(&battle_attack_queue + battle_attack_queue_write_bank_alt * 0x960 + offset))->slots[0].active) {
        battle_attack_step_table[battle_attack_table_alt[current->slots[0].type].idx](&current->slots[0]);
        offset += sizeof(Slot_1e07d0);
    }
}

float battle_take_dealt_damage(void) { float old=battle_dealt_damage; battle_dealt_damage=0.0f; return old; }

/* Signature and global addresses provisional. */  void battle_reset_shot_count(void) { *(char *)0x1ee95e2 = 0; }

 int battle_attack_allows_movement(unsigned short i) { return battle_attack_movement_is_allowed[i*24]; }

void battle_get_attack_ray(Character *obj, unsigned short id, void *a, void *b)
{
    switch (obj->kind) {
    case 0x100:
        switch (id) {
        case 77: case 78: player_get_limb_attack_ray(a, b, 0); break;
        case 79: player_get_limb_attack_ray(a, b, 1); break;
        case 80: case 81: player_get_limb_attack_ray(a, b, 2); break;
        case 82: player_get_limb_attack_ray(a, b, 3); break;
        case 40: case 41: case 42: case 43: case 46: case 47:
            player_weapon_get_point(a, b, 1);
            break;
        default:
            player_weapon_get_point(a, b, 0);
            break;
        }
        break;
    case 0x200: one_get_attack_ray(a, b, obj, id); break;
    case 0x201: ckn_get_attack_origin(a, b, obj, id); break;
    case 0x203: nse_get_attack_point(a, b, obj, id); break;
    case 0x204: deb_get_attack_source(a, b, obj, id); break;
    case 0x202: aid_get_attack_source(a, b, obj, id); break;
    case 0x210: smb_get_attack_ray(a, b, obj, id); break;
    case 0x213: hpb_get_attack_ray(a, b, obj, id); break;
    case 0x208: ded1_get_attack_source(a, b, obj, id); break;
    case 0x205: fly_get_attack_ray(a, b, obj, id); break;
    case 0x211: apb_get_attack_source(a, b, obj, id); break;
    case 0x206: ap2_get_attack_source(a, b, obj, id); break;
    case 0x215: bhr_get_attack_ray(a, b, obj, id); break;
    case 0x214: shb_get_attack_ray(a, b, obj, id); break;
    case 0x20a: lie_get_attack_origin(a, b, obj, id); break;
    case 0x20b: lix_get_attack_origin(a, b, obj, id); break;
    }
}

void battle_get_muzzle_ray(Character *object, unsigned short unused2, Vector_1dee60 *position,
                  Vector_1dee60 *direction)
{
    switch (object->kind) {
    case 0x100:
        player_weapon_get_point(position, direction, 1);
        break;
    case 0x202:
    case 0x210:
        break;
    }
}
