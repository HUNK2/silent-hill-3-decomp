/* sound/sd_sound_control: 0x0015dc20 to 0x00160b20. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-product-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/sound/sd_sound_control.h"
#include "game/camera/view_matrix.h"
#include "game/cutscene/cutscene_play.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"
#include "game/sound/adx_stream_setup.h"
#include "game/sound/area_sound.h"
#include "game/sound/sound_driver_ee.h"

typedef struct IntField IntField;

typedef float VectorView[4] __attribute__((aligned(16)));
struct IntField {
    int state;
    int parameter;
    int unused[3];
    int counter;
};
typedef struct { short value; unsigned char rest[22]; } ShortField;
typedef struct { float value; unsigned char rest[20]; } FloatField;
typedef struct {
    int state;
    int fade_in_rate;
    int fade_out_rate;
    float gain;
} Ch;
typedef struct {
    int f00, id, next_id, gain_mode;
    int next_gain_mode, room_change_option, next_room_change_option, fade_out_rate;
    int f20, f24;
    float radius;
    int reserved;
    __int128 position;
} Record;

/* Provisional audio state, callback prototypes and overlay reference. */

typedef struct {
    int mode, id[2], x[2], y[2], status;
    float gain[2], volume;
    Vector position;
} Channel;
typedef struct { Vector position; float volume; } Output;
/* Provisional channel and transition fields. */
typedef struct { int mode, from, to; float gain; } Volume;
typedef struct {
    int reserved[3];
    float value;
} Entry;

extern int debug_printf(int, ...);
extern void strcat(char *, int);
extern char *strcpy(void *, const void *);
extern float sound_se_call_pos_distance(float range, const VectorView *input, int mode);
extern signed char inventory_get_radio_volume(int);
extern void player_get_position(VectorView *);
extern float math_vector_heading(const Vector *);
extern float math_cos(float);
extern void camera_get_position(VectorView *);
extern void sound_driver_set_noise(int, int, int, int);
extern int sound_stream_volume_table[];
extern unsigned char sound_reverb_set_text[];
extern char sound_queued_stream_ready_text;
extern char sound_seq_data_not_ready_text;
extern char sound_seq_play_text;
extern unsigned char sound_seq_already_playing_text[];
extern char sound_data_dir_path;
extern unsigned char sound_seq_stop_text[];
extern const char sound_suspend_text[];
extern char sound_resume_text[];
extern char sound_bank_hd_extension_text[];
extern char sound_bank_file_missing_text[];
extern char sound_bank_already_loading_text[];
extern char sound_bank_load_start_text[];
extern char sound_bank_td_extension_text[];
extern char sound_bank_bd_extension_text[];
extern signed char sound_seq_data_name_table[];
extern signed char sound_seq_data_name_second_letter[];
extern signed char sound_seq_data_name_third_letter[];
extern const char sound_seq_number_error_text[];
extern char sound_seq_trg_no_error_text[];
extern char sound_mono_text[];
extern char sound_stereo_text[];
extern const char sound_position_distance_error_text[];
extern char sound_stream_file_missing_text[];
extern char sound_bank_load_path[];
extern int sound_bank_load_request;
extern int sound_suspend_step;
extern volatile int sound_saved_stream_0_id;
extern volatile int sound_saved_stream_0_next_id;
extern volatile int sound_saved_stream_0_gain_mode;
extern volatile int sound_saved_stream_0_next_gain_mode;
extern volatile int sound_saved_stream_0_room_change_option;
extern volatile int sound_saved_stream_0_next_room_change_option;
extern volatile int sound_saved_stream_0_fade_out_rate;
extern float sound_saved_stream_0_gain;
extern float sound_saved_stream_0_next_gain;
extern float sound_saved_stream_0_radius;
extern Quad sound_saved_stream_0_position;
extern volatile int sound_saved_stream_1_state;
extern volatile int sound_saved_stream_1_id;
extern volatile int sound_saved_stream_1_next_id;
extern volatile int sound_saved_stream_1_gain_mode;
extern volatile int sound_saved_stream_1_next_gain_mode;
extern volatile int sound_saved_stream_1_room_change_option;
extern volatile int sound_saved_stream_1_next_room_change_option;
extern volatile int sound_saved_stream_1_fade_out_rate;
extern float sound_saved_stream_1_gain;
extern float sound_saved_stream_1_next_gain;
extern float sound_saved_stream_1_radius;
extern Quad sound_saved_stream_1_position;
extern volatile int sound_saved_seq_state;
extern volatile int sound_saved_seq_playing_number;
extern volatile int sound_saved_seq_next_number;
extern volatile int sound_saved_seq_gain_mode;
extern volatile int sound_saved_seq_next_gain_mode;
extern volatile int sound_saved_seq_fade_out_rate;
extern float sound_saved_seq_gain;
extern float sound_saved_seq_next_volume;
extern float sound_bgm_volume;
extern float sound_se_volume;
extern float sound_queued_stream_volume;
extern float sound_duck_level;
extern int sound_bank_load_step;
extern int sound_bank_load_group;
extern int sound_noise_channel_0_volume;
extern int sound_noise_channel_1_state;
extern int sound_noise_channel_1_fade_rate;
extern int sound_noise_channel_1_volume;
extern int sound_noise_channel_1_angle;
extern short sound_noise_channel_1_number;
extern int sound_noise_channel_1_target_volume;
extern int sound_noise_channel_2_state;
extern int sound_noise_channel_2_fade_rate;
extern int sound_noise_channel_2_volume;
extern int sound_noise_channel_2_angle;
extern short sound_noise_channel_2_number;
extern int sound_noise_channel_2_target_volume;
extern int sound_noise_channel_3_state;
extern int sound_noise_channel_3_fade_rate;
extern int sound_noise_channel_3_volume;
extern int sound_noise_channel_3_angle;
extern short sound_noise_channel_3_number;
extern int sound_noise_channel_3_target_volume;
extern int sound_queued_stream_is_set;
extern int sound_queued_stream_is_set;
extern int sound_queued_stream_is_paused;
extern int sound_queued_stream_is_paused;
extern int sound_queued_stream_channel;
extern int sound_queued_stream_channel;
extern int sound_queued_stream_start_is_deferred;
extern int sound_queued_stream_start_is_deferred;
extern int stage_sound_section_load_step;
extern int sound_seq_bank_is_loading;
extern int sound_seq_bank_is_loading;
extern int stage_sound_stage_se_is_loading;
extern int stage_sound_stage_se_is_loading;
extern int stage_sound_enemy_se_is_loading;
extern int stage_sound_enemy_se_is_loading;
extern int sound_suspend_is_pending;
extern int area_sound_current_state;
extern int sound_mono_is_on;
extern int sound_stream_0;
extern int sound_stream_0;
extern int sound_stream_0_id;
extern int sound_stream_0_id;
extern int sound_stream_0_next_id;
extern int sound_stream_0_next_id;
extern int sound_stream_0_gain_mode;
extern int sound_stream_0_gain_mode;
extern int sound_stream_0_next_gain_mode;
extern int sound_stream_0_fade_out_rate;
extern int sound_stream_0_fade_out_rate;
extern int sound_stream_0_room_change_option;
extern int sound_stream_0_room_change_option;
extern int sound_stream_0_next_room_change_option;
extern float sound_stream_0_next_gain;
extern float sound_stream_0_radius;
extern int sound_stream_1;
extern int sound_stream_1;
extern int sound_stream_1_id;
extern int sound_stream_1_id;
extern int sound_stream_1_next_id;
extern int sound_stream_1_next_id;
extern int sound_stream_1_gain_mode;
extern int sound_stream_1_gain_mode;
extern int sound_stream_1_next_gain_mode;
extern int sound_stream_1_fade_out_rate;
extern int sound_stream_1_fade_out_rate;
extern int sound_stream_1_room_change_option;
extern int sound_stream_1_room_change_option;
extern int sound_stream_1_next_room_change_option;
extern float sound_stream_1_next_gain;
extern float sound_stream_1_radius;
extern int sound_seq_state;
extern int sound_seq_state;
extern int sound_seq_playing_number;
extern int sound_seq_playing_number;
extern int sound_seq_next_number;
extern int sound_seq_next_number;
extern int sound_seq_gain_mode;
extern int sound_seq_gain_mode;
extern int sound_seq_next_gain_mode;
extern int sound_seq_next_gain_mode;
extern int sound_seq_data_trg_no;
extern int sound_seq_data_trg_no;
extern int sound_seq_next_is_load_only;
extern float sound_seq_next_volume;
extern Entry sound_channel_fades_alt[];
extern Ch sound_channel_fades[6];
extern float sound_seq_channel_0_gain;
extern Volume sound_stream_0_fade_state;
extern float sound_stream_0_gain_alt;
extern Volume sound_stream_1_fade_state;
extern float sound_stream_1_gain_alt;
extern void FUN_01f6d680(void);
extern void OVL_01f6d740(void);

