/* sound/stage_sound_control: 0x001e2c60 to 0x001e4e20. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/sound/stage_sound_control.h"
#include "game/camera/camera_modes.h"
#include "game/cutscene/cutscene_play.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/graphics/vblank_sync.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/map/room_lookup.h"
#include "game/sound/adx_file.h"
#include "game/sound/adx_stream_setup.h"
#include "game/sound/area_sound.h"
#include "game/sound/sd_sound_control.h"
#include "game/sound/sound_driver_ee.h"

/* The field names describe the observed audio environment state transitions. */

typedef struct { char path[32]; } RoomName;
typedef struct { char name[16]; } ContextName;
typedef struct {
    int mode, fade_rate;
    float volume, angle;
    short number, pad;
    float target_volume;
} Fade;
typedef struct { int state, fade_in_rate, fade_out_rate; float gain; } Channel;
/* Event list filled by 0024d170: fade-rate indices for each of the eight channels. */
typedef struct { signed char up[8], down[8]; } EventRates;
typedef struct {
    char reserved[0x10];
    Vector listener_position;
    float listener_radius;
    int listener_music_state, rate_set_count;
    EventRates rates[8];
} EventList;
/* Initialization and asynchronous loading. State fields and resource types provisional. */
typedef struct { int state, limit, x, y; short count, pad; int data; } Slot;
typedef struct { int area_update_is_on, section_load_step, bank_is_loading; char flags[5]; int area_music_is_pending, progress[4]; } Control;
/* Inferred resource names and destinations. Rows are terminated by a zero
 * after at most three requests, so steps 6-7 are not normally reached. */
typedef struct { int id[3]; } Destinations;
/* Configuration comparison and delay. Mode roles inferred from the two-column table. */
typedef struct { int a, b; } Pair;
struct Entry1E4B {
    char pad0[0x1c];
    short type;
    short flags;
    char pad20[0xc];
    unsigned int play_flags;
    char pad30[0x30];
};

