/* Stage file mall_b_01. */

#include "sprite.h"
#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/mall_b_01.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/room_dust_particles.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_pulse_effect.h"
#include "game/event/event_common.h"
#include "game/event/event_main.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/mode_stack.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/player/player_status.h"
#include "game/sound/sd_sound_control.h"

/* Position and collision request fields are inferred from their uses. */

typedef struct { float time; void *data; } Cue;

typedef float Vector_f6dc10[4] __attribute__((aligned(16)));
typedef struct {
    unsigned char pad00[0x20];
    Vector_f6dc10 position;
} Actor;
typedef struct { char opaque[0x20]; Vector position; } Actor_f6de60;
/* Values written to the screen rectangle have four fractional bits. */
typedef struct { void *texture; int first, last; short type; } Header;

typedef struct {
    Header headers[2];
    Sprite draws[2];
    int fieldA8, fieldAC;
    signed char alpha;
} State;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))
typedef struct { unsigned char work[0xa8]; int step, frame, alpha; } Puzzle;
typedef struct {
    int pitch;
    int reserved;
    volatile float fractionalPitch;
} PitchState;
typedef struct { int ladder_rung_count; float ladder_info_heading; int unused[2]; float ladder_info_x,ladder_info_height,ladder_info_z; } Position;
typedef struct { char unknown[0x20]; Vector position, rotation; } Entity;

extern int character_delete(unsigned short, unsigned short);
extern Actor *character_get_player(void);
extern Entity *character_find(int, int);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, int *, int);
extern int event_get_character_facing(int, int, Matrix *, Vector *);
extern void event_sound_update_loop(int, float *, int, int, int, float, float);
extern int event_sound_start_loop(int, Vector *, int, int, float, float);
extern unsigned char game_data_get_action_level(void);
extern int game_data_get_riddle_level(void);
extern float math_wrap_angle(float);
extern void memory_clear(void *, int);
extern void collision_add_dynamic_walls(const void *);
extern void battle_request_stage_attack(int, const void *, const void *, int);
extern void mall_b_01_gas_request(Vec4 *);
extern unsigned inventory_owned_items_32;
extern void mall_b_01_start_room_sound(void);
extern void mall_b_01_walnut_draw_overlay(State *state);
extern char mall_b_01_room_33_before_walls[];
extern char mall_b_01_room_29_fall_guard_walls_a[];
extern char mall_b_01_room_29_fall_guard_walls_b[];
extern char mall_b_01_room_29_combat_guard_walls[];
extern char mall_b_01_room_37_before_walls[];
extern char mall_b_01_room_37_fall_guard_walls[];
extern char mall_b_01_room_37_after_walls[];
extern char mall_b_01_room_40_fall_guard_walls[];
extern char mall_b_01_room_34_fall_guard_walls_a[];
extern char mall_b_01_room_34_fall_guard_walls_b[];
extern char mall_b_01_movie_subtitle_times[];
extern Cue mall_b_01_bleach_scene_vibration_cues[];
extern char mall_b_01_bleach_scene_cutscene_record[];
extern char mall_b_01_bleach_scene_cutscene_fades[];
extern int mall_b_01_extra_ckn_ids[];
extern float mall_b_01_entry_grace_seconds;
extern int mall_b_01_room_is_started;
extern PitchState mall_b_01_fan_sound_pitch;
extern volatile float mall_b_01_fan_sound_pitch_exact;
extern float mall_b_01_fan_stop_remaining_seconds;
extern int mall_b_01_fan_state;
extern int mall_b_01_push_back_message;
extern int mall_b_01_push_back_step;
extern Cue *mall_b_01_bleach_scene_vibration_cue;
extern int mall_b_01_bleach_scene_step;
extern int mall_b_01_fan_sound_handle;
extern int mall_b_01_room_sound_handle;
extern int mall_b_01_movie_step;
extern unsigned event_flags_160;
extern unsigned int event_flags_192;

