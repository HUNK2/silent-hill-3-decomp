/* enemy/enemy_20c: 0x00312db0 to 0x00313960. The grouping is likely. */

#include "character.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_20c.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/effect/enemy_20c_jet.h"
#include "game/main/frame_time.h"

typedef struct Actor Actor;
typedef struct State2 State2;
typedef struct State State;

typedef struct {
    unsigned char pad0[0x19C];
    float health;
    float max_health;
} Sub;
typedef struct {
    int update_callback;
    Sub *character;
    unsigned char pad8[8];
    float f10;
    float f14;
    float f18;
    float f1c;
    unsigned char pad20[0x34];
    float body_height;
    float f58;
    float body_radius;
    float f60;
    float blood_hit_timer;
    float f68;
    float jet_timer;
    float jet_duration;
    float hit_sound_cooldown;
    unsigned char pad78[0xD8];
    int f150;
} Obj;

/* Observed timed toggle and effect parameters. Stage slot matches amusement_02. */
struct Actor {
    char pad0[32];
    Vector position;
    char pad30[4];
    float angle;
    char reserved38[0x8c];
    int type_variant;
};
typedef struct { int f0; int f4; unsigned char pad[0x15a - 8]; unsigned short f15a; } Obj_312ff0;
/* Inferred damage reaction, sound cooldown and hit counter. */

typedef struct {
    float hit_position[4],hit_direction[4];
    u16 hit_attack,pad[3];
    float damage_amount,hit_force;
    int result,fields[6];
    float health,max_health;
} Hit;

struct State {
    int update_callback;
    Character *character;
    char work[92];
    float blood_hit_timer;
    float rate;
    float jet_timer;
    float jet_duration;
    float hit_sound_cooldown;
    char fields[108];
    unsigned short rapid_hit_count;
    unsigned short pad[56];
    unsigned short state;
};
struct State2 {
    int pad0;
    Actor *actor;
    Vector location;
    char pad20[52];
    float height;
    char pad58[4];
    float clip;
    char reserved60[0xc];
    float timer;
    float delay;
};
typedef struct {
    unsigned char active, type;
    char pad2[2];
    int flags, value, padc;
    Vector first, second;
} Request;

/* Layout and callee declarations are provisional. */
typedef struct Actor_313960 Actor_313960;

extern int sound_se_play_at(int,float *,int,int,float,float);
extern void math_matrix_rotate_y(Matrix *, Matrix *, float);
extern float math_random_float(void);
extern int collision_add_body(Request *, Request *, Actor *, void (*)(void), int);
extern void character_set_update_callback(Sub *, void *);
extern int battle_queue_attack_directed(Actor *, Vec4 *, Vec4 *, int);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Hit *);
extern void enemy_set_flags(Character *,int);
extern void enemy_clear_flags(Character *,int);
extern void enemy_save_previous_transform(void *);
extern void enemy_set_state(State *,int);
extern void enemy_set_action(void *, int);
extern void enemy_set_update_callback(Obj *, void *);
extern void effect_request_hit_impact(Hit *,float *,int);
extern void enemy_20c_jet_start(unsigned char *, int, float);
extern int enemy_20c_model_update_alt;
extern void enemy_20c_get_jet_points(const Actor *placement, Vector *first, Vector *second);
extern int enemy_20c_update_alt;
extern void enemy_20c_handle_damage(State *s);
extern void enemy_20c_update_collision(State2 *state);
extern void enemy_20c_request_blood_hit(State *state, Actor_313960 *actor, void *first, void *second, int third);
extern const Vector enemy_20c_jet_start_offset;
extern void (*enemy_20c_action_handlers[])(Obj_312ff0 *);
extern int OVL_01f6f550(void);

void enemy_20c_init(Obj *arg0) {
    float val;
    enemy_set_update_callback(arg0, &enemy_20c_update_alt);
    character_set_update_callback(arg0->character, &enemy_20c_model_update_alt);
    enemy_set_action(arg0, 0);
    arg0->f150 = 0;
    val = 700.0f - 400.0f * math_random_float();
    arg0->character->max_health = val;
    arg0->character->health = val;
    arg0->body_radius = 250.0f;
    arg0->body_height = 1100.0f;
    arg0->f10 = 5.0f;
    arg0->f14 = 0.0f;
    arg0->f18 = 170.0f;
    arg0->f1c = 1.0f;
    arg0->blood_hit_timer = 1.0f;
    arg0->f68 = 0.0f;
    arg0->jet_timer = 4.0f + 10.0f * math_random_float();
    arg0->jet_duration = 1.0f + 4.0f * math_random_float();
    arg0->hit_sound_cooldown = 0.0f;
    arg0->character->health = arg0->character->max_health;
}

