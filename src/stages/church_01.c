/* Stage file church_01. */

#include "character.h"
#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "stages/church_01.h"
#include "game/camera/camera_modes.h"
#include "game/character/event_actor_motion.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/screen_fade.h"
#include "game/effect/screen_filter.h"
#include "game/event/event_common.h"
#include "game/input/pad_manager.h"
#include "game/inventory/inventory.h"
#include "game/lighting/light_manager.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/menu/message_text.h"
#include "game/player/player_access.h"
#include "game/sound/sd_sound_control.h"

#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

/* Stage event. Inferred index, transform and callback types. The list must end with a zero ID. */

typedef struct { int id; float at; int extra; } Cue;
typedef struct { char unknown[12]; short kind, id; } Actor;
typedef struct { short area,id; int x,z; short y,angle,a,b,c,d; } Spawn;
typedef struct {
    int reserved;
    short area,id;
    int padding[2];
    float x,y,z,w,pitch,yaw,roll;
    int reserved2,a,d,reserved3[2];
} Placement;
/* Provisional room-specific effects and entity types. */

extern void *character_find(short, short);
extern void character_get_joint_matrix(float (*)[4], short, short, int);
extern int sound_se_play_at(int,Vector *,int,int,float,float);
extern void cutscene_start(void *);
extern void *character_spawn(Placement *);
extern int character_can_spawn_entry(Spawn *);
extern int event_play_cutscene(void *, void *);
extern void event_get_locator_matrices(Matrix **,int *,int);
extern int event_get_character_facing(int, int, const Matrix *, Vector *);
extern int event_play_voiced_scene(int, int, void *);
extern void player_get_position(float *);
extern void player_get_rotation(float *);
extern void player_set_position_and_yaw(float *, float);
extern int math_random_int(void);
extern void memory_clear(void *,int);
extern void camera_set_callback(void *, int, int);
extern void character_set_visible(Character *, int);
extern int character_is_animation_finished(Character *);
extern void effect_request_footprint(Vector *,int,float);
extern int math_matrix_to_angles_negated(Matrix *, Vector *);
extern unsigned event_flags_0[];
extern unsigned int event_flags_864;
extern unsigned event_flags_2528;
extern int church_01_footprint_step;
extern char church_01_tape_camera_alt[];
static void church_01_stop_sound_cues(void);
extern Spawn church_01_character_placements[];
extern char church_01_cassette_tape_subtitle_times[];
extern char church_01_church_map_page_sounds[];
extern char church_01_confessional_cutscene_record[];
extern char church_01_confessional_choice_cutscene_record[];
extern char church_01_confessional_answer_cutscene_record[];
extern char church_01_confessional_cutscene_fades[];
extern char church_01_confessional_answer_cutscene_fades[];
extern char church_01_claudia_diary_page_sounds[];
extern char church_01_birthday_card_page_sounds[];
extern const Vector church_01_tape_camera_position;
extern const Vector church_01_tape_camera_target;
extern char church_01_podium_notebook_page_sounds[];
extern Cue church_01_footprint_list[];
extern char church_01_prop_sound_times[];
extern int church_01_flagged_enemy_numbers[];
extern int church_01_confessional_light_was_on;
extern int church_01_footprint_update_step;
extern Vector church_01_footprint_initial_angles;
extern const Vector church_01_room_251_prop_initial_rotation;
extern const Vector church_01_room_244_prop_initial_rotation;
extern int church_01_prop_is_placed;
extern int church_01_prop_sound_id;
extern float *church_01_prop_sound_next_time;
extern float church_01_prop_sound_elapsed_seconds;
extern float church_01_footprint_elapsed_seconds;
extern int church_01_footprint_entry_index;
extern unsigned event_flags_832;