/* SH3_RODATA 0x01f72820 */
void mall_b_01_update_room(void)
{
    extern unsigned event_flags_0[];
    extern float mall_b_01_fan_angle;
    extern float mall_b_01_attack_wait_seconds;
    extern float mall_b_01_room_29_sound_position[];
    extern unsigned char game_data_get_riddle_level(void);
    extern char mall_b_01_push_back_walls[];
    if (!mall_b_01_room_is_started) mall_b_01_start_room();
    switch (map_get_room()) {
    case 31:
        if (!CHECK(181)) {
            SET(1595);
            event_set_map_part_flag(1);
        } else CLEAR(1595);
        break;
    case 34:
        if (player_is_in_event_action()) SET(204);
        else CLEAR(204);
        if (player_is_fall_prevented()) {
            collision_add_dynamic_walls(mall_b_01_room_34_fall_guard_walls_a);
            collision_add_dynamic_walls(mall_b_01_room_34_fall_guard_walls_b);
        }
        break;
    case 33:
        if (!CHECK(183)) {
            collision_add_dynamic_walls(mall_b_01_room_33_before_walls);
            SET(1596);
            event_set_map_part_flag(1);
        } else {
            CLEAR(1596);
            shadow_background_hide_begin(19);
            shadow_background_hide_part(19, 8);
        }
        break;
    case 35:
        if (game_data_get_riddle_level() != 0 && !CHECK(184)) {
            if (inventory_has_light()) SET(1598);
            else CLEAR(1598);
            event_set_map_part_flag(1);
        } else {
            CLEAR(1598);
            shadow_background_hide_begin(209);
            shadow_background_hide_part(209, 3);
            shadow_background_hide_part(209, 4);
            shadow_background_hide_part(209, 5);
        }
        break;
    case 41:
        event_set_map_part_flag(2);
        if (CHECK(190)) {
            event_set_map_part_flag(1);
            CLEAR(1600);
        } else SET(1600);
        break;
    case 29:
        if (player_is_in_event_action()) SET(211);
        else CLEAR(211);
        if (player_is_fall_prevented()) {
            collision_add_dynamic_walls(mall_b_01_room_29_fall_guard_walls_a);
            collision_add_dynamic_walls(mall_b_01_room_29_fall_guard_walls_b);
        }
        if (player_is_combat_action_active()) collision_add_dynamic_walls(mall_b_01_room_29_combat_guard_walls);
        if (!CHECK(180)) SET(1594);
        else CLEAR(1594);
        if (CHECK(217)) event_sound_update_loop(0x300f, mall_b_01_room_29_sound_position, 0, 0, mall_b_01_room_sound_handle, CHECK(180) ? 0.5f : 1.0f, 3000.0f);
        break;
    case 40:
        if (player_is_fall_prevented()) collision_add_dynamic_walls(mall_b_01_room_40_fall_guard_walls);
        break;
    case 36:
        if (game_data_get_riddle_level() != 0) SET(1599);
        else CLEAR(1599);
        mall_b_01_update_fan();
        background_part_rotate_z(1, mall_b_01_fan_angle);
        if (!CHECK(187)) event_set_map_part_flag(2);
        else event_set_map_part_flag(1);
        break;
    case 37:
        CLEAR(1603);
        mall_b_01_update_fan();
        background_part_rotate_z(2, mall_b_01_fan_angle);
        background_part_rotate_z(3, mall_b_01_fan_angle);
        background_part_rotate_z(4, mall_b_01_fan_angle);
        if (player_is_fall_prevented()) collision_add_dynamic_walls(mall_b_01_room_37_fall_guard_walls);
        if (game_data_get_riddle_level() <= 0) {
            shadow_background_hide_begin(34);
            shadow_background_hide_part(34, 1);
            break;
        }
        if (!player_is_invulnerable() && !player_is_held() && mall_b_01_entry_grace_seconds > 0.0f)
            mall_b_01_entry_grace_seconds -= frame_get_seconds();
        if (!CHECK(29)) {
            collision_add_dynamic_walls(mall_b_01_room_37_before_walls);
            event_set_map_part_flag(7);
            SET(1603);
            if (player_is_invulnerable() || player_is_held() || mall_b_01_entry_grace_seconds > 0.0f)
                collision_add_dynamic_walls(mall_b_01_push_back_walls);
        }
        if (CHECK(31)) {
            shadow_background_hide_begin(34);
            shadow_background_hide_part(34, 1);
            collision_add_dynamic_walls(mall_b_01_room_37_after_walls);
            event_set_map_part_flag(8);
            if (!CHECK(188)) {
                if (mall_b_01_entry_grace_seconds <= 0.0f && !player_is_invulnerable()) mall_b_01_attack_wait_seconds += frame_get_seconds();
                if (mall_b_01_attack_wait_seconds > 3.0f) {
                    mall_b_01_hit_player();
                    mall_b_01_attack_wait_seconds = 0.0f;
                }
            }
        }
        break;
    }
}