extern void debug_printf(const char *, ...);
extern char *strcat(char *, const char *);
extern int strcmp(char *, char *);
extern char *strcpy(char *, const char *);
extern void player_get_joint_matrix(Matrix *, int);
extern float sound_stream_get_position_gain(void *, int, float);
extern void player_get_position(Vector *);
extern int game_data_get_section(void);
extern int stage_sound_get_enemy_se_set(void);
extern int sound_driver_malloc_ee(int, int);
extern void area_sound_update_regions(void *);
extern void adx_file_close(int);
extern const ContextName stage_sound_partition_name_table[];
extern const RoomName stage_sound_sdb_path_table[];
extern const int sound_fade_rate_priority_table[];
extern const float sound_fade_rate_seconds_table[];
extern const float sound_duck_fade_seconds;
extern const char stage_sound_change_start_text[];
extern const char stage_sound_partition_active_text[];
extern const char stage_sound_background_dir_text[];
extern char stage_sound_background_dir_text_alt[];
extern const char stage_sound_set_partition_text[];
extern const char stage_sound_stream_not_ready_text[];
extern const char stage_sound_seq_wait_error_text[];
extern char stage_sound_sdb_buffer_text[];
extern char stage_sound_load_buffer_set_text[];
extern char stage_sound_load_buffer_fail_text[];
extern char stage_sound_start_bank_path_text[];
extern char stage_sound_bgm_bank_path_text[];
extern char stage_sound_stage_se_path_table[][0x18];
extern char stage_sound_no_stage_se_name_text[];
extern char stage_sound_no_stage_se_text[];
extern char stage_sound_stage_se_start_text[];
extern char stage_sound_stage_se_end_text[];
extern char stage_sound_stage_se_error_text[];
extern int stage_sound_enemy_se_set_table[][4];
extern char stage_sound_enemy_se_name_table[][8];
extern Destinations stage_sound_enemy_se_bank_ids;
extern char stage_sound_no_enemy_se_text[];
extern char stage_sound_bank_dir_text[];
extern char stage_sound_enemy_se_start_text[];
extern char stage_sound_enemy_se_end_text[];
extern char stage_sound_enemy_se_error_text[];
extern Pair stage_sound_reverb_table[];
extern char stage_sound_same_reverb_text[];
extern char stage_sound_reverb_se_stop_text[];
extern char stage_sound_reverb_set_text[];
extern char stage_sound_stop_stream_0_text[];
extern char stage_sound_stop_stream_1_text[];
extern char stage_sound_double_stream_1_text[];
extern char stage_sound_double_stream_0_text[];
extern const int sound_section_partition_table[];
extern volatile int sound_queued_stream_is_paused;
extern volatile int sound_queued_stream_start_is_deferred;
extern unsigned int event_flags_64;
extern unsigned int event_flags_736;
extern unsigned int event_flags_800;
extern float stage_sound_reverb_delay_seconds;
extern float stage_sound_reverb_wait_seconds;
extern int stage_sound_reverb_step;
extern int stage_sound_enemy_se_load_step;
extern char stage_sound_sdb_full_path[];
extern int stage_sound_sdb_read_request;
extern unsigned int sound_disc_mode_is_on;
extern volatile int stage_sound_section_load_step;
extern volatile int sound_seq_bank_is_loading;
extern volatile unsigned char stage_sound_loaded_section;
extern volatile unsigned char stage_sound_wanted_section;
extern unsigned char stage_sound_stage_se_section;
extern unsigned char stage_sound_enemy_se_set;
extern unsigned char stage_sound_reverb_section;
extern volatile int stage_sound_area_music_is_pending;
extern int stage_sound_stage_se_is_loading;
extern int stage_sound_enemy_se_is_loading;
extern int stage_sound_reverb_is_pending;
extern int area_sound_current_state;
extern int sound_mono_is_on;
extern int stage_sound_sdb_buffer;
extern int stage_sound_sdb_buffer;
extern int stage_sound_read_buffer;
extern int sound_stream_0_alt;
extern int sound_stream_0_id_alt;
extern int sound_stream_0_gain_mode_alt;
extern volatile int sound_stream_0_next_gain_mode;
extern int sound_stream_0_room_change_option;
extern volatile int sound_stream_0_next_room_change_option;
extern float sound_stream_0_next_gain;
extern char sound_stream_0_position[];
extern float sound_stream_0_radius;
extern int sound_stream_1_alt;
extern int sound_stream_1_gain_mode_alt;
extern volatile int sound_stream_1_next_gain_mode;
extern int sound_stream_1_room_change_option;
extern volatile int sound_stream_1_next_room_change_option;
extern float sound_stream_1_next_gain;
extern char sound_stream_1_position[];
extern float sound_stream_1_radius;
extern int sound_seq_playing_number;
extern volatile int sound_seq_next_gain_mode;
extern int sound_seq_data_trg_no;
extern int sound_seq_data_trg_no;
extern float sound_seq_next_volume;
extern char area_sound_query[];
extern Vector area_sound_listener_position;
extern float area_sound_listener_radius;
extern int area_sound_listener_music_state;
extern volatile int sound_stream_0_fade_state;
extern volatile int sound_stream_0_channel_fade_in_rate;
extern volatile int sound_stream_0_channel_fade_out_rate;
extern volatile float sound_stream_0_gain;
extern volatile int sound_stream_1_fade_state;
extern volatile int sound_stream_1_channel_fade_in_rate;
extern volatile int sound_stream_1_channel_fade_out_rate;
extern volatile float sound_stream_1_gain;
extern struct Entry1E4B *area_sound_query_alt;
extern volatile int sound_stream_0;
extern volatile int sound_stream_0_id;
extern volatile int sound_stream_0_next_id;
extern volatile int sound_stream_0_gain_mode;
extern volatile int sound_stream_0_fade_out_rate;
extern volatile int sound_stream_1;
extern volatile int sound_stream_1_id;
extern volatile int sound_stream_1_next_id;
extern volatile int sound_stream_1_gain_mode;
extern volatile int sound_stream_1_fade_out_rate;
extern volatile int sound_seq_state;
extern volatile int sound_seq_next_number;
extern volatile int sound_seq_gain_mode;
extern volatile int sound_seq_fade_out_rate;
extern volatile int sound_seq_next_is_load_only;