static inline int clip_volume(int high, int low, int volume)
{
    return sh3_int_clamp(volume, low, high);
}
int sound_se_play(int channel, float scale, float angle)
{
    int high, low, level;
    if (!channel)
        return -1;

    level = (int)(scale * (127.0f * sound_get_se_volume()));
    level = clip_volume(high = 127, low = 0, level);
    return sound_driver_play_se(channel, level, sound_angle_to_pan(angle), 0);
}

static inline float clip_gain(float high, float low, float gain)
{
    return sh3_fpu_clamp(gain, low, high);
}
static inline int clip_pitch(int low, int high, int pitch)
{
    return sh3_int_clamp(pitch, low, high);
}
static inline float positionGain(float range, int mode, const VectorView *position)
{
    return sound_se_call_pos_distance(range, position, mode);
}
int sound_se_play_at(int channel, const VectorView *position, int mode, int pitch,
                 float gain, float range)
{
    float attenuation, angle, upper, lower, maximumRange;
    int level, high, low, direction, pitchMin, pitchMax;
    const VectorView *source;

    if (!channel)
        return -1;
    attenuation = gain * positionGain(maximumRange = range, mode, source = position);
    attenuation = clip_gain(upper = 1.0f, lower = 0.0f, attenuation);
    angle = sound_get_position_angle((Vector *)position);
    level = (int)(attenuation * (127.0f * sound_get_se_volume()));
    level = clip_volume(high = 127, low = 0, level);
    direction = sound_angle_to_pan(angle);
    pitch = clip_volume(pitchMax = 12287, pitchMin = -1024, pitch);
    return sound_driver_play_se(channel, level, direction, pitch);
}

int sound_se_set_volume_pan(int channel, int mode, float scale, float angle)
{
    int high, low, level;
    if (!channel)
        return -1;

    level = (int)(scale * (127.0f * sound_get_se_volume()));
    level = clip_volume(high = 127, low = 0, level);
    sound_driver_change_se(channel, level, sound_angle_to_pan(angle), 0, mode);
    return 0x63;
}

int sound_se_update_at(int channel, float gain, const VectorView *position, int mode, int pitch, int flags, float range)
{
    int level;
    float angle;
    float attenuation;
    float upper, lower;
    int direction;
    int high, low, pitchMax;

    if (!channel)
        return -1;
    attenuation = gain * sound_se_call_pos_distance(range, position, mode);
    attenuation = clip_gain(upper = 1.0f, lower = 0.0f, attenuation);
    angle = sound_get_position_angle((Vector *)position);
    level = (int)(attenuation * (127.0f * sound_get_se_volume()));
    level = clip_volume(high = 127, low = 0, level);
    direction = sound_angle_to_pan(angle);
    pitch = clip_volume(pitchMax = 12287, low = -1024, pitch);
    sound_driver_change_se(channel, level, direction, pitch, flags);
    return 99;
}

void sound_se_stop(int arg0, int arg1)
{
    if (arg0 != 0) {
        sound_driver_stop_se(arg0, arg1);
    }
}

void sound_noise_set_channel(int index, float start, short parameter, int id, float end)
{
    extern IntField sound_noise_channels[];
    extern IntField sound_noise_channel_0_fade_rate[];
    extern FloatField sound_noise_channel_0_angle[];
    extern FloatField sound_noise_channel_0_target_volume[];
    extern ShortField sound_noise_channel_0_number[];
    sound_noise_channels[index].state = 2;
    sound_noise_channel_0_fade_rate[index].state = id;
    sound_noise_channel_0_angle[index].value = end;
    sound_noise_channel_0_number[index].value = parameter;
    sound_noise_channel_0_target_volume[index].value = start;
}

void sound_noise_fade_out(int parameter)
{
    extern IntField sound_noise_channels[4];
    int i = 0;
    do {
        if (sound_noise_channels[i].state != 0)
            break;
        ++i;
    } while (i < 4);
    if (i == 4)
        return;

    sound_noise_channels[0].state = 4;
    sound_noise_channels[0].parameter = parameter;
    sound_noise_channels[0].counter = 0;
    sound_noise_channels[1].state = 4;
    sound_noise_channels[1].parameter = parameter;
    sound_noise_channels[1].counter = 0;
    sound_noise_channels[2].state = 4;
    sound_noise_channels[3].state = 4;
    sound_noise_channels[2].parameter = parameter;
    sound_noise_channels[3].parameter = parameter;
    sound_noise_channels[2].counter = 0;
    sound_noise_channels[3].counter = 0;
}

void sound_noise_apply_channel(int channel, int mode, float gain, float angle)
{
    float upper, lower;
    int high, low, level;
    float setting = (float)(inventory_get_radio_volume(0x1f) + 10);
    setting /= 15.0f;
    setting = clip_gain(upper = 1.0f, lower = 0.0f, setting);
    level = (int)(gain * ((127.0f * setting) * sound_get_duck_level()));
    level = clip_volume(high = 127, low = 0, level);
    sound_driver_set_noise(channel, level, sound_angle_to_pan(angle), mode);
}

void sound_noise_stop(void)
{
    extern int sound_noise_channels;
    extern int sound_noise_channel_0_fade_rate;
    extern int sound_noise_channel_0_angle;
    extern short sound_noise_channel_0_number;
    extern int sound_noise_channel_0_target_volume;
    sound_driver_stop_noise();
    sound_noise_channels = 0;
    sound_noise_channel_0_fade_rate = 7;
    sound_noise_channel_0_volume = 0;
    sound_noise_channel_0_angle = 0;
    sound_noise_channel_0_number = 0;
    sound_noise_channel_0_target_volume = 0;
    sound_noise_channel_1_state = 0;
    sound_noise_channel_1_fade_rate = 7;
    sound_noise_channel_1_volume = 0;
    sound_noise_channel_1_angle = 0;
    sound_noise_channel_1_number = 0;
    sound_noise_channel_1_target_volume = 0;
    sound_noise_channel_2_state = 0;
    sound_noise_channel_2_fade_rate = 7;
    sound_noise_channel_3_fade_rate = 7;
    sound_noise_channel_2_volume = 0;
    sound_noise_channel_2_angle = 0;
    sound_noise_channel_2_number = 0;
    sound_noise_channel_2_target_volume = 0;
    sound_noise_channel_3_state = 0;
    sound_noise_channel_3_volume = 0;
    sound_noise_channel_3_angle = 0;
    sound_noise_channel_3_number = 0;
    sound_noise_channel_3_target_volume = 0;
}