void mall_b_01_start_room(void)
{
    extern unsigned event_flags_0;
    extern Vector mall_b_01_fan_sound_position;
    Entity *entity;
    mall_b_01_room_is_started = 1;
    switch (map_get_room()) {
    case 0x1d: {
        Matrix *objects[4];
        int sizes[4];
        Vector rotation;
        mall_b_01_start_room_sound();

        entity = character_find(0x102d, 0x3d);
        if (entity) {
            event_get_locator_matrices(objects, sizes, 6);
            event_get_character_facing(0x102d, 0, objects[0], &rotation);
            sh3_transfer_quad(&objects[0]->row[3], &entity->position);
            sh3_transfer_quad(&rotation, &entity->rotation);
        }
        entity = character_find(0x102d, 0x3e);
        if (entity) {
            event_get_locator_matrices(objects, sizes, 7);
            event_get_character_facing(0x102d, 0, objects[0], &rotation);
            sh3_transfer_quad(&objects[0]->row[3], &entity->position);
            sh3_transfer_quad(&rotation, &entity->rotation);
        }
        entity = character_find(0x102d, 0x3f);
        if (entity) {
            event_get_locator_matrices(objects, sizes, 8);
            event_get_character_facing(0x102d, 0, objects[0], &rotation);
            sh3_transfer_quad(&objects[0]->row[3], &entity->position);
            sh3_transfer_quad(&rotation, &entity->rotation);
        }
        break;
    }
    case 0x28: {
        Matrix *objects[4];
        int sizes[4];
        Vector rotation;
        entity = character_find(0x102d, 0x41);
        if (entity) {
            event_get_locator_matrices(objects, sizes, 4);
            event_get_character_facing(0x102d, 0, objects[0], &rotation);
            sh3_transfer_quad(&objects[0]->row[3], &entity->position);
            sh3_transfer_quad(&rotation, &entity->rotation);
        }
        break;
    }
    case 0x24:
        if (!((event_flags_160 >> 27) & 1))
            mall_b_01_fan_sound_handle = event_sound_start_loop(0x300d, &mall_b_01_fan_sound_position, 0, 0, 1.0f, 5000.0f);
        break;
    case 0x25: {
        Matrix *objects[4];
        int sizes[4];
        Vector rotation;
        if (!((event_flags_160 >> 27) & 1))
            mall_b_01_fan_sound_handle = event_sound_start_loop(0x300d, &mall_b_01_fan_sound_position, 0, 0, 1.0f, 5000.0f);
        if ((unsigned char)game_data_get_riddle_level()) {
            if (!((event_flags_0 >> 31) & 1)) {
                player_end_invulnerability();
                room_insect_place_flying();
            } else {
                room_insect_place_dead();
            }
        }
        if (((event_flags_0 >> 31) & 1) && !((event_flags_160 >> 28) & 1)) {
            player_end_invulnerability();
            effect_request_tint_pulse();
        }
        entity = character_find(0x102d, 0x40);
        if (entity) {
            event_get_locator_matrices(objects, sizes, 5);
            event_get_character_facing(0x102d, 0, objects[0], &rotation);
            sh3_transfer_quad(&objects[0]->row[3], &entity->position);
            sh3_transfer_quad(&rotation, &entity->rotation);
        }
        break;
    }
    }
}

void mall_b_01_start_room_sound(void)
{
    extern Vector mall_b_01_room_29_sound_position;
    Matrix *matrices[4];
    int counts[4];
    float gain;
    if (((event_flags_192 >> 25) & 1u) == 0) {
        if ((event_flags_160 >> 20) & 1u)
            gain = 0.5f;
        else
            gain = 1.0f;
        event_get_locator_matrices(matrices, counts, 1);
        sh3_copy_quad(&mall_b_01_room_29_sound_position, &matrices[0]->row[3]);
        mall_b_01_room_sound_handle = event_sound_start_loop(0x300f, &mall_b_01_room_29_sound_position, 0, 0, gain, 3000.0f);
        event_flags_192 |= 0x2000000u;
    }
}