static inline float increase_gain(float current,float increment)
{
    return current+increment;
}
static inline void clear_request_flags(void)
{
    extern volatile int sound_queued_stream_is_set;
    sound_queued_stream_is_set = 0;
    sound_queued_stream_is_paused = 0;
    sound_queued_stream_start_is_deferred = 0;
}
static inline void load_request(char *path)
{
    strcpy(path, stage_sound_background_dir_text);
    strcat(path, stage_sound_sdb_path_table[stage_sound_wanted_section].path);
    fsserve_resolve_path(path, stage_sound_sdb_full_path, 127);
    stage_sound_sdb_read_request = file_server_read_file(stage_sound_sdb_full_path, 0, (void *)stage_sound_sdb_buffer);
    stage_sound_section_load_step = 3;
}
static inline void set_position(const Matrix *transform)
{
    if ((unsigned)transform == 0)
        sh3_vu_origin(&area_sound_listener_position);
    else
        sh3_transfer_quad(&transform->row[3], &area_sound_listener_position);
}
static inline void set_height(const Vector *point)
{
    if ((unsigned)point != 0)
        area_sound_listener_position.v[1] = point->v[1];
}
void stage_sound_update(void)
{
    extern volatile int stage_sound_work;
    extern Channel sound_channel_fades[];
    extern Fade sound_noise_channels[];
    Vector point;
    Matrix transform;
    char path[64];
    int scene, state, left, right, i, j;
    float amount;

    scene = mode_stack_get();
    if (scene == 5) {
        switch (stage_sound_section_load_step) {
        case 0:
            stage_sound_wanted_section = game_data_get_section();
            if (stage_sound_wanted_section != stage_sound_loaded_section) {
                debug_printf(stage_sound_change_start_text);
                if (adx_partition_is_change_needed(stage_sound_wanted_section)) {
                    if (sound_stream_0 && (!sound_queued_stream_is_deferred() || sound_queued_stream_get_channel()))
                        sound_stream_fade_out_channel(0, 2, 1);
                    if (sound_stream_1 && (!sound_queued_stream_is_deferred() || sound_queued_stream_get_channel() != 1))
                        sound_stream_fade_out_channel(1, 2, 1);
                    stage_sound_section_load_step = 1;
                } else {
                    adx_partition_set_current(stage_sound_wanted_section);
                    debug_printf(stage_sound_partition_active_text, stage_sound_wanted_section);
                    load_request(path);
                }
            } else {
                if (stage_sound_area_music_is_pending) {
                    stage_sound_start_area_music();
                    stage_sound_area_music_is_pending = 0;
                }
                if (cutscene_get_state() != 1 && camera_get_mode() != 1 && stage_sound_work) {
                    player_get_joint_matrix(&transform, 0);
                    set_position(&transform);
                    player_get_position(&point);
                    set_height(&point);
                    area_sound_listener_radius = 100.0f;
                    area_sound_listener_music_state = area_sound_get_state();
                    area_sound_update_regions(area_sound_query);
                    for (i = 0; i < 8; i++) {
                        int up, down, rate;
                        down = 0;
                        up = 0;
                        for (j = 0; j < ((EventList *)area_sound_query)->rate_set_count; j++) {
                            rate = ((EventList *)area_sound_query)->rates[j].up[i];
                            if (sound_fade_rate_priority_table[up] < sound_fade_rate_priority_table[rate])
                                up = rate;
                            rate = ((EventList *)area_sound_query)->rates[j].down[i];
                            if (sound_fade_rate_priority_table[down] < sound_fade_rate_priority_table[rate])
                                down = rate;
                        }
                        if (!up) {
                            if (sound_channel_fades[i].state)
                                sound_channel_fades[i].state = 3;
                        } else if (sound_channel_fades[i].state == 0 || sound_channel_fades[i].state == 3) {
                            sound_channel_fades[i].state = 1;
                            sound_channel_fades[i].fade_in_rate = up;
                            sound_channel_fades[i].fade_out_rate = down;
                        }
                    }
                }
                area_sound_update_spu_se();
            }
            break;
        case 1:
            state = sound_stream_0;
            if (!state && !sound_stream_1)
                goto change_room;
            if (!state && sound_queued_stream_is_deferred() && sound_queued_stream_get_channel() == 1)
                goto change_room;
            if (!sound_stream_1 && sound_queued_stream_is_deferred() && !sound_queued_stream_get_channel()) {
change_room:
                adx_partition_change_start(stage_sound_wanted_section);
                stage_sound_section_load_step = 2;
            }
            break;
        case 2:
            if (adx_is_partition_loaded(1)) {
                adx_partition_set_current(stage_sound_wanted_section);
                debug_printf(stage_sound_set_partition_text, stage_sound_partition_name_table[sound_section_partition_table[stage_sound_wanted_section]].name);
                load_request(path);
            }
            break;
        case 3:
            if (file_server_is_request_done(stage_sound_sdb_read_request, 0)) {
                stage_sound_loaded_section = stage_sound_wanted_section;
                sound_queued_stream_start_deferred();
                stage_sound_section_load_step = 0;
                stage_sound_area_music_is_pending = 1;
            }
            break;
        }
    }

    left = sound_stream_get_state(0);
    right = sound_stream_get_state(1);
    state = sound_stream_0;
    if (state == 1 && left == 2) {
        if (sound_queued_stream_get_channel() == 0) {
            if (!stage_sound_section_load_step) {
                sound_queued_stream_is_paused = 1;
                sound_stream_0 = 3;
            } else
                debug_printf(stage_sound_stream_not_ready_text);
        } else
            sound_stream_0 = 2;
    } else if (state == 2 && left == 0) {
        if (sound_queued_stream_get_channel() == 0)
            clear_request_flags();
        sound_stream_0 = 0;
        sound_stream_0_id = -1;
        sound_stream_0_gain = 0.0f;
    }

    state = sound_stream_1;
    if (state == 1 && right == 2) {
        if (sound_queued_stream_get_channel() == 1) {
            if (!stage_sound_section_load_step) {
                sound_queued_stream_is_paused = 1;
                sound_stream_1 = 3;
            } else
                debug_printf(stage_sound_stream_not_ready_text);
        } else
            sound_stream_1 = 2;
    } else if (state == 2 && right == 0) {
        if (sound_queued_stream_get_channel() == 1)
            clear_request_flags();
        sound_stream_1 = 0;
        sound_stream_1_id = -1;
        sound_stream_1_gain = 0.0f;
    }

    if (scene == 6 || scene == 9) {
        amount = frame_get_seconds() / sound_duck_fade_seconds;
        sound_set_duck_level(sound_get_duck_level() - amount);
    } else {
        float current;
        amount=frame_get_seconds()/sound_duck_fade_seconds;
        sound_set_duck_level(increase_gain(current=sound_get_duck_level(),amount));
    }

    {
        int fade_offset;
        i=0;
        fade_offset=0;
        do {
            Fade *fade = (Fade *)((char *)sound_noise_channels + fade_offset);
            if (fade->mode) {
                float *level;
                volatile int *rate;
                volatile float *limit;
                float target,volume;
                target=fade->target_volume;
                limit=&fade->target_volume;
                volume=fade->volume;
                level=&fade->volume;
                if (target != volume) {
                    int setting=fade->fade_rate;
                    rate=&fade->fade_rate;
                    if (setting == 4)
                        *level = target;
                    else if (!(target < volume)) {
                        float tick = frame_get_seconds();
                        float change = *level + tick / sound_fade_rate_seconds_table[*rate];
                        *level = change;
                        target = *limit;
                        if (!(change <= target))
                            *level = target;
                    } else {
                        float tick = frame_get_seconds();
                        float change = *level - tick / sound_fade_rate_seconds_table[*rate];
                        *level = change;
                        target = *limit;
                        if (change < target)
                            *level = target;
                    }
                }
                sound_noise_apply_channel(i, fade->number, *level, fade->angle);
            }
            ++i;
            fade_offset += sizeof(Fade);
        } while (i < 4);
    }
    for (i = 0; i < 4; ++i)
        if (sound_noise_channels[i].mode != 4 || !(sound_noise_channels[i].volume <= 0.0f))
            break;
    if (i == 4)
        sound_noise_stop();

    state = sound_seq_state;
    if (state == 4) {
        for (i = 0; i < 6; ++i) {
            sound_channel_fades[i].gain -= frame_get_seconds() / sound_fade_rate_seconds_table[sound_seq_fade_out_rate];
            if (sound_channel_fades[i].gain < 0.0f)
                sound_channel_fades[i].gain = 0.0f;
            sound_seq_set_channel_volume(i, sound_channel_fades[i].gain);
        }
        for (i = 0; i < 6; ++i)
            if (!(sound_channel_fades[i].gain <= 0.0f))
                break;
        if (i == 6) {
            int track;
            sound_seq_stop(0);
            track = sound_seq_next_number;
            if (track != -1)
                sound_seq_load_data();
        }
    } else if (state == 2) {
        int channel_offset;
        i=0;
        for (channel_offset=0; i<6; ++i) {
            int active=1;
            int dispatch=sound_seq_gain_mode;
            if (dispatch==active)
                goto emit_channel;
            switch (dispatch) {
            case 0: {
                Channel *channel;
                int channel_mode;
                volatile int *rate;
                volatile float *gain;
                channel = (Channel *)((char *)sound_channel_fades + channel_offset);
                channel_mode = channel->state;
                if (channel_mode == active) {
                    rate = &channel->fade_in_rate;
                    if (channel->fade_in_rate == 4)
                        channel->gain = 1.0f;
                    else
                        channel->gain += frame_get_seconds() / sound_fade_rate_seconds_table[*rate];
                    gain = &channel->gain;
                    {
                        float current=*gain;
                        float maximum=1.0f;
                        if (!(current<maximum)) {
                            channel->state=2;
                            *gain=maximum;
                        }
                    }
                } else if (channel_mode == 3) {
                    rate = &channel->fade_out_rate;
                    if (channel->fade_out_rate == 4)
                        channel->gain = 0.0f;
                    else
                        channel->gain -= frame_get_seconds() / sound_fade_rate_seconds_table[*rate];
                    gain = &channel->gain;
                    {
                        float current=*gain;
                        float minimum=0.0f;
                        if (current<=minimum) {
                            channel->state=0;
                            *gain=minimum;
                        }
                    }
                }
                break;
            }
            }
emit_channel:
            sound_seq_set_channel_volume(i, ((Channel *)((char *)sound_channel_fades + channel_offset))->gain);
            channel_offset += sizeof(Channel);
        }
    }
    state = sound_stream_0;
    if (state == 4) {
        sound_stream_0_gain -= frame_get_seconds() / sound_fade_rate_seconds_table[sound_stream_0_fade_out_rate];
        if (sound_stream_0_gain < 0.0f)
            sound_stream_0_gain = 0.0f;
        sound_stream_set_volume(0, sound_stream_0_gain);
        if (sound_stream_0_gain <= 0.0f) {
            sound_stream_stop(0, 0);
            if (sound_queued_stream_get_channel() == 0)
                clear_request_flags();
            left = sound_stream_0_next_id;
            if (left != -1)
                sound_stream_play_on_channel(left, 0, sound_stream_0_next_gain_mode, sound_stream_0_next_room_change_option, sound_stream_0_next_gain);
        }
    } else if (state == 2) {
        switch (sound_stream_0_gain_mode) {
        case 0:
        {
            int channelState=sound_stream_0_fade_state;
            if (channelState==1) {
                if (sound_stream_0_channel_fade_in_rate == 4)
                    sound_stream_0_gain = 1.0f;
                else
                    sound_stream_0_gain += frame_get_seconds() / sound_fade_rate_seconds_table[sound_stream_0_channel_fade_in_rate];
                {
                    float gain=sound_stream_0_gain;
                    float maximum=1.0f;
                    if (!(gain<maximum)) {
                        sound_stream_0_gain=maximum;
                        sound_stream_0_fade_state=2;
                    }
                }
            } else if (channelState==3) {
                if (sound_stream_0_channel_fade_out_rate == 4)
                    sound_stream_0_gain = 0.0f;
                else
                    sound_stream_0_gain -= frame_get_seconds() / sound_fade_rate_seconds_table[sound_stream_0_channel_fade_out_rate];
                {
                    float gain=sound_stream_0_gain;
                    float minimum=0.0f;
                    if (gain<=minimum) {
                        sound_stream_0_gain=minimum;
                        sound_stream_0_fade_state=0;
                    }
                }
            }
            break;
        }
        case 1:
            break;
        case 2:
            sound_stream_position_hook_empty(0, sound_stream_0_position);
            /* fall through */
        case 3:
            sound_stream_0_gain = sound_stream_get_position_gain(sound_stream_0_position, 2, sound_stream_0_radius);
            break;
        }
        sound_stream_set_volume(0, sound_stream_0_gain);
    }

    state = sound_stream_1;
    if (state == 4) {
        sound_stream_1_gain -= frame_get_seconds() / sound_fade_rate_seconds_table[sound_stream_1_fade_out_rate];
        if (sound_stream_1_gain < 0.0f)
            sound_stream_1_gain = 0.0f;
        sound_stream_set_volume(1, sound_stream_1_gain);
        if (sound_stream_1_gain <= 0.0f) {
            sound_stream_stop(1, 0);
            if (sound_queued_stream_get_channel() == 1)
                clear_request_flags();
            right = sound_stream_1_next_id;
            if (right != -1)
                sound_stream_play_on_channel(right, 1, sound_stream_1_next_gain_mode, sound_stream_1_next_room_change_option, sound_stream_1_next_gain);
        }
    } else if (state == 2) {
        switch (sound_stream_1_gain_mode) {
        case 0:
        {
            int channelState=sound_stream_1_fade_state;
            if (channelState==1) {
                if (sound_stream_1_channel_fade_in_rate == 4)
                    sound_stream_1_gain = 1.0f;
                else
                    sound_stream_1_gain += frame_get_seconds() / sound_fade_rate_seconds_table[sound_stream_1_channel_fade_in_rate];
                {
                    float gain=sound_stream_1_gain;
                    float maximum=1.0f;
                    if (!(gain<maximum)) {
                        sound_stream_1_gain=maximum;
                        sound_stream_1_fade_state=2;
                    }
                }
            } else if (channelState==3) {
                if (sound_stream_1_channel_fade_out_rate == 4)
                    sound_stream_1_gain = 0.0f;
                else
                    sound_stream_1_gain -= frame_get_seconds() / sound_fade_rate_seconds_table[sound_stream_1_channel_fade_out_rate];
                {
                    float gain=sound_stream_1_gain;
                    float minimum=0.0f;
                    if (gain<=minimum) {
                        sound_stream_1_gain=minimum;
                        sound_stream_1_fade_state=0;
                    }
                }
            }
            break;
        }
        case 1:
            break;
        case 2:
            sound_stream_position_hook_empty(1, sound_stream_1_position);
            /* fall through */
        case 3:
            sound_stream_1_gain = sound_stream_get_position_gain(sound_stream_1_position, 2, sound_stream_1_radius);
            break;
        }
        sound_stream_set_volume(1, sound_stream_1_gain);
    }

    if (sound_seq_bank_is_loading) {
        state = sound_bank_update_load();
        if (state == 1) {
            int track = sound_seq_next_number;
            if (track != -1 && sound_seq_next_is_load_only == 0)
                sound_seq_play(track, sound_seq_next_gain_mode, sound_seq_next_volume);
            sound_queued_stream_start_deferred();
            sound_seq_bank_is_loading = 0;
        } else if (state) {
            debug_printf(stage_sound_seq_wait_error_text);
            sound_seq_bank_is_loading = 0;
        }
    }
}

