/* Stage file hospital_turning_00. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/hospital_turning_00.h"
#include "game/character/character_core.h"
#include "game/collision/collision_body.h"
#include "game/combat/battle_interface.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/hospital_turning_00_splashes.h"
#include "game/effect/screen_fade.h"
#include "game/effect/water_contact_points.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/map/map_part_transform.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/save_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Entry Entry;
typedef struct Slot Slot;
typedef struct Entity Entity;

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Provisional event, character, and cue types. */
typedef struct { float time; void *data; } Cue;
/* Consecutive slots hold a pointer to a table entry and a state flag. */
struct Entry {
    int part;
    int room;
    int shadow_group;
    int shadow_part;
    void *walls;
    int movement;
    int trigger_flag;
    int moved_flag;
};
struct Slot {
    Entry *entry;
    int state;
    int vibration_toggle;
    float elapsed_seconds;
};
/* Stage object and flag roles inferred. */

/* Thirteen 80-byte rotor records end where the next stage state begins. */
struct Entity {
    float matrix[4][4];
    int part;
    float angle;
    float turn_speed;
    int other;
};
/* Position and stage flags are inferred from the accessed offsets. */

typedef struct { char opaque[0x20]; Vector position; } Actor;

/* Field names infer an elapsed time and a bounded value. */
typedef struct {
    float direction[4];
    float min_speed, max_speed, speed, speed_change, elapsed_seconds;
} Motion;

extern Actor *character_get_player(void);
extern void *character_find(int, int);
extern int sound_se_play_at(int, Vector *, int, int, float, float);
extern int event_play_cutscene(void *, void *);
extern int shadow_background_hide_begin(int);
extern int shadow_background_hide_part(int, int);
extern int shadow_background_move_begin(int);
extern int shadow_background_move_part(int, int, int);
extern void player_get_position(float *);
extern float math_wrap_angle(float);
extern float math_random_float(void);
extern void memory_clear(void *, unsigned int);
extern void background_part_set_matrix(int, Matrix *);
extern int background_part_copy_base_matrix(int, void *);
extern void battle_request_stage_attack(int, Vector *, Vector *, unsigned short);
extern unsigned event_flags_0[];
extern unsigned event_flags_64;
extern unsigned event_flags_672;
extern unsigned event_flags_864;
extern char hospital_turning_00_room_188_before_walls[];
extern char hospital_turning_00_rotor_guard_walls[];
extern char hospital_turning_00_movie_subtitle_times[];
extern char hospital_turning_00_gate_even_vibration[];
extern char hospital_turning_00_gate_odd_vibration[];
extern char hospital_turning_00_rumble_vibration[];
extern Cue hospital_turning_00_boss_intro_vibration_cues[];
extern char hospital_turning_00_boss_intro_cutscene_record[];
extern char hospital_turning_00_boss_intro_cutscene_fades[];
extern Cue hospital_turning_00_boss_end_vibration_cues[];
extern char hospital_turning_00_boss_end_cutscene_record[];
extern char hospital_turning_00_boss_end_cutscene_fades[];
extern Entry hospital_turning_00_gate_table[];
extern int hospital_turning_00_rotor_part_ids[];
extern const Vector hospital_turning_00_initial_flow_direction;
extern int hospital_turning_00_room_is_started;
extern float hospital_turning_00_entry_guard_seconds;
extern float hospital_turning_00_hit_delay_seconds;
extern int hospital_turning_00_play_movie_step;
extern Cue *hospital_turning_00_boss_end_vibration_cue;
extern int hospital_turning_00_boss_end_step;
extern Cue *hospital_turning_00_boss_intro_vibration_cue;
extern int hospital_turning_00_intro_streams_were_faded;
extern int hospital_turning_00_boss_intro_step;
extern volatile float hospital_turning_00_flow_min_speed;
extern float hospital_turning_00_flow_max_speed;
extern float hospital_turning_00_flow_speed;
extern float hospital_turning_00_flow_speed_change;
extern volatile unsigned int event_flags_608;
extern unsigned int event_flags_640;