void mall_b_01_stop_room_sound(void)
{
    if((event_flags_192>>25)&1){
        event_sound_stop_loop(0x300f,mall_b_01_room_sound_handle);
        event_flags_192&=~(1u<<25);
    }
}

int mall_b_01_play_movie(void)
{
    switch(mall_b_01_movie_step){
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.5f);
        ++mall_b_01_movie_step;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        event_start_movie(2,0x22,mall_b_01_movie_subtitle_times);
        ++mall_b_01_movie_step;
        break;
    default:
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

int mall_b_01_toggle_fan(void)
{
    extern unsigned event_flags_0;
    if (!((event_flags_160 >> 25) & 1)) {
        player_request_event_action(2);
        event_flags_160 |= 1u << 25;
    }
    if (!((event_flags_160 >> 26) & 1)) {
        if (!event_show_message(0x24))
            return 0;
        if (!event_get_message_choice()) {
            event_flags_160 |= 1u << 26;
            event_flags_160 |= 1u << 27;
            sound_se_play(0x300e, 1.0f, 0.0f);
        }
    } else if ((event_flags_160 >> 27) & 1) {
        if (!event_show_message(0x26))
            return 0;
        if (!event_get_message_choice()) {
            event_flags_160 &= ~(1u << 27);
            sound_se_play(0x300e, 1.0f, 0.0f);
            if (((event_flags_0 >> 31) & 1) && !((event_flags_160 >> 28) & 1))
                event_flags_160 |= 1u << 28;
        }
    } else {
        if (!event_show_message(0x25))
            return 0;
        if (!event_get_message_choice()) {
            event_flags_160 |= 1u << 27;
            sound_se_play(0x300e, 1.0f, 0.0f);
        }
    }
    player_request_event_action(0);
    event_flags_160 &= ~(1u << 25);
    return 1;
}

/* SH3_RODATA 0x01f727a0 */
static const Vec4 position = {51250.0f, 0.0f, 58000.0f, 0.0f};
int mall_b_01_play_bleach_scene(void)
{
    switch (mall_b_01_bleach_scene_step) {
    case 0:
        screen_fade_start(3, 0.3f);
        global_flag_set(7);
        ++mall_b_01_bleach_scene_step;
    case 1:
        if (!screen_fade_get_state(2))
            return 0;
        mall_b_01_bleach_scene_vibration_cue = mall_b_01_bleach_scene_vibration_cues;
        ++mall_b_01_bleach_scene_step;
        break;
    }
    if (!event_play_cutscene(mall_b_01_bleach_scene_cutscene_record, mall_b_01_bleach_scene_cutscene_fades)) {
        Vec4 point = position;
        float now = cutscene_get_frame();
        if (now > 115.0f)
            mall_b_01_gas_request(&point);
        if (mall_b_01_bleach_scene_vibration_cue->time > 0.0f && mall_b_01_bleach_scene_vibration_cue->time <= now) {
            pad_vibration_play(0, 1.0f, mall_b_01_bleach_scene_vibration_cue->data);
            ++mall_b_01_bleach_scene_vibration_cue;
        }
        return 0;
    }
    if ((inventory_owned_items_32 >> 12) & 1)
        inventory_owned_items_32 &= ~0x1000u;
    if ((inventory_owned_items_32 >> 16) & 1)
        inventory_owned_items_32 &= ~0x10000u;
    pad_vibration_stop(0);
    return 1;
}

int mall_b_01_push_player_back(void)
{
    extern const char mall_b_01_push_back_walls[];
    Actor *actor;
    Vector_f6dc10 east, west;
    unsigned int flags = event_flags_192;
    if (!((flags >> 20) & 1)) {
        mall_b_01_push_back_step = 0;
        if ((flags >> 21) & 1)
            mall_b_01_push_back_message = 0x1b;
        else
            mall_b_01_push_back_message = 0x1a;
        event_flags_192 |= 0x100000;
    }
    if (player_is_dead()) {
        message_reset_style();
        mall_b_01_push_back_step = 3;
    }
    if (mall_b_01_push_back_step)
        collision_add_dynamic_walls(mall_b_01_push_back_walls);
    switch (mall_b_01_push_back_step) {
    case 0:
        actor = character_get_player();
        actor->position[0] += -50.0f;
        sh3_copy_quad(&east, &actor->position);
        sh3_copy_quad(&west, &actor->position);
        east[0] += 1000.0f;
        west[0] -= 1000.0f;
        battle_request_stage_attack(0, &east, &west, 0xd9);
        ++mall_b_01_push_back_step;
        goto inactive;
    case 1:
        actor = character_get_player();
        if (!(actor->position[0] <= 52900.0f))
            actor->position[0] += -50.0f;
        if (!player_has_damage_reaction_ended())
            goto inactive;
        event_clear_cancel_request();
        player_request_event_action(2);
        ++mall_b_01_push_back_step;
    case 2:
        if (!event_show_message(mall_b_01_push_back_message))
            goto inactive;
        ++mall_b_01_push_back_step;
        break;
    }
    flags = event_flags_192;
    if (!((flags >> 21) & 1))
        event_flags_192 = flags | 0x200000;
    event_flags_192 &= ~0x100000u;
    player_request_event_action(0);
    return 1;
inactive:
    return 0;
}

int mall_b_01_hit_player(void)
{
    extern Actor_f6de60 *character_get_player(void);
    Vector right, left;
    Actor_f6de60 *actor = character_get_player();
    actor->position.f.x += -50.0f;
    sh3_copy_quad(&right, &actor->position);
    sh3_copy_quad(&left, &actor->position);
    right.f.x += 500.0f;
    left.f.x -= 500.0f;
    battle_request_stage_attack(0, &right, &left, 218);
    return 1;
}

int mall_b_01_view_picture_vis(void)
{
    mode_stack_push();
    if(!mode_stack_get()) player_request_event_action(2);
    mode_stack_pop();
    if(!event_show_picture_with_message(((event_flags_160>>30)&1)?0x45:0x47,0x28)) return 0;
    player_request_event_action(0);
    return 1;
}

void mall_b_01_walnut_draw_overlay(State *state)
{
    Header *h = &state->headers[1];
    Sprite *d = &state->draws[1];
    h->texture = picture_get_buffer(0);
    h->first = -1;
    h->last = -1;
    h->type = 2;
    picture_queue_upload(h);
    memory_clear(d, sizeof(*d));
    (*(void **)&d->texture) = picture_get_buffer(0);
    d->unk04 = -1;
    d->clut = -1;
    d->flags |= 1;
    d->coordinate[0] = 0;
    d->coordinate[1] = 0;
    d->coordinate[2] = 48 * 16;
    d->coordinate[3] = 48 * 16;
    d->flags &= ~8;
    d->flags |= 4;
    d->corner[0][0] = 19 * 16;
    d->corner[0][1] = 54 * 16;
    d->corner[1][0] = 67 * 16;
    d->corner[1][1] = 54 * 16;
    d->flags |= 2;
    d->corner[2][0] = 19 * 16;
    d->corner[2][1] = 102 * 16;
    d->corner[3][0] = 67 * 16;
    d->corner[3][1] = 102 * 16;
    d->flags |= 128;
    d->color[0] = 128;
    d->color[1] = 128;
    d->color[2] = 128;
    d->flags |= 16;
    d->color[3] = state->alpha;
    ((unsigned char *)&d->blend)[0] = 0;
    ((unsigned char *)&d->blend)[1] = 1;
    ((unsigned char *)&d->blend)[2] = 0;
    ((unsigned char *)&d->blend)[3] = 1;
    ((unsigned char *)&d->blend)[4] = 0;
    d->flags |= 32;
    d->unk35[0] = 1;
    d->unk35[1] = 6;
    d->unk35[2] = 0;
    d->unk35[3] = 0;
    d->unk35[4] = 0;
    d->unk35[5] = 0;
    d->unk35[6] = 1;
    d->unk35[7] = 1;
    d->flags |= 64;
    d->order = 3;
    picture_queue_draw(d);
}

void mall_b_01_walnut_draw_background(Sprite *a)
{
    Sprite *b=(Sprite *)((char *)a+0x20);
    a->texture=(int)picture_get_buffer(1);
    a->unk04=-1;
    a->clut=-1;
    a->corner[0][0]=0;
    picture_queue_upload(a);
    memory_clear(b,sizeof(*b));
    b->texture=(int)picture_get_buffer(1);
    b->unk04=-1;
    b->clut=-1;
    b->flags|=1;
    b->order=1;
    picture_queue_draw(b);
}

void mall_b_01_walnut_draw(unsigned char * object0)
{
    int value2;

    mall_b_01_walnut_draw_background((Sprite *)object0);
    value2 = *(int *)(object0 + 0xb0);
    if (value2 != 0) {
        mall_b_01_walnut_draw_overlay((State *)object0);
    }
}

/* SH3_RODATA 0x01f72800 */
int mall_b_01_use_walnut(void)
{
    extern unsigned event_flags_0[];
    Puzzle *p = memory_segment_get_address(9);
    if (!CHECK(189)) {
        memory_clear(p, sizeof(*p));
        p->alpha = 128;
        event_reset_message();
        SET(189);
        sound_se_play(0x300c, 1.0f, 0.0f);
    }
    switch (p->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(69, 1);
        picture_load_to_buffer(70, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        p->step = 1;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            p->step = 2;
        }
        break;
    case 2:
        mall_b_01_walnut_draw((unsigned char *)p);
        if (screen_fade_get_state(4)) p->step = 3;
        break;
    case 3:
        mall_b_01_walnut_draw((unsigned char *)p);
        if (pad_is_action_on_in_mode(0, 0, 1, 0x80000)) p->step = 4;
        break;
    case 4:
        mall_b_01_walnut_draw((unsigned char *)p);
        event_dim_background(1);
        if (event_show_message(41)) {
            event_reset_message();
            p->step = 5;
        }
        break;
    case 5:
        if (p->frame < 8) {
            ++p->frame;
            p->alpha = (8 - p->frame) * 128 / 8;
        } else {
            p->alpha = 0;
            p->step = 6;
            sound_se_play(0x2b21, 1.0f, 0.0f);
        }
        mall_b_01_walnut_draw((unsigned char *)p);
        event_dim_background(1);
        break;
    case 6:
        mall_b_01_walnut_draw((unsigned char *)p);
        event_dim_background(1);
        if (event_show_message(64)) {
            event_reset_message();
            p->step = 7;
        }
        break;
    case 7:
        mall_b_01_walnut_draw((unsigned char *)p);
        event_dim_background(1);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        if (screen_fade_get_state(2)) p->step = 8;
        break;
    default:
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        CLEAR(189);
        mall_b_01_remove_ckn();
        return 1;
    }
    return 0;
}

int mall_b_01_set_event_flag(void)
{
    int value0;

    value0 = ((int)event_flags_192);
    event_flags_192 = (unsigned int)((value0 | 16));
    return 1;
}

void mall_b_01_remove_ckn(void)
{
    int *id;
    int level = game_data_get_action_level();
    if (level <= 1) return;
    for (id = mall_b_01_extra_ckn_ids; *id; ++id) character_delete(0x201, *id);
}

void mall_b_01_update_fan(void)
{
    extern unsigned event_flags_0[];
    extern float mall_b_01_fan_angle;
    extern float mall_b_01_fan_sound_position[];
    float gain;
    int delta;
    switch (mall_b_01_fan_state) {
    case 0:
        mall_b_01_fan_sound_pitch_exact = 0.0f;
        mall_b_01_fan_sound_pitch.pitch = 0;
        gain = 1.0f;
        delta = 0;
        mall_b_01_fan_angle = math_wrap_angle(mall_b_01_fan_angle - 17.278761f * frame_get_seconds());
        if (CHECK(187)) {
            mall_b_01_fan_stop_remaining_seconds = 15.0f;
            mall_b_01_fan_state = 2;
        }
        break;
    case 2:
        mall_b_01_fan_stop_remaining_seconds -= frame_get_seconds();
        if (mall_b_01_fan_stop_remaining_seconds > 0.0f) {
            mall_b_01_fan_angle = math_wrap_angle(mall_b_01_fan_angle - mall_b_01_fan_stop_remaining_seconds * (17.278761f * frame_get_seconds()) / 15.0f);
            if (mall_b_01_fan_sound_pitch.pitch < -1299) delta = 0;
            else {
                float step = -130.0f * frame_get_seconds();
                float updated = mall_b_01_fan_sound_pitch_exact + step;
                float pitch = (float)*(volatile int *)&mall_b_01_fan_sound_pitch.pitch;
                mall_b_01_fan_sound_pitch_exact = updated;
                delta = mall_b_01_fan_sound_pitch.fractionalPitch - pitch;
            }
            if (mall_b_01_fan_stop_remaining_seconds > 5.0f) gain = 1.0f;
            else gain = mall_b_01_fan_stop_remaining_seconds / 5.0f;
        } else {
            gain = 0.0f;
            delta = gain;
            mall_b_01_fan_state = 1;
            event_sound_stop_loop(0x300d, mall_b_01_fan_sound_handle);
        }
        if (!CHECK(187)) {
            mall_b_01_fan_state = 0;
            gain = 1.0f;
            delta = -mall_b_01_fan_sound_pitch.pitch;
            mall_b_01_fan_sound_pitch.pitch = 0;
        }
        break;
    default:
        mall_b_01_fan_sound_pitch_exact = 0.0f;
        mall_b_01_fan_sound_pitch.pitch = 0;
        gain = 0.0f;
        delta = gain;
        if (!CHECK(187)) {
            gain = 1.0f;
            mall_b_01_fan_state = 0;
            mall_b_01_fan_sound_handle = event_sound_start_loop(0x300d, (Vector *)mall_b_01_fan_sound_position, 0, 0, gain, 5000.0f);
        }
        break;
    }
    if (mall_b_01_fan_state != 1) {
        event_sound_update_loop(0x300d, mall_b_01_fan_sound_position, 0, delta, mall_b_01_fan_sound_handle, gain, 5000.0f);
        mall_b_01_fan_sound_pitch.pitch += delta;
    }
}

int mall_b_01_climb_ladder_long(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=48;
        p->ladder_info_x=-20000.0f;
        p->ladder_info_height=1600.0f;
        p->ladder_info_z=-20000.0f;
        p->ladder_info_heading=-1.5707963705062866f;
    }
    return 1;
}