void stage_sound_init(void) {
    adx_file_init();
    stage_sound_sdb_buffer = sound_driver_malloc_ee(0x2580, 0x40);
    area_sound_query_alt = (struct Entry1E4B *)(stage_sound_sdb_buffer);
    debug_printf(stage_sound_sdb_buffer_text, stage_sound_sdb_buffer, 0x2580);
    stage_sound_read_buffer = sound_driver_malloc_ee(0x2D000, 0x40);
    if (fsserve_set_read_buffer(stage_sound_read_buffer, 0x2D000) != 0) {
        debug_printf(stage_sound_load_buffer_set_text, stage_sound_read_buffer);
    } else {
        debug_printf(stage_sound_load_buffer_fail_text);
    }
    sound_mono_is_on = 0;
    sound_seq_data_trg_no = -1;
    sound_set_bgm_volume(1.0f);
    sound_set_se_volume(1.0f);
}

void stage_sound_reset(void)
{
    extern Slot sound_noise_channels[4];
    extern Control stage_sound_work;
    extern int sound_queued_stream_is_set[4];
    extern int sound_channel_fades[32];
    int i;
    sound_stream_stop(2, 1);
    stage_sound_work.section_load_step = 0;
    stage_sound_work.area_update_is_on = 1;
    stage_sound_work.bank_is_loading = 0;
    for (i = 0; i < 5; ++i) stage_sound_work.flags[i] = 0;
    stage_sound_work.area_music_is_pending = 0;
    for (i = 0; i < 4; ++i) sound_queued_stream_is_set[i] = 0;
    sound_stream_0 = 0;
    sound_stream_0_id = -1;
    sound_stream_0_next_id = -1;
    sound_stream_0_gain_mode = 0;
    sound_stream_0_fade_out_rate = 1;
    sound_stream_0_next_gain = 1.0f;
    sound_stream_1_next_gain = 1.0f;
    sound_stream_1 = 0;
    sound_stream_1_id = -1;
    sound_stream_1_next_id = -1;
    sound_stream_1_gain_mode = 0;
    sound_stream_1_fade_out_rate = 1;
    sound_seq_fade_out_rate = 1;
    sound_seq_state = 0;
    sound_seq_playing_number = -1;
    sound_seq_next_number = -1;
    sound_seq_gain_mode = 0;
    sound_seq_next_is_load_only = 0;
    sound_saved_state_clear();
    area_sound_clear_spu_se();
    for (i = 0; i < 8; ++i) sound_channel_fades[0 + i] = 0;
    for (i = 0; i < 8; ++i) sound_channel_fades[8 + i] = 0;
    for (i = 0; i < 8; ++i) sound_channel_fades[16 + i] = 0;
    for (i = 0; i < 8; ++i) sound_channel_fades[24 + i] = 0;
    for (i = 0; i < 4; ++i) {
        sound_noise_channels[i].state = 0;
        sound_noise_channels[i].limit = 7;
        sound_noise_channels[i].x = 0;
        sound_noise_channels[i].y = 0;
        sound_noise_channels[i].count = 0;
        sound_noise_channels[i].data = 0;
    }
    /* a0 is cleared before this call, although the callee appears to ignore it. */
    adx_file_close(0);
    adx_partition_change_wait(0);
    stage_sound_work.flags[0] = 0;
    stage_sound_work.flags[1] = 0;
    for (i = 0; i < 4; ++i) stage_sound_work.progress[i] = 0;
    sound_set_duck_level(1.0f);
    sound_set_master_volume(1.0f);
    adx_set_reload_sector(0);
    sound_seq_stop(1);
    sound_se_stop_all();
    sound_noise_stop();
    sound_set_reverb(2, 50);
    stage_sound_work.flags[4] = 0;
    stage_sound_work.progress[2] = 0;
    sound_bank_request_load(2, stage_sound_start_bank_path_text);
    for (;;) {
        if (sound_bank_update_load() == 1) break;
        sound_driver_update();
        vblank_wait(0, 0);
    }
    stage_sound_work.flags[2] = 0;
    stage_sound_work.progress[0] = 0;
    sound_bank_request_load(1, stage_sound_bgm_bank_path_text);
    for (;;) {
        if (sound_bank_update_load() == 1) break;
        sound_driver_update();
        vblank_wait(0, 0);
    }
    sound_seq_data_trg_no = sound_seq_no_to_trg_no(50001);
    stage_sound_work.bank_is_loading = 0;
}