int hospital_turning_00_play_boss_intro(void)
{
    int done;
    void *actor;
    float frame;
    switch (hospital_turning_00_boss_intro_step) {
    case 0:
        screen_fade_start(2, 0.0f);
        hospital_turning_00_intro_streams_were_faded = 0;
        hospital_turning_00_boss_intro_vibration_cue = hospital_turning_00_boss_intro_vibration_cues;
        hospital_turning_00_boss_intro_step++;
        break;
    }
    done = event_play_cutscene(hospital_turning_00_boss_intro_cutscene_record, hospital_turning_00_boss_intro_cutscene_fades);
    actor = character_find(0x213, 0x136);
    if (!done) {
        frame = cutscene_get_frame();
        if (frame > 0.0f && !hospital_turning_00_intro_streams_were_faded) {
            hospital_turning_00_intro_streams_were_faded++;
            if (sound_stream_get_id(0) == 0x2734 || sound_stream_get_id(0) == 10) sound_stream_fade_out(0, 3);
            if (sound_stream_get_id(1) == 0x2734 || sound_stream_get_id(1) == 10) sound_stream_fade_out(1, 3);
        }
        while (hospital_turning_00_boss_intro_vibration_cue->time > 0.0f) {
            if (hospital_turning_00_boss_intro_vibration_cue->time <= frame) {
                pad_vibration_play(0, 1.0f, hospital_turning_00_boss_intro_vibration_cue->data);
                hospital_turning_00_boss_intro_vibration_cue++;
            } else break;
        }
        if ((frame >= 1584.0f && frame <= 1717.0f) || (frame >= 2633.0f && frame <= 2703.0f))
            pad_vibration_play(0, 0.4f, hospital_turning_00_rumble_vibration);
        if (frame >= 2143.0f && frame <= 2442.0f)
            pad_vibration_play(0, frame < 2330.0f ? (frame - 2143.0f) / 187.0f : 1.0f, hospital_turning_00_rumble_vibration);
        battle_set_character_active(0x213, 0x136, 0);
        character_set_visible(actor, 0);
    } else {
        battle_set_character_active(0x213, 0x136, 1);
        character_set_visible(actor, 1);
        sound_stream_fade_out(2, 2);
        sound_stream_play(0x2769, 3, 1, 1.0f);
        pad_vibration_stop(0);
        player_request_event_action(0);
        screen_fade_start(5, 0.5f);
    }
    return done;
}

int hospital_turning_00_play_boss_end(void)
{
    int result;
    void *actor;
    float now;
    switch (hospital_turning_00_boss_end_step) {
    case 0:
        screen_fade_start(3, 0.5f);
        event_flags_864 |= 1u << 29;
        hospital_turning_00_boss_end_vibration_cue = hospital_turning_00_boss_end_vibration_cues;
        ++hospital_turning_00_boss_end_step;
        /* Fall through. */
    case 1:
        if (!screen_fade_get_state(2))
            return 0;
        actor = character_find(0x213, 0x136);
        battle_set_character_active(0x213, 0x136, 0);
        character_set_visible(actor, 0);
        ++hospital_turning_00_boss_end_step;
        break;
    }
    result = event_play_cutscene(hospital_turning_00_boss_end_cutscene_record, hospital_turning_00_boss_end_cutscene_fades);
    now = cutscene_get_frame();
    if (result) {
        event_flags_864 &= ~(1u << 29);
        pad_vibration_stop(0);
    } else {
        while (hospital_turning_00_boss_end_vibration_cue->time > 0.0f) {
            if (hospital_turning_00_boss_end_vibration_cue->time > now)
                break;
            pad_vibration_play(0, 1.0f, hospital_turning_00_boss_end_vibration_cue->data);
            ++hospital_turning_00_boss_end_vibration_cue;
        }
    }
    return result;
}

