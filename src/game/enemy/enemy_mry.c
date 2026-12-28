/* enemy/enemy_mry: 0x002dfc40 to 0x002e06a0. The grouping is well supported. */

#include "character.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/enemy/enemy_mry.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"

typedef struct Obj Obj;

typedef struct Entity Entity;


struct Obj {
    char update_callback[4];
    Character *character;
    char reserved08[0x8];
    float f10;
    int f14;
    float f18;
    float f1C;
    char pad20[52];
    float body_height;
    char pad58[8];
    float f60;
    int pad64;
    float health_regeneration_rate;
    float blood_hit_timer;
    int f70;
    char pad74[220];
    int f150;
    char reserved154[0x8];
    unsigned short action_step;
};
/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int phase; } Object;
/* The three nearby stage slots in 002dfef0 agree with amusement_02. */
typedef struct Body Body;
typedef struct State {
    int id;
    Body *body;
    char data[0x4c];
    float scale;
    char work[0x102];
    unsigned short phase;
} State;
/* Amusement 02 stage overlay. Inferred damage reaction, regeneration and hit counter. */

typedef struct {
    float hit_position[4],hit_direction[4];
    u16 hit_attack,pad[3];
    float damage_amount,hit_force;
    int result,fields[6];
    float health,max_health;
} Hit;
/* Animation and event layouts are provisional. */

struct Entity {
    int update_callback;
    Character *character;
    char reserved08[0x5c];
    float timer;
    float health_regeneration_rate;
    float blood_hit_timer;
    float data;
    float cooldown;
    char fields[108];
    unsigned short rapid_hit_count;
    char reservede6[0x6a];
    float dead_timer;
    unsigned char beforeMode[2];
    unsigned short phase;
    unsigned short state_step;
    unsigned char action[2];
    unsigned short action_step;
};
/* Both vector fields are 16-byte aligned. */

typedef struct {
    char beforePosition[0x20];
    Vec4 position;
    char beforeAdjusted[0x60];
    Vec4 body_center;
} State_2e02b0;
typedef struct Obj_2e0460 {
    char update_callback[4];
    void *character;
    char pad1[0x154];
    unsigned short action_step;
} Obj_2e0460;
typedef struct { int words[3]; } Entry;
/* Layout and callee declarations are provisional. */
typedef struct Actor Actor;

extern float math_random_float(void);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(Character *, void *);
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Hit *);
extern void enemy_set_flags(Character *, int);
extern void enemy_clear_flags(Character *, int);
extern void enemy_save_previous_transform(Body *);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_set_update_callback(Obj *, void *);
extern void effect_request_hit_impact(Hit *,float *,int);
extern char mry_start_animation_callback_alt;
extern char mry_update_alt;
extern void mry_update_damage(Entity *s);
extern void mry_update_center_point(State_2e02b0 *state, float offset);
static void mry_action_common_empty(Obj *object);
extern void mry_show_hit_blood(Entity *state, Hit *hit, float *direction, Character *body, int third);
extern Entry enemy_animation_table[];
extern const char mry_initial_animation_clip[];
extern void (*mry_action_handlers[])(State *);
extern int OVL_01f6f510(void);
extern void OVL_01f6f520(int);
extern int OVL_01f6f530(void);

/* Empty per-frame hook defined earlier in the same source file. */
static void mry_action_common_empty(Obj *object)
{
}

void mry_action_hurt(Obj *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        mry_play_animation((char *)a0, 0x144a, 1);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x200);
        a0->action_step++;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 1);
            enemy_set_state(a0, 0);
        }
        if (ent->damage.health <= 0.0f) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 4);
        }

        break;
    }
    mry_action_common_empty(a0);
}

void mry_action_die(Obj_2e0460 *a0) {
    void *ent = a0->character;
    unsigned short state = a0->action_step;
    switch (state) {
    case 0:
        mry_play_animation((char *)a0, 0x144b, 1);
        ++a0->action_step;
    case 1:
        character_set_animation_speed(ent, -0x200);
        ++a0->action_step;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 4);
            enemy_set_state(a0, 5);
        }
        break;
    }
    mry_action_common_empty((Obj *)a0);
}

void mry_action_dead(Entity *entity)
{
    Character *anim = entity->character;

    switch (entity->action_step) {
    case 0:
        enemy_set_flags(anim, 8);
        enemy_set_flags(anim, 4);
        anim->speed = 0.0f;
        anim->move_angle = 0.0f;
        ++entity->action_step;
        /* Fall through. */
    case 1:
        entity->dead_timer += frame_get_seconds();
        if (!(entity->dead_timer < 10.0f)) {
            enemy_clear_flags(anim, 8);
            enemy_clear_flags(anim, 4);
            enemy_set_flags(anim, 2);
            enemy_set_state(entity, 6);
            ++entity->action_step;
        }
        mry_action_common_empty((Obj *)entity);
        break;
    case 2:
        break;
    }
}