int stage_sound_load_stage_se(void) {
    extern unsigned char game_data_get_section(void);
    extern void debug_printf(char *, ...);
    char buf[0x40];
    if (stage_sound_stage_se_section != game_data_get_section()) {
        stage_sound_stage_se_section = game_data_get_section();
        stage_sound_stage_se_is_loading = 1;
        if (strcmp(stage_sound_stage_se_path_table[stage_sound_stage_se_section], stage_sound_no_stage_se_name_text) == 0) {
            debug_printf(stage_sound_no_stage_se_text);
            stage_sound_stage_se_is_loading = 0;
            return 1;
        }
        strcpy(buf, stage_sound_background_dir_text_alt);
        strcat(buf, stage_sound_stage_se_path_table[stage_sound_stage_se_section]);
        sound_bank_request_load(2, buf);
        debug_printf(stage_sound_stage_se_start_text, stage_sound_stage_se_path_table[stage_sound_stage_se_section]);
    } else if (stage_sound_stage_se_is_loading == 0) {
        return 1;
    }
    {
        int r = sound_bank_update_load();
        if (r == 1) {
            stage_sound_stage_se_is_loading = 0;
            debug_printf(stage_sound_stage_se_end_text, stage_sound_stage_se_path_table[stage_sound_stage_se_section]);
            return 1;
        } else if (r == 0) {
            return 0;
        } else {
            stage_sound_stage_se_is_loading = 0;
            debug_printf(stage_sound_stage_se_error_text);
            return 1;
        }
    }
}