int church_01_update_footprints(void)
{
    int done=0;
    Vector position;
    Matrix transform;
    Vector direction;
    Matrix *items[4];
    int counts[4];
    switch(church_01_footprint_update_step){
    case 0:
        if(!((event_flags_832>>15)&1)) return 1;
        if((event_flags_832>>16)&1) return 1;
        if(church_01_footprint_step<2) church_01_footprint_step++;
        else if(church_01_footprint_step>=4) church_01_footprint_step=2;
        else if(math_random_int()%3){
            church_01_footprint_step++;
            event_flags_832|=1u<<16;
            done=1;
            break;
        } else church_01_footprint_step=2;
        church_01_footprint_entry_index=0;
        church_01_footprint_update_step=1;
        church_01_footprint_elapsed_seconds=0.0f;
    case 1:
        if(church_01_footprint_list[church_01_footprint_entry_index].id){
            church_01_footprint_elapsed_seconds+=frame_get_seconds();
            if(church_01_footprint_list[church_01_footprint_entry_index].at<church_01_footprint_elapsed_seconds){
                direction=church_01_footprint_initial_angles;
                event_get_locator_matrices(items,counts,church_01_footprint_list[church_01_footprint_entry_index].id);
                sh3_copy_matrix4(&transform, items[0]);
                sh3_transfer_quad(&transform.row[3], &position);
                math_matrix_to_angles_negated(&transform, &direction);
                effect_request_footprint(&position,church_01_footprint_entry_index%2,direction.v[1]);
                sound_se_play_at(0x3cf0,&position,0,0,1.0f,10000.0f);
                if(church_01_footprint_list[church_01_footprint_entry_index].extra) sound_se_play_at(0x3d54,&position,0,0,1.0f,10000.0f);
                church_01_footprint_entry_index++;
            }
        } else church_01_footprint_update_step=2;
        break;
    case 2:
        event_flags_832|=1u<<16;
        done=1;
        break;
    }
    return done;
}

int church_01_take_church_map(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step){
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(church_01_church_map_page_sounds);
        screen_fade_start(3,0.8f);
        church_01_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        church_01_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(0xcd,0x49)) return 0;
        church_01_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

/* SH3_RODATA 0x01f70580 */
int church_01_confessional(void)
{
    extern int church_01_event_step;
    int done = 0;
    switch (church_01_event_step) {
    case 0:
        SET(893);
        player_request_event_action(2);
        sound_stream_fade_out(2, 3);
        church_01_confessional_light_was_on = inventory_has_light();
        church_01_event_step++;
    case 1:
        screen_fade_start(3, 0.5f);
        church_01_event_step++;
    case 2:
        if (!event_play_cutscene(church_01_confessional_cutscene_record, church_01_confessional_cutscene_fades)) break;
        church_01_event_step++;
        cutscene_start(church_01_confessional_choice_cutscene_record);
    case 3:
        cutscene_update();
        if (cutscene_get_state() >= 2) {
            screen_fade_start(5, 0.5f);
            church_01_event_step++;
        }
        break;
    case 4:
        cutscene_update();
        if (event_wait_seconds(0, 1.5f)) {
            church_01_event_step++;
            message_reset_style();
            event_reset_cutscene();
        }
        break;
    case 5:
        cutscene_update();
        if (!event_show_message(39)) return 0;
        if (event_get_message_choice() == 1) {
            done = 1;
            church_01_event_step = 0;
            sound_queued_stream_clear();
            cutscene_end();
            CLEAR(893);
            player_request_event_action(0);
            inventory_set_item_in_use(34, church_01_confessional_light_was_on);
        } else {
            sound_queued_stream_fade_out(5);
            cutscene_end();
            screen_fade_start(3, 0.3f);
            event_reset_message();
            church_01_event_step++;
        }
        break;
    case 6:
        if (!screen_fade_get_state(2)) break;
        church_01_event_step++;
    case 7:
        if (event_play_cutscene(church_01_confessional_answer_cutscene_record, church_01_confessional_answer_cutscene_fades)) {
            done = 1;
            screen_fade_start(5, 0.5f);
            SET(835);
            CLEAR(893);
            player_request_event_action(0);
            inventory_set_item_in_use(34, church_01_confessional_light_was_on);
            church_01_event_step = 0;
        }
        break;
    }
    return done;
}

int church_01_view_st_alessa(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.8f);
        church_01_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        church_01_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(89,68)) return 0;
        church_01_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        if(!screen_fade_get_state(4)) return 0;
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

int church_01_view_st_nicholas(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.8f);
        church_01_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        church_01_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(91,70)) return 0;
        church_01_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        if(!screen_fade_get_state(4)) return 0;
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