void sound_set_reverb(int arg0,int arg1)
{
    debug_printf((int)sound_reverb_set_text,arg0,arg1);
    sound_driver_set_reverb(arg0, arg1);
}

/* SH3_RODATA 0x003be3f0 */
int sound_stream_get_state(int arg0)
{
    int iVar1;

    iVar1 = adx_stream_get_status(arg0);
    switch(iVar1) {
    case 0:
    case 5:
    case 6:
        iVar1 = 0;
        break;
    case 1:
    case 2:
        iVar1 = 1;
        break;
    case 3:
        iVar1 = 2;
        break;
    case 4:
        iVar1 = 3;
        break;
    default:
        iVar1 = 0;
    }
    return iVar1;
}

void sound_queued_stream_prepare(int id, int mode) {
    int channel;
    if (mode == 3) {
        if (sound_stream_0 == 0) {
            channel = 0;
        } else if (sound_stream_1 == 0) {
            channel = 1;
        } else if (sound_stream_1_id >= 0x4e20) {
            channel = 1;
        } else {
            channel = 0;
        }
    } else {
        channel = mode;
    }
    sound_queued_stream_is_paused = 0;
    sound_queued_stream_is_set = 1;
    sound_queued_stream_channel = channel;
    sound_queued_stream_start_is_deferred = 0;
    if (stage_sound_section_load_step == 0) {
        int vol, low, high;
        float gain = sound_get_queued_stream_volume();
        low = 0;
        gain = 127.0f * gain;
        high = 127;
        vol = sh3_fpu_to_int(gain);
        vol = sh3_int_clamp(vol, low, high);
        adx_stream_set_volume(channel, *(int *)((unsigned int)sound_stream_volume_table + ((unsigned int)vol << 2)));
        adx_stream_pause(channel, 1);
        adx_stream_start_afs(channel, 1, id);
    } else {
        sound_queued_stream_start_is_deferred = 1;
    }
    if (channel == 0) {
        sound_stream_0_id = id;
        sound_stream_0 = 1;
        sound_stream_0_next_id = -1;
        sound_stream_0_gain_mode = 1;
        sound_stream_0_fade_out_rate = 2;
        sound_stream_0_gain_alt = 1.0f;
        sound_stream_0_room_change_option = 0;
    } else {
        sound_stream_1_id = id;
        sound_stream_1 = 1;
        sound_stream_1_next_id = -1;
        sound_stream_1_gain_mode = 1;
        sound_stream_1_fade_out_rate = 2;
        sound_stream_1_gain_alt = 1.0f;
        sound_stream_1_room_change_option = 0;
    }
}

void sound_queued_stream_start_deferred(void)
{
    extern void debug_printf(const char *);
    int id, level, high, low;
    if (!sound_queued_stream_start_is_deferred)
        return;

    if (sound_queued_stream_channel == 0)
        id = sound_stream_0_id;
    else
        id = sound_stream_1_id;

    level = (int)(127.0f * sound_get_queued_stream_volume());
    level = clip_volume(high = 127, low = 0, level);
    adx_stream_set_volume(sound_queued_stream_channel, sound_stream_volume_table[level]);
    adx_stream_pause(sound_queued_stream_channel, 1);
    adx_stream_start_afs(sound_queued_stream_channel, 1, id);
    sound_queued_stream_start_is_deferred = 0;
    debug_printf(&sound_queued_stream_ready_text);
}

void sound_queued_stream_start(void)
{
    if ((sound_queued_stream_is_set != 0) && (sound_queued_stream_is_paused != 0)) {
        adx_stream_pause(sound_queued_stream_channel, 0);
        sound_queued_stream_is_paused = 0;
        if (sound_queued_stream_channel == 0) {
            sound_stream_0 = 2;
        }
        else {
            sound_stream_1 = 2;
        }
    }
}

void sound_queued_stream_pause(void)
{
    if ((((sound_queued_stream_is_set != 0) && (sound_queued_stream_is_paused == 0)) && ((sound_queued_stream_channel != 0 || (sound_stream_0 != 4))))
          && ((sound_queued_stream_channel != 1 || (sound_stream_1 != 4)))) {
        adx_stream_pause(sound_queued_stream_channel, 1);
        sound_queued_stream_is_paused = 1;
        if (sound_queued_stream_channel == 0) {
            sound_stream_0 = 3;
        }
        else {
            sound_stream_1 = 3;
        }
    }
}

void sound_queued_stream_fade_out(int arg0)
{
    if (sound_queued_stream_is_set != 0) {
        if (sound_queued_stream_channel == 0) {
            sound_stream_0 = 4;
            sound_stream_0_next_id = 0xffffffff;
            sound_stream_0_fade_out_rate = arg0;
        }
        else {
            sound_stream_1 = 4;
            sound_stream_1_next_id = 0xffffffff;
            sound_stream_1_fade_out_rate = arg0;
        }
    }
}

void sound_queued_stream_clear(void)
{
    int value0;

    value0 = sound_queued_stream_is_set;
    if (value0 != 0) {
        sound_queued_stream_is_set = 0;
        sound_queued_stream_is_paused = 0;
        sound_queued_stream_start_is_deferred = 0;
    }
}

/* Signature and global addresses provisional. */ int sound_queued_stream_is_active(void) { return *(int *)0x1d30760; }

/* Signature and global addresses provisional. */ int sound_queued_stream_is_deferred(void) { return *(int *)0x1d3076c; }

/* Signature and global addresses provisional. */ int sound_queued_stream_is_ready(void) { return *(int *)0x1d30764; }

int sound_queued_stream_get_channel(void)
{
    int value0;
    int value1;

    value0 = sound_queued_stream_is_set;
    if (value0 != 0) {
        value1 = sound_queued_stream_channel;
        return value1;
    }
    return -1;
}

int sound_queued_stream_get_time(void) { if (sound_queued_stream_is_set) return adx_stream_get_time(sound_queued_stream_channel); return 0; }

void sound_seq_play(int a0, int a1, float f) {
    extern void debug_printf(void *, ...);
    int vol, high, low;
    int i;
    float gain;

    if (sound_seq_data_trg_no != sound_seq_no_to_trg_no(a0)) {
        debug_printf(&sound_seq_data_not_ready_text);
        return;
    }
    if (a1 == 0) {
        f = 0.0f;
    }
    gain = 127.0f * sound_get_bgm_volume() * sound_get_duck_level();
    low = 0;
    high = 127;
    vol = sh3_fpu_to_int(f * gain);
    vol = sh3_int_clamp(vol, low, high);
    sound_driver_play_seq(a0, vol);
    debug_printf(&sound_seq_play_text, a0);
    sound_seq_playing_number = a0;
    sound_seq_state = 2;
    sound_seq_next_number = -1;
    sound_seq_gain_mode = a1;
    sound_seq_next_gain_mode = 0;
    for (i = 0; i < 6; i++) {
        sound_channel_fades[i].state = 0;
        sound_channel_fades[i].fade_in_rate = 0;
        sound_channel_fades[i].fade_out_rate = 0;
        sound_channel_fades[i].gain = f;
    }
}