int stage_sound_get_enemy_se_set(void)
{
    int area = map_get_room();
    unsigned char scene = game_data_get_section();

    switch (scene) {
    case 0x04:
        switch (area) {
        case 0x28:
        case 0x29:
        case 0x22:
            return 0x2c;
        default:
            return 0x04;
        }
    case 0x05:
        if (area == 0x2d)
            return 0x28;
        break;
    case 0x22:
        return ((event_flags_64 >> 30) & 1) ? 0x22 : 0;
    case 0x23:
        if ((event_flags_64 >> 23) & 1)
            return 0;
        if (area == 0xeb)
            return 0x29;
        break;
    case 0x25:
        return ((event_flags_800 >> 28) & 1) ? 0x2a : 0x25;
    case 0x26:
        switch (area) {
        case 0x103:
        case 0x104:
        case 0x105:
        case 0x109:
            return 0x2b;
        default:
            return 0x26;
        }
    }
    return game_data_get_section();
}

/* SH3_RODATA 0x003bfcc0 */
int stage_sound_load_enemy_se(void)
{
    extern unsigned char stage_sound_get_enemy_se_set(void);
    extern int debug_printf(char *,...);
    char path[64];
    Destinations dest=stage_sound_enemy_se_bank_ids;
    int status;
    if(stage_sound_enemy_se_set!=stage_sound_get_enemy_se_set()){
        stage_sound_enemy_se_set=stage_sound_get_enemy_se_set();
        stage_sound_enemy_se_is_loading=1;
        stage_sound_enemy_se_load_step=0;
        if(!stage_sound_enemy_se_set_table[stage_sound_enemy_se_set][0]){
            debug_printf(stage_sound_no_enemy_se_text);
            stage_sound_enemy_se_is_loading=0;
            return 1;
        }
    }else if(!stage_sound_enemy_se_is_loading)return 1;
    switch(stage_sound_enemy_se_load_step){
    case 0: case 2: case 4: case 6:
        strcpy(path,stage_sound_bank_dir_text);
        strcat(path,stage_sound_enemy_se_name_table[stage_sound_enemy_se_set_table[stage_sound_enemy_se_set][stage_sound_enemy_se_load_step>>1]]);
        sound_bank_request_load(dest.id[stage_sound_enemy_se_load_step>>1],path);
        debug_printf(stage_sound_enemy_se_start_text,stage_sound_enemy_se_name_table[stage_sound_enemy_se_set_table[stage_sound_enemy_se_set][stage_sound_enemy_se_load_step>>1]]);
        stage_sound_enemy_se_load_step++;
        return 0;
    case 1: case 3: case 5: case 7:
        status=sound_bank_update_load();
        if(status==1){
            debug_printf(stage_sound_enemy_se_end_text,stage_sound_enemy_se_name_table[stage_sound_enemy_se_set_table[stage_sound_enemy_se_set][stage_sound_enemy_se_load_step>>1]]);
            stage_sound_enemy_se_load_step++;
            if(!stage_sound_enemy_se_set_table[stage_sound_enemy_se_set][stage_sound_enemy_se_load_step>>1]){
                stage_sound_enemy_se_is_loading=0;
                return 1;
            }
            return 0;
        }else if(!status)return 0;
        else{
            stage_sound_enemy_se_is_loading=0;
            debug_printf(stage_sound_enemy_se_error_text);
            return 1;
        }
    }
    return 1;
}