int church_01_view_st_jennifer(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step) {
    case 0:
        player_request_event_action(2);
        screen_fade_start(3,0.8f);
        church_01_event_step=1;
    case 1:
        if(!screen_fade_get_state(2)) return 0;
        church_01_event_step=2;
        screen_fade_start(5,0.8f);
    case 2:
        if(!event_show_picture_with_message(90,71)) return 0;
        church_01_event_step=3;
        screen_fade_start(5,0.8f);
    case 3:
        if(!screen_fade_get_state(4)) return 0;
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

int church_01_examine_angel_picture(void)
{
    extern volatile int church_01_event_step;
    switch (church_01_event_step) {
    case 0:
        player_request_event_action(2);
        church_01_event_step = 1;
        /* fall through */
    case 1:
        if (!event_show_message(0x4a)) return 0;
        if (event_get_message_choice() == 1) {
            player_request_event_action(0);
            church_01_event_step = 0;
            return 1;
        }
        screen_fade_start(3, 0.8f);
        church_01_event_step = 2;
        sound_se_play(0x3cf3, 1.0f, 0.0f);
        /* fall through */
    case 2:
        if (!screen_fade_get_state(2)) return 0;
        church_01_event_step = 3;
        /* fall through */
    case 3:
        event_flags_832 |= 1;
        church_01_event_step = 4;
        screen_fade_start(5, 0.8f);
        /* fall through */
    case 4:
        player_request_event_action(0);
        break;
    }
    church_01_event_step = 0;
    return 1;
}

int church_01_read_claudia_diary(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step) {
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(church_01_claudia_diary_page_sounds);
        ++church_01_event_step;
    case 1:
        if(!((event_flags_832>>21)&1)){
            if(!event_show_message(95)) return 0;
            event_reset_message();
        }
        ++church_01_event_step;
    case 2:
        if(!event_show_picture_with_message(28,94)) return 0;
        player_request_event_action(0);
        event_flags_832|=1u<<21;
        break;
    }
    church_01_event_step=0;
    return 1;
}

int church_01_view_birthday_card(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step) {
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(church_01_birthday_card_page_sounds);
        ++church_01_event_step;
    case 1:
        if(!((event_flags_832>>22)&1)){
            if(!event_show_message(97)) return 0;
            event_reset_message();
        }
        ++church_01_event_step;
    case 2:
        if(!event_show_picture_with_message(27,96)) return 0;
        player_request_event_action(0);
        event_flags_832|=1u<<22;
        break;
    }
    church_01_event_step=0;
    return 1;
}

void church_01_tape_camera(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode)
{
    Vector localEye = church_01_tape_camera_position;
    sh3_copy_quad(eye, &localEye);
    *eyeSet = 1;
    {
        Vector localTarget = church_01_tape_camera_target;
        sh3_copy_quad(target, &localTarget);
    }
    *targetSet = 1;
    *mode = 0;
}

int church_01_play_cassette_tape(void)
{
    extern int church_01_event_step;
    float pos[4], rot[4];
    switch (church_01_event_step) {
    case 0:
        screen_fade_start(2, 0.0f);
        screen_fade_start(5, 1.0f);
        SET(893);
        player_request_event_action(2);
        player_get_position(pos);
        player_get_rotation(rot);
        pos[2] -= 750.0f;
        player_set_position_and_yaw(pos, rot[1]);
        camera_set_callback(church_01_tape_camera_alt, 999999, 1);
        ++church_01_event_step;
        break;
    case 1:
        global_flag_set(7);
        screen_filter_request_letterbox(0);
        if (event_play_voiced_scene(10, 43, church_01_cassette_tape_subtitle_times) || pad_is_action_on_in_mode(0, 0, 1, 4)) {
            sound_queued_stream_fade_out(5);
            screen_fade_start(3, 0.5f);
            ++church_01_event_step;
        }
        break;
    case 2:
        if (!screen_fade_get_state(1)) {
            global_flag_clear(7);
            cutscene_voice_stop();
            cutscene_subtitle_stop();
            ++church_01_event_step;
        }
        break;
    case 3:
        event_reset_voiced_scene();
        CLEAR(893);
        player_get_position(pos);
        player_get_rotation(rot);
        pos[2] += 600.0f;
        player_set_position_and_yaw(pos, rot[1]);
        player_request_event_action(0);
        camera_end_callback(1);
        church_01_event_step = 0;
        screen_fade_start(5, 1.0f);
        return 1;
    }
    return 0;
}