void sound_seq_request(int arg0,int arg1,int arg2,float arg3)
{
    int lVar1;
    int uVar2;
    int lVar3;

    if (((sound_seq_state == 2) && (sound_seq_playing_number == arg0)) ||
          ((sound_seq_state == 1 && (sound_seq_next_number == arg0)))) {
        debug_printf((int)sound_seq_already_playing_text);
    }
    else {
        lVar3 = (int)sound_seq_data_trg_no;
        lVar1 = sound_seq_no_to_trg_no(arg0);
        if (lVar3 == lVar1) {
            sound_seq_play(arg0,arg2,arg3);
        }
        else {
            sound_seq_next_gain_mode = (int)arg2;
            sound_seq_next_number = (int)arg0;
            sound_seq_next_volume = arg3;
            uVar2 = sound_seq_no_to_trg_no(arg0);
            sound_seq_data_trg_no = (int)uVar2;
            sound_seq_next_is_load_only = 0;
            if (sound_seq_state == 0) {
                sound_seq_load_data();
            }
            else {
                sound_seq_fade_out((void *)arg1,0);
            }
        }
    }
}

void sound_seq_request_data(int arg0,int arg1)
{
    int lVar1;
    int uVar2;
    int lVar3;

    lVar3 = (int)sound_seq_data_trg_no;
    lVar1 = sound_seq_no_to_trg_no(arg0);
    if (lVar3 != lVar1) {
        sound_seq_next_number = (int)arg0;
        uVar2 = sound_seq_no_to_trg_no(arg0);
        sound_seq_data_trg_no = (int)uVar2;
        sound_seq_next_is_load_only = 1;
        if (sound_seq_state == 0) {
            sound_seq_load_data();
        }
        else {
            sound_seq_fade_out((void *)arg1,0);
        }
    }
}

void sound_seq_load_data(void) {
    char buf[0x40];

    if (stage_sound_stage_se_is_loading != 0 || stage_sound_enemy_se_is_loading != 0) {
        sound_seq_stop(1);
        return;
    }
    strcpy(buf, &sound_data_dir_path);
    strcat(buf, (int)sound_seq_get_data_name(sound_seq_data_trg_no));
    sound_bank_request_load(1, buf);
    sound_seq_state = 1;
    sound_seq_playing_number = -1;
    sound_seq_bank_is_loading = 1;
}

void sound_seq_stop(int arg0)
{
    sound_driver_stop_seq();
    debug_printf((int)sound_seq_stop_text);
    sound_seq_state = 0;
    sound_seq_playing_number = 0xffffffff;
    if (arg0 != 0) {
        sound_seq_next_number = 0xffffffff;
    }
}

void sound_seq_fade_out(void *resource, int reset)
{
    extern void *sound_seq_fade_out_rate;
    switch (sound_seq_state) {
    case 1:
    case 2:
    case 4:
        sound_seq_state = 4;
        if (reset)
            sound_seq_next_number = -1;
        sound_seq_fade_out_rate = resource;
        break;
    }
}

void sound_stream_stop(int arg0,int arg1)
{
    extern int sound_stream_0_gain;
    extern int sound_stream_1_gain;
    if ((arg0 == 0) || (arg0 == 2)) {
        adx_stream_stop(0);
        sound_stream_0 = 0;
        sound_stream_0_id = 0xffffffff;
        if (arg1 != 0) {
            sound_stream_0_next_id = 0xffffffff;
        }
        sound_stream_0_gain = 0;
    }
    if ((arg0 == 1) || (arg0 == 2)) {
        adx_stream_stop(1);
        sound_stream_1 = 0;
        sound_stream_1_id = 0xffffffff;
        if (arg1 != 0) {
            sound_stream_1_next_id = 0xffffffff;
        }
        sound_stream_1_gain = 0;
    }
}

void sound_seq_set_channel_volume(int channel, float scale)
{
    int high, low;
    float volume = 127.0f * sound_get_bgm_volume();
    int level = (int)(scale * (volume * sound_get_duck_level()));
    sound_driver_set_seq_volume(channel, clip_volume(high = 127, low = 0, level));
}

static inline int gain_index(float value, float scale)
{
    float gain = 127.0f * value;
    gain = sh3_product(gain, sound_get_duck_level());
    return sh3_fpu_to_int(scale * gain);
}
static inline int limit_gain(int maximum, int minimum, int index)
{
    return sh3_int_clamp(index, minimum, maximum);
}
void sound_stream_set_volume(int channel, float scale)
{
    int index, cue, lower, upper;
    if (channel == 0) {
        cue = sound_stream_0_id;
        if (cue < 10000)
            index = gain_index(sound_get_queued_stream_volume(), scale);
        else if (cue < 20000)
            index = gain_index(sound_get_bgm_volume(), scale);
        else
            index = gain_index(sound_get_se_volume(), scale);
        index = limit_gain(upper = 127, lower = 0, index);
        adx_stream_set_volume(lower, sound_stream_volume_table[index]);
    } else {
        int upper, lower, index;
        cue = sound_stream_1_id;
        if (cue < 10000)
            index = gain_index(sound_get_queued_stream_volume(), scale);
        else if (cue < 20000)
            index = gain_index(sound_get_bgm_volume(), scale);
        else
            index = gain_index(sound_get_se_volume(), scale);
        index = limit_gain(upper = 127, lower = 0, index);
        adx_stream_set_volume(1, sound_stream_volume_table[index]);
    }
}

void sound_stream_fade_out_channel(int channel, int command, int reset)
{
    if (channel == 0 || channel == 2) {
        switch (sound_stream_0) {
        case 1:
        case 2:
        case 4:
            sound_stream_0 = 4;
            if (reset)
                sound_stream_0_next_id = -1;
            sound_stream_0_fade_out_rate = command;
            break;
        }
    }
    if (channel == 1 || channel == 2) {
        switch (sound_stream_1) {
        case 1:
        case 2:
        case 4:
            sound_stream_1 = 4;
            if (reset)
                sound_stream_1_next_id = -1;
            sound_stream_1_fade_out_rate = command;
            break;
        }
    }
}

/* The table and position field are quadword aligned. */
void sound_saved_state_clear(void)
{
    extern Record sound_saved_channels[3];
    int i;

    for (i = 0; i < 3; i++) {
        sound_saved_channels[i].f00 = 0;
        sound_saved_channels[i].id = -1;
        sound_saved_channels[i].next_id = -1;
        sound_saved_channels[i].gain_mode = 1;
        sound_saved_channels[i].next_gain_mode = 1;
        sound_saved_channels[i].room_change_option = 0;
        sound_saved_channels[i].next_room_change_option = 0;
        sound_saved_channels[i].fade_out_rate = 2;
        sound_saved_channels[i].f20 = 0;
        sound_saved_channels[i].f24 = 0;
        sound_saved_channels[i].radius = 10000.0f;
        sh3_vu_origin(&sound_saved_channels[i].position);
    }
}

int sound_stream_get_resume_id(int id)
{
    switch ((unsigned char)game_data_get_section()) {
    case 33:
        if (id == 4)
            return 10026;
        break;
    case 1:
        if (id == 6 || id == 8)
            return 10004;
        break;
    case 2:
        if (id == 5)
            return 10028;
        break;
    case 5:
        if (id == 5)
            return 10040;
        break;
    case 20:
        if (id == 13)
            return 10034;
        if (id == 9)
            return 10014;
        break;
    case 27:
        if (id == 5)
            return 10025;
        break;
    case 8:
        if (id == 17)
            return 20017;
        break;
    case 30:
        if (id == 10)
            return 10036;
        break;
    }
    return id;
}

