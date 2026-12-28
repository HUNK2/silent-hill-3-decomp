/* camera/special_area_cameras: 0x002fc940 to 0x002fdbe0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-direction-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/camera/special_area_cameras.h"
#include "game/camera/camera_control.h"
#include "game/enemy/enemy_smb.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"

typedef struct Focus Focus;


typedef struct { char pad00[0x38]; float fallbackY; } Config;
typedef struct {
    char pad00[0x70]; Vector position; char pad80[0x120]; Vector player_position;
    char pad1b0[0x2c]; float player_heading; char pad1e0[0x5440]; Config *config;
} State;
struct Focus {
    char prefix[12];
    short kind;
    short id;
    char reserved10[0x10];
    Vector position;
};
typedef struct { float targetZ, maximumZ, minimumZ; } Boundary;
typedef struct {
    char pad0[0x74];
    float height;
    char pad78[0x128];
    Vector player_position;
} State_2fcfa0;
typedef float Vector_2fd3e0[4] __attribute__((aligned(16)));
typedef struct {
    char reserved00[0x20];
    float x, z;
    char reserved28[8];
    float edgeX;
    char reserved34[4];
    float leftY, rightY;
    char reserved40[0x14];
    float heightOffset;
    char reserved58[24];
    float leftYaw, rightYaw;
    int reserved78;
    float radiusStep;
} CameraLimits;
typedef struct {
    char reserved00[0x70];
    Vector_2fd3e0 position;
    char reserved80[0x120];
    Vector_2fd3e0 player_position;
    char reserved1b0[0x2c];
    float player_heading;
    char reserved1e0[0x5440];
    CameraLimits *limits;
} View;
typedef struct {
    char reserved00[0x20];
    Vector_2fd3e0 position;
} Actor;
typedef struct {
    char prefix[0x20];
    float minX, maxZ;
    char beforeMaxX[8];
    float maxX, minZ, height;
    char beforeYawOffset[0x34];
    float yawOffset;
    char beforeDistance[8];
    float distance;
} CameraSettings;
typedef struct {
    char beforePosition[0x1a0];
    Vector player_position;
    char beforeSettings[0x5470];
    const CameraSettings *settings;
} Camera;

typedef struct {
    char beforeIndex[0x48];
    int index;
} CameraSettings_2fd9c0;
typedef struct {
    char beforeAngle[0x1dc];
    float player_heading;
    char beforeSettings[0x5440];
    CameraSettings_2fd9c0 *settings;
} Camera_2fd9c0;
typedef struct {
    char prefix[0x70];
    Vector position;
} Camera_2fdb50;

extern void character_get_joint_matrix(Matrix *, short, short, unsigned);
extern void player_get_joint_matrix(Vector *,int);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern void camera_get_player_look_at(Vector *, int *, Camera_2fd9c0 *, int, int);
extern void camera_angles_to_vector(float, float *, const float *);
extern void *battle_get_enemy_target(int);
extern const Boundary camera_smb_fight_row_bounds[];
extern unsigned event_flags_0;
extern Vector camera_goal_position;
extern Vector camera_eye_position;
extern volatile int camera_move_heading;
extern Vector camera_velocity;
extern Vector camera_angle_velocity;
extern float camera_goal_yaw;
extern Vector camera_goal_velocity;
extern volatile int camera_goal_speed;
extern volatile int camera_smb_fight_jump_is_requested;
extern Vector camera_area39_target_position;
extern Actor *volatile camera_area35_target_enemy;
extern float camera_smb_fight_action_26_seconds;
extern volatile int camera_smb_fight_enemy_row;
extern Focus *camera_smb_fight_enemy;
extern unsigned int camera_flags;
extern Focus *camera_area39_target_enemy;
extern volatile int camera_smb_fight_enemy_cell;
extern volatile int camera_smb_fight_action;

/* Keep the camera X inside the near or far lane. The limits are named, low
   first, and the parameter is updated in place, only because that selects the
   original load order and registers. */
