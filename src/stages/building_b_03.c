/* Stage file building_b_03. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "stages/building_b_03.h"
#include "game/camera/camera_control.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/building_b_03_scene_effects.h"
#include "game/effect/screen_fade.h"
#include "game/event/event_common.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/screen_cursor.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

typedef struct Small Small;
typedef struct Region Region;

typedef struct { float time; void *data; } Cue;
struct Small {
    char *handle;
    int from;
    int token;
    short flags;
    short pad;
};
typedef struct { char *handle; int id,token; char pad[0x34]; short active,flags; } Large;
/* The region table supplies source and screen rectangles. Packet field names are provisional. */
typedef struct {
    void *texture;
    int first, last;
    short xy[8];
    int uv[4];
    unsigned char color[4], blend[5], reserved[11];
    short layers;
    short flags;
} DrawPacket;
struct Region {
    int floor;
    int here_flag;
    int arrival_flag;
    int locator;
    char extra_arrival_flags[0x8];
    int lamp_x;
    int lamp_y;
    int lamp_u;
    int lamp_v;
    int cursor_area[4];
};
/* The countdown and transform fields are inferred from the stage code. */

typedef struct {
    char pad[0x8e0];
    Matrix pose;
    char pad920[0x10];
    int current;
    volatile int selected;
} State;
typedef struct {
    char pad0[0x8a0];
    Matrix pose;
    char pad8e0[0x50];
    int id;
    int flags;
    char pad938[0x18];
} State_f6de40;
/* Provisional elevator and floor fields. The destination is assumed to occur in the eight table entries. */
typedef struct {
    char data[0x8d4];
    float start, extra[15], end, other[2];
    int step, skip, state, choice, current, destination, mode, sound;
    float rate, elapsed, duration, height;
} Elevator;

extern int pad_is_action_on_in_mode(int, int, int, int);
extern void pad_vibration_play(int, float, const void *);
extern void pad_vibration_stop(int);
extern int sound_se_play_at(int, const Vector *, int, int, float, float);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **, void *, int);
extern void event_sound_update_loop(int, float *, int, int, int, float, float);
extern int event_sound_start_loop(int, float *, int, int, float, float);
extern void picture_draw(void *);
extern void picture_upload(Small *);
extern void player_get_position(float *);
extern void memory_clear(void *, unsigned int);
extern void collision_add_dynamic_walls(const void *);
extern void background_part_set_matrix(int, const void *);
extern int background_part_copy_base_matrix(int, float *);
extern void deferred_callback_add(void *, void *, int);
extern void cursor_areas_clear(void);
extern int cursor_areas_add(unsigned short, float, float, float, float);
extern unsigned short cursor_areas_find_at(float, float);
extern void effect_building_b_03_smoke_add(void *);
extern unsigned event_flags_32;
extern unsigned event_flags_384;
extern unsigned event_flags_416;
extern unsigned event_flags_1440;
extern unsigned event_flags_1696;
extern unsigned event_flags_1728;
extern unsigned event_flags_2944;
extern unsigned inventory_owned_items_32;
extern void building_b_03_draw_elevator_background(Small *a);
extern char building_b_03_draw_elevator_panel_alt;
extern int building_b_03_update_floor_cursor(State *state);
extern void building_b_03_setup_elevator_panel(State_f6de40 *state);
extern const char building_b_03_room_142_fall_guard_walls[];
extern const char building_b_03_part_landing_vibration[];
extern char building_b_03_elevator_start_stop_vibration[];
extern char building_b_03_elevator_ride_vibration[];
extern Cue building_b_03_burn_picture_vibration_cues[];
extern char building_b_03_burn_picture_cutscene_record[];
extern char building_b_03_burn_picture_cutscene_fades[];
extern char building_b_03_burn_picture_smoke_position[];
extern int building_b_03_elevator_step;
extern float building_b_03_elevator_elapsed_seconds;
extern float building_b_03_part_drop_delay_seconds;
extern float building_b_03_part_drop_height;
extern int building_b_03_picture_message;
extern Cue *building_b_03_burn_picture_vibration_cue;
extern int building_b_03_room_parts_are_set_up;
extern int building_b_03_burn_picture_step;