int stage_sound_apply_reverb(void)
{
    extern unsigned char game_data_get_section(void);
    extern int debug_printf(char *, ...);
    if (stage_sound_reverb_section != game_data_get_section()) {
        if (stage_sound_reverb_table[stage_sound_reverb_section].a == stage_sound_reverb_table[game_data_get_section()].a &&
            stage_sound_reverb_table[stage_sound_reverb_section].b == stage_sound_reverb_table[game_data_get_section()].b) {
            debug_printf(stage_sound_same_reverb_text);
            stage_sound_reverb_is_pending = 0;
            return 1;
        }
        if (stage_sound_reverb_section == 0) stage_sound_reverb_delay_seconds = 3.0f;
        else stage_sound_reverb_delay_seconds = 1.0f;
        stage_sound_reverb_wait_seconds = 0.0f;
        stage_sound_reverb_section = game_data_get_section();
        stage_sound_reverb_is_pending = 1;
        stage_sound_reverb_step = 0;
    } else if (!stage_sound_reverb_is_pending) return 1;
    switch (stage_sound_reverb_step) {
    case 0:
        stage_sound_reverb_wait_seconds += frame_get_seconds();
        if (stage_sound_reverb_wait_seconds < stage_sound_reverb_delay_seconds) return 0;
        if (stage_sound_reverb_wait_seconds > 2.0f) {
            sound_se_stop(0x2717, 0);
            sound_se_stop(0x271b, 0);
            debug_printf(stage_sound_reverb_se_stop_text);
        }
        ++stage_sound_reverb_step;
    case 1:
        sound_set_reverb(stage_sound_reverb_table[stage_sound_reverb_section].a, stage_sound_reverb_table[stage_sound_reverb_section].b);
        debug_printf(stage_sound_reverb_set_text, stage_sound_reverb_section);
        stage_sound_reverb_is_pending = 0;
        return 1;
    }
    stage_sound_reverb_is_pending = 0;
    return 1;
}