/* SH3_RODATA 0x003be410 */
/* SH3_RODATA 0x003be430 */
int sound_suspend(int request)
{
    extern int sound_seq_fade_out_rate;
    extern float sound_stream_0_gain;
    extern float sound_stream_1_gain;
    extern const Quad sound_stream_0_position;
    extern const Quad sound_stream_1_position;
    extern volatile int sound_saved_channels;
    extern void debug_printf(const char *, ...);
    struct { int f, e, d, c, b, a; float z, y, x; } fields;

    if (sound_suspend_is_pending == 0) {
        debug_printf(sound_suspend_text, request);
        sound_saved_state_clear();

        fields.a = sound_stream_0;
        fields.b = sound_stream_0_id;
        fields.c = sound_stream_0_next_id;
        fields.d = sound_stream_0_gain_mode;
        fields.e = sound_stream_0_next_gain_mode;
        fields.f = sound_stream_0_room_change_option;
        sound_saved_channels = fields.a;
        sound_saved_stream_0_id = fields.b;
        sound_saved_stream_0_next_id = fields.c;
        sound_saved_stream_0_gain_mode = fields.d;
        sound_saved_stream_0_next_gain_mode = fields.e;
        sound_saved_stream_0_room_change_option = fields.f;
        fields.a = sound_stream_0_next_room_change_option;
        fields.b = sound_stream_0_fade_out_rate;
        fields.x = sound_stream_0_gain;
        fields.y = sound_stream_0_next_gain;
        fields.z = sound_stream_0_radius;
        sound_saved_stream_0_next_room_change_option = fields.a;
        sound_saved_stream_0_fade_out_rate = fields.b;
        sound_saved_stream_0_gain = fields.x;
        sound_saved_stream_0_next_gain = fields.y;
        sound_saved_stream_0_radius = fields.z;
        sh3_transfer_quad(&sound_stream_0_position, &sound_saved_stream_0_position);
        fields.a = sound_saved_stream_0_id;
        if (fields.a < 10000) {
            sound_saved_stream_0_id = sound_stream_get_resume_id(fields.a);
            if (sound_saved_stream_0_id < 10000) {
                sound_saved_channels = 0;
                sound_saved_stream_0_id = -1;
                sound_stream_0_gain = 0.0f;
            }
        }

        fields.a = sound_stream_1;
        fields.b = sound_stream_1_id;
        fields.c = sound_stream_1_next_id;
        fields.d = sound_stream_1_gain_mode;
        fields.e = sound_stream_1_next_gain_mode;
        fields.f = sound_stream_1_room_change_option;
        sound_saved_stream_1_state = fields.a;
        sound_saved_stream_1_id = fields.b;
        sound_saved_stream_1_next_id = fields.c;
        sound_saved_stream_1_gain_mode = fields.d;
        sound_saved_stream_1_next_gain_mode = fields.e;
        sound_saved_stream_1_room_change_option = fields.f;
        fields.a = sound_stream_1_next_room_change_option;
        fields.b = sound_stream_1_fade_out_rate;
        fields.x = sound_stream_1_gain;
        fields.y = sound_stream_1_next_gain;
        fields.z = sound_stream_1_radius;
        sound_saved_stream_1_next_room_change_option = fields.a;
        sound_saved_stream_1_fade_out_rate = fields.b;
        sound_saved_stream_1_gain = fields.x;
        sound_saved_stream_1_next_gain = fields.y;
        sound_saved_stream_1_radius = fields.z;
        sh3_transfer_quad(&sound_stream_1_position, &sound_saved_stream_1_position);
        fields.a = sound_saved_stream_1_id;
        if (fields.a < 10000) {
            sound_saved_stream_1_id = sound_stream_get_resume_id(fields.a);
            if (sound_saved_stream_1_id < 10000) {
                sound_saved_stream_1_state = 0;
                sound_saved_stream_1_id = -1;
                sound_stream_1_gain = 0.0f;
            }
        }

        sound_suspend_step = 0;
        fields.a = sound_seq_state;
        fields.b = sound_seq_playing_number;
        fields.c = sound_seq_next_number;
        fields.d = sound_seq_gain_mode;
        fields.e = sound_seq_next_gain_mode;
        fields.x = sound_seq_channel_0_gain;
        sound_saved_seq_state = fields.a;
        sound_saved_seq_playing_number = fields.b;
        sound_saved_seq_next_number = fields.c;
        sound_saved_seq_gain_mode = fields.d;
        sound_saved_seq_next_gain_mode = fields.e;
        sound_saved_seq_gain = fields.x;
        fields.x = sound_seq_next_volume;
        fields.a = sound_seq_fade_out_rate;
        sound_saved_seq_next_volume = fields.x;
        sound_saved_seq_fade_out_rate = fields.a;
        switch (request) {
        case -2:
            sound_suspend_is_pending = 0;
            return 1;
        case -5:
        case -4:
        case -3:
        case -1:
            sound_stream_fade_out_channel(2, 2, 1);
            sound_suspend_is_pending = 1;
            return 0;
        case 0:
            if (sound_stream_1 == 0) {
                sound_stream_play_on_channel(0x4e99, 1, 1, 0, 1.0f);
                sound_stream_fade_out_channel(0, 2, 1);
            } else {
                sound_stream_play_on_channel(0x4e99, 0, 1, 0, 1.0f);
                sound_stream_fade_out_channel(1, 2, 1);
            }
            if ((unsigned char)game_data_get_section() == 4 && map_get_room() == 29)
                OVL_01f6d740();
            sound_suspend_is_pending = 1;
            return 0;
        default:
            sound_stream_fade_out_channel(2, 5, 1);
            sound_seq_fade_out((void *)5, 1);
            sound_noise_stop();
            sound_suspend_is_pending = 1;
            return 0;
        }
    }
    switch (request) {
    case -2:
        sound_suspend_is_pending = 0;
        return 1;
    case -4:
    case -3:
        if (sound_stream_0 == 0 && sound_stream_1 == 0) {
            sound_suspend_is_pending = 0;
            return 1;
        }
        return 0;
    case -5:
    case -1:
    case 0:
        switch (sound_suspend_step) {
        case 0:
            if (sound_seq_bank_is_loading == 0)
                ++sound_suspend_step;
            return 0;
        case 1:
            sound_seq_request_data(0xc351, 2);
            ++sound_suspend_step;
            return 0;
        default:
            if (sound_seq_bank_is_loading == 0) {
                sound_suspend_is_pending = 0;
                return 1;
            }
            return 0;
        }
    default:
        if (sound_stream_0 == 0 && sound_stream_1 == 0 && sound_seq_state == 0) {
            sound_suspend_is_pending = 0;
            sound_set_master_volume(sound_get_bgm_volume());
            return 1;
        }
        return 0;
    }
}