void building_b_03_update_room(void)
{
    extern float building_b_03_part_drop_elapsed_seconds;
    if (!building_b_03_room_parts_are_set_up)
        building_b_03_setup_room_parts();
    switch (map_get_room()) {
    case 0x93:
        if (!(building_b_03_part_drop_delay_seconds <= 0.0f)) {
            float delta = frame_get_seconds();
            building_b_03_part_drop_delay_seconds -= delta;
        } else if (!(building_b_03_part_drop_height <= 0.0f)) {
            Matrix *source[4];
            void *aux[4];
            Matrix transform;
            float elapsed;
            event_get_locator_matrices(source, aux, 6);
            sh3_store_matrix4(source[0], &transform);
            building_b_03_part_drop_elapsed_seconds += frame_get_seconds();
            elapsed = building_b_03_part_drop_elapsed_seconds;
            building_b_03_part_drop_height = 1500.0f - (1500.0f * elapsed) * elapsed;
            if (building_b_03_part_drop_height <= 0.0f) {
                Vector position;
                building_b_03_part_drop_height = 0.0f;
                sh3_copy_quad(&position, &transform.row[3]);
                sound_se_play_at(0x2b44, &position, 0, 0, 1.0f, 10000.0f);
                pad_vibration_play(0, 1.0f, building_b_03_part_landing_vibration);
            }
            transform.row[3].v[1] -= building_b_03_part_drop_height;
            background_part_set_matrix(2, &transform);
        }
        shadow_background_move_begin(0xdf);
        shadow_background_move_part(0xdf, 12, 2);
        break;
    case 0x90:
        if (!((event_flags_384 >> 16) & 1)) {
            event_set_map_part_flag(8);
            event_flags_1728 |= 8;
        } else {
            event_flags_1728 &= ~8u;
        }
        break;
    case 0x8e:
        if (player_is_fall_prevented())
            collision_add_dynamic_walls(building_b_03_room_142_fall_guard_walls);
        break;
    case 0x92:
        if (!((event_flags_32 >> 13) & 1))
            event_set_map_part_flag(1);
        else
            event_set_map_part_flag(2);
        break;
    }
}

int building_b_03_burn_picture(void)
{
    extern unsigned event_flags_0[];
    int done;
    float frame;
    switch (building_b_03_burn_picture_step) {
    case 0:
        effect_building_b_03_reset_cues();
        screen_fade_start(3, 0.5f);
        global_flag_set(7);
        ++building_b_03_burn_picture_step;
    case 1:
        if (!screen_fade_get_state(2)) return 0;
        building_b_03_burn_picture_vibration_cue = building_b_03_burn_picture_vibration_cues;
        ++building_b_03_burn_picture_step;
    case 2:
        done = event_play_cutscene(building_b_03_burn_picture_cutscene_record, building_b_03_burn_picture_cutscene_fades);
        frame = cutscene_get_frame();
        if (frame > 0.0f) effect_building_b_03_run_cutscene();
        if (frame > 75.0f) effect_building_b_03_smoke_add(building_b_03_burn_picture_smoke_position);
        while (building_b_03_burn_picture_vibration_cue->time > 0.0f) {
            if (!(building_b_03_burn_picture_vibration_cue->time <= frame)) break;
            pad_vibration_play(0, 1.0f, building_b_03_burn_picture_vibration_cue->data);
            ++building_b_03_burn_picture_vibration_cue;
        }
        if (!done) return 0;
        ++building_b_03_burn_picture_step;
    default:
        effect_building_b_03_end_cutscene();
        if ((inventory_owned_items_32 >> 25) & 1) inventory_owned_items_32 &= ~(1u << 25);
        if ((inventory_owned_items_32 >> 26) & 1) inventory_owned_items_32 &= ~(1u << 26);
        if ((inventory_owned_items_32 >> 27) & 1) inventory_owned_items_32 &= ~(1u << 27);
        screen_fade_start(5, 0.5f);
        pad_vibration_stop(0);
        SET(2975);
        return 1;
    }
}

int building_b_03_examine_picture(void)
{
    if(!((event_flags_416>>6)&1)){
        player_request_event_action(2);
        event_flags_416 |= 0x40;
        if(!((event_flags_416>>3)&1)) building_b_03_picture_message=0x19;
        else building_b_03_picture_message=0x1a;
    }
    if(!event_show_message(building_b_03_picture_message)) return 0;
    if(!((event_flags_416>>3)&1)) event_flags_416 |= 8;
    event_flags_1440 |= 0x20;
    event_flags_2944 |= 0x40000000;
    event_flags_416 &= ~0x40u;
    player_request_event_action(0);
    return 1;
}