void stage_sound_stop_before_connect(void) {
    extern void debug_printf(char *);
    struct Entry1E4B *p;
    if (sound_stream_0_alt != 0 && (sound_stream_0_gain_mode_alt >= 2 || sound_stream_0_room_change_option == 1)) {
        sound_stream_fade_out_channel(0, 6, 1);
        debug_printf(stage_sound_stop_stream_0_text);
    }
    if (sound_stream_1_alt != 0 && (sound_stream_1_gain_mode_alt >= 2 || sound_stream_1_room_change_option == 1)) {
        sound_stream_fade_out_channel(1, 6, 1);
        debug_printf(stage_sound_stop_stream_1_text);
    }
    if (sound_stream_0_alt == 2 && sound_stream_1_alt == 2) {
        if (sound_stream_0_id_alt < 0x4e20) {
            sound_stream_fade_out_channel(1, 6, 1);
            debug_printf(stage_sound_double_stream_1_text);
        } else {
            sound_stream_fade_out_channel(0, 6, 1);
            debug_printf(stage_sound_double_stream_0_text);
        }
    }
    sound_driver_stop_loop_se();
    area_sound_clear_spu_se();
    for (p = area_sound_query_alt; !(p->flags & 0x8000); p++) {
        if (p->type == 2 && (p->play_flags & 8)) {
            p->play_flags &= ~4u;
        }
    }
}

void stage_sound_fade_marked_streams(void) {
    if (sound_stream_0_alt == 2 && sound_stream_0_room_change_option >= 2) {
        sound_stream_fade_out_channel(0, sound_stream_0_room_change_option - 1, 1);
        sound_stream_0_room_change_option = 1;
    }
    if (sound_stream_1_alt == 2 && sound_stream_1_room_change_option >= 2) {
        sound_stream_fade_out_channel(1, sound_stream_1_room_change_option - 1, 1);
        sound_stream_1_room_change_option = 1;
    }
}

void stage_sound_start_area_music(void)
{
    area_sound_current_state = 0;
    switch ((unsigned char)game_data_get_section()) {
    case 0x21:
        if ((event_flags_736 >> 8) & 1)
            area_sound_current_state = 1;
        break;
    }
    area_sound_start_room_stream();
    if (area_sound_get_stage_seq() == -1)
        goto otherwise;
    sound_seq_request(area_sound_get_stage_seq(), 2, 0, 0.0f);
    return;
otherwise:
    sound_seq_fade_out((void *)2, 1);
}

/* Signature and global addresses provisional. */  int sound_is_disc_mode(void) { return *(int *)0x1eeab68; }

void sound_set_disc_mode(void) { sound_disc_mode_is_on = 1; }

/* Signature and global addresses provisional. */  int sound_is_adxi_only(void) { return *(int *)0x1eeab6c; }