int mall_b_01_climb_ladder_short(void)
{
    if(player_request_event_action(8)){
        Position *p=player_get_ladder_info();
        p->ladder_rung_count=3;
        p->ladder_info_x=63603.96875f;
        p->ladder_info_height=505.20001220703125f;
        p->ladder_info_z=24132.640625f;
        p->ladder_info_heading=0.0f;
    }
    return 1;
}

void mall_b_01_enter_room(void)
{
    extern unsigned event_flags_0[];
    extern int mall_b_01_fan_angle;
    extern int mall_b_01_attack_wait_seconds;
    extern float mall_b_01_fan_sound_position[];
    int id = map_get_room();
    mall_b_01_room_is_started = 0;
    switch (id) {
    case 34:
        SET(1597);
        break;
    case 29:
        if (!event_get_movie()) {
            mall_b_01_movie_step = 0;
            SET(1585);
            CLEAR(217);
            CLEAR(219);
            if (CHECK(209)) {
                player_request_event_action(0);
                CLEAR(209);
            }
        }
        break;
    case 36:
        mall_b_01_fan_sound_position[0] = 19200.0000000000f;
        mall_b_01_fan_sound_position[1] = -1200.0000000000f;
        mall_b_01_fan_sound_position[2] = 56140.0000000000f;
        mall_b_01_fan_sound_position[3] = 1.0f;
        if (!CHECK(186)) mall_b_01_fan_angle = 0;
        if (!CHECK(187)) mall_b_01_fan_state = 0;
        else mall_b_01_fan_state = 1;
        break;
    case 37:
        mall_b_01_bleach_scene_step = 0;
        mall_b_01_attack_wait_seconds = 0;
        mall_b_01_fan_sound_position[0] = 51600.0000000000f;
        mall_b_01_fan_sound_position[1] = -1199.7500000000f;
        mall_b_01_fan_sound_position[2] = 57339.0000000000f;
        mall_b_01_fan_sound_position[3] = 1.0f;
        mall_b_01_entry_grace_seconds = 0.4f;
        if (!CHECK(187)) mall_b_01_fan_state = 0;
        else mall_b_01_fan_state = 1;
        break;
    case 41:
        SET(1586);
        break;
    }
}