void building_b_03_draw_elevator_background(Small *a)
{
    Large *b=(Large *)((char *)a+0x20);
    a->handle=picture_get_buffer(1);
    a->from=-1;
    a->token=-1;
    a->flags=0;
    picture_upload(a);
    memory_clear(b,sizeof(*b));
    b->handle=picture_get_buffer(1);
    b->id=-1;
    b->token=-1;
    b->flags|=1;
    b->active=1;
    picture_draw(b);
}

void building_b_03_upload_floor_lamps(char *p)
{
    Small *e=(Small *)(p+16);
    e->handle=picture_get_buffer(0);
    e->from=-1;
    e->token=-1;
    e->flags=2;
    picture_upload(e);
}

void building_b_03_draw_floor_lamp(char *context, int region)
{
    extern Region building_b_03_elevator_floor_table[];
    Region *entry = building_b_03_elevator_floor_table;
    int index = 0;
    do {
        if (entry->floor == region)
            break;
        ++index;
        ++entry;
    } while (index < 8);
    if (index < 8) {
        int u, v, x, y, right, bottom;
        DrawPacket *packet;
        u = entry->lamp_u + 1;
        v = entry->lamp_v + 1;
        x = entry->lamp_x - 255;
        y = entry->lamp_y - 255;
        right = x + 46;
        bottom = y + 46;
        packet=(DrawPacket *)(context+(index+1)*sizeof(DrawPacket)+0x20);
        memory_clear(packet,sizeof(*packet));
        packet->texture=picture_get_buffer(0);
        packet->first=-1;
        packet->last=-1;
        packet->flags|=1;
        packet->color[3]=0x80;
        packet->blend[0]=0;
        packet->blend[1]=1;
        packet->blend[2]=0;
        packet->blend[3]=1;
        packet->blend[4]=0;
        packet->flags|=0x20;
        packet->uv[0]=u*16;
        packet->uv[1]=v*16;
        packet->uv[2]=(u+46)*16;
        packet->uv[3]=(v+46)*16;
        packet->flags &= ~8;
        packet->flags |= 4;
        packet->xy[0]=x*16;
        packet->xy[1]=y*16;
        packet->xy[2]=right*16;
        packet->xy[3]=y*16;
        packet->flags |= 2;
        packet->xy[4]=x*16;
        packet->xy[5]=bottom*16;
        packet->xy[6]=right*16;
        packet->xy[7]=bottom*16;
        packet->flags |= 0x80;
        packet->layers=3;
        picture_draw(packet);
    }
}

void building_b_03_draw_elevator_panel(char *p)
{
    int mode;
    building_b_03_draw_elevator_background((Small *)p);
    building_b_03_upload_floor_lamps(p);
    mode=*(int *)(p+0x934);
    if(mode!=15) building_b_03_draw_floor_lamp(p,mode);
}

 void building_b_03_elevator_queue_draw(void *x) { deferred_callback_add(&building_b_03_draw_elevator_panel_alt, x, 1); }

int building_b_03_update_floor_cursor(State *state)
{
    extern const Region building_b_03_elevator_floor_table[];
    Matrix *models[4];
    int counts[4];
    float x, y;
    int selection;

    game_data_add_play_time();
    screen_cursor_update();
    if (pad_is_action_on_in_mode(0, 0, 1, 2))
        return 1;

    cursor_get_position(&x, &y);
    selection = cursor_areas_find_at(x, y);
    if (pad_is_action_on_in_mode(0, 0, 1, 1)) {
        if (selection) {
            const Region *entry;
            int id;
            sound_se_play(0x4a59, 1.0f, 0.0f);
            entry = &building_b_03_elevator_floor_table[selection - 1];
            id = entry->floor;
            if (!id || (state->current != id && entry->arrival_flag)) {
                state->selected = id;
                if (state->selected != 0) {
                    event_get_locator_matrices(models, counts, entry->locator);
                    sh3_store_matrix4(models[0], &state->pose);
                }
                return 3;
            }
        }
    }
    return 0;
}