void mry_init(Obj *o) {
    float v;

    enemy_set_update_callback(o, &mry_update_alt);
    enemy_set_action(o, 1);
    o->f150 = 0;
    character_set_update_callback(o->character, &mry_start_animation_callback_alt);
    v = 1.2f * (1100.0f - 200.0f * math_random_float());
    o->character->max_health = v;
    o->character->damage.health = v;
    o->f60 = 190.0f;
    o->body_height = 900.0f;
    o->f10 = 5.0f;
    o->f14 = 0;
    o->f18 = 170.0f;
    o->f1C = 1.0f;
    o->blood_hit_timer = 1.0f;
    o->f70 = 0;
    switch (game_data_get_action_level()) {
    case 0:
        o->character->max_health *= 0.6f;
        o->character->damage.health = o->character->max_health;
        o->health_regeneration_rate = 0.01f;
        break;
    case 1:
        o->character->max_health *= 0.8f;
        o->character->damage.health = o->character->max_health;
        o->health_regeneration_rate = 1.0f;
        break;
    case 2:
        o->health_regeneration_rate = 5.0f;
        break;
    default:
        o->character->max_health *= 1.2f;
        o->character->damage.health = o->character->max_health;
        o->health_regeneration_rate = 10.0f;
        break;
    }
}

void mry_start_animation_callback(Object *object)
{
    switch (object->phase) {
    case 0:
        character_start_animation(object, 0, 0, mry_initial_animation_clip, character_get_animation_data(object));
        ++object->phase;
        break;
    case 1:
        break;
    }
}

void mry_update(State *state)
{
    enemy_save_previous_transform(state->body);
    mry_update_damage((Entity *)state);
    mry_action_handlers[state->phase](state);
    if (OVL_01f6f510())
        mry_update_center_point((State_2e02b0 *)state->body, 0.8f * state->scale);
    else
        mry_update_center_point((State_2e02b0 *)state->body, -7500.0f);
}

/* SH3_RODATA 0x003c7930 */
static inline void react(Entity *s,Hit *h,Character *b)
{
    if(h->hit_attack==37) effect_request_hit_impact(h,h->hit_direction,0);
    else mry_show_hit_blood(s,h,h->hit_direction,b,0);
}
void mry_update_damage(Entity *s)
{
    Character *b=s->character;
    Hit *h;
    battle_collect_hits(b);
    h=&(*(Hit *)&b->damage);
    if(OVL_01f6f510()){
        switch(s->phase){
        case 0: {
            float regen=s->health_regeneration_rate*frame_get_seconds();
            int canHeal=1;
            Character *target=s->character;
            float *hp=&(*(Hit *)&target->damage).health;
            if((*(Hit *)&target->damage).max_health<=*hp) canHeal=0;
            if(canHeal){
                *hp+=regen;
                target=s->character;
                hp=&(*(Hit *)&target->damage).health;
                canHeal=1;
                if((*(Hit *)&target->damage).max_health>=*hp) canHeal=0;
                if(canHeal) *hp=(*(Hit *)&target->damage).max_health;
            }
        }
        case 1: case 2:
            switch(battle_attack_get_hit_type(h->hit_attack)){
            case 0: break;
            case 1: case 3: case 4: case 6:
                h->health-=h->damage_amount;
                enemy_set_action(s,2);
                enemy_set_state(s,1);
                react(s,h,b);
                break;
            case 2: case 5: case 7:
                h->health-=h->damage_amount;
                if(s->phase!=2) enemy_set_action(s,2);
                enemy_set_state(s,2);
                mry_show_hit_blood(s,h,h->hit_direction,b,0);
                break;
            case 8:
                h->health-=h->damage_amount;
                enemy_set_action(s,2);
                enemy_set_state(s,3);
                mry_show_hit_blood(s,h,h->hit_direction,b,0);
                ++s->rapid_hit_count;
                break;
            }
            break;
        case 3:
            if(h->hit_attack==6 || h->hit_attack==48){
                h->health-=h->damage_amount;
                s->rapid_hit_count++;
                if(s->rapid_hit_count>=3){
                    s->rapid_hit_count=0;
                    enemy_set_action(s,2);
                    mry_show_hit_blood(s,h,h->hit_direction,b,0);
                }
            }
            break;
        case 5:
            if(battle_attack_get_hit_type(h->hit_attack)) react(s,h,b);
            break;
        }
    }
    enemy_clear_hit_result(h);
    s->blood_hit_timer+=frame_get_seconds();
    h->result=0;
    if((*(Hit *)&b->damage).health<=0){
        int bits=OVL_01f6f530();
        if(s->character->type_variant==19 && (bits&1)) OVL_01f6f520(bits^1);
        else if(s->character->type_variant==20 && (bits&2)) OVL_01f6f520(bits^2);
        else if(s->character->type_variant==21 && (bits&4)) OVL_01f6f520(bits^4);
    }
}

void mry_update_center_point(State_2e02b0 *state, float offset)
{
    sh3_copy_quad(&state->body_center, &state->position);
    state->body_center.y -= offset;
}

 void mry_action_start(int a) {
     enemy_set_action((void *)a,0x1); }

void mry_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    *(int *)(p+0x5c)=id;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x58)=id;
}

void mry_show_hit_blood(Entity *state, Hit *hit, float *direction, Character *body, int third)
{
    if (!(state->blood_hit_timer <= 0.300000012f)) {
        effect_request_blood_hit((Actor *)hit, direction, body, third);
        state->blood_hit_timer = 0.0f;
    }
}