static inline float limitNear(float value)
{
    float low = 97810.0f;
    float high = 99865.0f;

    value = sh3_fpu_clamp(value, low, high);
    return value;
}
static inline float limitFar(float value)
{
    float low = 95750.0f;
    float high = 97810.0f;

    value = sh3_fpu_clamp(value, low, high);
    return value;
}
void camera_get_smb_fight_position(Vector *result,State *state)
{
    extern Vector camera_smb_fight_enemy_position;
    Vector basis[4],teleport;
    Config *config=state->config;
    float distance,z;
    int index;

    player_get_joint_matrix(basis,9);
    distance=sh3_fpu_distance_xz(state->position.v,state->player_position.v);
    camera_smb_fight_enemy=battle_get_enemy_target(0);
    if (camera_smb_fight_enemy) {
        sh3_transfer_quad(&camera_smb_fight_enemy->position,&camera_smb_fight_enemy_position);
        /* The original computes this displacement and discards the result. */
        (void)sh3_fpu_distance_xz(state->position.v,camera_smb_fight_enemy_position.v);
    }
    camera_smb_fight_action=smb_get_action();
    if (camera_smb_fight_enemy_position.v[2] >= -19000.0f)
        camera_smb_fight_enemy_row=0;
    else if (camera_smb_fight_enemy_position.v[2] >= -21000.0f)
        camera_smb_fight_enemy_row=1;
    else
        camera_smb_fight_enemy_row=2;

    if (camera_smb_fight_enemy_position.v[0] >= 97750.0f)
        camera_smb_fight_enemy_cell=camera_smb_fight_enemy_row+3;
    else
        camera_smb_fight_enemy_cell=camera_smb_fight_enemy_row;

    if ((event_flags_0>>10)&1 && camera_smb_fight_jump_is_requested) {
        teleport.v[0]=97750.0f;
        teleport.v[1]=-3000.0f;
        teleport.v[2]=-20000.0f;
        teleport.v[3]=1.0f;
        sh3_zero_quad(&camera_angle_velocity);
        sh3_transfer_quad(&teleport,&camera_eye_position);
        camera_move_heading=0;
        sh3_zero_quad(&camera_velocity);
        sh3_transfer_quad(&teleport,&camera_goal_position);
        sh3_zero_quad(&camera_goal_velocity);
        camera_move_heading=0;
        camera_goal_speed=0;
        camera_goal_yaw=math_wrap_angle(3.1415927f+state->player_heading);
        camera_smb_fight_jump_is_requested=0;
        sh3_transfer_quad(&teleport,result);
        return;
    }
    result->v[2]=camera_smb_fight_row_bounds[camera_smb_fight_enemy_row].targetZ;
    switch (camera_smb_fight_action) {
    case 0x25:
    case 0x26:
        if (camera_smb_fight_enemy_cell<3)
            result->v[0]=100605.0f;
        else
            result->v[0]=95000.0f;
        break;
    case 0x30:
        if (state->position.v[1]<-3500.0f) {
            if (camera_smb_fight_enemy_cell<3)
                result->v[0]=99615.0f;
            else
                result->v[0]=96000.0f;
        } else {
            result->v[0]=97810.0f;
        }
        break;
    default:
        if (camera_smb_fight_enemy_cell<3) {
            index=camera_smb_fight_enemy_row;
            z=state->player_position.v[2];
            if (camera_smb_fight_row_bounds[index].minimumZ<z &&
                z<camera_smb_fight_row_bounds[index].maximumZ && basis[3].v[1]<-500.0f &&
                96500.0f<state->player_position.v[0]) {
                result->v[0] = 1250.0f + state->player_position.v[0];
                result->v[0] = limitNear(result->v[0]);
            } else {
                result->v[0]=99615.0f;
            }
        } else {
            index=camera_smb_fight_enemy_row;
            z=state->player_position.v[2];
            if (camera_smb_fight_row_bounds[index].minimumZ<z &&
                z<camera_smb_fight_row_bounds[index].maximumZ && basis[3].v[1]<-500.0f &&
                state->player_position.v[0]<99115.0f) {
                result->v[0] = state->player_position.v[0] - 1250.0f;
                result->v[0] = limitFar(result->v[0]);
            } else {
                result->v[0]=96000.0f;
            }
        }
        break;
    }
    result->v[3]=1.0f;
    switch (camera_smb_fight_action) {
    case 0xa: case 0xb: case 0xc: case 0xd: case 0xe:
        result->v[1]=-1700.0f;
        break;
    case 0x25: case 0x26:
        result->v[1]=-400.0f;
        break;
    case 0x30:
        result->v[1]=-4000.0f;
        break;
    default:
        if (distance>1750.0f)
            result->v[1]=config->fallbackY;
        else if (distance<750.0f)
            result->v[1]=-1200.0f;
        else
            result->v[1]=-1200.0f+(config->fallbackY-(-1200.0f))*((distance-750.0f)/1000.0f);
        break;
    }
}