/* SH3_RODATA 0x01f70f00 */
int hospital_turning_00_play_movie(void)
{
    unsigned int flags;
    switch (hospital_turning_00_play_movie_step) {
    case 0:
        player_request_event_action(2);
        hospital_turning_00_play_movie_step = 1;
        /* Fall through. */
    case 1:
        if (!event_show_message(0x3d)) return 0;
        screen_fade_start(0xb, 0.5f);
        pad_vibration_stop(0);
        hospital_turning_00_play_movie_step = 2;
        break;
    case 2:
        if (!screen_fade_get_state(2)) return 0;
        hospital_turning_00_play_movie_step = 3;
        /* Fall through. */
    case 3:
        event_start_movie(3, 0x39, hospital_turning_00_movie_subtitle_times);
        flags = event_flags_608;
        hospital_turning_00_play_movie_step = 4;
        event_flags_608 = flags | 0x40;
        break;
    case 4:
        screen_fade_start(5, 0.5f);
        hospital_turning_00_play_movie_step = 5;
        /* Fall through. */
    case 5:
        if (!screen_fade_get_state(4)) return 0;
        hospital_turning_00_play_movie_step = 6;
        /* Fall through. */
    case 6:
        if (!event_show_message(0x3e)) return 0;
        hospital_turning_00_play_movie_step = 7;
        /* Fall through. */
    default:
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

void hospital_turning_00_init_gates(void)
{
    extern Slot hospital_turning_00_gate_states[32];
    Entry *p;
    Slot *slot;
    memory_clear(hospital_turning_00_gate_states, sizeof(hospital_turning_00_gate_states));
    slot = hospital_turning_00_gate_states;
    for (p = hospital_turning_00_gate_table; p->part; ++p, ++slot) {
        slot->entry = p;
        if ((event_flags_0[p->trigger_flag >> 5] >> (p->trigger_flag & 31)) & 1)
            event_flags_0[p->moved_flag >> 5] |= 1u << (p->moved_flag & 31);
        switch (p->movement) {
        case 0:
            slot->state = 0;
            break;
        case 2:
            if ((event_flags_0[p->moved_flag >> 5] >> (p->moved_flag & 31)) & 1)
                slot->state = 1;
            else
                slot->state = 0;
            break;
        default:
            if ((event_flags_0[p->moved_flag >> 5] >> (p->moved_flag & 31)) & 1)
                slot->state = 0;
            else
                slot->state = 1;
            break;
        }
    }
}

void hospital_turning_00_update_gates(void)
{
    extern Slot hospital_turning_00_gate_states[];
    Matrix m;
    int room = map_get_room();
    Slot *e;
    Entry *o;

    for (e = hospital_turning_00_gate_states; (o = e->entry) != 0; ++e) {
        if (o->room != room)
            continue;
        background_part_copy_base_matrix(o->part, &m);
        shadow_background_move_begin((short)o->shadow_group);
        shadow_background_move_part((short)o->shadow_group, (short)o->shadow_part, (short)o->part);
        switch (e->state) {
        case 1:
            m.row[3].v[1] = -1200.0f;
            if (o->movement == 1 && ((event_flags_0[o->trigger_flag >> 5] >> (o->trigger_flag & 31)) & 1)) {
                Vector pos;

                e->state = 2;
                e->elapsed_seconds = 0.0f;
                sh3_copy_quad(&pos, &m.row[3]);
                sound_se_play_at(0x39d0, &pos, 0, 0, 1.0f, 10000.0f);
                if (e->vibration_toggle)
                    pad_vibration_play(0, 1.0f, hospital_turning_00_gate_even_vibration);
                else
                    pad_vibration_play(0, 1.0f, hospital_turning_00_gate_odd_vibration);
                e->vibration_toggle = (e->vibration_toggle + 1) & 1;
            }
            break;
        case 3:
            e->elapsed_seconds += frame_get_seconds();
            m.row[3].v[1] = -1200.0f * e->elapsed_seconds / 1.4f;
            if (!(e->elapsed_seconds < 1.4f)) {
                m.row[3].v[1] = -1200.0f;
                e->elapsed_seconds = 0.0f;
                e->state = 1;
                event_flags_0[o->moved_flag >> 5] |= 1u << (o->moved_flag & 31);
            }
            if (!(m.row[3].v[1] <= -850.0f))
                collision_add_dynamic_walls(o->walls);
            break;
        case 2:
            e->elapsed_seconds += frame_get_seconds();
            m.row[3].v[1] = -1200.0f * (1.4f - e->elapsed_seconds) / 1.4f;
            if (!(e->elapsed_seconds < 1.4f)) {
                m.row[3].v[1] = 0.0f;
                e->elapsed_seconds = 0.0f;
                e->state = 0;
                event_flags_0[o->moved_flag >> 5] |= 1u << (o->moved_flag & 31);
            }
            collision_add_dynamic_walls(o->walls);
            break;
        default:
            m.row[3].v[1] = 0.0f;
            if (o->movement == 2 && ((event_flags_0[o->trigger_flag >> 5] >> (o->trigger_flag & 31)) & 1)) {
                Vector pos;

                e->state = 3;
                e->elapsed_seconds = 0.0f;
                sh3_copy_quad(&pos, &m.row[3]);
                sound_se_play_at(0x39d0, &pos, 0, 0, 1.0f, 10000.0f);
                if (e->vibration_toggle)
                    pad_vibration_play(0, 1.0f, hospital_turning_00_gate_even_vibration);
                else
                    pad_vibration_play(0, 1.0f, hospital_turning_00_gate_odd_vibration);
                e->vibration_toggle = (e->vibration_toggle + 1) & 1;
            }
            collision_add_dynamic_walls(o->walls);
            break;
        }
        background_part_set_matrix(o->part, &m);
    }
}

float hospital_turning_00_get_rotor_speed(int i) {
    extern Entity hospital_turning_00_rotors[]; Entity *p; if (13<=i) return 0.0f; p=&hospital_turning_00_rotors[i]; return p->turn_speed; }

void hospital_turning_00_init_rotors(void)
{
    extern Entity hospital_turning_00_rotors[];
    int *id;
    Entity *e;
    memory_clear(hospital_turning_00_rotors,0x410);
    for(e=hospital_turning_00_rotors,id=hospital_turning_00_rotor_part_ids;*id;++id,++e){
        e->part=*id;
        e->turn_speed=math_random_float()*1.5707964f+0.3926991f;
    }
}

void hospital_turning_00_update_rotors(void)
{
    extern Entity hospital_turning_00_rotors[13];
    int i;
    float position[4];
    for (i = 0; i < 13; ++i) {
        Entity *r = &hospital_turning_00_rotors[i];
        r->angle = math_wrap_angle(r->angle - r->turn_speed * frame_get_seconds());
        background_part_rotate_y(r->part, r->angle);
        background_part_copy_base_matrix(r->part, r->matrix);
    }
    if (!cutscene_get_state()) {
        if (hospital_turning_00_entry_guard_seconds > 0.0f || ((event_flags_608 >> 8) & 1) ||
            player_is_invulnerable() || player_is_held())
            collision_add_dynamic_walls(hospital_turning_00_rotor_guard_walls);
        player_get_position(position);
        if (position[0] >= -17000.0f) {
            float amount;
            if (position[0] > -16000.0f)
                amount = 1.0f;
            else
                amount = (-16000.0f - position[0]) / 1000.0f;
            pad_vibration_play(0, amount, hospital_turning_00_rumble_vibration);
        }
    }
}

int hospital_turning_00_hit_player(void)
{
    Vector right, left;
    int event;
    int done;
    Actor *actor = character_get_player();

    actor->position.f.x += -100.0f;
    sh3_copy_quad(&right, &actor->position);
    sh3_copy_quad(&left, &actor->position);
    event_flags_608 |= 0x100;
    right.f.x += 500.0f;
    left.f.x -= 500.0f;
    event = ((event_flags_608 >> 7) & 1) ? 217 : 219;
    done = (event_flags_640 >> 17) & 1;
    hospital_turning_00_hit_delay_seconds = 0.5f;
    if (!done)
        battle_request_stage_attack(0, &right, &left, event);
    return 1;
}

void hospital_turning_00_update_hit_delay(void)
{
    if ((event_flags_608 >> 8) & 1) {
        if (player_is_invulnerable() || player_is_held()) return;
        hospital_turning_00_hit_delay_seconds -= frame_get_seconds();
        if (hospital_turning_00_hit_delay_seconds <= 0.0f)
            event_flags_608 &= ~0x100u;
    }
}

void hospital_turning_00_enter_room(void)
{
    extern int hospital_turning_00_boss_defeat_elapsed_seconds;
    int room;
    if (!((event_flags_640 >> 16) & 1)) {
        save_data_store_game(0);
        event_flags_640 |= 1u << 16;
    }
    room = map_get_room();
    hospital_turning_00_room_is_started = 0;
    switch (room) {
    case 0xbd:
        hospital_turning_00_boss_end_step = 0;
        hospital_turning_00_entry_guard_seconds = 2.0f;
        hospital_turning_00_boss_intro_step = 0;
        hospital_turning_00_boss_defeat_elapsed_seconds = 0;
        if (!((event_flags_64 >> 16) & 1)) {
            save_data_store_game(0);
            if ((event_flags_672 >> 18) & 1)
                screen_fade_start(2, 0.0f);
        }
        hospital_turning_00_init_rotors();
        hospital_turning_00_init_flow();
        hospital_turning_00_set_flow_speed(150.0f);
        hospital_turning_00_set_flow_change(0.0f);
        break;
    default:
        if (event_get_movie()) {
            screen_fade_start(2, 0.0f);
        } else {
            hospital_turning_00_init_gates();
            hospital_turning_00_play_movie_step = 0;
        }
        break;
    }
}

void hospital_turning_00_start_room(void)
{
    int id=map_get_room();
    hospital_turning_00_room_is_started=1;
    switch(id){
    case 0xbd:
        hospital_turning_00_reset_splashes();
        water_contact_reset_boss_points();
        break;
    }
}

void hospital_turning_00_update_room(void)
{
    extern float hospital_turning_00_boss_defeat_elapsed_seconds;
    if (!hospital_turning_00_room_is_started) hospital_turning_00_start_room();
    switch (map_get_room()) {
    case 189:
        if (!cutscene_get_state() && hospital_turning_00_entry_guard_seconds > 0.0f) hospital_turning_00_entry_guard_seconds -= frame_get_seconds();
        hospital_turning_00_update_rotors();
        hospital_turning_00_update_hit_delay();
        if (cutscene_get_id() == 46) event_set_map_part_flag(1);
        else {
            shadow_background_hide_begin(255);
            shadow_background_hide_part(255, 1);
            shadow_background_hide_part(255, 2);
            shadow_background_hide_part(255, 3);
            shadow_background_hide_part(255, 4);
            shadow_background_hide_part(255, 5);
            shadow_background_hide_part(255, 6);
            shadow_background_hide_part(255, 7);
            shadow_background_hide_part(255, 8);
            shadow_background_hide_part(255, 9);
            shadow_background_hide_part(255, 10);
            shadow_background_hide_part(255, 11);
            shadow_background_hide_part(255, 12);
            shadow_background_hide_part(255, 14);
            shadow_background_hide_part(255, 13);
            shadow_background_hide_part(255, 15);
            shadow_background_hide_part(255, 16);
            shadow_background_hide_part(255, 17);
        }
        if (CHECK(80) && !CHECK(81)) {
            hospital_turning_00_set_flow_speed(150.0f);
            hospital_turning_00_set_flow_change(1.0f);
            water_contact_reset_boss_points();
            SET(81);
        }
        hospital_turning_00_update_flow();
        hospital_turning_00_start_splashes();
        water_contact_update_boss(0, 0);
        if (player_is_dead()) break;
        if (CHECK(657) && !CHECK(617)) {
            hospital_turning_00_boss_defeat_elapsed_seconds += frame_get_seconds();
            if (hospital_turning_00_boss_defeat_elapsed_seconds >= 0.3f) {
                pad_vibration_stop(0);
                sound_stream_fade_out(2, 2);
                SET(617);
            }
        } else if (enemy_is_boss_defeated(3) && !CHECK(657)) {
            hospital_turning_00_boss_defeat_elapsed_seconds = 0.0f;
            SET(657);
        }
        break;
    case 188:
        if (!CHECK(614)) {
            event_set_map_part_flag(1);
            event_set_map_part_flag(6);
            collision_add_dynamic_walls(hospital_turning_00_room_188_before_walls);
            SET(1865);
        } else {
            event_set_map_part_flag(2);
            CLEAR(1865);
        }
    default:
        hospital_turning_00_update_gates();
        break;
    }
}

static inline void install_initial_vector(Vector *dst, const Vector *src)
{
    hospital_turning_00_flow_speed = hospital_turning_00_flow_min_speed;
    sh3_transfer_quad(src, dst);
}
void hospital_turning_00_init_flow(void)
{
    extern Vector hospital_turning_00_flow;
    Vector initial = hospital_turning_00_initial_flow_direction;
    memory_clear((unsigned char *)&hospital_turning_00_flow, 48);
    hospital_turning_00_flow_min_speed = 150.0f;
    hospital_turning_00_flow_max_speed = 500.0f;
    hospital_turning_00_flow_speed_change = 1.0f;
    install_initial_vector(&hospital_turning_00_flow, &initial);
}

/* Source and destination are 16-byte-aligned vectors. */
void hospital_turning_00_get_flow_direction(Vector *output)
{
    extern const Vector hospital_turning_00_flow;
    sh3_copy_quad(output, &hospital_turning_00_flow);
}

void hospital_turning_00_set_flow_speed(float x) { hospital_turning_00_flow_speed=x; }

float hospital_turning_00_get_flow_speed(void) { return hospital_turning_00_flow_speed; }

void hospital_turning_00_set_flow_change(float x) { hospital_turning_00_flow_speed_change=x; }

void hospital_turning_00_update_flow_speed(void)
{
    extern Motion hospital_turning_00_flow;
    Motion *m = &hospital_turning_00_flow;
    hospital_turning_00_flow.elapsed_seconds += frame_get_seconds();
    hospital_turning_00_flow.speed += hospital_turning_00_flow.speed_change * frame_get_seconds();
    if (hospital_turning_00_flow.speed < hospital_turning_00_flow.min_speed)
        m->speed = m->min_speed;
    if (m->speed > m->max_speed)
        m->speed = m->max_speed;
}

void hospital_turning_00_update_flow(void)
{
    float result3;

    hospital_turning_00_update_flow_speed();
    result3 = hospital_turning_00_get_flow_speed();
    water_set_flow_scale(result3);
}