/* SH3_RODATA 0x003be450 */
void sound_resume(int code)
{
    extern Channel sound_saved_channels[];
    extern Output sound_stream_0_position;
    extern Output sound_stream_1_position;
    extern void debug_printf(char *, ...);
    debug_printf(sound_resume_text, code);
    switch (code) {
    case -5: case -1:
        sound_seq_fade_out((void *)2, 1);
        break;
    case -4: case -2:
        break;
    default:
        sound_set_master_volume(1.0f);
    case -3: case 0:
        if (sound_saved_channels[0].id[1] != -1 && sound_saved_channels[0].id[1] != 20121)
            sound_stream_play_on_channel(sound_saved_channels[0].id[1], 0, sound_saved_channels[0].x[1], sound_saved_channels[0].y[1], sound_saved_channels[0].gain[1]);
        else if ((sound_saved_channels[0].mode == 2 || sound_saved_channels[0].mode == 1) && sound_saved_channels[0].id[0] != 20121)
            sound_stream_play_on_channel(sound_saved_channels[0].id[0], 0, sound_saved_channels[0].x[0], sound_saved_channels[0].y[0], sound_saved_channels[0].gain[0]);
        sound_stream_0_position.volume = sound_saved_channels[0].volume;
        sh3_transfer_quad(&sound_saved_channels[0].position, &sound_stream_0_position.position);
        if (sound_saved_channels[1].id[1] != -1 && sound_saved_channels[1].id[1] != 20121)
            sound_stream_play_on_channel(sound_saved_channels[1].id[1], 1, sound_saved_channels[1].x[1], sound_saved_channels[1].y[1], sound_saved_channels[1].gain[1]);
        else if ((sound_saved_channels[1].mode == 2 || sound_saved_channels[1].mode == 1) && sound_saved_channels[1].id[0] != 20121)
            sound_stream_play_on_channel(sound_saved_channels[1].id[0], 1, sound_saved_channels[1].x[0], sound_saved_channels[1].y[0], sound_saved_channels[1].gain[0]);
        sound_stream_1_position.volume = sound_saved_channels[1].volume;
        sh3_transfer_quad(&sound_saved_channels[1].position, &sound_stream_1_position.position);
        if (area_sound_get_stage_seq() != -1)
            sound_seq_request(area_sound_get_stage_seq(), 2, 0, 0.0f);
        else if (!code)
            sound_seq_fade_out((void *)2, 1);
        if (!code && game_data_get_section() == 4 && map_get_room() == 29)
            FUN_01f6d680();
        break;
    }
}

 void *sound_bank_begin_load(int group, int type, int key) { return (void *)(sound_driver_begin_load(group, type, key)); }

 void sound_bank_end_load(int group, int slot) { sound_driver_end_load(group, slot); }

void sound_bank_request_load(int arg0, char *arg1)
{
    extern unsigned char sound_bank_load_name[];
    sound_bank_load_step = 0;
    sound_bank_load_group = arg0;
    strcpy(sound_bank_load_name, (void *)arg1);
}

/* SH3_RODATA 0x003be470 */
int sound_bank_update_load(void)
{
    extern char sound_bank_load_name[];
    extern char *strcat(char *, const char *);
    extern void debug_printf(char *, ...);
    char name[128];
    void *dest;
    switch (sound_bank_load_step) {
    case 0:
        strcpy(name, sound_bank_load_name);
        strcat(name, sound_bank_hd_extension_text);
        fsserve_resolve_path(name, sound_bank_load_path, 127);
        if (!fsserve_file_exists(sound_bank_load_path)) {
            debug_printf(sound_bank_file_missing_text, sound_bank_load_path);
            return -1;
        }
        dest = sound_bank_begin_load(sound_bank_load_group, 1, fsserve_get_file_size(sound_bank_load_path));
        if (!dest) {
            debug_printf(sound_bank_already_loading_text);
            return 0;
        }
        sound_bank_load_request = file_server_read_file_to_iop(sound_bank_load_path, 0, dest);
        debug_printf(sound_bank_load_start_text, sound_bank_load_path);
        ++sound_bank_load_step;
        break;
    case 1:
        if (file_server_is_request_done(sound_bank_load_request, 0)) {
            sound_bank_end_load(sound_bank_load_group, 1);
            ++sound_bank_load_step;
        }
        break;
    case 2:
        strcpy(name, sound_bank_load_name);
        strcat(name, sound_bank_td_extension_text);
        fsserve_resolve_path(name, sound_bank_load_path, 127);
        if (!fsserve_file_exists(sound_bank_load_path)) {
            debug_printf(sound_bank_file_missing_text, sound_bank_load_path);
            return -1;
        }
        dest = sound_bank_begin_load(sound_bank_load_group, 0, fsserve_get_file_size(sound_bank_load_path));
        if (!dest) {
            debug_printf(sound_bank_already_loading_text);
            return 0;
        }
        sound_bank_load_request = file_server_read_file_to_iop(sound_bank_load_path, 0, dest);
        debug_printf(sound_bank_load_start_text, sound_bank_load_path);
        ++sound_bank_load_step;
        break;
    case 3:
        if (file_server_is_request_done(sound_bank_load_request, 0)) {
            sound_bank_end_load(sound_bank_load_group, 0);
            ++sound_bank_load_step;
        }
        break;
    case 4:
        strcpy(name, sound_bank_load_name);
        strcat(name, sound_bank_bd_extension_text);
        fsserve_resolve_path(name, sound_bank_load_path, 127);
        if (!fsserve_file_exists(sound_bank_load_path)) {
            debug_printf(sound_bank_file_missing_text, sound_bank_load_path);
            return -1;
        }
        dest = sound_bank_begin_load(sound_bank_load_group, 2, fsserve_get_file_size(sound_bank_load_path));
        if (!dest) {
            debug_printf(sound_bank_already_loading_text);
            return 0;
        }
        sound_bank_load_request = file_server_read_file_to_iop(sound_bank_load_path, 0, dest);
        debug_printf(sound_bank_load_start_text, sound_bank_load_path);
        ++sound_bank_load_step;
        break;
    case 5:
        if (file_server_is_request_done(sound_bank_load_request, 0)) {
            sound_bank_end_load(sound_bank_load_group, 2);
            ++sound_bank_load_step;
        }
        break;
    case 6:
        if (sound_driver_get_bank_state(sound_bank_load_group) == 7)
            return 1;
        break;
    }
    return 0;
}

const signed char *sound_seq_get_data_name(int index)
{
    extern void debug_printf(const char *);
    int offset = index * 16;
    const signed char *name = sound_seq_data_name_table + offset;
    if (*name == 's' && sound_seq_data_name_second_letter[offset] == 'h' && sound_seq_data_name_third_letter[offset] == '3')
        goto done;
    debug_printf(sound_seq_number_error_text);
    name = sound_seq_data_name_table;
done:
    return name;
}

int sound_seq_no_to_trg_no(int a0) {
    extern void debug_printf(char *);
    int v = a0 - 50000;
    if (v < 10) return v;
    if (v >= 100) return v - 90;
    debug_printf(sound_seq_trg_no_error_text);
    return 0;
}

int sound_can_interrupt(void)
{
    if (sound_seq_bank_is_loading || stage_sound_stage_se_is_loading || stage_sound_enemy_se_is_loading || cutscene_get_state() == 1)
        return 0;
    return 1;
}