void enemy_20c_model_update(void) {}

void enemy_20c_get_jet_points(const Actor *placement, Vector *first, Vector *second)
{
    Matrix rotation;
    const Vector *position;
    const Vector *base;
    Matrix *matrix;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, placement->angle);
    base = &enemy_20c_jet_start_offset;
    matrix = &rotation;
    sh3_transform_vector(base, matrix, first);
    sh3_vu_add4(first, first, &placement->position);
    position = &placement->position;

    {
        Vector offset;
        offset.v[0] = 0.0f;
        offset.v[1] = 400.0f;
        offset.v[2] = 700.0f;
        offset.v[3] = 0.0f;
        sh3_vu_add4(&offset, &offset, base);
        sh3_transform_vector(&offset, matrix, second);
    }
    sh3_vu_add4(second, second, position);
}

 void enemy_20c_update(Obj_312ff0 *p) { enemy_save_previous_transform((void *)p->f4); enemy_20c_handle_damage((State *)p); enemy_20c_action_handlers[p->f15a](p); }

/* SH3_RODATA 0x003c8390 */
static inline void play_hit(float distance, float volume, Character *b, int sound)
{
    sound_se_play_at(sound,b->position.v,0,0,volume,distance);
}
static inline void hit_sound(State *s,Character *b)
{
    if (s->hit_sound_cooldown < 0.0f) {
        sound_se_play_at(0x3c28,b->position.v,0,0,1.0f,10000.0f);
        s->hit_sound_cooldown = 0.5f;
    }
}
static inline void react(State *s,Character *b,Hit *h)
{
    if(h->health>0){
        hit_sound(s,b);
    }else sound_se_play_at(0x3c29,b->position.v,0,0,1,10000);
}
void enemy_20c_handle_damage(State *s)
{
    extern void enemy_20c_request_blood_hit(State *,Hit *,float *,Character *,int);
    Character *b=s->character;
    Hit *h;
    battle_collect_hits(b);
    h=&(*(Hit *)&b->damage);
    s->hit_sound_cooldown-=frame_get_seconds();
    switch(s->state){
    case 0: case 1: case 2:
        switch(battle_attack_get_hit_type(h->hit_attack)){
        case 0: break;
        case 1: case 3: case 4: case 6:
            h->health-=h->damage_amount;
            react(s,b,h);
            if(h->hit_attack==37) effect_request_hit_impact(h,h->hit_direction,0);
            else enemy_20c_request_blood_hit(s,h,h->hit_direction,b,0);
            break;
        case 2: case 5: case 7:
            h->health-=h->damage_amount;
            react(s,b,h);
            enemy_set_state(s,2);
            enemy_20c_request_blood_hit(s,h,h->hit_direction,b,0);
            break;
        case 8:
            if (s->hit_sound_cooldown < 0.0f) {
                float distance;
                play_hit(distance = 10000.0f, 1.0f, b, 0x3c28);
                s->hit_sound_cooldown = 0.5f;
            }
            h->health-=h->damage_amount;
            enemy_20c_request_blood_hit(s,h,h->hit_direction,b,0);
            s->rapid_hit_count++;
            break;
        }
        break;
    case 3:
        if(h->hit_attack==6 || h->hit_attack==48){
            h->health-=h->damage_amount;
            s->rapid_hit_count++;
            if(s->rapid_hit_count>=3){
                s->rapid_hit_count=0;
                enemy_20c_request_blood_hit(s,h,h->hit_direction,b,0);
                react(s,b,h);
            }
        }
        break;
    }
    if(h->health<=0){
        enemy_set_action(s,2);
        enemy_set_state(s,4);
        enemy_clear_flags(b,8);
        enemy_clear_flags(b,4);
        enemy_set_flags(b,2);
    }
    enemy_clear_hit_result(h);
    s->blood_hit_timer+=frame_get_seconds();
    h->result=0;
}

