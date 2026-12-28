/* sound/radio_noise: 0x001a9510 to 0x001a9b10. The grouping is likely. */

#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/sound/radio_noise.h"
#include "game/camera/view_matrix.h"
#include "game/main/global_flags.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];
typedef struct {
    char header[12];
    unsigned short kind,id;
    char other[16];
    float x,y,z;
    char field2c[368];
    float health,max_health,health_percent;
} Actor;
typedef struct {
    unsigned short kind,id;
    unsigned char active[4];
    float volume[4],range[4];
} Mix;

extern void sound_noise_set_channel(int, float, short, int, float);
extern void sound_noise_fade_out(int);
extern float math_vector_heading(const Vector *);
extern float math_random_float(void);
extern int memory_clear(void *, int);
extern float radio_noise_get_angle(const Vector *input);
static void radio_noise_step_volume(float *value, const float *target);
static void radio_noise_step_pitch(short *value, const short *target);
extern Actor *battle_get_radio_enemy(void);
extern float battle_get_enemy_move_distance(Actor *);
extern Mix radio_noise_enemy_mix_table[];
extern Actor *player_character;
extern float player_frame_seconds;
extern unsigned char player_combat_action_is_active;
extern unsigned char player_worn_item_flags;
extern float radio_noise_volume_variation;
extern short radio_noise_goal_enemy_speed;
extern short radio_noise_enemy_speed;
extern volatile float radio_noise_angle;

float radio_noise_get_angle(const Vector *input)
{
    Vector point;
    const Matrix *transform;

    sh3_geo_point(&point, input);
    transform = camera_get_view_matrix();
    sh3_vu_transform4(&point, transform, &point);
    return math_vector_heading(&point);
}

static inline float clampLower(float value, float minimum)
{
    return value > minimum ? value : minimum;
}
static inline float clampUpper(float value, float maximum)
{
    return value > maximum ? maximum : value;
}
static void radio_noise_step_volume(float *value, const float *target)
{
    float current = *value;
    if (!(current <= *target)) {
        float adjusted = current - 0.25f * player_frame_seconds;
        *value = adjusted;
        *value = clampLower(adjusted, *target);
    } else {
        float adjusted = current + 0.25f * player_frame_seconds;
        *value = adjusted;
        *value = clampUpper(adjusted, *target);
    }
}

static void radio_noise_step_pitch(short *value, const short *target)
{
    extern short player_frame_step;
    if (*value > *target) {
        *value -= player_frame_step;
        {
            short targetValue = *target;
            short current = *value;
            *value = targetValue < current ? current : targetValue;
        }
    } else {
        *value += player_frame_step;
        *value = *target < *value ? *target : *value;
    }
}

/* Volume table row for a sound source kind. */
static inline unsigned short mixIndex(const Actor *a)
{
    if(a->kind==0x103d) return 15;
    if(a->kind&16) return a->kind-0x203;
    return a->kind-0x200;
}
static inline float atMost(float value, float maximum)
{
    if (value > maximum)
        value = maximum;
    return value;
}
/* Channel volume, halved while the flag is clear. */
static inline float outputVolume(int channel)
{
    extern Mix radio_noise_current_mix;
    if (player_combat_action_is_active == 0)
        return 0.5f*radio_noise_current_mix.volume[channel];
    return radio_noise_current_mix.volume[channel];
}
/* Cap a level at full volume. */
static inline float cap(float level)
{
    return level > 1.f ? 1.f : level;
}
/* Limit the volume, add the shared random variation and limit it again. */
static inline void vary(float *volume, float level)
{
    *volume=cap(level);
    *volume+=radio_noise_volume_variation;
    *volume=0.f>*volume?0.f:*volume;
    *volume=atMost(*volume,1.f);
}
void radio_noise_update(void)
{
    extern int player_frame_step;
    extern float radio_noise_variation_elapsed_seconds;
    extern Mix radio_noise_goal_mix;
    extern Mix radio_noise_current_mix;
    Actor *a;
    int i, t;
    unsigned short index;
    float distance, factor, level;

    if (player_worn_item_flags & 2) {
        radio_noise_variation_elapsed_seconds += player_frame_seconds;
        if (radio_noise_variation_elapsed_seconds > 0.5f) {
            radio_noise_variation_elapsed_seconds = 0;
            radio_noise_volume_variation = 0.3f * math_random_float() - 0.1f;
        }
        a = battle_get_radio_enemy();
        if (a && (a->kind == 0x103d || a->health > 0)) {
            radio_noise_goal_mix.kind = a->kind;
            radio_noise_goal_mix.id = a->id;
            distance = sh3_distance3(&player_character->x, &a->x);
            index = mixIndex(a);
            for (i = 0; i < 4; i++) {
                if (radio_noise_enemy_mix_table[index].active[i] && distance < radio_noise_enemy_mix_table[index].range[i]) {
                    radio_noise_goal_mix.volume[i] = radio_noise_enemy_mix_table[index].volume[i];
                    radio_noise_goal_mix.volume[i] = 0.1f + 0.01f * (radio_noise_goal_mix.volume[i] * a->health_percent);
                    level = radio_noise_goal_mix.volume[i] * (2.f * (radio_noise_enemy_mix_table[index].range[i] - distance)) / radio_noise_enemy_mix_table[index].range[i];
                    radio_noise_goal_mix.volume[i] = level;
                    vary(&radio_noise_goal_mix.volume[i], level);
                } else {
                    radio_noise_goal_mix.volume[i] = 0;
                }
            }
            factor = global_flag_is_set(16) ? 3.175f : 3.8100002f;
            t = player_frame_step ? player_frame_step : 1;
            level = battle_get_enemy_move_distance(a);
            radio_noise_goal_enemy_speed = level * factor / t;
            radio_noise_goal_enemy_speed = radio_noise_goal_enemy_speed > 127 ? 127 : radio_noise_goal_enemy_speed;
            radio_noise_step_pitch(&radio_noise_enemy_speed, &radio_noise_goal_enemy_speed);
            radio_noise_angle = radio_noise_get_angle((const Vector *)&a->x);
        } else {
            memory_clear(&radio_noise_goal_mix, 40);
        }
        for (i = 0; i < 4; i++)
            radio_noise_step_volume(&radio_noise_current_mix.volume[i], &radio_noise_goal_mix.volume[i]);
        for (i = 0; i < 4; i++) {
            level = outputVolume(i);
            sound_noise_set_channel(i, level, radio_noise_enemy_speed, 7, radio_noise_angle);
        }
    }
}

void radio_noise_reset(void)
{
    extern int radio_noise_variation_elapsed_seconds;
    extern unsigned char radio_noise_current_mix[];
    extern unsigned char radio_noise_goal_mix[];
    sound_noise_fade_out(3);
    radio_noise_variation_elapsed_seconds = 0;
    radio_noise_goal_enemy_speed = 0;
    radio_noise_enemy_speed = 0;
    memory_clear((void *)((int)radio_noise_current_mix),0x28);
    memory_clear((void *)((int)radio_noise_goal_mix),0x28);
}

/* Case labels inferred from a comparison chain. Types and field names provisional. */

int radio_noise_is_enemy_audible(unsigned char * object0)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 12);
    switch (value0) {
    case 0x207:
    case 0x208:
    case 0x212:
    case 0x214:
    case 0x215:
        return 0;
    default:
        return 1;
    }
}