int church_01_view_alessa_desk(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step){
    case 0:
        player_request_event_action(0x2);
        ++church_01_event_step;
    case 1:
        if(!event_show_picture_with_message(0x15,0x53)) return 0;
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

int church_01_read_podium_notebook(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step) {
    case 0:
        player_request_event_action(2);
        event_start_page_sounds(church_01_podium_notebook_page_sounds);
        ++church_01_event_step;
        if((event_flags_832>>5)&1) {
            ++church_01_event_step;
            return 0;
        }
    case 1:
        if(!event_show_message(0x5c)) return 0;
        event_reset_message();
        ++church_01_event_step;
    case 2:
        if(!event_show_picture_with_message(1,0x5d)) return 0;
        event_reset_message();
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

int church_01_view_manuscript(void)
{
    extern int church_01_event_step;
    switch(church_01_event_step){
    case 0:
        player_request_event_action(0x2);
        ++church_01_event_step;
    case 1:
        if(!event_show_picture_with_message(0x16,0x4e)) return 0;
        player_request_event_action(0);
        break;
    }
    church_01_event_step=0;
    return 1;
}

 static void church_01_stop_sound_cues(void) {
    extern unsigned int church_01_prop_sound_is_active; church_01_prop_sound_is_active=0; }

void church_01_start_prop_sounds(int first,int second,int third,float *duration)
{
    extern float church_01_prop_sound_is_active;
    extern int church_01_prop_sound_actor_kind;
    extern int church_01_prop_sound_actor_id;
    if(0.0f!=*duration){
        church_01_prop_sound_elapsed_seconds=0.0f;
        church_01_prop_sound_is_active=1.0f;
        church_01_prop_sound_next_time=duration;
        church_01_prop_sound_actor_kind=first;
        church_01_prop_sound_actor_id=second;
        church_01_prop_sound_id=third;
    }
}

static inline void sendSound(int id, float *point, float gain, float range, int mode, int pitch)
{
    sound_se_play_at(id, (Vector *)point, mode, pitch, gain, range);
}
static inline void playAt(int id, float *point, float gain)
{
    sendSound(id, point, gain, 10000.0f, 0, 0);
}
void church_01_update_prop_sounds(void)
{
    extern float church_01_prop_sound_is_active;
    extern short church_01_prop_sound_actor_kind;
    extern short church_01_prop_sound_actor_id;
    float matrix[4][4];
    Actor *actor;
    if (!church_01_prop_sound_is_active) return;
    church_01_prop_sound_elapsed_seconds += frame_get_seconds();
    if (*church_01_prop_sound_next_time <= church_01_prop_sound_elapsed_seconds) {
        ++church_01_prop_sound_next_time;
        actor = character_find(church_01_prop_sound_actor_kind, church_01_prop_sound_actor_id);
        if (actor) {
            character_get_joint_matrix(matrix, actor->kind, actor->id, 0);
            playAt(church_01_prop_sound_id, matrix[3], 1.0f);
        }
    }
    if (0.0f == *church_01_prop_sound_next_time) church_01_prop_sound_is_active = 0.0f;
}

/* Placement and spawn layouts inferred from the strides and member accesses. */
void church_01_spawn_flagged_enemy(void)
{
    int *id;
    event_flags_832 |= 128;
    if ((event_flags_2528 >> 20) & 1) return;
    for(id=church_01_flagged_enemy_numbers;*id;++id) {
        if(!character_find(518,(short)*id)) {
            int kind;
            Spawn *s=church_01_character_placements;
            while(s && (kind=s->area)) {
                if(kind==518 && s->id==*id) break;
                ++s;
            }
            if(s && character_can_spawn_entry(s)) {
                Placement p;
                memory_clear(&p,0x40);
                p.area=s->area;
                p.id=s->id;
                p.x=(float)s->x;
                p.y=(float)s->y;
                p.z=(float)s->z;
                p.yaw=(6.2831855f*(float)s->angle)/4096.0f;
                p.a=s->a;
                p.d=s->d;
                character_spawn(&p);
            }
        }
    }
}

/* SH3_RODATA 0x01f705a0 */
void church_01_enter_room(void)
{
    extern int church_01_event_step;
    short room = map_get_room();
    church_01_prop_is_placed = 0;
    church_01_event_step = 0;
    church_01_footprint_update_step = 0;
    church_01_stop_sound_cues();
    switch (room) {
    case 0xf1:
    case 0xf3:
    case 0xf4:
    case 0xf5:
    case 0xf6:
    case 0xf7:
    case 0xf8:
    case 0xfa:
    case 0xfb:
    case 0xfc:
        break;
    case 0xf2:
        if (event_flags_864 & 1)
            break;
        sound_stream_play(0x32, 3, 1, 1.0f);
        return;
    case 0xf9:
        event_flags_832 &= ~0x8000u;
        event_flags_832 &= ~0x10000u;
        break;
    }
}

void church_01_place_spi_prop(void)
{
    int room = map_get_room();
    church_01_prop_is_placed = 1;
    switch ((short)room) {
    case 251: {
        Matrix pose;
        Vector direction = church_01_room_251_prop_initial_rotation;
        Matrix *models[4];
        int counts[4];
        Character *object = character_find(0x101f, 0x19a);
        Matrix **modelsOut = models;
        if (object != 0) {
            event_get_locator_matrices(modelsOut, counts, 3);
            sh3_store_matrix4(models[0], &pose);
            sh3_transfer_quad(&pose.row[3], &object->position);
            event_get_character_facing(0x101f, 0, models[0], &direction);
            sh3_transfer_quad(&direction, &object->rotation);
            event_actor_play_animation(object, 0x2716, 0);
            character_set_visible(object, 1);
            church_01_start_prop_sounds(object->kind, object->id, 0x3cf5, (float *)church_01_prop_sound_times);
        }
        break;
    }
    case 244: {
        Matrix pose;
        Vector direction = church_01_room_244_prop_initial_rotation;
        Matrix *models[4];
        int counts[4];
        Character *object = character_find(0x101f, 0x19b);
        Matrix **modelsOut = models;
        if (object != 0) {
            event_get_locator_matrices(modelsOut, counts, 7);
            sh3_store_matrix4(models[0], &pose);
            sh3_transfer_quad(&pose.row[3], &object->position);
            event_get_character_facing(0x101f, 0, models[0], &direction);
            sh3_transfer_quad(&direction, &object->rotation);
            event_actor_play_animation(object, 0x2716, 0);
            character_set_visible(object, 1);
            church_01_start_prop_sounds(object->kind, object->id, 0x3cf5, (float *)church_01_prop_sound_times);
        }
        break;
    }
    }
}

/* SH3_RODATA 0x01f705d0 */
void church_01_update_room(void)
{
    short room = map_get_room();
    Character *actor;
    float direction[4], color[4];
    if (!church_01_prop_is_placed) church_01_place_spi_prop();
    switch (room) {
    case 241:
        if (!CHECK(833)) event_set_map_part_flag(1);
        else event_set_map_part_flag(2);
        if (!CHECK(834)) event_set_map_part_flag(12);
        break;
    case 243:
        if (CHECK(828)) {
            color[0] = color[1] = color[2] = 0.2f;
            direction[0] = 0.0f;
            direction[1] = 0.7f;
            direction[2] = -0.7f;
            if (!global_flag_is_set(2)) light_add_directional_world(color, direction, 0);
        }
        break;
    case 244:
        if (CHECK(838) && !CHECK(839)) church_01_spawn_flagged_enemy();
        actor = character_find(0x101f, 411);
        if (actor && character_is_animation_finished(actor)) {
            event_actor_play_animation(actor, 0x2716, 0);
            church_01_start_prop_sounds(actor->kind, actor->id, 0x3cf5, (float *)church_01_prop_sound_times);
        }
        break;
    case 247:
        if (!CHECK(829)) event_set_map_part_flag(8);
        break;
    case 248:
        if (!CHECK(830)) event_set_map_part_flag(5);
        break;
    case 249:
        if (!CHECK(832)) {
            event_set_map_part_flag(1);
            shadow_background_hide_begin(226);
            shadow_background_hide_part(226, 0);
        } else {
            event_set_map_part_flag(2);
            shadow_background_hide_begin(226);
            shadow_background_hide_part(226, 1);
        }
        church_01_update_footprints();
        break;
    case 251:
        actor = character_find(0x101f, 410);
        if (actor && character_is_animation_finished(actor)) {
            event_actor_play_animation(actor, 0x2716, 0);
            church_01_start_prop_sounds(actor->kind, actor->id, 0x3cf5, (float *)church_01_prop_sound_times);
        }
        break;
    case 242: case 245: case 246: case 250: case 252:
    default:
        break;
    }
    church_01_update_prop_sounds();
}