void enemy_20c_update_collision(State2 *state)
{
    Request start, end;
    Matrix rotation;
    Vector point;
    int handle;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, state->actor->angle);
    start.active = 1;
    end.active = 1;
    start.type = 3;
    start.value = 0x1000;
    end.value = 0x1000;
    start.flags = 3;
    end.type = 3;
    end.flags = 3;

    point.v[0] = state->location.v[0];
    point.v[1] = state->location.v[1];
    point.v[2] = state->location.v[2];
    point.v[3] = 1.0f;
    sh3_transform_vector(&point, &rotation, &point);
    sh3_vu_add4(&end.first, &point, &state->actor->position);
    end.second.v[1] = end.first.v[1] - state->height;
    end.second.v[3] = state->clip;
    sh3_transfer_quad(&end.first, &start.first);
    start.second.v[1] = -1500.0f;
    start.second.v[3] = 175.0f;

    point.v[0] = 0.0f;
    point.v[1] = 0.0f;
    point.v[2] = 250.0f;
    point.v[3] = 1.0f;
    sh3_transform_vector(&point, &rotation, &point);
    sh3_vu_add4(&end.first, &point, &state->actor->position);
    end.first.v[1] -= 750.0f;
    handle = collision_add_body(&start, &end, state->actor, enemy_20c_body_callback, 0);

    start.second.v[3] = 0.0f;
    point.v[0] = 0.0f;
    point.v[1] = 0.0f;
    point.v[2] = -175.0f;
    point.v[3] = 1.0f;
    sh3_transform_vector(&point, &rotation, &point);
    sh3_vu_add4(&end.first, &point, &state->actor->position);
    end.first.v[1] -= 750.0f;
    collision_add_body(&start, &end, state->actor, enemy_20c_body_callback, handle);
}

void enemy_20c_body_callback(void) {}

void enemy_20c_action_start(unsigned char * object0)
{
    unsigned char * value0;
    float value1;
    int value2;

    value0 = *(unsigned char * *)(object0 + 4);
    value1 = *(float *)(value0 + 0x34);
    value2 = *(int *)(value0 + 0xc4);
    enemy_20c_jet_start(value0, value2, value1);
    enemy_set_action(object0, 1);
}

void enemy_20c_action_jet(State2 *state)
{
    Actor *body = state->actor;
    if (state->timer < 0.0f && !enemy_20c_jet_is_active(body->type_variant))
        enemy_20c_jet_set_active(body->type_variant, 1);
    if (state->timer < -state->delay && enemy_20c_jet_is_active(body->type_variant)) {
        enemy_20c_jet_set_active(body->type_variant, 0);
        state->timer = 4.0f + 10.0f * math_random_float();
        state->delay = 1.0f + 4.0f * math_random_float();
    }
    if (OVL_01f6f550() && !enemy_20c_jet_is_active(body->type_variant))
        enemy_20c_jet_set_active(body->type_variant, 1);
    state->timer -= frame_get_seconds();
    if (enemy_20c_jet_is_active(body->type_variant)) {
        Vec4 a, b;
        enemy_20c_get_jet_points(body, (Vector *)&a, (Vector *)&b);
        b.w = 250.0f;
        battle_queue_attack_directed(body, &a, &b, 0xda);
    }
    enemy_20c_update_collision(state);
}

void enemy_20c_action_dead(State2 *state)
{
    Actor *body = state->actor;
    if (OVL_01f6f550()) {
        if (!enemy_20c_jet_is_active(body->type_variant))
            enemy_20c_jet_set_active(body->type_variant, 1);
    } else if (enemy_20c_jet_is_active(body->type_variant)) {
        enemy_20c_jet_set_active(body->type_variant, 0);
    }
    if (enemy_20c_jet_is_active(body->type_variant)) {
        Vec4 a, b;
        enemy_20c_get_jet_points(body, (Vector *)&a, (Vector *)&b);
        b.w = 250.0f;
        battle_queue_attack_directed(body, &a, &b, 0xda);
    }
}

void enemy_20c_request_blood_hit(State *state, Actor_313960 *actor, void *first, void *second, int third)
{
    if (!(state->blood_hit_timer <= 0.300000012f)) {
        effect_request_blood_hit(actor, first, second, third);
        state->blood_hit_timer = 0.0f;
    }
}