void camera_get_smb_fight_look_at(Vector *out, int *status, const State_2fcfa0 *state)
{
    extern const Vector camera_smb_fight_enemy_position;
    float zero = 0.0f;
    float ratio;
    float height;
    *status = 0;

    if (camera_smb_fight_enemy_cell < 3) {
        float x = state->player_position.v[0];
        if (x < 97810.0f)
            ratio = zero;
        else if (99615.0f < x)
            ratio = 1.0f;
        else
            ratio = (x - 97810.0f) / 1805.0f;
    } else {
        float x = state->player_position.v[0];
        if (97810.0f < x)
            ratio = zero;
        else if (x < 96000.0f)
            ratio = 1.0f;
        else {
            ratio = (97810.0f - x) / 1810.0f;
        }
    }
    ratio = sh3_fpu_clamp(ratio, zero, 1.0f);
    height = -600.0f * (1.0f - ratio);

    switch (camera_smb_fight_action) {
    case 0x25:
        camera_smb_fight_action_26_seconds = 0.0f;
        /* fall through */
    case 0x26:
        sh3_copy_quad(out, &camera_smb_fight_enemy_position);
        {
            unsigned flags;
            if ((camera_smb_fight_action == 0x26 && camera_smb_fight_action_26_seconds < 1.5f)
                || ((flags = camera_flags) & 0x200))
                camera_flags &= ~0x80;
            else
                camera_flags = flags | 0x80;
        }
        camera_smb_fight_action_26_seconds += frame_get_seconds();
        break;
    case 0x30:
        sh3_copy_quad(out, &camera_smb_fight_enemy_position);
        camera_flags &= ~0x80;
        break;
    default:
        if (camera_flags & 0x200) {
            sh3_copy_quad(out, &camera_smb_fight_enemy_position);
            camera_flags &= ~0x80;
        } else {
            Vector sum;
            sh3_offset4(&camera_smb_fight_enemy_position, &state->player_position, &sum);
            sh3_vu_scale4(out, &sum, 0.5f);
            camera_flags |= 0x80;
        }
        break;
    }

    {
        register float high;
        register float low;
        register float x;
        x = *(const volatile float *)&out->v[0];
        low = 96200.0f;
        high = 99415.0f;
        out->v[0] = sh3_fpu_clamp(x, low, high);
    }
    out->v[1] = height;
    out->v[3] = 1.0f;
    if (camera_smb_fight_action == 0x30) {
        if (state->height < -3000.0f)
            out->v[1] += -3700.0f - state->height;
        else
            out->v[1] -= 700.0f;
    }

    switch (camera_smb_fight_action) {
    case 0x25:
        camera_set_shake_level(2);
        return;
    case 0x26:
        camera_set_shake_level(1);
        break;
    case 0x23:
        if (smb_get_area_attack_shake())
            camera_set_shake_level(5);
        break;
    case 0x17:
        if (smb_get_sound_action_shake())
            camera_set_shake_level(5);
        break;
    default:
        camera_set_shake_level(0);
        break;
    }
}