void building_b_03_setup_elevator_panel(State_f6de40 *state)
{
    extern const Region building_b_03_elevator_floor_table[];
    extern unsigned int event_flags_0[];
    Matrix *models[4];
    int counts[4];
    const Region *entry;
    int i;

    memory_clear(state, sizeof(*state));
    entry = building_b_03_elevator_floor_table;
    for (i = 0; i < 8; ++i, ++entry) {
        int flag = entry->here_flag;
        if (flag && ((event_flags_0[flag >> 5] >> (flag & 31)) & 1u))
            break;
    }
    state->id = entry->floor;
    event_get_locator_matrices(models, counts, entry->locator);
    sh3_store_matrix4(models[0], &state->pose);
    screen_cursor_init();
    cursor_areas_clear();

    entry = building_b_03_elevator_floor_table;
    for (i = 0; i < 8; ++i, ++entry)
        cursor_areas_add((unsigned short)(i + 1), entry->cursor_area[0], entry->cursor_area[1], entry->cursor_area[2], entry->cursor_area[3]);
    state->flags = 15;
}

/* SH3_RODATA 0x01f6fb80 */
int building_b_03_run_elevator_panel(void)
{
    float gain;
    extern unsigned event_flags_0[];
    extern int building_b_03_elevator_floor_table[][14];
    int i;
    Elevator *e = memory_segment_get_address(9);
    if (!CHECK(385)) {
        SET(385);
        building_b_03_setup_elevator_panel((State_f6de40 *)e);
        player_request_event_action(2);
    }
    switch (e->step) {
    case 0:
        event_reset_background_dim();
        event_start_screen_mode();
        picture_load_to_buffer(17, 1);
        picture_load_to_buffer(16, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        e->step = 1;
    case 1:
        if (!file_server_is_request_done(0, 1)) break;
        if (!screen_fade_get_state(2)) break;
        screen_fade_start(5, 0.8f);
        e->step = 2;
        break;
    case 2:
        building_b_03_elevator_queue_draw(e);
        if (screen_fade_get_state(4)) e->step = 3;
        break;
    case 3:
        e->choice = building_b_03_update_floor_cursor((State *)e);
        if (e->choice) {
            screen_fade_start(4, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
            e->step = 4;
        }
        building_b_03_elevator_queue_draw(e);
        break;
    case 4:
        building_b_03_elevator_queue_draw(e);
        if (!screen_fade_get_state(2)) break;
        event_end_screen_mode();
        screen_fade_start(5, 0.8f);
        if (e->choice == 1) e->step = 8;
        else if (!e->destination) {
            e->destination = e->current;
            e->step = 7;
        } else {
            float pos[4];
            float distance;
            e->elapsed = 0.0f;
            distance = e->current - e->destination;
            e->duration = __s_abs(distance);
            e->duration = 1.5f + 6.0f * (e->duration - 1.0f) / 4.0f;
            e->duration += 2.0f;
            e->rate = (e->end - e->start) / (1.0f + (e->duration - 2.0f));
            e->step = 5;
            screen_fade_start(5, 0.8f);
            player_get_position(pos);
            e->sound = event_sound_start_loop(0x4a57, pos, 0, 0, gain = 1.0f, 5000.0f);
            pad_vibration_play(0, 1.0f, building_b_03_elevator_start_stop_vibration);
        }
        break;
    case 5:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) {
            event_sound_stop_loop(0x4a57, e->sound);
            e->skip = 1;
            e->step = 6;
        } else {
            float pos[4], matrix[16], offset;
            camera_set_shake_level(1);
            player_get_position(pos);
            event_sound_update_loop(0x4a57, pos, 0, 0, e->sound, 1.0f, 5000.0f);
            e->elapsed += frame_get_seconds();
            if (e->elapsed >= e->duration) {
                e->elapsed = e->duration;
                e->step = 6;
                event_sound_stop_loop(0x4a57, e->sound);
                sound_se_play(0x4a58, 1.0f, 0.0f);
                pad_vibration_play(0, 1.0f, building_b_03_elevator_start_stop_vibration);
            } else pad_vibration_play(0, 1.0f, building_b_03_elevator_ride_vibration);
            if (e->elapsed > e->duration - 1.0f) {
                float rampTimeTotal = 2.0f;
                offset = e->rate / rampTimeTotal + e->rate * (e->duration - rampTimeTotal);
                offset += e->rate * (1.0f + e->elapsed - e->duration)
                        - e->rate * (1.0f + e->elapsed - e->duration)
                                  * (1.0f + e->elapsed - e->duration) / rampTimeTotal;
            } else if (e->elapsed > 1.0f) {
                offset = e->rate / 2.0f + e->rate * (e->elapsed - 1.0f);
            } else {
                offset = e->elapsed * (e->rate * e->elapsed) / 2.0f;
            }
            if (e->elapsed >= e->duration) e->height = e->end;
            else e->height = e->start + offset;
            background_part_copy_base_matrix(1, matrix);
            matrix[13] = e->height;
            background_part_set_matrix(1, matrix);
            if (e->step == 5) break;
        }
    case 6:
        if (pad_is_action_on_in_mode(0, 0, 1, 4)) e->skip = 1;
        camera_set_shake_level(0);
        e->elapsed += frame_get_seconds();
        if (!e->skip && e->elapsed < 1.0f + e->duration) break;
        e->step = 7;
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
    case 7:
        for (i = 0; i < 8; ++i) if (e->destination == building_b_03_elevator_floor_table[i][0]) break;
        SET(building_b_03_elevator_floor_table[i][2]);
        SET(building_b_03_elevator_floor_table[i][4]);
        SET(building_b_03_elevator_floor_table[i][5]);
        CLEAR(390);
        CLEAR(391);
        CLEAR(392);
        CLEAR(393);
        CLEAR(407);
        e->step = 8;
    default:
        pad_vibration_stop(0);
        CLEAR(385);
        player_request_event_action(0);
        return 1;
    }
    return 0;
}

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}
static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}
int building_b_03_use_elevator(void)
{
    int result = 0;
    if ((event_flags_384 >> 0x16 & 1) == 0) {
        building_b_03_elevator_step = 0;
        event_flags_384 = event_flags_384 | 0x400000;
        building_b_03_elevator_elapsed_seconds = 0.0f;
        screen_fade_start(3,1.5f);
        event_start_screen_mode();
        sound_se_play(0x4a59, 1.0f, 0.0f);
    }
    building_b_03_elevator_elapsed_seconds += frame_get_seconds();
    switch (building_b_03_elevator_step) {
    case 0:
        if (building_b_03_elevator_elapsed_seconds < 0.5f)
            return 0;
        playSound(0x4a58);
        ++building_b_03_elevator_step;
    case 1:
        if (building_b_03_elevator_elapsed_seconds < 1.5f)
            return 0;
        event_end_screen_mode();
        ++building_b_03_elevator_step;
        break;
    default:
        result = 1;
        event_flags_384 &= 0xffbfffff;
        event_flags_1696 = event_flags_1696 | 0x80000000;
        event_flags_384 |= 0x200;
        event_flags_2944 = event_flags_2944 | 0x2000;

        break;
    }
    return result;
}