void FUN_0015ed80(int id, int ch, int mode, int options, float gain)
{
    int level, high, low;
    if (id < 20000) level = sh3_fpu_to_int(gain * (sound_duck_level * (127.0f * sound_get_bgm_volume())));
    else level = sh3_fpu_to_int(gain * (sound_duck_level * (127.0f * sound_get_se_volume())));
    low = 0;
    high = 127;
    level = sh3_int_clamp(level, low, high);
    adx_stream_set_volume(ch, sound_stream_volume_table[level]);
    adx_stream_start_afs(ch, 1, sound_stream_get_file_no(id));
    if (!ch) {
        sound_stream_0 = 1;
        sound_stream_0_id = id;
        sound_stream_0_gain_mode = mode;
        sound_stream_0_next_id = -1;
        sound_stream_0_fade_out_rate = 2;
        sound_stream_0_room_change_option = options;
        sound_stream_0_fade_state.gain = gain;
        sound_stream_0_next_gain_mode = 1;
    } else {
        sound_stream_1 = 1;
        sound_stream_1_id = id;
        sound_stream_1_gain_mode = mode;
        sound_stream_1_next_id = -1;
        sound_stream_1_fade_out_rate = 2;
        sound_stream_1_room_change_option = options;
        sound_stream_1_fade_state.gain = gain;
        sound_stream_1_next_gain_mode = 1;
    }
}
void sound_stream_play_on_channel(int id, int ch, int mode, int options, float gain)
{
    int state, value;
    if (mode == 0) value = state = 0;
    else value = state = 2;
    if (mode != 1) gain = 0.0f;
    if (!ch) {
        sound_stream_0_fade_state.mode = state;
        sound_stream_0_fade_state.from = value;
        sound_stream_0_fade_state.to = value;
        sound_stream_0_fade_state.gain = gain;
    }
    else {
        sound_stream_1_fade_state.mode = state;
        sound_stream_1_fade_state.from = value;
        sound_stream_1_fade_state.to = value;
        sound_stream_1_fade_state.gain = gain;
    }
    FUN_0015ed80(id, ch, mode, options, gain);
}

void sound_stream_play(int id, int mode, int arg2, float vol) {
    int actualMode;
    if (mode == 3) {
        actualMode = mode;
        if (id < 0x7530) {
            if (sound_stream_0 == 0)
                actualMode = 0;
            else if (sound_stream_1 == 0)
                actualMode = 1;
            else if (sound_stream_1_id >= 0x4e20)
                actualMode = 1;
            else
                actualMode = 0;
        }
    } else {
        actualMode = mode;
    }
    if (actualMode == 0 || actualMode == 1) {
        sound_stream_play_on_channel(id, actualMode, arg2, 0, vol);
    }
    if (actualMode == -1) {
        if (id == 0xc351) {
            sound_seq_play(0xc351, 1, 1.0f);
        } else {
            sound_seq_request(id, 2, arg2, vol);
        }
    }
}

void sound_stream_fade_out(int arg0,int arg1)
{
    if ((arg0 == 0) || (arg0 == 2)) {
        sound_stream_fade_out_channel(0,arg1,1);
    }
    if ((arg0 == 1) || (arg0 == 2)) {
        sound_stream_fade_out_channel(1,arg1,1);
    }
    if (arg0 == -1) {
        sound_seq_fade_out((void *)arg1,1);
    }
}

int sound_stream_get_id(int arg0)
{
    int lVar1;

    if ((int)arg0 == 0) {
        lVar1 = (int)sound_stream_0_id;
    }
    else if ((int)arg0 == 1) {
        lVar1 = (int)sound_stream_1_id;
    }
    else {
        lVar1 = -1;
    }
    return lVar1;
}

int sound_stream_is_not_fading(int mode)
{
    switch (mode) {
    case 0: return sound_stream_0 != 4;
    case 1: return sound_stream_1 != 4;
    case 2:
        if (sound_stream_0 != 4 && sound_stream_1 != 4)
            return 1;
        return 0;
    }
    return 1;
}

/* The selector chooses either channel or both. */
int sound_stream_is_stopped(int mode)
{
    int one = 1;
    if (mode == 2)
        goto both;
    if (mode == one)
        goto second;
    switch (mode) {
    case 0:
        return sound_stream_0 == 0;
    second:
        return sound_stream_1 == 0;
    both:
        if (sound_stream_0 == 0) {
            if (sound_stream_1 != 0)
                goto busy;
            return one;
        }
    busy:
        return 0;
    default:
        return one;
    }
}

void sound_se_stop_all(void) { sound_driver_stop_all_se(); }

void sound_set_mono(int a0) {
    extern void debug_printf(const char *);
    if (a0 != 0) {
        if (sound_mono_is_on == 0) {
            adx_set_mono(1);
            sound_driver_set_mono(1);
            sound_mono_is_on = 1;
            debug_printf(sound_mono_text);
        }
    } else {
        if (sound_mono_is_on != 0) {
            adx_set_mono(0);
            sound_driver_set_mono(0);
            sound_mono_is_on = 0;
            debug_printf(sound_stereo_text);
        }
    }
}

static inline float limit(float upper, float lower, float value)
{
    return sh3_fpu_clamp(value, lower, upper);
}
void sound_set_bgm_volume(float value)
{
    extern float sound_stream_0_gain;
    extern float sound_stream_1_gain;
    float upper, lower;
    int index;
    int offset;
    value = limit(upper = 1.0f, lower = 0.0f, value);
    sound_bgm_volume = value;
    index = 0;
    offset = 0;
    do {
        Entry *entry = (Entry *)((char *)sound_channel_fades_alt + offset);
        sound_seq_set_channel_volume(index, entry->value);
        ++index;
        offset += sizeof(Entry);
    } while (index < 6);
    sound_stream_set_volume(0, sound_stream_0_gain);
    sound_stream_set_volume(1, sound_stream_1_gain);
    sound_set_queued_stream_volume(value);
}

/* Signature and global addresses provisional. */ float sound_get_bgm_volume(void) { return *(float *)0x1d306c0; }

void sound_set_se_volume(float value)
{
    float upper, lower;
    sound_se_volume = limit(upper = 1.0f, lower = 0.0f, value);
}

/* Signature and global addresses provisional. */ float sound_get_se_volume(void) { return *(float *)0x1d306c4; }

void sound_set_queued_stream_volume(float value)
{
    float upper, lower;
    sound_queued_stream_volume = limit(upper = 1.0f, lower = 0.0f, value);
}

/* Signature and global addresses provisional. */ float sound_get_queued_stream_volume(void) { return *(float *)0x1d306c8; }

/* Signature provisional. */ void sound_menu_open_hook_empty(int unused1) {  }

void sound_set_duck_level(float value)
{
    float upper, lower;
    sound_duck_level = limit(upper = 1.0f, lower = 0.5f, value);
}

/* Signature and global addresses provisional. */ float sound_get_duck_level(void) { return *(float *)0x1d306cc; }

void sound_set_master_volume(float value)
{
    int high, low;
    int volume = (int)(127.0f * value);
    sound_driver_set_master_volume(clip_volume(high = 127, low = 0, volume));
}

 float sound_stream_get_position_gain(const VectorView *input, int mode, float range) {
    return sound_se_call_pos_distance(range, input, mode); }

/* Signature provisional. */ void sound_stream_position_hook_empty(int unused1, void *unused2) {  }

int sound_angle_to_pan(float angle)
{
    int high, low;
    int level = (int)(127.0f * ((1.0f + math_cos(1.5707964f - angle)) / 2.0f));
    return clip_volume(high = 127, low = 0, level);
}