/* Move the radius toward the actual edge distance while nearly aligned. */
static inline float adjustRadius(float angle, const float *edge, float radius,
                                 const CameraLimits *limits)
{
    if (sh3_unary_abs(angle) >= 0.174532935f)
        return radius;
    if (sh3_length_xz(edge) >= radius)
        return radius - limits->radiusStep;
    return radius + limits->radiusStep;
}
void camera_get_area35_position(Vector_2fd3e0 *result, const View *view)
{
    Vector_2fd3e0 origin, edgeDelta, centerDelta, actorDelta;
    int positive;
    CameraLimits *limits = view->limits;
    float *originZ = &origin[2];
    float edgeYaw, centerYaw, offset, delta, radius;
    float bearing, angle, adjust, high, low;
    const Actor *actor;

    origin[0] = limits->x;
    origin[1] = limits->leftY;
    *originZ = limits->z;
    origin[3] = 0;
    radius = sh3_unary_abs(limits->edgeX - limits->x);
    /* The untyped locals in these blocks, and their order, only select the
       address registers of the subtraction. */
    {
        const void *from;
        const void *target;
        target = &view->player_position;
        from = &origin;
        sh3_xyz_sub(&edgeDelta, target, from);
    }
    edgeYaw = math_atan2_xy(edgeDelta[2], edgeDelta[0]);
    {
        const void *from;
        const void *target;
        target = &view->position;
        from = &origin;
        sh3_xyz_sub(&centerDelta, target, from);
    }
    centerYaw = math_atan2_xy(centerDelta[2], centerDelta[0]);
    delta = centerYaw - edgeYaw;
    angle = math_wrap_angle(delta);
    positive = 0;
    if (!(angle < 0.0f))
        positive = 1;
    radius = adjustRadius(angle, edgeDelta, radius, limits);

    camera_area35_target_enemy = battle_get_enemy_target(0);
    actor = camera_area35_target_enemy;
    if (actor) {
        const void *from;
        from = &origin;
        sh3_xyz_sub(&actorDelta, &actor->position, from);
        bearing = math_atan2_xy(actorDelta[2], actorDelta[0]);
    } else {
        bearing = 999.900024f;
    }

    if (999.900024f == bearing) {
        offset = limits->leftYaw;
        (*result)[1] = limits->leftY;
        limits->heightOffset = -375.0f;
    } else if (positive) {
        float actorAngle = math_wrap_angle(centerYaw - bearing);
        if (actorAngle < math_wrap_angle(delta)) {
            offset = limits->rightYaw;
            (*result)[1] = limits->rightY;
            limits->heightOffset = 400.0f;
        } else {
            offset = limits->leftYaw;
            (*result)[1] = limits->leftY;
            limits->heightOffset = -375.0f;
        }
    } else {
        float actorAngle = math_wrap_angle(centerYaw - bearing);
        if (!(actorAngle <= math_wrap_angle(delta))) {
            offset = limits->rightYaw;
            (*result)[1] = limits->rightY;
            limits->heightOffset = 400.0f;
        } else {
            offset = limits->leftYaw;
            (*result)[1] = limits->leftY;
            limits->heightOffset = -375.0f;
        }
    }

    if (camera_flags & 0x200) {
        adjust = math_wrap_angle(edgeYaw - (1.5707964f + view->player_heading));
        if (positive) {
            if (sh3_unary_abs(adjust) >= 2.09439516f)
                angle = math_wrap_angle(edgeYaw - offset);
            else
                angle = math_wrap_angle(edgeYaw + offset);
        } else {
            if (sh3_unary_abs(adjust) <= 1.04719758f)
                angle = math_wrap_angle(edgeYaw + offset);
            else
                angle = math_wrap_angle(edgeYaw - offset);
        }
    } else {
        if (positive)
            angle = math_wrap_angle(edgeYaw + offset);
        else
            angle = math_wrap_angle(edgeYaw - offset);
    }

    angle = math_wrap_angle(angle - centerYaw);
    low = -0.349065870f;
    high = 0.349065870f;
    angle = sh3_fpu_clamp(angle, low, high);
    angle = math_wrap_angle(centerYaw + angle);
    (*result)[0] = origin[0] + radius * math_sin(angle);
    (*result)[2] = *originZ + radius * math_cos(angle);
    (*result)[3] = 1.0f;
}

void camera_get_area39_position(Vector *out, const Camera *camera)
{
    const CameraSettings *settings = camera->settings;
    Vector delta;
    float yaw;

    camera_area39_target_enemy = battle_get_enemy_target(0);
    if (camera_area39_target_enemy) {
        sh3_copy_quad(&camera_area39_target_position, &camera_area39_target_enemy->position);
    } else {
        camera_area39_target_position.v[0] = 20000.0f;
        camera_area39_target_position.v[1] = -500.0f;
        camera_area39_target_position.v[2] = 25250.0f;
        camera_area39_target_position.v[3] = 1.0f;
    }

    sh3_direction3(&camera_area39_target_position, &camera->player_position, &delta);
    yaw = math_atan2_xy(delta.v[2], delta.v[0]);
    if (camera->player_position.v[0] <= 20000.0f)
        yaw = math_wrap_angle(yaw - settings->yawOffset);
    else
        yaw = math_wrap_angle(yaw + settings->yawOffset);

    out->v[0] = camera->player_position.v[0] + settings->distance * math_sin(yaw);
    out->v[1] = settings->height;
    out->v[2] = camera->player_position.v[2] + settings->distance * math_cos(yaw);
    out->v[3] = 1.0f;
    out->v[0] = sh3_fpu_clamp(out->v[0], settings->minX, settings->maxX);
    out->v[2] = sh3_fpu_clamp(out->v[2], settings->minZ, settings->maxZ);
}