void building_b_03_enter_room(void)
{
    extern unsigned building_b_03_part_drop_elapsed_seconds;
    unsigned flags;
    int scene=map_get_room();
    building_b_03_room_parts_are_set_up=(int)(0);
    switch(scene){
    case 0x90: break;
    case 0x92:
        building_b_03_burn_picture_step=(int)(0);
        event_flags_1728 |= 0x10;
        break;
    case 0x93:
        building_b_03_part_drop_elapsed_seconds=0;
        building_b_03_part_drop_delay_seconds=1.0f;
        event_flags_1728|=0x20;
        building_b_03_part_drop_height=1500.0f;
        if (!((event_flags_384>>6)&1) && !((event_flags_384>>7)&1) &&
            !((event_flags_384>>8)&1) && !((event_flags_384>>9)&1))
            event_flags_384 |= 0x80;
        break;
    }
}

void building_b_03_setup_room_parts(void)
{
    extern const Region building_b_03_elevator_floor_table[];
    extern unsigned int event_flags_0[];
    Matrix *models[4];
    int counts[4];
    Matrix pose;
    const Region *entry;
    int flag;
    Matrix **modelsOut;
    int room;

    building_b_03_room_parts_are_set_up = 1;
    room = map_get_room();
    modelsOut = models;
    switch (room) {
    default:
        return;
    case 147:
        event_get_locator_matrices(modelsOut, counts, 6);
        sh3_store_matrix4(models[0], &pose);
        pose.row[3].v[1] -= building_b_03_part_drop_height;
        background_part_set_matrix(2, &pose);

        entry = building_b_03_elevator_floor_table;
        while (1) {
            flag = entry->here_flag;
            if ((event_flags_0[flag >> 5] >> (flag & 31)) & 1u)
                break;
            ++entry;
        }

        event_get_locator_matrices(models, counts, entry->locator);
        sh3_store_matrix4(models[0], &pose);
        background_part_set_matrix(1, &pose);
        break;
    }
}
