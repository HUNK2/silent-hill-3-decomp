/* effect/enemy_214_spray: 0x00330d90 to 0x003318f0. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "game/effect/enemy_214_spray.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Params Params;

/* Effect initialization. The facing, phase and vector meanings are inferred. */
typedef struct {
    int info[5];
    float time,progress,height,angle0,angle1;
    int phase;
    float blend,other,work[18],sign,data[4],pos[4],a[4],b[4],c[4];
} Effect;
struct Params {
    float fields[8];
    float height;
    float height_24;
    float heightDelta;
    char reserved2c[4];
    float proximity;
    float other;
    int facing;
};

typedef struct {
    char pad0[0x74];
    int f74;
    int f78;
    int pad7C;
    char f80[0x10];
} Obj;

typedef struct {
    int active;
    char reserved04[12];
    int phase;
    float elapsed, limit, step, angle, turn;
    int effectValue;
    unsigned firstIndex, secondIndex;
    int firstSamples[12];
    int secondSamples[5];
    int result;
    float scale;
    Vector position, from, middle, stepVector, next;
} Motion;

extern int rand(void);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0SubVector(Vector *, const Vector *, const Vector *);
extern void sceVu0TransMatrix(Matrix *, Matrix *, const Vector *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0UnitMatrix(Matrix *);
extern void sceVu0RotMatrixY(Matrix *, Matrix *, float);
extern float fmodf(float,float);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, void *, int, int, int, float);
extern void player_get_position(Vector *);
extern float math_vector_heading(const Vector *);
extern int effect_create(EffectRequest *);
extern int enemy_214_spray_init(Effect *e,Params *params);
extern void enemy_214_spray_update_sound(Obj *o);
extern const unsigned enemy_214_spray_sweep_puff_limit;
extern const unsigned enemy_214_spray_line_puff_limit;
extern float enemy_214_spray_half_angle_degrees;
extern Vector enemy_214_spray_initial_point;
extern const float enemy_214_spray_sound_gain;
extern const Vector enemy_214_spray_center_position;
extern const EffectRequest enemy_214_spray_sweep_request_template;
extern const EffectRequest enemy_214_spray_line_request_template;

static inline float wrap(float a)
{
    if(a>0){
        a=fmodf(a,6.2831855f);
        if(a>3.1415927f) a-=6.2831855f;
    }else{
        a=fmodf(a,-6.2831855f);
        if(a< -3.1415927f) a+=6.2831855f;
    }
    return a;
}
int enemy_214_spray_init(Effect *e,Params *params)
{
    Vector init=enemy_214_spray_initial_point;
    e->time=0;
    e->blend=0;
    e->other=0;
    e->angle0=-wrap(0.017453292f*enemy_214_spray_half_angle_degrees);
    e->angle1=wrap(0.017453292f*enemy_214_spray_half_angle_degrees);
    switch(params->facing){
    case 0:
        e->angle1*=-1.0f;
        e->angle0*=-1.0f;
        e->pos[0]=params->proximity;
        e->sign=-1;
        break;
    case 1:
        e->pos[0]=params->proximity;
        e->sign=1;
        break;
    case 2:
        e->angle1*=-1.0f;
        e->angle0*=-1.0f;
        e->pos[0]=-params->proximity;
        e->sign=-1;
        break;
    case 3: default:
        e->pos[0]=-params->proximity;
        e->sign=1;
        break;
    }
    e->pos[1]=0;
    e->pos[2]=0;
    e->pos[3]=1;
    e->progress=0;
    e->height=params->height;
    sceVu0CopyVector(e->a,init.v);
    sceVu0CopyVector(e->b,init.v);
    sceVu0CopyVector(e->c,init.v);
    e->a[2]=params->proximity;
    e->b[2]=400.0f;
    e->b[3]=0;
    switch(game_data_get_action_level()){
    case 0: case 1: case 2: e->phase=1; break;
    default:
        if(rand()%2) e->phase=3;
        else e->phase=2;
    }
    return 1;
}

void enemy_214_spray_update_sound(Obj *o) {
    switch (o->f78) {
        case 0:
            break;
        case 1:
            o->f74 = sound_se_play_at(0x42E2, o->f80, 0, 0, enemy_214_spray_sound_gain, 10000.0f);
            o->f78 = 2;
            break;
        case 2: {
            float d = enemy_214_spray_sound_gain;
            sound_se_update_at(0x42E2, d, o->f80, 0, 0, o->f74, 10000.0f);
            }
            break;
        case 3:
            sound_se_stop(0x42E2, o->f74);
            o->f78 = 0;
            break;
    }
}