void camera_get_area39_look_at(Vector *result, int *status, Camera_2fd9c0 *camera)
{
    Matrix focus;
    Focus *selected;
    float clampLow, height;
    camera_get_player_look_at(result, status, camera, 14, camera->settings->index);
    *status = 0;
    selected = camera_area39_target_enemy;
    clampLow = 0.0f;
    if (selected)
        character_get_joint_matrix(&focus, selected->kind, selected->id, 11);
    else
        focus.row[3].v[1] = -500.0f;

    if (camera_flags & 0x200) {
        sh3_copy_quad(result, &camera_area39_target_position);
        height = focus.row[3].v[1];
        height = sh3_fpu_min(height, -500.0f);
    } else {
        height = 0.5f * (1.0f + math_cos(camera->player_heading));
        height = sh3_fpu_clamp(height, clampLow, 1.0f);
        height = -500.0f * height;
    }
    camera_flags &= ~0x80u;
    result->v[1] = height;
    result->v[3] = 1.0f;
}

void camera_get_fixed_entry_position(float *a0) {
    switch ((unsigned char)game_data_get_section()) {
    case 0x21:
    default:
        a0[0] = -97916.0f;
        a0[1] = -1340.0f;
        a0[2] = 18195.0f;
        a0[3] = 1.0f;
        break;
    }
}

void camera_get_fixed_entry_look_at(Vector *out, int *mode, const Camera_2fdb50 *camera)
{
    Vector angles, direction;
    *mode = 0;
    sh3_vu_origin(&angles);

    switch (game_data_get_section()) {
    case 0x21:
    default:
        angles.v[0] = -0.5061454772949219f;
        angles.v[1] = -2.076941967010498f;
        break;
    }

    camera_angles_to_vector(2000.0f, direction.v, angles.v);
    sh3_offset4(&camera->position, &direction, out);
    out->v[3] = 1.0f;
}

/* SH3_RODATA 0x003c7bf0 */
int camera_get_region_flag_number(int id)
{
    switch (game_data_get_section()) {
    case 1:
        switch (id) {
        case 100: return 117;
        }
        break;
    case 2:
        switch (id) {
        case 200: return 137;
        case 201: return 123;
        case 202: return 134;
        }
        break;
    case 3:
        switch (id) {
        case 300: return 173;
        case 301: return 171;
        case 302: return 169;
        }
        break;
    case 4:
        switch (id) {
        case 400: return 184;
        case 401: return 181;
        case 402: return 183;
        case 403: return 190;
        case 404: return 188;
        }
        break;
    case 5:
        switch (id) {
        case 500: return 193;
        }
        break;
    case 6:
        switch (id) {
        case 600: return 231;
        case 601: return 232;
        case 602: return 230;
        }
        break;
    case 7:
        switch (id) {
        case 700: return 238;
        }
        break;
    case 9:
        switch (id) {
        case 900: return 272;
        case 901: return 274;
        case 902: return 275;
        case 903: return 271;
        }
        break;
    case 10:
        switch (id) {
        case 1000: return 273;
        }
        break;
    case 11:
        switch (id) {
        case 1100: return 317;
        }
        break;
    case 13:
        switch (id) {
        case 1300: return 342;
        }
        break;
    case 14:
        switch (id) {
        case 1400: return 353;
        }
        break;
    case 15:
        switch (id) {
        case 1500: return 396;
        }
        break;
    case 17:
        switch (id) {
        case 1700: return 399;
        case 1701: return 401;
        }
        break;
    case 24:
        switch (id) {
        case 2400: return 507;
        }
        break;
    case 25:
        switch (id) {
        case 2500: return 515;
        }
        break;
    case 28:
        switch (id) {
        case 2800: return 518;
        }
        break;
    case 29:
        switch (id) {
        case 2900: return 641;
        }
        break;
    case 32:
        switch (id) {
        case 3200: return 689;
        }
        break;
    case 34:
        switch (id) {
        case 3400: return 760;
        }
        break;
    case 38:
        switch (id) {
        case 3800: return 831;
        case 3801: return 828;
        case 3802: return 825;
        }
        break;
    case 0: case 8: case 12: case 16: case 18: case 19: case 20: case 21: case 22: case 23: case 26: case 27: case 30: case 31: case 33: case 35: case 36: case 37: case 39: default: break;
    }
    return 0;
}