float sound_se_call_pos_distance(float range, const VectorView *input, int mode)
{
    extern void debug_printf(const char *, ...);
    VectorView point, origin, reference, delta;
    float upper = 1.0f;
    float scale = upper / range;
    register float bias, lower;
    float distance, nearDistance, farDistance;

    sh3_geo_point(&point, input);
    player_get_position(&origin);
    camera_get_position(&reference);

    switch (mode) {
    case 0: {
        sh3_vec_direction(&origin, &reference, &delta);
        distance = sh3_length_xyz(delta);
        bias = 1500.0f;
        lower = 0.0f;
        distance -= bias;
        nearDistance = distance * scale;
        nearDistance = sh3_fpu_max(nearDistance, lower);
        nearDistance = sh3_fpu_min(nearDistance, upper);
        sh3_vec_sub(&point, &origin, &delta);
        distance = sh3_length_xyz(delta);
        distance -= bias;
        farDistance = distance * scale;
        farDistance = sh3_fpu_max(farDistance, (lower = 0.0f));
        farDistance = sh3_fpu_min(farDistance, upper);
        farDistance = 1.0f - farDistance;
        nearDistance = 1.0f - nearDistance;
        return nearDistance * farDistance;
    }
    case 1:
        return 1.0f;
    case 2: {
        sh3_vec_direction(&origin, &point, &delta);
        distance = sh3_length_xz(delta);
        farDistance = distance * scale;
        farDistance = sh3_fpu_max(farDistance, 0.0f);
        farDistance = sh3_fpu_min(farDistance, upper);
        return 1.0f - farDistance;
    }
    default:
        debug_printf(sound_position_distance_error_text);
        return 1.0f;
    }
}

float sound_get_position_angle(const Vector *input)
{
    Vector point;
    const Matrix *matrix;
    sh3_geo_point(&point, input);
    matrix = camera_get_view_matrix();
    sh3_vu_transform4(&point, matrix, &point);
    return math_vector_heading(&point);
}

 void *sound_malloc_iop(int x) { return (void *)(sound_driver_malloc_iop(x)); }

/* Signature and global addresses provisional. */ void area_sound_disable(void) { *(int *)0x1eeab70 = 0; }

static inline int limit_setting(int max, int min, int value)
{
    return sh3_int_clamp(value, min, max);
}
void area_sound_set_state(int value)
{
    int high, low;
    area_sound_current_state = limit_setting(high = 10, low = 0, value);
}

int sound_stream_get_file_no(int id)
{
    extern void debug_printf(const char *, ...);
    int result;
    switch (id) {
    case 10002: result = 4; break;
    case 10017: result = 5; break;
    case 10004: result = 13; break;
    case 20002: result = 14; break;
    case 10071:
        if (game_data_get_section() == 9) result = 11;
        else if (game_data_get_section() == 38) result = 22;
        else result = 15; break;
    case 10028: result = 16; break;
    case 20003: result = 17; break;
    case 20015: result = 19; break;
    case 10056: result = 21; break;
    case 10041:
        if (game_data_get_section() == 4) result = 8;
        else result = 22; break;
    case 20049: result = 24; break;
    case 20005: result = 18; break;
    case 20022: result = 20; break;
    case 10092: result = 23; break;
    case 20053: result = 25; break;
    case 10066:
        if (game_data_get_section() == 9) result = 9;
        else result = 26; break;
    case 20043: result = 27; break;
    case 20061: result = 28; break;
    case 20071:
        if (game_data_get_section() == 9) result = 16;
        else result = 29; break;
    case 20134:
        if (game_data_get_section() == 18) result = 7;
        else result = 30; break;
    case 10007: result = 6; break;
    case 10021: result = 7; break;
    case 20007: result = 9; break;
    case 20052: result = 10; break;
    case 20075: result = 12; break;
    case 10072: result = 11; break;
    case 20104: result = 13; break;
    case 20097:
        if (game_data_get_section() == 4) result = 14;
        else result = 15; break;
    case 10040: result = 6; break;
    case 20072: result = 7; break;
    case 10075: result = 8; break;
    case 20019: result = 18; break;
    case 20028: result = 19; break;
    case 10037:
        if (game_data_get_section() == 1 || game_data_get_section() == 6) result = 17;
        else result = 22; break;
    case 20048: result = 20; break;
    case 10011:
        if (game_data_get_section() == 11) result = 9;
        else result = 16; break;
    case 20110: result = 21; break;
    case 20059:
        if (game_data_get_section() == 10) result = 16;
        else result = 23; break;
    case 20017: result = 20; break;
    case 20023: result = 21; break;
    case 10080: result = 13; break;
    case 20033: result = 14; break;
    case 10069:
        if (game_data_get_section() == 9) result = 10;
        else result = 8; break;
    case 10076: result = 12; break;
    case 20068: result = 15; break;
    case 10062:
        if (game_data_get_section() == 9) result = 8;
        else if (game_data_get_section() == 14) result = 6;
        else result = 7; break;
    case 20105: result = 17; break;
    case 20041: result = 18; break;
    case 20127: result = 19; break;
    case 20118: result = 13; break;
    case 20120: result = 14; break;
    case 10079:
        if (game_data_get_section() == 10) result = 15;
        else if (game_data_get_section() == 32) result = 9;
        else result = 24; break;
    case 20064:
        if (game_data_get_section() == 10) result = 17;
        else result = 7; break;
    case 20140: result = 18; break;
    case 20008: result = 6; break;
    case 20014:
        if (game_data_get_section() == 11) result = 7;
        else result = 7; break;
    case 20031: result = 8; break;
    case 10077: result = 10; break;
    case 20016: result = 8; break;
    case 10049: result = 4; break;
    case 20004: result = 5; break;
    case 10051: result = 7; break;
    case 10050: result = 6; break;
    case 20125: result = 8; break;
    case 10053:
        if (game_data_get_section() == 16) result = 9;
        else result = 6; break;
    case 20001: result = 10; break;
    case 10047: result = 6; break;
    case 10073: result = 8; break;
    case 20098: result = 9; break;
    case 20108: result = 8; break;
    case 10014: result = 14; break;
    case 10034: result = 15; break;
    case 20095: result = 6; break;
    case 20115: result = 7; break;
    case 10025: result = 6; break;
    case 20112: result = 6; break;
    case 10074: result = 8; break;
    case 20135: result = 9; break;
    case 20139: result = 10; break;
    case 10089: result = 8; break;
    case 10036:
        if (game_data_get_section() == 32) result = 5;
        else result = 11; break;
    case 20060: result = 12; break;
    case 20106: result = 13; break;
    case 10044:
        if (game_data_get_section() == 38) result = 20;
        else result = 14; break;
    case 20088: result = 16; break;
    case 10038: result = 6; break;
    case 20122: result = 7; break;
    case 20032: result = 4; break;
    case 20123: result = 6; break;
    case 20137: result = 10; break;
    case 10026: result = 12; break;
    case 20025: result = 13; break;
    case 10005:
        if (game_data_get_section() == 33) result = 14;
        else result = 11; break;
    case 20101: result = 15; break;
    case 10042: result = 23; break;
    case 10087: result = 25; break;
    case 20013: result = 26; break;
    case 20124: result = 27; break;
    case 10090: result = 12; break;
    case 10084: result = 13; break;
    case 10081: result = 14; break;
    case 10096: result = 15; break;
    case 10008: result = 12; break;
    case 20054: result = 13; break;
    case 10012: result = 18; break;
    case 20082: result = 19; break;
    case 20011: result = 21; break;
    case 10086: result = 23; break;
    case 10045: result = 24; break;
    case 20073: result = 25; break;
    case 10095: result = 26; break;
    case 10091: result = 8; break;
    case 20121: result = 0; break;
    case 1: result = 1; break;
    case 2: result = 2; break;
    case 50: result = 7; break;
    case 10060: result = 3; break;
    default:
        debug_printf(sound_stream_file_missing_text, id);
        result = 3; break;
    }
    return result;
}