static inline float wrap_angle(float a)
{
    const float turn = 6.2831855f, half = 3.1415927f;
    if (a > 0.0f) {
        a = fmodf(a, turn);
        if (a > half) {
            a -= turn;
        }
    } else {
        a = fmodf(a, -turn);
        if (a < -half) {
            a += turn;
        }
    }
    return a;
}
/* Phase meanings, field names and the untyped first argument are inferred. */
int enemy_214_spray_step(void *self, Params *settings)
{
    int running = 1;
    float angle = 0.0f;
    Motion *motion = self;

    switch (motion->phase) {
    case 0:
        enemy_214_spray_init((Effect *)motion, settings);
        motion->result = running;
        ++motion->phase;
        break;
    case 1: {
        EffectRequest effect;
        Vector transformed;
        Matrix rotation;
        Vector direction, reference;
        float referenceAngle;

        if (!(motion->elapsed < motion->limit)) {
            effect = enemy_214_spray_sweep_request_template;
            /* The original also evaluates this wrap and ignores its result. */
            (void)wrap_angle(motion->angle);
            sceVu0UnitMatrix(&rotation);
            sceVu0RotMatrixY(&rotation, &rotation, wrap_angle(motion->angle));
            sceVu0ApplyMatrix(&transformed, &rotation, &motion->from);
            sceVu0AddVector(&transformed, &enemy_214_spray_center_position, &transformed);
            effect.object_id = 0;
            effect.effect_class = 15;
            (*(int **)&effect.id_output) = &motion->firstSamples[motion->firstIndex];
            sceVu0CopyVector(&effect.position, &transformed);
            effect.intensity = settings->height_24 + settings->heightDelta;
            effect.scale = settings->height_24;
            effect.variant = motion->effectValue;
            (*(float *)&effect.index) = wrap_angle(motion->angle);
            effect_create(&effect);
            sceVu0SubVector(&transformed, &transformed, &enemy_214_spray_center_position);
            angle = math_vector_heading(&transformed);
            angle *= motion->scale;
            angle -= 1.1364f;
            if (angle < 0.0f) {
                angle += 6.2831855f;
            }
            sceVu0CopyVector(&motion->position, &transformed);
            motion->limit += motion->step;
            motion->angle += motion->turn;
            ++motion->firstIndex;
        }
        if (motion->firstIndex > enemy_214_spray_sweep_puff_limit) {
            motion->phase = 3;
        }
        player_get_position(&reference);
        sceVu0SubVector(&direction, &reference, &enemy_214_spray_center_position);
        referenceAngle = math_vector_heading(&direction);
        referenceAngle *= motion->scale;
        referenceAngle -= 1.1364f;
        if (referenceAngle < 0.0f) {
            referenceAngle += 6.2831855f;
        }
        if (!(angle <= referenceAngle)) {
            player_get_position(&motion->next);
            if (sh3_spatial_distance(motion->next.v, enemy_214_spray_center_position.v) < settings->proximity) {
                motion->stepVector.v[2] *= -1.0f;
            }
            motion->phase = 2;
        }
        break;
    }
    case 2: {
        EffectRequest effect;
        Vector direction;
        Matrix rotation;
        Vector transformed;
        if (!(motion->elapsed < motion->limit)) {
            effect = enemy_214_spray_line_request_template;
            sceVu0SubVector(&direction, &motion->next, &enemy_214_spray_center_position);
            angle = math_vector_heading(&direction);
            sceVu0UnitMatrix(&rotation);
            sceVu0RotMatrixY(&rotation, &rotation, angle);
            sceVu0TransMatrix(&rotation, &rotation, &enemy_214_spray_center_position);
            sceVu0ApplyMatrix(&transformed, &rotation, &motion->middle);
            sceVu0AddVector(&motion->middle, &motion->middle, &motion->stepVector);
            effect.object_id = 0;
            effect.effect_class = 15;
            (*(int **)&effect.id_output) = &motion->secondSamples[motion->secondIndex];
            sceVu0CopyVector(&effect.position, &transformed);
            effect.intensity = settings->height_24 + settings->heightDelta;
            effect.scale = settings->height_24;
            effect.variant = motion->effectValue;
            (*(float *)&effect.index) = wrap_angle(angle);
            effect_create(&effect);
            motion->limit += motion->step;
            ++motion->secondIndex;
            sceVu0CopyVector(&motion->position, &transformed);
        }
        if (motion->secondIndex > enemy_214_spray_line_puff_limit) {
            motion->phase = 3;
        }
        break;
    }
    case 3:
        if (motion->secondSamples[motion->secondIndex - 1] == 0) {
            motion->result = 3;
            motion->phase = 4;
        }
        break;
    case 4:
    default:
        motion->active = 0;
        running = 0;
        break;
    }
    enemy_214_spray_update_sound((Obj *)motion);
    motion->elapsed += 0.033333335f;
    return running;
}

void enemy_214_spray_stop_sound(unsigned char * object0)
{
    int value0;
    int value1;

    value0 = *(int *)(object0 + 0x78);
    switch (value0) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        value1 = *(int *)(object0 + 0x74);
        sound_se_stop(0x42e2, value1);
        *(int *)(object0 + 0x78) = 1;
        break;
    }
}
