/* camera/camera_control: 0x001b6c20 to 0x001bf690. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-position-v1.h"
#include "ps2-helpers/ee-product-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-rot-transpose-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-direction-v1.h"
#include "ps2-helpers/vu-displacement-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-scale-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/camera/camera_control.h"
#include "game/camera/camera_math.h"
#include "game/camera/special_area_cameras.h"
#include "game/camera/view_matrix.h"
#include "game/character/character_objects.h"
#include "game/effect/screen_fade.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"

typedef union Data Data;
typedef union VectorView VectorView;
typedef struct Scan Scan;
typedef struct Settings Settings;
typedef struct Bounds2 Bounds2;
typedef struct Descriptor Descriptor;
typedef struct Mode Mode;
typedef struct Limits Limits;
typedef struct MatrixView MatrixView;
typedef struct Camera Camera;
typedef struct Actor Actor;
typedef struct Region2 Region2;
typedef struct Limits2 Limits2;

typedef struct {
    unsigned char pad0[0x4];
    int type;
    unsigned char pad8[0x28];
    float f30;
    float f34;
    float f38;
    float f3c;
    unsigned char pad40[0x110];
} Fields;
typedef struct {
    unsigned char reserved00[0x38];
    float minimum, maximum;
    unsigned char reserved40[0x10];
    unsigned mode;
    unsigned char reserved54[0x18];
    int shape;
    float yOffset;
    unsigned char reserved74[4];
    float angle;
} RegionConfig;
union Data {
    __int128 quads[21];
    Fields fields;
    struct { RegionConfig *config; } fields_0;
    struct { Settings *f0; unsigned char pad4[332]; } fields_0_0;
};

typedef struct {
    Quad values[0x15];
} Big;
typedef struct {
    float x, y;
    volatile float z;
    float w;
} Vec;
typedef union {
    Quad quad;
    Vec vector;
} AlignedVector;
typedef struct {
    AlignedVector origin;
    AlignedVector scale;
} Pair;
/* Transform a point by the aligned basis, then add the translation row. */
/* Segment table layout and bounding-box records are inferred. */
/* Camera-state field names are inferred from use. */
/* Builds the view matrix that looks from origin to focus with a roll about
   the view axis, then records the camera points. Names inferred from use. */
union VectorView {
    __int128 alignment;
    float axis[4];
    unsigned int word[4];
};
typedef struct {
    unsigned char pad0[0x40];
    volatile int f40;
    int f44;
    unsigned char pad48[0xc];
    float f54;
    float f58;
    unsigned char pad5c[0x4];
    float f60;
    unsigned char pad64[0x8];
    int f6c;
    volatile float f70;
    unsigned char pad74[0xc];
} Entry;
typedef struct { __int128 words[21]; } Preset;

typedef float Vector_1b7560[4] __attribute__((aligned(16)));
typedef struct { unsigned char reserved[0x44]; int f44, f48; } Control;
typedef struct {
    unsigned char prefix[0xe0];
    VectorView angles;
    VectorView second;
} State;
typedef struct Sub {
    int entry_view_is_active;
    int entry_view_kind;
    float entry_view_seconds;
    float entry_view_heading;
} Sub;
typedef struct Obj {
    char pad0[0x10];
    Sub f10;
    char entry_view_position[0x10];
    float entry_view_player_distance;
    char pad1[0x16c];
    float f1a0;
    float f1a4;
    float f1a8;
    char pad2[0x30];
    float player_heading;
    char pad3[0x5594];
    float focus_enemy_distance;
} Obj;
/* Inferred geometry fields and action dispatch. */
struct Mode {
    char reserved00[0x40];
    int f40;
    unsigned int flags;
    char reserved48[0x2c];
    float f74;
};
struct Actor {
    char pad0[32];
    float x;
    char pad1[4];
    float z;
    char pad2[4];
    float entry_view_player_distance;
    char pad3[364];
    float goalX;
    char pad4[4];
    float goalZ;
    char pad5[48];
    float player_heading;
    int view_is_flipped;
    float flip_yaw_offset;
    float flip_x_offset;
    float flip_z_offset;
    char pad1_1f0[21552];
    Mode *mode;
    int f5624;
};
typedef struct {
    char beforeOrigin[0x70];
    float position[4];
    char beforePosition[0x140];
    float player_focus_point[4];
    char beforeHeight[0x55a4];
    float focus_enemy_distance;
} State_1b7d70;

typedef struct Enemy {
    char pad0[0x20];
    Vec4 position;
} Enemy;
/* Inferred proximity scan. Flag meanings and tracked actor types unknown. */
struct Scan {
    char reserved00[0x10];
    int entry_view_is_active;
    int entry_view_kind;
    char reserved18[0x8c];
    float eye_height;
    char reserveda8[0xfc];
    float height;
    char reserved1a8[0x55c8];
    int focus_enemy;
    char reserved5774[0x8];
    Enemy *focus_object;
    float focus_object_distance;
    int high_enemy_count;
    float high_enemy_nearest_distance;
    float high_enemy_distances[20];
    int height_is_forced;
};
typedef struct {
    int entry_view_is_active;
    int entry_view_kind;
    float entry_view_seconds;
    float entry_view_heading;
    Vector_1b7560 entry_view_position;
    float entry_view_player_distance;
} Effect;
typedef struct {
    unsigned char pad00[0x10];
    union {
        Effect effect;
        struct {
            unsigned char pad10[0x10];
            Vector_1b7560 entry_view_position;
        } spatial;
    } group;
    unsigned char pad40[0x160];
    Vector_1b7560 player_position;
    unsigned char pad1b0[12];
    float player_y;
    unsigned char pad1c0[0x1c];
    float player_heading;
} State_1b8300;
typedef struct {
    unsigned char reserved[0x20];
    float position[4];
} Actor_1b84a0;
typedef struct {
    unsigned char reserved[0x5770];
    Actor_1b84a0 *focus_enemy;
    float focus_enemy_distance;
} State_1b84a0;
typedef struct {
    char prefix[12];
    unsigned short kind;
    short id;
    char other[16];
    float x,y,z;
} Actor_1b8650;
struct MatrixView {
    VectorView row[4];
};
typedef struct {
    float from_x, from_z, base_x, base_z, to_x, to_z, lower, upper;
    float alt_from_x, alt_from_z, alt_base_x, alt_base_z, alt_to_x, alt_to_z;
    float alt_lower, alt_upper;
    unsigned unknown40, flags;
    unsigned unknown48, data4c;
    unsigned unknown50[3], data5c;
    unsigned char reserved[32];
} Segment;
typedef struct {
    Segment *segment;
    unsigned data04, data08;
    float score;
    float contact_x, contact_z;
    float alt_min_x, alt_max_x, alt_min_z, alt_max_z;
    float alt_lower, alt_upper;
    float min_x, max_x, min_z, max_z;
    float lower, upper;
    unsigned char reserved48[8];
    MatrixView alt_inverse, alt_forward, inverse, forward;
} Hit;
typedef struct {
    unsigned char reserved00[0x1a0];
    VectorView player_position;
    unsigned char reserved1b0[0x60];
    Hit near_regions[64];
    int near_region_count;
} State_1b8a30;
/* Inferred camera region selection. Assumes valid orientation 0..2
   and a non-null fallback from the lookup helper. */
typedef struct { int data[17]; unsigned flags; } Info;
typedef struct {
    Info *info;
    int orientation,priority;
    float distance;
    __int128 data[20];
} Region;
typedef struct {
    float state[104],player_position[4],params[9],player_move_direction,other[14];
    Region near_regions[64];
    int near_region_count,flags[3];
    Region current_region;
} Context;
struct Settings {
    unsigned char pad0[68];
    unsigned int f44;
    char reserved48[0x14];
    int axis;
    float f60;
    unsigned char pad64[4];
    float f68;
    int f6c;
};
struct Camera {
    char reserved00[0x70];
    float xCenter;
    float pad74;
    float zCenter;
    unsigned char pad7c[292];
    float x;
    float pad1a4;
    float z;
    unsigned char pad1ac[48];
    float player_heading;
    char reserved1e0[0x5440];
    Data current_region;
};
/* Inferred region lookup. Bounds, priority and fallback fields provisional. */
typedef struct { int data[17]; unsigned flags; int param,type; int fields[5]; unsigned condition:31,negate:1; } Info_1b9630;
typedef struct {
    Info_1b9630 *info;
    int id,priority,params[3];
    float bounds[6],alt[4],upper,lower;
    float data[34],transform[32];
} Region_1b9630;
/* Inferred region lookup. Bounds, priority and fallback fields provisional. */
typedef struct { int data[17]; unsigned flags; int param,type; int fields[5]; unsigned condition; } Info_1b98b0;
typedef struct {
    Info_1b98b0 *info;
    int id,priority,params[3];
    float bounds[6],alt[4],upper,lower;
    float data[34],transform[32];
} Region_1b98b0;
typedef struct { int header[132]; Region_1b98b0 near_regions[64]; int near_region_count,words[3]; Info_1b98b0 *current; } Context_1b98b0;
typedef struct {
    unsigned char fields[0x44];
    unsigned int flags;
    int index, mode;
} State_1b9b70;
typedef struct {
    char pad0[0x14];
    int entry_view_kind;
    char pad1[0xa8];
    Vec4 look_at;
    float look_at_max_y;
    int result;
    char pad2[0xc8];
    Vec4 player_position;
    char player_low_y[4];
    float player_head_y;
} Actor_1b9c10;
typedef struct { char pad[0x6c]; int type; } MovementState;

typedef struct {
    unsigned char fields0[0x70];
    Vec4 position;
    unsigned char fields80[0x120];
    Vec4 player_position;
    float player_low_y;
    unsigned char fields1b4[0x28];
    float player_heading;
} State_1b9e90;
typedef struct {
    unsigned char fields[0x54];
    float lift;
} Settings_1b9e90;
typedef struct {
    unsigned char pad00[0x70];
    float pitch;
    float yaw;
    float limit;
    float distance;
} CameraParams;
typedef struct {
    unsigned char pad00[0x70];
    Vector_1b7560 position;
    unsigned char pad80[0x164];
    float flip_yaw_offset;
    unsigned char pad1e8[0x5438];
    CameraParams *volatile params;
} CameraState;
typedef struct {
    unsigned char pad00[0x70];
    Vector_1b7560 position;
    unsigned char pad80[0x55a0];
    CameraParams *volatile params;
} CameraState_1ba0b0;
typedef struct {
    char pad0[0x1c];
    float entry_view_heading;
    char pad1[0x50];
    Vec4 position;
    char pad2[0x15c];
    float player_heading;
} Actor_1ba1c0;
typedef struct {
    char pad0[12];
    unsigned short kind;
    char pad1[0x16];
    float height;
} Focus;
typedef struct {
    char pad0[0x70];
    Vec4 position;
    char pad1[0x120];
    Vec4 player_position;
    float player_low_y;
    char pad2[0x28];
    float player_heading;
    char pad3[0x5590];
    Focus *focus_enemy;
    float focus_enemy_distance;
    char pad4[4];
    Focus *focus_object;
    float focus_object_distance;
} Actor_1ba3c0;
struct Limits {
    float first[2];
    char reserved08[8];
    float second[2];
    char reserved18[0x8];
    float x;
    float z;
    char pad1[16];
    float y;
    char reserved3c[0xc];
    int state;
    int pad4c;
    int mode;
    unsigned char pad54[12];
    float radius;
    char reserved64[0xc];
    float pitch;
    float yaw;
    float offset;
    float radius_7c;
};
typedef struct {
    char pad0[0x60];
    Vec4 goal_position;
    char pad1[0x110];
    Vec4 goal_velocity;
    float goal_move_heading, goal_speed;
    char pad2[0x18];
    float player_low_y;
    char pad3[0x546c];
    Limits *volatile region;
} Actor_1ba9f0;
typedef struct {
    unsigned char pad0[0x1D0];
    float player_speed;
    float player_move_direction;
    float player_turn_speed;
} A;
typedef struct {
    float unk0;
    float unk4;
    float maxDist;
} B;
typedef struct {
    unsigned char pad00[8];
    unsigned int flags;
    unsigned char pad0C[0x194];
    Vector_1b7560 player_position;
    unsigned char player_low_y[4];
    float player_head_y;
    unsigned char pad1b8[8];
    Vector_1b7560 player_focus_point;
    unsigned char pad1d0[12];
    float player_heading;
} State_1bae40;
typedef struct {
    unsigned char reserved0[0x70];
    VectorView position;
    unsigned char reserved80[0x120];
    VectorView player_position;
    float player_low_y, player_head_y;
    unsigned char reserved1b8[0x24];
    float player_heading;
    float adjustment[4];
    unsigned char reserved1f0[0x5430];
    Limits *view;
    unsigned char reserved5624[0x14];
    float bounds[4];
    unsigned char reserved5648[0x28];
    MatrixView toLocal, toWorld;
} Camera_1baf10;
/* Camera offset and yaw terms are inferred from the trigonometric calls. */
typedef struct {
    int entry_view_is_active, entry_view_kind;
    float entry_view_seconds, entry_view_heading, x, y, z;
} View_1bb1e0;
typedef struct {
    int reserved[3], entry_view_is_requested;
    View_1bb1e0 view;
    float reserved2c[108], player_heading;
} Context_1bb1e0;
typedef struct {
    char reserved00[0xa4];
    float eye_height;
    char reserveda8[0xf8];
    VectorView player_position;
    char reserved1b0[0x40];
    VectorView corner_origin, corner_extent;
    char reserved210[0x5410];
    const Limits *limits;
    char reserved5624[44];
    float minX, maxX, minZ, maxZ;
} View_1bb4f0;
typedef struct {
    char pad00[0x38];
    float high, low;
    char pad40[0x2c];
    int height_mode;
    float height_offset;
} Bounds;
typedef struct {
    Bounds *bounds;
    char pad04[0x14];
    float rect[4];
    char pad28[0x28];
    MatrixView to_local, to_world;
    char padd0[0x94];
    int high_enemy_count;
} Constraint;
typedef struct {
    char pad00[0x74];
    float actor_height;
    char pad78[0x2c];
    float eye_height;
    char pada8[0xc8];
    float goal_yaw;
    char pad174[0x2c];
    VectorView player_position;
    char pad1b0[0x28];
    float player_turn_speed, player_heading;
    char pad1e0[0x5440];
    Constraint constraint;
} Region_1bbb60;
/* The stored bounds, threshold and blend fields are provisional. */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register preservation through direct calls is inferred from Ghidra. */
/* Register-based calling conventions are inferred and need review. */
struct Bounds2 {
    unsigned char reserved00[32];
    float x;
    float z;
    unsigned char reserved28[8];
    float edge_x;
    float reserved34;
    float height;
    float low;
    char reserved40[0x30];
    float min_heading;
    float max_heading;
    float heading_step;
    float radius_step;
};
struct Region2 {
    unsigned char reserved00[112];
    VectorView position;
    unsigned char reserved80[32];
    VectorView height_source;
    unsigned char reservedb0[240];
    VectorView player_position;
    unsigned char reserved1b0[44];
    float player_heading;
    unsigned char reserved1e0[21568];
    Bounds2 *bounds;
    unsigned char reserved5624[352];
    int high_enemy_count;
    float high_enemy_nearest_distance;
    char high_enemy_distances[80];
    int height_is_forced;
    float forced_height;
};
typedef struct {
    unsigned char pad00[0x20];
    float low_x, high_z;
    unsigned char pad28[8];
    float high_x, low_z;
    unsigned char pad38[0x38];
    float pitch, yaw, elevation, distance;
} CameraParams_1bc290;
typedef struct {
    unsigned char pad00[0x1a0];
    Vector_1b7560 player_position;
    unsigned char pad1b0[0x5470];
    CameraParams_1bc290 *params;
} State_1bc290;
/* Inferred constrained camera placement and provisional field names. */
typedef struct {
    float unused[8];
    float left, front;
    float extra[2];
    float right, back, top, bottom;
    int data[7];
    int axis;
    int pad[4];
    float angle, radius, otherAngle, otherRadius;
} Bounds_1bc390;
typedef struct {
    float data[28];
    float x, y, z;
    char rest[0x124];
    float targetX, targetY, targetZ;
    float more[2];
    float player_head_y;
    float other[9];
    float player_heading;
    char tail[0x5440];
    Bounds_1bc390 *bounds;
} Camera_1bc390;
typedef struct {
    float x0;
    float x1;
    float y0;
    float y1;
} Rect;
typedef struct {
    unsigned char pad00[0x60];
    Vector_1b7560 goal_position;
} State_1bca50;
typedef union {
    __int128 words[2];
    float lane[8];
} RegionCenter;
typedef struct {
    unsigned char reserved00[0x60];
    float goal_position[4];
    unsigned char reserved70[0x34];
    float eye_height;
    unsigned char reserveda8[0xf8];
    float player_position[4];
    unsigned char player_low_y[4];
    float player_head_y;
    unsigned char reserved1b8[0x38];
    RegionCenter center;
    unsigned char reserved210[0x5410];
    Data current_region;
    unsigned char reserved5770[0x6c];
    int height_is_forced;
    float forced_height;
} State_1bcb70;
typedef struct { Vec4 rows[4]; } Matrix_1bcea0;
typedef struct { char pad[0x44]; unsigned flags; int reserved, queryId; } RegionInfo;
typedef struct {
    RegionInfo *info;
    char pad0[0x14];
    float minX, maxX, minZ, maxZ;
    char pad1[0x28];
    Matrix_1bcea0 inverse, forward;
} Region_1bcea0;
typedef struct {
    char pad0[0x60];
    Vec4 goal_position;
    char pad1[0x30];
    float min_player_distance;
    char pad2[0xfc];
    Vec4 player_position;
    char pad3[0x2c];
    float player_heading;
    char pad4[0x5440];
    Region_1bcea0 region;
} Actor_1bcea0;
/* Provisional lighting outputs and per-object override fields. */
typedef struct {
    int reserved[2];
    unsigned flags;
    char pad0c[0x40];
    float forced_goal_speeds[4];
    char pad5c[0x4c];
    float forced_look_at_speeds[4];
    char padb8[0x118];
    float player_speed;
} Lighting;

typedef struct {
    unsigned char pad00[8];
    unsigned int flags;
    unsigned char pad0c[0x54];
    Vector goal_position;
    Vector position;
    float move_heading;
    Vector velocity;
} State_1bd730;
struct Descriptor {
    char reserved00[0x44];
    unsigned int flags;
    char reserved48[0x10];
    float scale;
    char reserved5c[0x10];
    int mode;
    float low_override;
    float high_override;
    float low_default;
    float high_default;
};
struct Limits2 {
    char pad0[8];
    unsigned int flags;
    char reserved0c[0x38];
    float half_view_angle_vertical;
    float half_view_angle_horizontal;
    char reserved4c[0x24];
    VectorView position;
    char pad80[96];
    VectorView angles;
    VectorView result1;
    char pad100[48];
    VectorView angle_offset;
    VectorView angle_velocity;
    VectorView base_angles;
    char pad160[64];
    VectorView player_position;
    float player_low_y;
    float player_head_y;
    char pad1b8[21608];
    Descriptor *descriptor;
};
typedef struct {
    unsigned char pad0[0x130];
    Vec4 angle_offset;
    unsigned char angle_velocity[0x10];
    Vec4 base_angles;
} Actor_1bddb0;
typedef Vector_1b7560 Matrix_1bdf30[4];
typedef struct {
    unsigned char pad00[0x70];
    Vector_1b7560 position;
    unsigned char pad80[0x40];
    Vector_1b7560 look_at;
    unsigned char look_at_max_y[4];
    float roll;
} State_1bdf30;
typedef struct {
    float x, y;
} Angles;
typedef struct {
    char reserved[0xf0];
    Matrix_1bdf30 pose;
} Camera_1be4c0;
typedef struct {
    char reserved[0x44];
    float half_view_angle_vertical, half_view_angle_horizontal;
} Camera_1be9e0;
typedef float Matrix_1beb20[4][4];
typedef struct {
    unsigned char reserved[0x20];
    float x;
    float z;
    unsigned char reserved28[0x10];
    float y;
    unsigned char reserved3c[0x30];
    int mode;
} StagePoint;

extern unsigned long long float_to_double(float);
extern unsigned long long softfloat_divide_double(unsigned long long, unsigned long long);
extern float double_to_float(unsigned long long);
extern unsigned long long tan(unsigned long long);
extern void player_get_position(VectorView *);
extern void player_get_rotation(VectorView *);
extern int player_get_weapon(void);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern void math_heading_to_vector(Vector_1b7560 *, float);
extern void math_matrix_rotate_y(MatrixView *, const MatrixView *, float);
extern void math_matrix_multiply(void *, const void *, const void *);
extern void camera_set_view_matrix(const void *);
extern float camera_get_region_progress(Data d, float *p0, float *p1);
extern float camera_get_region_center_ratio(Big b, Pair pair, Vec *point);
extern void camera_transform_to_region(VectorView *out, const VectorView matrix[4], const VectorView *in);
extern void camera_transform_from_region(VectorView *result, const VectorView *matrix, const VectorView *point);
extern int camera_select_action(Obj *state);
extern int camera_is_entry_view_over(Obj *a0);
extern float camera_get_look_blend(int active, unsigned kind, Actor *actor);
extern float camera_get_close_speed_blend(int mode, const State_1b7d70 *state, float unused3);
extern void camera_prepare_frame(Scan *actor, void *context);
extern void camera_control_entry_view(State_1b8300 *state, int command);
extern void camera_find_focus_enemy(State_1b84a0 *state);
extern void camera_scan_nearby_enemies(Scan *s);
extern void camera_find_focus_object(Scan *a0);
extern void camera_collect_regions(float range, State_1b8a30 *state, Segment **lists, int unused4);
extern int camera_select_region(Context *ctx);
extern void camera_switch_region(Camera *obj, int *outFlag, Data **dataPtr);
extern void camera_cut_on_opposite_side(Camera *camera, Settings *settings);
extern float camera_find_best_region(Region_1b9630 **out,int mode,float *p,void *ctx);
extern float camera_find_nearest_region(Region_1b98b0 **out,int mode,int type,float *p,Context_1b98b0 *ctx,int filter);
extern float camera_get_region_hysteresis(const State_1b9b70 **root);
extern void camera_update_look_at(Actor_1b9c10 *actor, int action, int index, float weight, float unused5);
extern void camera_get_player_look_at(Vec4 *output, int *status, State_1b9e90 *state, int mode, int index);
extern void camera_get_turned_look_at(Vector_1b7560 *out, float *limit, CameraState *state);
extern void camera_get_angled_look_at(Vector_1b7560 *out, float *limit, CameraState_1ba0b0 *state);
extern void camera_get_rolled_look_at(Vector_1b7560 *out, float *limit, CameraState_1ba0b0 *state);
extern void camera_get_entry_view_look_at(Vec4 *out, float *state, const Actor_1ba1c0 *actor);
extern void camera_get_view_button_look_at(Vec4 *out, Actor_1ba3c0 *actor, int kind);
extern void camera_update_goal_position(Actor_1ba9f0 *actor, int kind, B *limits, unsigned flags, int mode, float unused6);
extern float camera_get_max_step(A *arg0, B *arg1);
extern void camera_get_close_position(Vector_1b7560 *out, const State_1bae40 *state, int unused3);
extern void camera_get_fixed_yaw_position(VectorView *result, Camera_1baf10 *camera);
extern void camera_get_entry_view_position(float *out, Context_1bb1e0 *context);
extern void camera_get_corner_position(VectorView *out, View_1bb4f0 *view);
extern void camera_get_chase_position(VectorView *position, Region_1bbb60 *region, int mode);
extern void camera_get_pivot_position(VectorView *output, Region2 *camera);
extern void camera_get_angled_position(Vector_1b7560 *out, const State_1bc290 *state);
extern void camera_get_rail_position(float *out, Camera_1bc390 *cam);
extern float camera_adjust_region_height(Region2 *region,float value);
extern void camera_clamp_to_region_rect(float *px, float *py, const Rect *r);
extern void camera_get_step_to_goal(Vector_1b7560 *out, const Vector_1b7560 *target, const State_1bca50 *state, float limit);
extern void camera_limit_height_step(float *motion, State_1bcb70 *state);
extern void camera_keep_min_distance(float maxLength, Vec4 *out, Actor_1bcea0 *actor, int kind);
extern void camera_select_speeds(float **direct, float **ambient, Lighting *obj, float blend, float boost);
extern void camera_follow_goal_position(State_1bd730 *state, const float *control);
extern void camera_update_rotation(Limits2 *state, int mode, int source, int adjust);
extern void camera_get_base_angles(VectorView *, int, Limits2 *);
extern void camera_rebase_angle_offset(Actor_1bddb0 *actor, const Vec4 *rotation);
extern void camera_get_look_at_angles(float *angles, const Matrix_1bdf30 *basis, const State_1bdf30 *state);
extern void camera_get_framing_angles(float *first, float *second, const Matrix_1bdf30 *basis, const Vector_1b7560 *origin, const Vector_1b7560 *target, float height_first, float height_second);
extern void camera_clamp_to_framing_angles(Angles *angles, const Angles *lower, const Angles *target, const Limits2 *limits);
extern void camera_smooth_rotation(VectorView *, VectorView *, const VectorView *, int);
extern void camera_compose_pose(Matrix_1bdf30 *out, Matrix_1bdf30 *combined, Vector_1b7560 *angles, const Vector_1b7560 *other_angles, const Vector_1b7560 *position);
extern void camera_apply_pose_with_sway(Camera_1be4c0 *camera, int mode);
extern void camera_update_zoom(Camera_1be9e0 *camera);
extern void camera_clamp_yaw_to_region(float *angle, const Descriptor *entry);
extern void camera_flip_view_side(Actor *a0);
extern void camera_update_height_zoom(Limits **actor, float position);
extern void camera_get_player_focus_point(Vec4 *);
extern void camera_set_callback(void (*)(Quad *, int *, Quad *, int *, int *), int, int);
extern void camera_angles_to_vector(float, void *, const void *);
extern float camera_vector_to_angles(void *, const void *);
extern int math_interpolate_table(unsigned char *, int, int, int, int);
extern void camera_rotate_matrix_by_angles(const void *, void *);
extern void camera_matrix_to_angles(void *, const void *);
extern void camera_set_pose_matrix(int, VectorView *);
extern void *battle_get_listed_target(int, int);
extern Actor_1b8650 *battle_get_enemy_target(int);
extern int battle_is_player_aiming_at(Actor_1b84a0 *);
extern int enemy_is_down(Actor_1b84a0 *);
extern float enemy_get_death_time(Actor_1b84a0 *);
extern void camera_get_smb_fight_position(Vec4 *, Actor_1ba9f0 *);
extern void camera_get_smb_fight_look_at(Vec4 *, int *, Actor_1b9c10 *);
extern void camera_get_area35_position(Vec4 *, Actor_1ba9f0 *);
extern void camera_get_area39_position(Vec4 *, Actor_1ba9f0 *);
extern void camera_get_area39_look_at(Vec4 *, int *, Actor_1b9c10 *);
extern void camera_get_fixed_entry_look_at(Vec4 *, int *, Actor_1b9c10 *);
extern unsigned char camera_min_distance_by_turn_table[];
extern char camera_default_region_lists[];
extern float *camera_search_distance_pointers[];
extern Region_1b9630 **camera_search_region_pointers[];
extern float camera_look_at_normal_speeds[4];
extern float camera_look_at_area_12_speeds[4];
extern float camera_look_at_close_speeds;
extern float camera_close_yaw_acceleration;
extern float camera_close_pitch_max_speed;
extern float camera_close_yaw_max_speed;
extern float camera_goal_normal_speeds[4];
extern float camera_goal_area_12_speeds[4];
extern float camera_look_ahead_distances[];
extern float camera_look_ahead_margins[];
extern float camera_view_button_look_distances[];
extern const float camera_chase_radii[];
extern const float camera_chase_ease_start_distances[];
extern const float camera_chase_ease_end_distances[];
extern const float camera_region_hysteresis_margins[];
extern float camera_min_distance_scales[];
extern unsigned event_flags_0[];
extern float camera_held_eye_y;
extern float camera_held_eye_z;
extern float camera_held_eye_w;
extern Region_1b9630 *camera_search_region_type_4;
extern Region_1b9630 *camera_search_region_type_3;
extern Region_1b9630 *camera_search_region_type_2;
extern Region_1b9630 *camera_search_region_type_1;
extern Region_1b9630 *camera_search_region_type_0;
extern float camera_search_distance_type_4;
extern float camera_search_distance_type_3;
extern float camera_search_distance_type_2;
extern float camera_search_distance_type_1;
extern float camera_search_distance_type_0;
extern float camera_zoom_goal_distance;
extern float camera_zoom_goal_distance;
extern float camera_zoom_start_distance;
extern float camera_zoom_start_distance;
extern volatile float camera_zoom_step;
extern float camera_zoom_step_alt;
extern int camera_zoom_mode;
extern int camera_zoom_mode;
extern float camera_player_state_y;
extern float camera_player_state_heading;
extern float camera_player_state_turn_speed;
extern float camera_player_state_speed;
extern float camera_player_state_move_direction;
extern unsigned int camera_flags_alt;
extern int camera_entry_view_is_requested;
extern void *camera_entry_view_kind;
extern int camera_shake_strength;
extern float camera_half_view_angle_vertical;
extern float camera_half_view_angle_horizontal;
extern Vec3 camera_eye_position_alt;
extern float camera_min_player_distance;
extern Vec3 camera_look_at_position_alt;
extern float camera_look_at_max_y;
extern float camera_framing_height_shift;
extern Vector_1b7560 camera_view_angles;
extern float camera_view_angles_alt;
extern float camera_view_yaw;
extern float camera_player_low_y;
extern float camera_player_head_y;
extern float camera_player_middle_y;
extern float camera_player_y;
extern Vec4 camera_player_focus_point;
extern float camera_player_speed;
extern float camera_player_move_direction;
extern float camera_player_turn_speed;
extern float camera_player_heading;
extern float camera_player_state_head_pitch;
extern float camera_player_state_head_yaw;
extern float camera_player_state_ground_height;
extern int camera_motion_is_continuous;
extern int camera_previous_motion_is_continuous;
extern float camera_player_low_point_raise;
extern VectorView camera_view_position;
extern VectorView camera_shown_rotation;
extern int camera_smb_fight_jump_is_requested;
extern float __s_abs(float);
extern int camera_region_lists;

float camera_get_region_progress(Data d, float *p0, float *p1) {
    float ang = p0[2] - p1[2];
    float x = p0[0] - p1[0];
    float out[4] __attribute__((aligned(16)));
    float heading;
    float res = 0.0f;
    ang = math_atan2_xy(ang, x);
    heading = math_wrap_angle(ang);
    camera_transform_to_region((VectorView *)out, (VectorView *)(d.fields.pad40 + 0x90), (VectorView *)p0);
    switch (d.fields.type) {
    case 0:
        if (res <= heading && heading < 3.1415927f) {
            float edge = d.fields.f34;
            float coord = out[0];
            float other = d.fields.f30;
            res = (edge - coord) / (edge - other);
        } else {
            float edge = d.fields.f30;
            float coord = out[0];
            float other = d.fields.f34;
            res = (coord - edge) / (other - edge);
        }
        break;
    case 1:
        if (-1.5707964f <= heading && heading < 1.5707964f) {
            float edge = d.fields.f3c;
            float coord = out[2];
            float other = d.fields.f38;
            res = (edge - coord) / (edge - other);
        } else {
            float edge = d.fields.f38;
            float coord = out[2];
            float other = d.fields.f3c;
            res = (coord - edge) / (other - edge);
        }
        break;
    default:
        break;
    }
    return res;
}

float camera_get_region_center_ratio(Big b, Pair pair, Vec *point)
{
    float tmp[4] __attribute__((aligned(16)));
    float angle;
    float centerZ;
    float deltaZ;
    float deltaX;

    deltaZ = point->z;
    centerZ = pair.origin.vector.z;
    deltaX = point->x;
    angle = math_wrap_angle(math_atan2_xy(deltaZ - centerZ, deltaX - pair.origin.vector.x));
    camera_transform_to_region((VectorView *)tmp, (VectorView *)&b.values[0xd], (VectorView *)point);
    if ((-2.3561945f <= angle && angle < -0.7853982f) ||
        (0.7853982f <= angle && angle < 2.3561945f)) {
        return __s_abs((pair.origin.vector.x - point->x) / pair.scale.vector.x);
    }
    return __s_abs((centerZ - point->z) / pair.scale.vector.z);
}

void camera_transform_to_region(VectorView *out, const VectorView matrix[4], const VectorView *in)
{
    sh3_vu_add4(out, in, &matrix[3]);
    sh3_geo_transform_basis(out, matrix, out);
}

void camera_transform_from_region(VectorView *result, const VectorView *matrix, const VectorView *point)
{
    sh3_geo_transform_basis(result, matrix, point);
    sh3_vu_add4(result, result, &matrix[3]);
}

float camera_get_wall_margin(void) { if (map_is_area_12(0)) return 500.0f; return 400.0f; }

void camera_fill_data_defaults(Entry *entry)
{
    float sentinelA = 10000.0f;
    float sentinelB = 10001.0f;
    float sentinelC = 10002.0f;
    float value;
    float zero = 0.0f;

    while ((entry->f44 & 1) == 0) {
        entry->f40 = (unsigned int)entry->f40 << 16;
        entry->f40 = entry->f40 >> 16;

        value = entry->f54;
        if (sentinelA == value)
            entry->f54 = -300.0f;
        else if (sentinelB == value)
            entry->f54 = -375.0f;
        else if (sentinelC == value)
            entry->f54 = -600.0f;

        value = entry->f60;
        if (value == zero)
            entry->f60 = 448.0f;
        else if (sentinelB == value)
            entry->f60 = 384.0f;

        value = entry->f58;
        if (sentinelA == value)
            entry->f58 = -300.0f;
        else if (sentinelB == value)
            entry->f58 = -150.0f;
        else if (sentinelC == value)
            entry->f58 = 150.0f;

        switch (entry->f6c) {
        case 0:
            if (sentinelA == entry->f70)
                entry->f70 = -500.0f;
            if (sentinelB == entry->f70)
                entry->f70 = -125.0f;
            break;
        case 2:
            if (sentinelA == entry->f70)
                entry->f70 = -0.52359879f;
            break;
        }
        ++entry;
    }
}

void camera_reset_with_data(void *source)
{
    extern const Preset camera_default_region;
    extern Preset camera_current_region;
    extern int camera_work;
    extern int camera_shake_wave_time;
    extern int camera_look_at_speeds;
    extern int camera_look_at_yaw_acceleration;
    extern int camera_look_at_pitch_max_speed;
    extern int camera_look_at_yaw_max_speed;
    extern int camera_goal_speeds;
    extern int camera_goal_vertical_acceleration;
    extern int camera_goal_horizontal_max_speed;
    extern int camera_goal_vertical_max_speed;
    camera_work = 0;
    camera_shake_strength = 0;
    if (!source)
        camera_region_lists = (int)(camera_default_region_lists);
    else
        camera_region_lists = (int)(source);
    camera_current_region = camera_default_region;
    camera_shake_wave_time = 0;
    camera_min_player_distance = -1.0f;
    camera_look_at_speeds = 0;
    camera_look_at_max_y = 50000.0f;
    camera_look_at_yaw_acceleration = 0;
    camera_look_at_pitch_max_speed = 0;
    camera_look_at_yaw_max_speed = 0;
    camera_goal_speeds = 0;
    camera_goal_vertical_acceleration = 0;
    camera_goal_horizontal_max_speed = 0;
    camera_goal_vertical_max_speed = 0;
}

void camera_activate(void) {
    extern unsigned int camera_work; camera_work = 1; }

void camera_force_look_at(const Vec4 *origin, const Vec4 *color, float amount, int extra)
{
    extern volatile unsigned camera_flags;
    extern Vec4 camera_look_at_position;
    extern float camera_roll;
    extern Vec4 camera_forced_look_at_speeds;
    extern const Vec4 camera_forced_look_at_default_speeds __attribute__((aligned(4)));
    camera_flags &= ~0x82u;
    camera_flags |= 2;
    if (extra)
        camera_flags |= 8;

    sh3_transfer_quad(origin, &camera_look_at_position);
    camera_roll = amount;
    if (!color)
        camera_forced_look_at_speeds = camera_forced_look_at_default_speeds;
    else
        camera_forced_look_at_speeds = *color;
}

void camera_force_goal_position(const Vec4 *origin, const Vec4 *color, int extra)
{
    extern volatile unsigned camera_flags;
    extern Vec4 camera_goal_position;
    extern Vec4 camera_forced_goal_speeds __attribute__((aligned(4)));
    extern const Vec4 camera_forced_goal_default_speeds __attribute__((aligned(4)));
    camera_flags &= ~5u;
    camera_flags |= 1;
    if (extra)
        camera_flags |= 4;

    sh3_transfer_quad(origin, &camera_goal_position);
    if (!color)
        camera_forced_goal_speeds = camera_forced_goal_default_speeds;
    else
        camera_forced_goal_speeds = *color;
}

void camera_get_aim_point(Vec3 *arg0) {
    float cy = math_cos(camera_view_angles_alt);
    float sy = math_sin(camera_view_angles_alt);
    float cx = math_cos(camera_view_yaw);
    float sx = math_sin(camera_view_yaw);
    const Vec3 *target;
    const Vec3 *position;
    float dist;
    position = &camera_eye_position_alt;
    target = &camera_look_at_position_alt;
    dist = sh3_distance3(&position->x, &target->x);
    arg0->x = position->x + cy * (dist * sx);
    arg0->z = position->z + cy * (dist * cx);
    arg0->y = position->y - dist * sy;
}

/* The source object and output vector are 16-byte aligned. */
void camera_get_eye_position(Vector *output)
{
    extern const Vector camera_eye_position;
    sh3_copy_quad(output, &camera_eye_position);
}

/* The camera control fields and helper interfaces remain provisional. */
int camera_update_follow(void)
{
    extern Control *camera_current_region;
    extern int camera_work;
    extern volatile unsigned int camera_flags;
    extern Vector_1b7560 camera_eye_position;
    extern Vector_1b7560 camera_look_at_position;
    Vector_1b7560 previousPosition, previousAngles;
    int flags;
    int view;
    int mode;
    void *region;
    float blend, lift;
    float *direct, *ambient;
    if (!camera_work)
        return 0;

    sh3_transfer_quad(&camera_eye_position, &previousPosition);
    sh3_transfer_quad(&camera_view_angles, &previousAngles);
    camera_prepare_frame((Scan *)&camera_work, (void *)camera_region_lists);
    region = (void *)camera_select_region((Context *)&camera_work);
    flags = camera_current_region->f44;
    mode = camera_current_region->f48;
    view = camera_select_action((Obj *)&camera_work);
    blend = camera_get_look_blend(camera_flags & 0x200, view, (Actor *)&camera_work);
    lift = camera_get_close_speed_blend(view, (State_1b7d70 *)&camera_work, blend);
    if (!(camera_flags & 3))
        camera_update_framing_flags(view, (int)region, blend);
    if (camera_flags & 0x10)
        camera_min_player_distance = -1.0f;
    camera_select_speeds(&direct, &ambient, (Lighting *)&camera_work, lift, blend);

    if (!(camera_flags & 1))
        camera_update_goal_position((Actor_1ba9f0 *)&camera_work, view, (B *)ambient, flags, mode, blend);
    camera_follow_goal_position((State_1bd730 *)&camera_work, ambient);
    if (!(camera_flags & 1))
        camera_update_zoom((Camera_1be9e0 *)&camera_work);
    if (!(camera_flags & 2)) {
        camera_update_look_at((Actor_1b9c10 *)&camera_work, view, mode, blend, lift);
        if (camera_current_region->f44 & 0x10)
            camera_limit_look_up((Vec4 *)&camera_look_at_position, (Vec4 *)&camera_eye_position);
    }
    camera_update_rotation((Limits2 *)&camera_work, (int)direct, view, camera_flags & 0x80);
    camera_apply_pose_with_sway((Camera_1be4c0 *)&camera_work, view);
    camera_clear_frame_requests();
    return camera_is_motion_continuous(previousPosition, camera_eye_position, previousAngles, camera_view_angles);
}

void camera_set_pose_from_angles(State *state, char *mode, char *index)
{
    VectorView zero;
    VectorView *argument = &zero;
    camera_compose_pose((float (*)[4][4])&state->angles, (float (*)[4][4])&state->second, (float (*)[4])((argument->alignment = 0, argument)), (float (*)[4])index, (float (*)[4])mode);
    camera_set_pose_matrix(0, &state->second);
}

/* Positions have three components. Angle pairs use two radians values. */
int camera_is_motion_continuous(const float *oldPosition, const float *newPosition, const float *oldAngles, const float *newAngles)
{
    float frames = (float)frame_get_step();
    float high, low;
    float travel;
    float pitch;
    float yaw;
    int close;
    low = 1.0f;
    high = 4.0f;
    frames = sh3_fpu_clamp(frames, low, high);
    travel = sh3_distance3(newPosition, oldPosition) / frames;
    if (!(travel <= 100.0f))
        return 0;
    pitch = __s_abs(newAngles[0] - oldAngles[0]) / frames;
    if (!(pitch <= 0.34906584f))
        return 0;
    yaw = __s_abs(math_wrap_angle(newAngles[1] - oldAngles[1])) / frames;
    yaw *= math_cos(newAngles[0]);
    close = 1;
    if (yaw <= 0.5235988f)
        close = 0;
    return close ^ 1;
}

int camera_select_action(Obj *state)
{
    extern int camera_flags;

    if (state->f10.entry_view_is_active != 0) {
        if (camera_is_entry_view_over(state) == 0)
            return 0xf;
        if (state->f10.entry_view_kind == 3)
            camera_flags = camera_flags | 0x1c;
        camera_control_entry_view((State_1b8300 *)state, 1);
    }
    return *(int *)(*(int *)((char *)state + 0x5620) + 0x6c);
}

int camera_is_entry_view_over(Obj *a0) {
    extern int camera_flags;
    Sub *s = &a0->f10;
    float d = a0->entry_view_player_distance;
    if (s->entry_view_is_active == 0) {
        return 1;
    }
    if (s->entry_view_seconds > 1.2f && a0->focus_enemy_distance < 600.0f) {
        if (a0->f10.entry_view_kind == 2) {
            camera_flags |= 0x1c;
        }
        return 1;
    }
    if (d > 800.0f) {
        return 1;
    }
    if (d > 250.0f) {
        float z0 = *(volatile float *)&a0->f1a8;
        float z1 = ((float *)a0->entry_view_position)[2];
        float x0 = a0->f1a0;
        float x1 = ((float *)a0->entry_view_position)[0];
        float dz = z0 - z1;
        float dx = x0 - x1;
        float ang = math_atan2_xy(dz, dx);
        float limit = 1.2217305f;
        ang = math_wrap_angle(a0->player_heading - ang);
        ang = sh3_unary_abs(ang);
        if (!(ang <= limit))
            return 1;
    }
    if (s->entry_view_kind == 2) {
        float ang = math_wrap_angle(s->entry_view_heading - a0->player_heading);
        float limit = 1.5707964f;
        ang = sh3_unary_abs(ang);
        if (!(ang <= limit)) {
            camera_flags |= 0x1c;
            return 1;
        }
    }
    return 0;
}

/* SH3_RODATA 0x003bf7d0 */
float camera_get_look_blend(int active, unsigned kind, Actor *actor)
{
    extern unsigned camera_flags;
    float amount, distance, angle, relative;

    if ((camera_flags & 0x102) || (actor->mode->flags & 0x800))
        amount = 0.0f;
    else switch (kind) {
    case 2:
        amount = 0.0f;
        if (active && !map_is_area_12(0))
            camera_flip_view_side(actor);
        break;
    case 3: case 7: case 9: case 10:
        amount = 0.0f;
        break;
    case 0: case 1: case 4: case 6: case 8: case 14:
        if (active)
            amount = 1.0f;
        else
            amount = 0.0f;
        break;
    case 15:
        if (active) {
            amount = 1.0f;
        } else {
            distance = actor->entry_view_player_distance;
            amount = 0.9f - (0.9f * distance) / 800.0f;
            amount = sh3_fpu_max(amount, 0.0f);
            if (!(distance <= 250.0f)) {
                angle = math_atan2_xy(actor->goalZ - actor->z, actor->goalX - actor->x);
                relative = math_wrap_angle(actor->player_heading - angle);
                relative = __s_abs(relative);
                amount = amount * (1.22173047f - relative) / 1.22173047f;
                amount = sh3_fpu_max(amount, 0.0f);
            }
        }
        break;
    default:
        amount = 0.0f;
        break;
    }

    return amount;
}

static inline float clampRange(float value, float low, float high)
{
    if (value < low)
        return low;
    if (value > high)
        return high;
    return value;
}
float camera_get_close_speed_blend(int mode, const State_1b7d70 *state, float unused3)
{
    float gain, distance, result, height, factor;
    switch (mode) {
    case 3:
    case 0x0f:
        break;
    default:
        return 0.0f;
    }

    if (mode == 3)
        gain = 1.0f;
    else
        gain = 0.35f;
    distance = sh3_distance3(state->position, state->player_focus_point);
    if (distance < 250.0f)
        result = gain;
    else if (!(distance <= 600.0f))
        result = 0.0f;
    else
        result = (gain * (600.0f - distance)) / 350.0f;

    height = state->focus_enemy_distance;
    if (!(height <= 2000.0f))
        factor = 1.0f;
    else if (height < 1000.0f)
        factor = 0.0f;
    else
        factor = (height - 1000.0f) / 1000.0f;
    result *= factor;

    return clampRange(result, 0.0f, gain);
}

/* SH3_RODATA 0x003bf810 */
void camera_update_framing_flags(int kind, int flag, float value)
{
    extern unsigned camera_flags;
    if (0.0f != value) {
        camera_flags &= ~0x80;
    } else {
        switch (kind) {
        case 0: case 1: case 4: case 5: case 6: case 8:
        case 11: case 12: case 13: case 14:
        default:
            camera_flags |= 0x80;
            break;
        case 2: case 3: case 7: case 9: case 10: case 15:
            camera_flags &= ~0x80;
            break;
        }
    }
    if (kind == 3) camera_flags |= 0x14;
    if (flag) camera_flags |= 0x1c;
    if (0.0f != value) camera_flags |= 0x10;
}

void camera_prepare_frame(Scan *actor, void *context)
{
    extern Vec4 camera_player_state_position;
    extern Vec4 camera_player_position;
    extern unsigned camera_flags;
    extern char camera_work[];
    Vec4 position __attribute__((aligned(16)));
    float previousY = camera_player_state_y;
    float y, upper, lower, mid, progress, adjust;
    float first, second, third, fourth;
    unsigned flags;
    float duration;

    camera_get_player_focus_point(&position);
    y = camera_player_state_y;
    progress = camera_player_low_point_raise;
    lower = y - 835.0f;
    adjust = -250.0f * progress;
    upper = y + adjust;
    if (!(progress <= 0.0f))
        camera_flags |= 0x100;
    else
        camera_flags &= ~0x100u;

    sh3_transfer_quad(&camera_player_state_position, &camera_player_position);
    mid = upper + lower;
    camera_player_low_y = upper;
    camera_player_head_y = lower;
    mid = (upper + lower) / 2.0f;
    camera_player_y = previousY;
    camera_player_middle_y = mid;
    sh3_transfer_quad(&position, &camera_player_focus_point);

    first = camera_player_state_speed;
    second = camera_player_state_move_direction;
    third = camera_player_state_turn_speed;
    fourth = camera_player_state_heading;
    camera_player_speed = first;
    camera_player_move_direction = second;
    camera_player_turn_speed = third;
    camera_player_heading = fourth;

    if (0.0f != frame_get_seconds()) {
        flags = camera_flags;
        if (flags & 0x200)
            camera_flags = flags | 0x400;
        else
            camera_flags = flags & ~0x400u;
        if (player_is_view_button_held())
            camera_flags |= 0x200;
        else
            camera_flags &= ~0x200u;
    }

    first = camera_get_screen_distance();
    second = camera_get_screen_width();
    camera_half_view_angle_horizontal = math_atan2_xy(first, second) / 2.0f;
    first = camera_get_screen_distance();
    second = camera_get_screen_height();
    camera_half_view_angle_vertical = math_atan2_xy(first, second) / 2.0f;
    if (camera_entry_view_is_requested)
        camera_control_entry_view((State_1b8300 *)camera_work, 0);
    camera_control_entry_view((State_1b8300 *)camera_work, 2);
    camera_find_focus_enemy((State_1b84a0 *)actor);
    camera_scan_nearby_enemies(actor);
    if (actor->focus_enemy == 0)
        camera_find_focus_object(actor);
    duration = 10000.0f;
    camera_collect_regions(duration, (State_1b8a30 *)actor, (Segment **)context, actor->focus_enemy != 0);
    if (map_is_area_12(0))
        actor->eye_height = -437.5f + camera_player_head_y;
    else
        actor->eye_height = -187.5f + camera_player_head_y;
    actor->height_is_forced = 0;
}

void camera_control_entry_view(State_1b8300 *state, int command)
{
    Effect *effect = &state->group.effect;
    switch (command) {
    case 0:
        effect->entry_view_is_active = 1;
        effect->entry_view_seconds = 0.0f;
        effect->entry_view_heading = state->player_heading;
        sh3_position_copy(&effect->entry_view_position, &state->player_position);
        effect->entry_view_position[1] = -925.0f + state->player_y;
        break;
    case 1:
        effect->entry_view_is_active = 0;
        effect->entry_view_seconds = 0.0f;
        effect->entry_view_kind = 1;
        break;
    case 2:
        if (effect->entry_view_is_active) {
            effect->entry_view_player_distance = sh3_fpu_distance_xz(state->player_position, state->group.spatial.entry_view_position);
            if (screen_fade_get_state(1) == 0) {
                effect->entry_view_seconds += frame_get_seconds();
                if (effect->entry_view_seconds <= 0.65f)
                    effect->entry_view_position[1] += -115.0f * frame_get_seconds();
            }
        }
        break;
    }
}

void camera_request_entry_view(void *arg0)
{
    extern unsigned char camera_work[];
    int lVar1;

    camera_control_entry_view((State_1b8300 *)camera_work,1);
    if (!((arg0 == 0) || (lVar1 = player_get_weapon(), lVar1 == 7))) {
        camera_entry_view_kind = arg0;
        camera_entry_view_is_requested = 1;
    }
    else {
        camera_entry_view_is_requested = 0;
    }
}

/* Candidate priorities and fields inferred from the two selection paths. */
void camera_find_focus_enemy(State_1b84a0 *state)
{
    extern float camera_player_state_position[4];
    Actor_1b84a0 *actor, *nearby, *preferred;
    int i;
    float preferredDistance = 7500.0f;
    float nearbyDistance = preferredDistance;

    i = 0;
    preferred = 0;
    nearby = 0;
    for (; i < 20; ++i) {
        float distance;
        int eligible;
        actor = battle_get_listed_target(i, 1);
        if (!actor)
            break;
        if (!(enemy_get_death_time(actor) <= 1.5f))
            continue;
        distance = sh3_fpu_distance_xz(camera_player_state_position, actor->position);
        if (!(distance < 7500.0f))
            continue;
        if (distance < nearbyDistance) {
            nearbyDistance = distance;
            nearby = actor;
        }
        if (!enemy_is_down(actor))
            eligible = 1;
        else if (battle_is_player_aiming_at(actor) && player_is_in_combat_action())
            eligible = 1;
        else
            eligible = 0;
        if (eligible && distance < preferredDistance) {
            preferredDistance = distance;
            preferred = actor;
        }
    }
    if (preferred) {
        state->focus_enemy = preferred;
        state->focus_enemy_distance = preferredDistance;
    } else {
        state->focus_enemy = nearby;
        state->focus_enemy_distance = nearbyDistance;
    }
}

static inline float limit_height(float upper, float lower, float value)
{
    return sh3_fpu_clamp(value, lower, upper);
}
void camera_scan_nearby_enemies(Scan *s)
{
    extern float camera_eye_position[];
    extern int camera_flags;
    float m[16];
    int i,bone,found=0;
    float height, lower, upper;
    Actor_1b8650 *a;
    s->high_enemy_count=0;
    s->high_enemy_nearest_distance=3.402823466e38f;
    for(i=0;i<20;i++){
        a=battle_get_enemy_target(i);
        if(!a) break;
        if(a->kind==0x20a || a->kind==0x20b) found=1;
        if(a->kind==0x202 || a->kind==0x204 || a->kind==0x206 || a->kind==0x205 || a->kind==0x211){
            if(a->kind==0x202) bone=6;
            else if(a->kind==0x204) bone=8;
            else if(a->kind==0x206 || a->kind==0x211) bone=9;
            else bone=10;
            character_get_joint_matrix(m,a->kind,a->id,bone);
            if(a->kind==0x205) m[13]=a->y;
            if(m[13]<s->height-300.f){
                s->high_enemy_distances[s->high_enemy_count] = sh3_fpu_distance_xz(camera_eye_position, &a->x);
                if(s->high_enemy_distances[s->high_enemy_count]<s->high_enemy_nearest_distance) s->high_enemy_nearest_distance=s->high_enemy_distances[s->high_enemy_count];
                s->high_enemy_count++;
            }
        }
    }
    if(found) camera_framing_height_shift-=(-200.f*frame_get_seconds())/3.f;
    else camera_framing_height_shift+=(-200.f*frame_get_seconds())/3.f;
    camera_framing_height_shift = limit_height(upper = 0.0f, lower = -200.0f, height = camera_framing_height_shift);
    if(s->entry_view_is_active && s->high_enemy_count>0 && s->high_enemy_nearest_distance<1750.f){
        if(s->entry_view_kind>=2) camera_flags|=28;
        camera_control_entry_view((State_1b8300 *)s,1);
    }
}

void camera_find_focus_object(Scan *a0) {
    extern Vec4 camera_player_state_position;
    Enemy *best = 0;
    int i;
    float minDist = 5000.0f;
    for (i = 0; i < 0x14; i++) {
        Enemy *e = battle_get_listed_target(i, 2);
        if (e == 0) {
            break;
        }
        {
            float d = sh3_fpu_distance_xz(&camera_player_state_position.x, &e->position.x);
            if (d < 5000.0f && d < minDist) {
                minDist = d;
                best = e;
            }
        }
    }
    a0->focus_object = best;
    a0->focus_object_distance = minDist;
}

static inline float heightOutside(float lower, float height, const float *upper)
{
    if (lower < height)
        return sh3_unary_abs(height - lower);
    if (!(*upper <= height))
        return sh3_unary_abs(lower - height);
    return 0.0f;
}
void camera_collect_regions(float range, State_1b8a30 *state, Segment **lists, int unused4)
{
    VectorView point, projected;
    MatrixView alternate, main;
    VectorView a, b;
    Segment *segment;
    Segment *list;

    sh3_vu_origin(&point);
    state->near_region_count = 0;
    while ((list = *lists++) != 0) {
        for (segment = list; !(segment->flags & 1); ++segment) {
            float alt_theta, theta;
            float alt_min_x, alt_min_z, min_x, min_z;
            float alt_max_x, alt_max_z, max_x, max_z;
            float left, right, near, far;

            float dx = segment->alt_from_x - segment->alt_base_x;
            float dz = segment->alt_from_z - segment->alt_base_z;

            alt_theta = math_atan2_xy(dz, dx);
            sh3_vu_identity4(&alternate);
            math_matrix_rotate_y(&alternate, &alternate, math_wrap_angle(-alt_theta));
            alternate.row[3].axis[0] = segment->alt_base_x;
            alternate.row[3].axis[2] = segment->alt_base_z;
            point.axis[0] = segment->alt_from_x;
            point.axis[2] = segment->alt_from_z;
            camera_transform_to_region(&a, (VectorView *)&alternate, &point);
            point.axis[0] = segment->alt_to_x;
            point.axis[2] = segment->alt_to_z;
            camera_transform_to_region(&b, (VectorView *)&alternate, &point);
            if (a.axis[0] > b.axis[0]) {
                alt_min_x = b.axis[0];
                alt_max_x = a.axis[0];
            } else {
                alt_min_x = a.axis[0];
                alt_max_x = b.axis[0];
            }
            if (a.axis[2] > b.axis[2]) {
                alt_min_z = b.axis[2];
                alt_max_z = a.axis[2];
            } else {
                alt_min_z = a.axis[2];
                alt_max_z = b.axis[2];
            }

            dx = segment->from_x - segment->base_x;
            dz = segment->from_z - segment->base_z;
            theta = math_atan2_xy(dz, dx);
            sh3_vu_identity4(&main);
            math_matrix_rotate_y(&main, &main, math_wrap_angle(-theta));
            main.row[3].axis[0] = segment->base_x;
            main.row[3].axis[2] = segment->base_z;
            point.axis[0] = segment->from_x;
            point.axis[2] = segment->from_z;
            camera_transform_to_region(&a, (VectorView *)&main, &point);
            point.axis[0] = segment->to_x;
            point.axis[2] = segment->to_z;
            camera_transform_to_region(&b, (VectorView *)&main, &point);
            if (a.axis[0] > b.axis[0]) {
                min_x = b.axis[0];
                max_x = a.axis[0];
            } else {
                min_x = a.axis[0];
                max_x = b.axis[0];
            }
            if (a.axis[2] > b.axis[2]) {
                min_z = b.axis[2];
                max_z = a.axis[2];
            } else {
                min_z = a.axis[2];
                max_z = b.axis[2];
            }

            point.axis[0] = state->player_position.axis[0];
            point.axis[2] = state->player_position.axis[2];
            camera_transform_to_region(&projected, (VectorView *)&main, &point);
            left = projected.axis[0] - range;
            near = projected.axis[2] - range;
            right = projected.axis[0] + range;
            far = projected.axis[2] + range;
            if ((min_x <= right && !(max_x < left) && min_z <= far && !(max_z < near)) ||
                (alt_min_x <= right && !(alt_max_x < left) && alt_min_z <= far && !(alt_max_z < near))) {
                Hit *hit = &state->near_regions[state->near_region_count];
                float lower;

                hit->segment = segment;
                hit->score = camera_get_distance_to_rect(&hit->contact_x, &hit->contact_z,
                                         hit->segment->flags & 0x80, projected.axis[0],
                                         projected.axis[2], min_x, max_x, min_z, max_z);
                lower = hit->lower;
                hit->score += heightOutside(lower, state->player_position.axis[1], &hit->upper);
                hit->data04 = segment->data5c;
                hit->data08 = segment->data4c;
                hit->alt_min_x = alt_min_x;
                hit->alt_max_x = alt_max_x;
                hit->alt_min_z = alt_min_z;
                hit->alt_max_z = alt_max_z;
                hit->min_x = min_x;
                hit->max_x = max_x;
                hit->min_z = min_z;
                hit->max_z = max_z;
                hit->lower = segment->lower;
                hit->upper = segment->upper;
                hit->alt_lower = segment->alt_lower;
                hit->alt_upper = segment->alt_upper;
                sh3_copy_matrix4(&hit->alt_inverse, &alternate);
                sh3_vu_identity4(&alternate);
                math_matrix_rotate_y(&alternate, &alternate, alt_theta);
                alternate.row[3].axis[0] = -segment->alt_base_x;
                alternate.row[3].axis[2] = -segment->alt_base_z;
                sh3_copy_matrix4(&hit->alt_forward, &alternate);
                sh3_copy_matrix4(&hit->inverse, &main);
                sh3_vu_identity4(&main);
                math_matrix_rotate_y(&main, &main, theta);
                main.row[3].axis[0] = -segment->base_x;
                main.row[3].axis[2] = -segment->base_z;
                sh3_copy_matrix4(&hit->forward, &main);
                ++state->near_region_count;
            }
        }
    }
}

int camera_select_region(Context *ctx)
{
    extern int camera_flags;
    extern float camera_get_region_hysteresis(Region *);
    Region *candidate,*r,*old;
    int changed=0;
    float d,margin,axis,dist,angle;
    d=camera_find_best_region((Region_1b9630 **)&candidate,1,ctx->player_position,ctx);
    r=ctx->near_regions;
    old=0;
    for(;r<ctx->near_regions+ctx->near_region_count;r++){
        if(r->info==ctx->current_region.info) old=r;
    }
    if(!old){
        camera_switch_region((Camera *)ctx,&changed,(Data **)&candidate);
        return changed;
    }
    margin=camera_get_region_hysteresis(old);
    if(candidate->priority<old->priority && old->distance<2*margin){
        ctx->current_region=*old;
    }else if(old->priority<candidate->priority && candidate->distance<=0){
        camera_switch_region((Camera *)ctx,&changed,(Data **)&candidate);
    }else{
        dist=old->distance;
        switch(old->orientation){
        case 0: axis=0; break;
        case 1: axis=1.5707964f; break;
        case 2: axis=0; break;
        }
        angle=math_wrap_angle(ctx->player_move_direction-axis);
        if(angle<0) angle+=3.1415927f;
        if(angle>1.5707964f) angle=3.1415927f-angle;
        if(dist-margin<=d) ctx->current_region=*old;
        else if(dist<0 && angle<0.34906584f) ctx->current_region=*old;
        else camera_switch_region((Camera *)ctx,&changed,(Data **)&candidate);
    }
    if((candidate->info->flags&1024)||(old->info->flags&1024)) changed=0;
    if(camera_flags&32) camera_reset_view_flip((int)old,(int *)ctx);
    return changed;
}

void camera_switch_region(Camera *obj, int *outFlag, Data **dataPtr) {
    int a;
    Settings *inner;
    float zero = 0.0f;
    if ((*dataPtr)->fields_0_0.f0->f44 & 2) {
        *outFlag = 1;
    }
    if (obj->current_region.fields_0_0.f0->f44 & 4) {
        *outFlag = 1;
    }
    obj->current_region = **dataPtr;
    if (zero == (*dataPtr)->fields_0_0.f0->f68) {
        a = 0;
    } else {
        float step = frame_time_get_rate();
        a = (int)((*dataPtr)->fields_0_0.f0->f68 * step);
    }
    camera_start_zoom(a, (*dataPtr)->fields_0_0.f0->f60);
    camera_flags_alt |= 0x20;
    inner = (*dataPtr)->fields_0_0.f0;
    switch (inner->f6c) {
    case 0xa:
        camera_cut_on_opposite_side(obj, inner);
        break;
    case 0xe:
        if (game_data_get_section() == 5)
            camera_smb_fight_jump_is_requested = 1;
        break;
    }
}

/* Marks the view when the camera faces away from the side it is on. */
void camera_cut_on_opposite_side(Camera *camera, Settings *settings)
{
    float zCenter, z;
    float xCenter, x;

    switch (settings->axis) {
    default:
        z = camera->z;
        zCenter = camera->zCenter;
        if (z <= zCenter && __s_abs(camera->player_heading) <= 1.5707964f) {
            camera_flags_alt |= 0x1cu;
        } else if (z > zCenter && __s_abs(camera->player_heading) >= 1.5707964f) {
            camera_flags_alt |= 0x1cu;
        }
        break;
    case 1:
        x = camera->x;
        xCenter = camera->xCenter;
        if (x <= xCenter && camera->player_heading >= 0.0f) {
            camera_flags_alt |= 0x1cu;
        } else if (x > xCenter && camera->player_heading <= 0.0f) {
            camera_flags_alt |= 0x1cu;
        }
        break;
    }
}

float camera_find_best_region(Region_1b9630 **out,int mode,float *p,void *ctx)
{
    extern Region_1b9630 camera_default_region;
    float best=3.402823466e38f,tmp;
    Region_1b9630 *selected=0;
    int i,priority;
    camera_search_distance_type_0=camera_find_nearest_region((Region_1b98b0 **)&camera_search_region_type_0,mode,0,p,ctx,0);
    camera_search_distance_type_1=camera_find_nearest_region((Region_1b98b0 **)&camera_search_region_type_1,mode,1,p,ctx,0);
    camera_search_distance_type_2=camera_find_nearest_region((Region_1b98b0 **)&camera_search_region_type_2,mode,2,p,ctx,0);
    camera_search_distance_type_3=camera_find_nearest_region((Region_1b98b0 **)&camera_search_region_type_3,mode,3,p,ctx,0);
    camera_search_distance_type_4=camera_find_nearest_region((Region_1b98b0 **)&camera_search_region_type_4,mode,4,p,ctx,0);
    priority=0;
    for(i=0;i<5;i++){
        float d=*camera_search_distance_pointers[i];
        Region_1b9630 *r=*camera_search_region_pointers[i];
        int replace=0;
        if(r){
            if(priority<r->priority){
                if(d<=0 || d<best) replace=1;
            }else if(r->priority<priority){
                if(best>0 && d<best) replace=1;
            }else if(d<best) replace=1;
        }
        if(replace){
            priority=r->priority;
            best=d;
            selected=r;
        }
    }
    if(!selected){
        selected=&camera_default_region;
        best=camera_get_distance_to_rect(&tmp,&tmp,selected->info->flags&128,p[0],p[2],selected->bounds[0],selected->bounds[1],
                            selected->bounds[2],selected->bounds[3]);
    }
    *out=selected;
    return best;
}

float camera_find_nearest_region(Region_1b98b0 **out,int mode,int type,float *p,Context_1b98b0 *ctx,int filter)
{
    Region_1b98b0 *r,*selected=0;
    float best=3.402823466e38f;
    for(r=ctx->near_regions;r<ctx->near_regions+ctx->near_region_count;r++){
        float a,b,c,d,q[4],tmp,distance;
        if(r->info->type!=type) continue;
        if(filter && !(r->info->flags&128)) continue;
        if(r->info->type==4 && r->info!=ctx->current){
            if(r->info->condition&0x80000000){
                if(!((event_flags_0[camera_get_region_flag_number(r->info->condition&0x7fffffff)>>5]>>(camera_get_region_flag_number(r->info->condition&0x7fffffff)&31))&1)) continue;
            }else{
                if((event_flags_0[camera_get_region_flag_number(r->info->condition&0x7fffffff)>>5]>>(camera_get_region_flag_number(r->info->condition&0x7fffffff)&31))&1) continue;
            }
        }
        switch(mode){
        case 0:
            a=r->bounds[0]; b=r->bounds[1]; c=r->bounds[2]; d=r->bounds[3];
            break;
        case 1:
            a=r->alt[0]; b=r->alt[1]; c=r->alt[2]; d=r->alt[3];
            break;
        default: continue;
        }
        camera_transform_to_region((VectorView *)q,(VectorView *)r->transform,(VectorView *)p);
        distance=camera_get_distance_to_rect(&tmp,&tmp,r->info->flags&128,q[0],q[2],a,b,c,d);
        if(distance<=best && p[1]<=r->upper && p[1]>=r->lower){
            best=distance;
            selected=r;
        }
    }
    *out=selected;
    return best;
}

float camera_get_region_hysteresis(const State_1b9b70 **root)
{
    const State_1b9b70 *state = *root;
    if (state->flags & 0x100)
        return 0.0f;
    switch (state->mode) {
    case 0: case 1: case 2: case 3:
        return camera_region_hysteresis_margins[state->index];
    case 4:
        return 50.0f;
    }
    return 0.0f;
}

/* SH3_RODATA 0x003bf850 */
void camera_update_look_at(Actor_1b9c10 *actor, int action, int index, float weight, float unused5)
{
    extern MovementState *camera_current_region;
    Vec4 previous __attribute__((aligned(16)));
    Vec4 adjustment __attribute__((aligned(16)));
    float height, ceiling;
    int motionType, routedAction, cameraKind;

    camera_get_view_button_look_at(&previous, (Actor_1ba3c0 *)actor, index);
    switch (action) {
    case 2:
        camera_get_turned_look_at((float (*)[4])&actor->look_at, (float *)&actor->result, (CameraState *)actor);
        break;
    case 9:
        camera_get_angled_look_at((float (*)[4])&actor->look_at, (float *)&actor->result, (CameraState_1ba0b0 *)actor);
        break;
    case 7:
        camera_get_rolled_look_at((float (*)[4])&actor->look_at, (float *)&actor->result, (CameraState_1ba0b0 *)actor);
        break;
    default:
        if (action == 14 && game_data_get_section() == 5) {
            camera_get_smb_fight_look_at(&actor->look_at, &actor->result, actor);
            break;
        }
        if (action == 14 && game_data_get_section() == 0x27) {
            camera_get_area39_look_at(&actor->look_at, &actor->result, actor);
            break;
        }
    case 15:
        if (action == 15 && actor->entry_view_kind == 2) {
            camera_get_entry_view_look_at(&actor->look_at, (float *)&actor->result, (Actor_1ba1c0 *)actor);
            break;
        }
        routedAction = action;
        if (action != 15)
            goto adjust;
        if (actor->entry_view_kind == 3) {
            camera_get_fixed_entry_look_at(&actor->look_at, &actor->result, actor);
            break;
        }
    case 0: case 1: case 4: case 6: case 8: case 10:
        routedAction = action;
    adjust:
        camera_get_player_look_at((Vec4 *)&actor->look_at, &actor->result, (State_1b9e90 *)actor, routedAction, index);
        if (0.0f != weight) {
            cameraKind = option_get_control_type();
            if (cameraKind == 1) {
                motionType = camera_current_region->type;
                if (motionType == 0 || motionType == 4) {
                    sh3_copy_quad(&actor->look_at, &actor->player_position);
                    actor->look_at.y = 225.0f + actor->player_head_y;
                }
            }
            sh3_direction3(&actor->look_at, &previous, &adjustment);
            sh3_vu_scale3(&adjustment, &adjustment, weight);
            sh3_xyz_add(&actor->look_at, &actor->look_at, &adjustment);
        }
        break;
    case 3:
        sh3_copy_quad(&actor->look_at, &previous);
        break;
    }

    height = actor->look_at.y;
    if (height <= (ceiling = actor->look_at_max_y))
        return;
    actor->look_at.y = ceiling;
}

void camera_get_player_look_at(Vec4 *output, int *status, State_1b9e90 *state, int mode, int index)
{
    extern Settings_1b9e90 *camera_current_region;
    float distance, offset, radius, lift;
    *status = 0;
    distance = sh3_fpu_distance_xz(&state->player_position.x, &state->position.x);
    switch (mode) {
    case 3:
    case 1:
    case 6:
    default:
        radius = camera_look_ahead_distances[index] / 2.0f;
        offset = 0.0f;
        break;
    case 15:
    case 0:
    case 4:
    case 8:
    case 10:
    case 14:
        radius = camera_look_ahead_distances[index];
        offset = radius + camera_look_ahead_margins[index];
        offset = distance < offset ? offset - distance : 0.0f;
        break;
    }
    lift = camera_current_region->lift + state->player_low_y;
    camera_offset_look_at((Vec3 *)output, (Vec3 *)&state->player_position, (Vec3 *)&state->position, offset, radius, state->player_heading);
    camera_set_look_at_height((float *)output, (float *)state, mode, lift);
    output->w = 1.0f;
}

void camera_get_turned_look_at(Vector_1b7560 *out, float *limit, CameraState *state)
{
    Vector_1b7560 angles;
    Vector_1b7560 offset;
    Vector_1b7560 *position;
    float yaw;
    float extra;
    *limit = 0.0f;
    sh3_vu_origin(&angles);
    angles[0] = state->params->pitch;
    extra = state->flip_yaw_offset;
    yaw = state->params->yaw;
    angles[1] = math_wrap_angle(yaw + extra);
    camera_angles_to_vector(state->params->distance, offset, angles);
    position = &state->position;
    sh3_offset4(position, &offset, out);
    (*out)[3] = 1.0f;
}

void camera_get_angled_look_at(Vector_1b7560 *out, float *limit, CameraState_1ba0b0 *state)
{
    Vector_1b7560 angles;
    Vector_1b7560 offset;
    Vector_1b7560 *position;
    *limit = 0.0f;
    sh3_vu_origin(&angles);
    angles[0] = state->params->pitch;
    angles[1] = state->params->yaw;
    camera_angles_to_vector(state->params->distance, offset, angles);
    position = &state->position;
    sh3_offset4(position, &offset, out);
    (*out)[3] = 1.0f;
}

void camera_get_rolled_look_at(Vector_1b7560 *out, float *limit, CameraState_1ba0b0 *state)
{
    Vector_1b7560 angles;
    Vector_1b7560 offset;
    Vector_1b7560 *position;
    float distance;
    *limit = state->params->limit;
    sh3_vu_origin(&angles);
    distance = 2000.0f;
    angles[0] = state->params->pitch;
    angles[1] = state->params->yaw;
    camera_angles_to_vector(distance, offset, angles);
    position = &state->position;
    sh3_offset4(position, &offset, out);
    (*out)[3] = 1.0f;
}

void camera_get_entry_view_look_at(Vec4 *out, float *state, const Actor_1ba1c0 *actor)
{
    extern unsigned camera_flags;
    Vec4 angles __attribute__((aligned(16)));
    Vec4 offset __attribute__((aligned(16)));
    float tilt, yaw, lo, hi, first, second;
    float zero;

    *state = zero = 0.0f;
    sh3_vu_origin(&angles);
    if (camera_flags & 0x200) {
        tilt = camera_player_state_head_pitch;
        if (!(tilt <= zero))
            tilt *= 0.5f;
        {
            float high, low;
            low = -0.5235988f;
            high = 0.43633232f;
            angles.x = sh3_fpu_clamp(tilt, low, high);
        }
    } else {
        angles.x = -0.16842426f;
    }

    tilt = camera_player_state_head_yaw;
    first = 0.3f * tilt;
    yaw = math_wrap_angle(actor->player_heading + first);
    if (game_data_get_section() == 8) {
        angles.y = actor->entry_view_heading;
    } else {
        lo = math_wrap_angle(actor->entry_view_heading - 0.2617994f);
        hi = math_wrap_angle(0.2617994f + actor->entry_view_heading);
        if (lo <= hi) {
            angles.y = sh3_fpu_clamp(yaw, lo, hi);
        } else if (!(yaw < lo) || yaw <= hi) {
            angles.y = yaw;
        } else {
            first = sh3_unary_abs(math_wrap_angle(yaw - lo));
            second = sh3_unary_abs(math_wrap_angle(yaw - hi));
            if (first < second)
                angles.y = lo;
            else
                angles.y = hi;
        }
    }
    camera_angles_to_vector(2000.0f, &offset, &angles);
    sh3_offset4(&actor->position, &offset, out);
    out->w = 1.0f;
}

void camera_get_view_button_look_at(Vec4 *out, Actor_1ba3c0 *actor, int kind)
{
    Vec4 direction __attribute__((aligned(16)));
    float height;
    float range, distance, adjustment, target, baseline;
    float angle, secondTilt;
    float bottom, top, heightSquare;
    float *flatRange;
    Focus *primary, *secondary;

    range = camera_view_button_look_distances[kind];
    height = -450.0f + actor->player_position.y;
    primary = actor->focus_enemy;
    if (primary || actor->focus_object) {
        float savedDistance;
        if (primary)
            savedDistance = distance = actor->focus_enemy_distance;
        else
            savedDistance = distance = actor->focus_object_distance;

        if (distance < 850.0f)
            adjustment = (-350.0f * distance) / 850.0f;
        else
            adjustment = -350.0f;
        distance += adjustment;
        target = distance;
        if (!(range <= target))
            range = target;
        if (range < 200.0f)
            range = 200.0f;

        player_get_ground_height(&height);
        baseline = -250.0f + actor->player_position.y;
        target = baseline + savedDistance / 2.0f;
        if (!(height <= target))
            height = target;

        primary = actor->focus_enemy;
        if (primary) {
            unsigned short id = primary->kind;
            if (id == 0x20a || id == 0x20b)
                height = -250.0f + actor->player_low_y;
            else if (id != 0x205)
                height = sh3_fpu_min(-500.0f + actor->player_low_y, primary->height);
        } else {
            secondary = actor->focus_object;
            if (secondary) {
                baseline = actor->player_low_y;
                top = -500.0f + baseline;
                bottom = -2500.0f + baseline;
                height = sh3_fpu_clamp(secondary->height, bottom, top);
            }
        }
    }

    target = actor->player_heading;
    angle = math_wrap_angle(target + camera_player_state_head_yaw);
    target = math_sin(angle);
    out->x = actor->player_position.x + range * target;
    out->y = height;
    target = math_cos(angle);
    adjustment = range * target;
    out->z = actor->player_position.z + adjustment;
    out->w = 1.0f;

    sh3_vu_sub4(&direction, out, &actor->position);
    angle = math_vector_heading(&direction);
    target = math_sin(angle);
    out->x = actor->player_position.x + range * target;
    target = math_cos(angle);
    adjustment = range * target;
    out->z = actor->player_position.z + adjustment;

    direction.x = actor->position.y - out->y;
    *(flatRange = &direction.z) = sh3_fpu_distance_xz(&actor->position.x, &out->x);
    angle = math_vector_heading(&direction);

    range *= range;
    target = height - camera_player_state_ground_height;
    heightSquare = target * target;
    range += heightSquare;
    range = sh3_unary_sqrt(range);
    target = math_sin(camera_player_state_head_pitch);
    direction.y = -range * target;
    out->y += direction.y;
    direction.x = actor->position.y - out->y;
    *flatRange = sh3_fpu_distance_xz(&actor->position.x, &out->x);
    secondTilt = math_vector_heading(&direction);
    out->y = height;
    secondTilt -= angle;
    distance = sh3_distance3(&actor->position.x, &out->x);
    target = math_sin(secondTilt);
    out->y = height + -distance * target;
    out->w = 1.0f;
}

void camera_offset_look_at(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2, float f12, float f13, float f14) {
    float ang = math_atan2_xy(arg1->z - arg2->z, arg1->x - arg2->x);
    float s = f12 * math_sin(ang) + f13 * math_sin(f14);
    float c = f12 * math_cos(ang) + f13 * math_cos(f14);
    arg0->x = arg1->x + s;
    arg0->z = arg1->z + c;
}

void camera_set_look_at_height(float *p,float *q,int n,float x) { if (n!=3) p[1]=x; else p[1]=q[110]; }

void camera_limit_look_up(Vec4 *point, const Vec4 *center)
{
    float angleLimit;
    float angle;
    float distance = camera_get_screen_distance();
    float width = camera_get_screen_height();
    distance = math_atan2_xy(distance, width / 2.0f);
    angleLimit = math_atan2_xy(6500.0f, -(-2500.0f - center->y));
    angleLimit -= distance;
    distance = sh3_fpu_distance_xz(&point->x, &center->x);
    angle = math_atan2_xy(distance, -(point->y - center->y));
    if (angle > angleLimit) {
        point->y = center->y - distance * math_sin(angleLimit) / math_cos(angleLimit);
    }
}

/* SH3_RODATA 0x003bf890 */
void camera_update_goal_position(Actor_1ba9f0 *actor, int kind, B *limits, unsigned flags, int mode, float unused6)
{
    extern unsigned camera_flags;
    extern void camera_update_height_zoom(Limits *volatile *, float);
    Vec4 delta __attribute__((aligned(16)));
    Vec4 target __attribute__((aligned(16)));
    Vec4 *position;
    int selector;
    int id;
    float elapsed, zero;

    switch (kind) {
    case 3:
        camera_get_close_position((Vector_1b7560 *)&target, (State_1bae40 *)actor, mode);
        break;
    case 2:
        camera_get_fixed_yaw_position((VectorView *)&target, (Camera_1baf10 *)actor);
        break;
    case 15:
        camera_get_entry_view_position((float *)&target, (Context_1bb1e0 *)actor);
        break;
    case 4:
        camera_get_corner_position((VectorView *)&target, (View_1bb4f0 *)actor);
        break;
    case 6:
    case 7:
        target.x = actor->region->x;
        target.y = actor->region->y;
        target.z = actor->region->z;
        target.w = 1.0f;
        break;
    case 8:
        camera_get_pivot_position((VectorView *)&target, (Region2 *)actor);
        break;
    case 9:
        camera_get_angled_position((float (*)[4])&target, (State_1bc290 *)actor);
        break;
    case 10:
        camera_get_rail_position((float *)&target, (Camera_1bc390 *)actor);
        break;
    case 14:
        id = game_data_get_section();
        switch (id) {
        case 5:
            camera_get_smb_fight_position(&target, actor);
            break;
        case 0x23:
            camera_get_area35_position(&target, actor);
            break;
        case 0x27:
            camera_get_area39_position(&target, actor);
            break;
        default:
            camera_get_chase_position((VectorView *)&target, (Region_1bbb60 *)actor, mode);
            break;
        }
        break;
    default:
        camera_get_chase_position((VectorView *)&target, (Region_1bbb60 *)actor, mode);
        break;
    }

    if (camera_flags & 0x10)
        sh3_copy_quad(&actor->goal_position, &target);

    /* The observed dispatcher only assigns the selector on supported modes. */
    switch (kind) {
    case 0: case 1: case 2: case 4: case 6: case 7:
    case 8: case 9: case 10: case 14: case 15:
        selector = 0;
        break;
    case 3:
        selector = 1;
        break;
    case 5: case 11: case 12: case 13:
    default:
        break;
    }

    switch (selector) {
    case 0: {
        float limit = camera_get_max_step((A *)actor, limits);
        camera_get_step_to_goal((float (*)[4])&delta, (float (*)[4])&target, (State_1bca50 *)actor, limit);
        if ((kind == 0 || kind == 4) && !(flags & 8))
            camera_keep_min_distance(limit, &delta, (Actor_1bcea0 *)actor, mode);
        if (kind != 15)
            camera_limit_height_step((float *)&delta, (State_1bcb70 *)actor);
        break;
    }
    case 1:
        camera_get_step_to_goal((float (*)[4])&delta, (float (*)[4])&target, (State_1bca50 *)actor, 500.0f);
        break;
    }
    actor->goal_move_heading = math_vector_heading(&delta);
    elapsed = frame_get_seconds();
    zero = 0.0f;
    position = &actor->goal_position;
    if (zero != elapsed || (camera_flags & 0x10)) {
        sh3_xyz_add(position, position, &delta);
        elapsed = frame_get_seconds();
        sh3_xyzscale_reciprocal(&delta, &actor->goal_velocity, elapsed);
        actor->goal_speed = sh3_length_xz(&actor->goal_velocity.x);
    } else {
        actor->goal_velocity.x = zero;
        actor->goal_velocity.z = zero;
        actor->goal_speed = zero;
    }
    camera_update_height_zoom(&actor->region, actor->goal_position.y - actor->player_low_y);
}

float camera_get_max_step(A *arg0, B *arg1) {
    float f = 8.0f * arg0->player_turn_speed;
    float d, sum;
    float minD;
    sum = 500.0f + arg0->player_speed;
    f = sh3_unary_abs(f);
    d = sum + f;
    if (map_is_area_12(0) != 0) {
        minD = 1980.0f;
    } else {
        minD = 1200.0f;
    }
    d = sh3_fpu_clamp(d, minD, arg1->maxDist);
    return d * frame_get_seconds();
}

void camera_get_close_position(Vector_1b7560 *out, const State_1bae40 *state, int unused3)
{
    if (state->flags & 8) {
        sh3_position_copy(out, &state->player_position);
        (*out)[1] = state->player_head_y;
    } else {
        float angle = math_wrap_angle(2.96705961227417f + state->player_heading);
        (*out)[1] = 50.0f + state->player_focus_point[1];
        (*out)[0] = state->player_focus_point[0] + 90.0f * math_sin(angle);
        (*out)[2] = state->player_focus_point[2] + 90.0f * math_cos(angle);
    }
}

void camera_get_fixed_yaw_position(VectorView *result, Camera_1baf10 *camera)
{
    extern unsigned camera_flags;
    VectorView angle;
    VectorView limits[2];
    VectorView local;
    float distanceX, distanceZ;
    float radius, push, center, scale, farLimit, nearLimit, distance;
    float *heading;

    if (camera_flags & 0x20) {
        camera->adjustment[0] = 0.0f;
        camera->adjustment[1] = 0.0f;
        camera->adjustment[2] = 0.0f;
        camera->adjustment[3] = 0.0f;
    }
    sh3_vu_origin(&angle);
    angle.axis[0] = camera->view->pitch;
    *(heading = &angle.axis[1]) = math_wrap_angle(camera->view->yaw + camera->adjustment[1]);
    limits[0].axis[0] = camera->bounds[0] + camera->adjustment[2];
    limits[0].axis[1] = camera->bounds[1] + camera->adjustment[2];
    limits[0].axis[2] = camera->bounds[2] + camera->adjustment[3];
    limits[0].axis[3] = camera->bounds[3] + camera->adjustment[3];
    camera_transform_to_region(&local, (VectorView *)&camera->toLocal, &camera->player_position);
    camera_get_distance_to_rect(&distanceX, &distanceZ, 0, local.axis[0], local.axis[2],
                 camera->bounds[0], camera->bounds[1], camera->bounds[2], camera->bounds[3]);
    distanceX = sh3_unary_abs(distanceX);
    distanceZ = sh3_unary_abs(distanceZ);
    radius = 1000.0f + sh3_fpu_max(distanceX, distanceZ) / 2.0f;
    scale = camera->view->radius_7c / 2000.0f;
    push = 350.0f * scale;
    farLimit = 3500.0f * scale;
    nearLimit = 750.0f * scale;
    distance = sh3_fpu_distance_xz(camera->player_position.axis, camera->position.axis);
    if (!(distance < farLimit))
        scale = 0.0f;
    else if (distance <= nearLimit)
        scale = push;
    else
        scale = sh3_product((distance - farLimit) / (nearLimit - farLimit), push);
    push = scale;

    center = camera->player_position.axis[0] + push * math_sin(camera->player_heading);
    result->axis[0] = center + radius * math_sin(3.1415927f + *heading);
    center = camera->player_position.axis[2] + push * math_cos(camera->player_heading);
    result->axis[2] = center + radius * math_cos(3.1415927f + *heading);
    result->axis[1] = camera->player_position.axis[1];
    camera->player_head_y += camera->view->offset;
    camera_transform_to_region(result, (VectorView *)&camera->toLocal, result);
    camera_clamp_to_region_rect(&result->axis[0], &result->axis[2], (Rect *)limits[0].axis);
    camera_transform_from_region(result, (VectorView *)&camera->toWorld, result);
}

void camera_get_entry_view_position(float *out, Context_1bb1e0 *context)
{
    View_1bb1e0 *view = &context->view;
    if (!view->entry_view_is_active)
        return;

    switch (view->entry_view_kind) {
    case 0:
    case 1:
    default: {
        float offset, fore, side;
        if (context->entry_view_is_requested || (view->entry_view_seconds == 0.0f && screen_fade_get_state(1))) {
            fore = -400.0f;
            side = 0.0f;
        } else {
            float angle = math_wrap_angle(context->player_heading - view->entry_view_heading);
            float turn = sh3_unary_abs(angle) - 0.7853982f;
            float clamped = sh3_fpu_max(0.0f, turn);
            float amplitude = 475.0f;
            float displacement = math_cos(3.1415927f * clamped / 2.3561945f);
            fore = 375.0f + -amplitude * displacement;
            amplitude = 425.0f;
            side = -amplitude * math_sin(context->player_heading - view->entry_view_heading);
        }
        offset = view->x + fore * math_sin(view->entry_view_heading);
        out[0] = offset + side * math_cos(view->entry_view_heading);
        offset = view->z + fore * math_cos(view->entry_view_heading);
        out[2] = offset + side * -math_sin(view->entry_view_heading);
        out[1] = view->y;
        break;
    }
    case 2:
        if (context->entry_view_is_requested || (0.0f == view->entry_view_seconds && screen_fade_get_state(1))) {
            float offset = view->x + -400.0f * math_sin(view->entry_view_heading);
            float wave = math_cos(view->entry_view_heading);
            float zero = sh3_fpr_bits(0);
            out[0] = offset + zero * wave;
            offset = view->z + -400.0f * math_cos(view->entry_view_heading);
            wave = -math_sin(view->entry_view_heading);
            zero = sh3_fpr_bits(0);
            out[2] = offset + zero * wave;
            out[1] = view->y;
            break;
        } else {
            float angle = math_wrap_angle(3.1415927f + view->entry_view_heading);
            out[0] = view->x + 150.0f * math_sin(angle);
            out[2] = view->z + 150.0f * math_cos(angle);
        }
        out[1] = view->y;
        break;
    case 3:
        camera_get_fixed_entry_position(out);
        break;
    }
}

void camera_get_corner_position(VectorView *out, View_1bb4f0 *view)
{
    extern unsigned int camera_flags;
    VectorView origin, extent;
    float offset, yaw, radius;
    float *originZ;

    yaw = math_wrap_angle(view->limits->offset);
    radius = view->limits->radius_7c;
    if (camera_flags & 0x20) {
        view->corner_extent.alignment = 0;
        sh3_vu_origin(&view->corner_origin);
        view->corner_extent.axis[0] = sh3_unary_abs(view->maxX - view->minX);
        view->corner_extent.axis[2] = sh3_unary_abs(view->maxZ - view->minZ);
        if (-3.1415927f <= yaw && yaw < -1.5707964f) {
            view->corner_origin.axis[0] = sh3_fpu_max(view->limits->first[0], view->limits->second[0]);
            view->corner_origin.axis[2] = sh3_fpu_max(view->limits->first[1], view->limits->second[1]);
        } else if (-1.5707964f <= yaw && yaw < 0.0f) {
            view->corner_origin.axis[0] = sh3_fpu_max(view->limits->first[0], view->limits->second[0]);
            view->corner_origin.axis[2] = sh3_fpu_min(view->limits->first[1], view->limits->second[1]);
        } else if (0.0f <= yaw && yaw < 1.5707964f) {
            view->corner_origin.axis[0] = sh3_fpu_min(view->limits->first[0], view->limits->second[0]);
            view->corner_origin.axis[2] = sh3_fpu_min(view->limits->first[1], view->limits->second[1]);
        } else {
            view->corner_origin.axis[0] = sh3_fpu_min(view->limits->first[0], view->limits->second[0]);
            view->corner_origin.axis[2] = sh3_fpu_max(view->limits->first[1], view->limits->second[1]);
        }
    }

    if (0.0f != view->limits->pitch && 0.0f != view->limits->yaw) {
        origin.axis[0] = view->limits->pitch;
        origin.axis[2] = view->limits->yaw;
    } else {
        sh3_copy_quad(&origin, &view->corner_origin);
    }
    sh3_copy_quad(&extent, &view->corner_extent);
    originZ = &origin.axis[2];
    offset = math_atan2_xy(view->player_position.axis[2] - *originZ,
                          view->player_position.axis[0] - origin.axis[0]) - yaw;
    offset *= 2.0f;

    if (-3.1415927f <= yaw && yaw < -1.5707964f) {
        if (!(offset <= 0.0f)) {
            out->axis[0] = (origin.axis[0] - extent.axis[0]) - radius * math_sin(offset);
            out->axis[2] = *originZ - extent.axis[2] * math_cos(offset);
        } else if (offset < 0.0f) {
            out->axis[0] = origin.axis[0] - extent.axis[0] * math_cos(offset);
            out->axis[2] = (*originZ - extent.axis[2]) - radius * -math_sin(offset);
        } else {
            out->axis[0] = origin.axis[0] - extent.axis[0];
            out->axis[2] = *originZ - extent.axis[2];
        }
    } else if (-1.5707964f <= yaw && yaw < 0.0f) {
        if (!(offset <= 0.0f)) {
            out->axis[0] = origin.axis[0] - extent.axis[0] * math_cos(offset);
            out->axis[2] = (*originZ + extent.axis[2]) + radius * math_sin(offset);
        } else if (offset < 0.0f) {
            out->axis[0] = (origin.axis[0] - extent.axis[0]) - radius * -math_sin(offset);
            out->axis[2] = *originZ + extent.axis[2] * math_cos(offset);
        } else {
            out->axis[0] = origin.axis[0] - extent.axis[0];
            out->axis[2] = *originZ + extent.axis[2];
        }
    } else if (0.0f < yaw && yaw < 1.5707964f) {
        if (!(offset <= 0.0f)) {
            out->axis[0] = (origin.axis[0] + extent.axis[0]) + radius * math_sin(offset);
            out->axis[2] = *originZ + extent.axis[2] * math_cos(offset);
        } else if (offset < 0.0f) {
            out->axis[0] = origin.axis[0] + extent.axis[0] * math_cos(offset);
            out->axis[2] = (*originZ + extent.axis[2]) + radius * -math_sin(offset);
        } else {
            out->axis[0] = origin.axis[0] + extent.axis[0];
            out->axis[2] = *originZ + extent.axis[2];
        }
    } else {
        if (!(offset <= 0.0f)) {
            out->axis[0] = origin.axis[0] + extent.axis[0] * math_cos(offset);
            out->axis[2] = (*originZ - extent.axis[2]) - radius * math_sin(offset);
        } else if (offset < 0.0f) {
            out->axis[0] = (origin.axis[0] + extent.axis[0]) + radius * -math_sin(offset);
            out->axis[2] = *originZ - extent.axis[2] * math_cos(offset);
        } else {
            out->axis[0] = origin.axis[0] + extent.axis[0];
            out->axis[2] = *originZ - extent.axis[2];
        }
    }
    out->axis[1] = view->eye_height;
}

static inline float clamp_turn(float high, float low, float turn)
{
    return sh3_fpu_clamp(turn, low, high);
}
/* Ease from one radius to another as distance moves from low to high. */
static inline float easeRadius(float distance, float low, float high, float near, float far)
{
    if (distance > high)
        return far;
    if (distance > low)
        return near + (far - near) * (distance - low) / (high - low);
    return near;
}
void camera_get_chase_position(VectorView *position, Region_1bbb60 *region, int mode)
{
    Constraint *constraint;
    VectorView local;
    float x, z;
    float center = 3.1415927f + region->player_heading;
    float delta = math_wrap_angle(region->goal_yaw - center);
    float radius, excess, distance, low, high;

    if (!(sh3_unary_abs(region->player_turn_speed) <= 0.34906584f)) {
        float high_turn, low_turn;
        delta = clamp_turn(high_turn = 0.209439516f, low_turn = -0.209439516f, delta);
    } else if (!(delta < 0.0f))
        delta = 0.209439516f;
    else
        delta = -0.209439516f;

    if ((unsigned char)option_get_control_type() == 1)
        region->goal_yaw = math_wrap_angle(center);
    else
        region->goal_yaw = math_wrap_angle(delta + center);
    radius = camera_chase_radii[mode];
    position->axis[0] = region->player_position.axis[0] + radius * math_sin(region->goal_yaw);
    position->axis[2] = region->player_position.axis[2] + radius * math_cos(region->goal_yaw);
    switch (region->constraint.bounds->height_mode) {
    case 0:
        position->axis[1] = region->eye_height + region->constraint.bounds->height_offset;
        break;
    case 1:
        position->axis[1] = region->eye_height;
        break;
    }
    position->axis[3] = 1.0f;
    if (region->constraint.high_enemy_count)
        position->axis[1] = camera_adjust_region_height((Region2 *)region, position->axis[1]);
    x = 0.0f;
    z = 0.0f;
    constraint = &region->constraint;
    excess = sh3_fpu_max(sh3_unary_abs(region->actor_height - region->player_position.axis[1]) - 750.0f, 0.0f);
    position->axis[1] = sh3_fpu_clamp(position->axis[1], constraint->bounds->low,
                                     constraint->bounds->high);
    camera_transform_to_region(&local, (VectorView *)&constraint->to_local, &region->player_position);
    x = local.axis[0];
    z = local.axis[2];
    camera_clamp_to_region_rect(&x, &z, (Rect *)constraint->rect);
    sh3_vu_origin(&local);
    local.axis[0] = x;
    local.axis[2] = z;
    camera_transform_from_region(&local, (VectorView *)&constraint->to_world, &local);
    x = local.axis[0];
    z = local.axis[2];
    distance = math_length_xyz(x - region->player_position.axis[0], excess, z - region->player_position.axis[2]);
    low = camera_chase_ease_start_distances[mode];
    high = camera_chase_ease_end_distances[mode];
    radius = easeRadius(distance, low, high, radius, 200.0f);

    position->axis[0] = region->player_position.axis[0] + radius * math_sin(region->goal_yaw);
    position->axis[2] = region->player_position.axis[2] + radius * math_cos(region->goal_yaw);
    camera_transform_to_region(&local, (VectorView *)&constraint->to_local, position);
    camera_clamp_to_region_rect(&local.axis[0], &local.axis[2], (Rect *)constraint->rect);
    camera_transform_from_region(&local, (VectorView *)&constraint->to_world, &local);
    position->axis[0] = local.axis[0];
    position->axis[2] = local.axis[2];
}

void camera_get_pivot_position(VectorView *output, Region2 *camera)
{
    extern unsigned int camera_flags;
    int nonnegative;
    VectorView origin, to_target, to_look;
    Bounds2 *bounds;
    float *origin_z = &origin.axis[2];
    float radius, heading, look_heading, turn;

    bounds = camera->bounds;
    origin.axis[0] = bounds->x;
    origin.axis[1] = bounds->height;
    *origin_z = bounds->z;
    origin.axis[3] = 0.0f;

    radius = sh3_unary_abs(bounds->edge_x - bounds->x);
    sh3_direction3(&origin, &camera->player_position, &to_target);
    heading = math_atan2_xy(to_target.axis[2], to_target.axis[0]);
    sh3_direction3(&origin, &camera->position, &to_look);
    look_heading = math_atan2_xy(to_look.axis[2], to_look.axis[0]);
    turn = math_wrap_angle(look_heading - heading);
    nonnegative = 0;
    if (!(turn < 0.0f))
        nonnegative = 1;
    {
        float next_radius;
        if (!(sh3_unary_abs(turn) < 0.17453294f))
            next_radius = radius;
        else if (!(sh3_length_xz(to_target.axis) < radius))
            next_radius = radius - bounds->radius_step;
        else
            next_radius = radius + bounds->radius_step;
        radius = next_radius;
    }

    if (camera_flags & 0x200) {
        float relative = math_wrap_angle(heading - (1.5707964f + camera->player_heading));

        if (nonnegative) {
            if (!(sh3_unary_abs(relative) < 2.0943952f))
                heading = math_wrap_angle(heading - bounds->heading_step);
            else
                heading = math_wrap_angle(heading + bounds->heading_step);
        } else {
            if (sh3_unary_abs(relative) <= 1.0471976f)
                heading = math_wrap_angle(heading + bounds->heading_step);
            else
                heading = math_wrap_angle(heading - bounds->heading_step);
        }
    } else {
        if (nonnegative)
            heading = math_wrap_angle(heading + bounds->heading_step);
        else
            heading = math_wrap_angle(heading - bounds->heading_step);
    }

    if ((game_data_get_section() & 0xff) == 0x21) {
        if (map_get_room() == 0xd3 && !(heading <= bounds->min_heading) &&
            heading < bounds->max_heading) {
            if (camera->player_position.axis[0] > 20250.0f)
                heading = bounds->max_heading;
            else
                heading = bounds->min_heading;
        }
    }
    turn = math_wrap_angle(heading - look_heading);
    {
        float upper, lower;

        lower = -0.34906587f;
        upper = 0.34906587f;
        turn = sh3_fpu_max(turn, lower);
        turn = sh3_fpu_min(turn, upper);
    }
    heading = math_wrap_angle(look_heading + turn);

    output->axis[0] = origin.axis[0] + radius * math_sin(heading);
    output->axis[1] = camera->height_source.axis[1];
    output->axis[2] = *origin_z + radius * math_cos(heading);
    output->axis[3] = 1.0f;
    if (camera->high_enemy_count)
        output->axis[1] = camera_adjust_region_height(camera, output->axis[1]);
}

static inline float clamp_component(float high, float value, float low)
{
    return sh3_fpu_clamp(value, low, high);
}
void camera_get_angled_position(Vector_1b7560 *out, const State_1bc290 *state)
{
    Vector_1b7560 angles;
    Vector_1b7560 displacement;
    Vector_1b7560 reference;
    CameraParams_1bc290 *params = state->params;
    float distance = params->distance;
    float x, z;
    float low, high;

    sh3_copy_quad(&reference, &state->player_position);
    reference[1] += params->elevation;
    sh3_vu_origin(&angles);
    angles[0] = -params->pitch;
    angles[1] = math_wrap_angle(3.1415927410125732f + params->yaw);
    camera_angles_to_vector(distance, displacement, angles);
    sh3_offset4(&reference, &displacement, out);
    (*out)[3] = 1.0f;

    (*out)[0] = sh3_fpu_clamp((*out)[0], params->low_x, params->high_x);
    (*out)[2] = sh3_fpu_clamp((*out)[2], params->low_z, params->high_z);
}

/* Decide whether the camera follows the character's heading. */
static inline int headingLocked(Camera_1bc390 *cam, Bounds_1bc390 *b)
{
    extern unsigned camera_flags;
    if ((camera_flags & 0x1c) == 0x1c)
        return 1;
    if (camera_flags & 0x200) {
        switch (b->axis) {
        case 0:
        default:
            if (cam->targetZ <= cam->z && sh3_unary_abs(cam->player_heading) <= 0.7853982f) {
                camera_flags |= 0x1c;
                return 1;
            }
            if (cam->targetZ > cam->z && sh3_unary_abs(cam->player_heading) >= 2.3561945f) {
                camera_flags |= 0x1c;
                return 1;
            }
            return 0;
        case 1:
            if (cam->targetX <= cam->x && cam->player_heading >= 0.7853982f && cam->player_heading <= 2.3561945f) {
                camera_flags |= 0x1c;
                return 1;
            }
            if (cam->targetX > cam->x && cam->player_heading <= -0.7853982f && cam->player_heading >= -2.3561945f) {
                camera_flags |= 0x1c;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
static inline float sideZ(Camera_1bc390 *cam, int fixed)
{
    if (fixed) {
        if (cam->player_heading >= 1.5707964f || cam->player_heading <= -1.5707964f)
            return 1.0f;
        return -1.0f;
    }
    if (cam->targetZ <= cam->z)
        return 1.0f;
    return -1.0f;
}
static inline float sideX(Camera_1bc390 *cam, int fixed)
{
    if (fixed) {
        if (cam->player_heading <= 0.0f)
            return 1.0f;
        return -1.0f;
    }
    if (cam->targetX <= cam->x)
        return 1.0f;
    return -1.0f;
}
void camera_get_rail_position(float *out, Camera_1bc390 *cam)
{
    Bounds_1bc390 *b = cam->bounds;
    int fixed = headingLocked(cam, b);
    float sign;

    if (b->axis != 1) {
        out[0] = b->left;
        out[3] = 1.0f;
        sign = sideZ(cam, fixed);
        if (sign >= 0.0f) {
            out[2] = cam->targetZ + b->radius * math_cos(b->angle);
            out[1] = cam->player_head_y + b->radius * math_sin(b->angle);
        } else {
            out[2] = cam->targetZ - b->otherRadius * math_cos(b->otherAngle);
            out[1] = cam->player_head_y + b->otherRadius * math_sin(b->otherAngle);
        }
        out[2] = sh3_fpu_clamp(out[2], b->back, b->front);
    } else {
        out[2] = b->front;
        out[3] = 1.0f;
        sign = sideX(cam, fixed);
        if (sign >= 0.0f) {
            out[0] = cam->targetX + b->radius * math_cos(b->angle);
            out[1] = cam->player_head_y + b->radius * math_sin(b->angle);
        } else {
            out[0] = cam->targetX - b->otherRadius * math_cos(b->otherAngle);
            out[1] = cam->player_head_y + b->otherRadius * math_sin(b->otherAngle);
        }
        out[0] = sh3_fpu_clamp(out[0], b->left, b->right);
    }
    out[1] = sh3_fpu_clamp(out[1], b->bottom, b->top);
}

float camera_adjust_region_height(Region2 *region,float value)
{
    float fVar1;
    float fVar2;

    if (!(region->bounds->height - region->bounds->low <= 1290.0f)) {
        fVar2 = region->bounds->low;
        fVar1 = region->high_enemy_nearest_distance;
        if (fVar1 < 750.0f) {
            region->height_is_forced = 1;
            region->forced_height = fVar2;
            value = fVar2;
        }
        else if (fVar1 < 1750.0f) {
            value = fVar2 + ((fVar1 - 750.0f) / 1000.0f) * (value - fVar2);
            region->height_is_forced = 1;
            region->forced_height = value;
        }
    }
    return value;
}

static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
void camera_clamp_to_region_rect(float *px, float *py, const Rect *r)
{
    float x, y, pad;
    float x0, x1, y0, y1;

    x = *px;
    y = *py;
    pad = camera_get_wall_margin();
    x0 = r->x0 + pad;
    x1 = r->x1 - pad;
    y0 = r->y0 + pad;
    y1 = r->y1 - pad;
    if (!(x0 <= x1))
        x0 = x1 = (x0 + x1) / 2.0f;
    if (!(y0 <= y1))
        y0 = y1 = (y0 + y1) / 2.0f;
    x = clamp(x, x0, x1);
    y = clamp(y, y0, y1);
    *px = x;
    *py = y;
}

void camera_get_step_to_goal(Vector_1b7560 *out, const Vector_1b7560 *target, const State_1bca50 *state, float limit)
{
    extern unsigned int camera_flags;
    Vector_1b7560 delta;
    Vector_1b7560 direction;
    const Vector_1b7560 *base = &state->goal_position;
    float length;
    float angle;
    float zero;

    sh3_xyz_sub(&delta, target, base);
    length = sh3_length_xz(delta);
    angle = math_vector_heading(&delta);
    if (length < limit) {
        sh3_position_copy(out, &delta);
    } else {
        math_heading_to_vector(&direction, angle);
        sh3_vu_scale3(out, &direction, limit);
    }
    zero = 0.0f;
    if (zero == frame_get_seconds() && !(camera_flags & 0x10))
        (*out)[1] = zero;
    else
        (*out)[1] = (*target)[1] - state->goal_position[1];
}

/* SH3_RODATA 0x003bf8d0 */
void camera_limit_height_step(float *motion, State_1bcb70 *state)
{
    extern float camera_get_region_center_ratio(Data, RegionCenter, const float *);
    RegionConfig *cfg = state->current_region.fields_0.config;
    float distance = sh3_fpu_distance_xz(state->player_position, state->goal_position);
    float weight, minimum, maximum, middle, extent, base;

    if (cfg->mode == 4 || cfg->mode == 5) {
        if (cfg->shape != 4) {
            weight = camera_get_region_progress(state->current_region, state->player_position, state->goal_position);
        } else {
            weight = camera_get_region_center_ratio(state->current_region, state->center, state->player_position);
            if (cfg->angle < -3.1415927f || !(cfg->angle < 3.1415927f))
                weight = 1.0f - weight;
        }
    } else {
        float limited = sh3_fpu_clamp(distance, 600.0f, 3500.0f);
        float remaining = 3500.0f - limited;
        weight = 0.0003448275862f;
        weight = remaining * weight;
    }
    weight = sh3_fpu_clamp(weight, 0.0f, 1.0f);

    switch (state->current_region.fields_0.config->mode) {
    default:
    case 0:
        if (state->height_is_forced) {
            maximum = minimum = state->forced_height;
        } else {
            extent = minimum = 0.0f;
            extent = sh3_fpu_max(extent, (distance - 150.0f) / 4.0f);
            base = -250.0f + state->player_head_y;
            maximum = base + extent;
            minimum = base - extent;
        }
        break;
    case 1:
        maximum = minimum = cfg->minimum * (1.0f - weight) + cfg->maximum * weight;
        break;
    case 2:
        maximum = minimum = cfg->maximum * (1.0f - weight) + cfg->minimum * weight;
        break;
    case 3:
        minimum = cfg->maximum;
        maximum = cfg->minimum;
        break;
    case 4:
        extent = map_is_area_12(0) ? -250.0f : 0.0f;
        base = state->eye_height;
        if (state->current_region.fields_0.config->shape == 0) {
            float delta = state->current_region.fields_0.config->yOffset;
            extent += delta;
            base += delta;
        }
        middle = extent + (cfg->minimum + state->player_position[1]);
        minimum = maximum = (1.0f - weight) * middle + base * weight;
        break;
    case 5:
        extent = map_is_area_12(0) ? -250.0f : 0.0f;
        base = state->eye_height;
        if (state->current_region.fields_0.config->shape == 0) {
            float delta = state->current_region.fields_0.config->yOffset;
            extent += delta;
            base += delta;
        }
        middle = extent + (cfg->maximum + state->player_position[1]);
        maximum = minimum = (1.0f - weight) * middle + base * weight;
        break;
    }
    base = state->goal_position[1];
    motion[1] = sh3_fpu_clamp(base + motion[1], minimum, maximum) - base;
}

void camera_keep_min_distance(float maxLength, Vec4 *out, Actor_1bcea0 *actor, int kind)
{
    extern Region_1bcea0 camera_default_region;
    extern void math_heading_to_vector(float, Vec4 *);
    Vec4 origin __attribute__((aligned(16)));
    Vec4 limited __attribute__((aligned(16)));
    Vec4 next __attribute__((aligned(16)));
    Vec4 axis __attribute__((aligned(16)));
    Vec4 local __attribute__((aligned(16)));
    float angle;
    Region_1bcea0 *region;
    float range, capped, radius;
    float minX, maxX, minZ, maxZ;
    RegionInfo *info;
    Vec4 *result, *base;

    sh3_xyz_add(&origin, out, &actor->goal_position);
    origin.w = 1.0f;
    origin.y = 0.0f;
    range = camera_get_distance_shortfall(&angle, &actor->min_player_distance, (Vec4 *)&origin, (Vec4 *)&actor->player_position, kind, actor->player_heading);
    if (range <= 0.0f)
        return;

    capped = range > 250.0f ? 250.0f : range;
    sh3_zero_quad(&axis);
    math_heading_to_vector(angle, &axis);
    sh3_vu_scale3(result = &limited, &axis, capped);
    sh3_xyz_add(result, &origin, result);

    info = actor->region.info;
    if (!(info->flags & 0x80))
        region = &actor->region;
    else {
        float clearance = camera_find_nearest_region((Region_1b98b0 **)&region, 0, info->queryId, (float *)&origin, (Context_1b98b0 *)actor, 1);
        if (region == 0)
            region = &camera_default_region;
        else if (!(clearance <= 0.0f))
            region = &actor->region;
    }

    sh3_vu_scale3(result = &next, &axis, range);
    sh3_xyz_add(result, base = &origin, result);
    radius = camera_get_wall_margin();
    minX = region->minX + radius;
    maxX = region->maxX - radius;
    minZ = region->minZ + radius;
    maxZ = region->maxZ - radius;
    if (!(minX <= maxX))
        minX = maxX = (minX + maxX) / 2.0f;
    if (!(minZ <= maxZ))
        minZ = maxZ = (minZ + maxZ) / 2.0f;

    camera_transform_to_region((VectorView *)&local, (VectorView *)&region->inverse, (VectorView *)&next);
    local.x = local.x < minX ? minX : (local.x > maxX ? maxX : local.x);
    local.z = local.z < minZ ? minZ : (local.z > maxZ ? maxZ : local.z);
    camera_transform_from_region((VectorView *)&next, (VectorView *)&region->forward, (VectorView *)&local);
    out->x = next.x - actor->goal_position.x;
    out->z = next.z - actor->goal_position.z;
    if (!(sh3_length_xz(&out->x) <= maxLength)) {
        math_heading_to_vector(math_vector_heading(out), &axis);
        sh3_vu_scale3(out, &axis, maxLength);
    }
}

float camera_get_distance_shortfall(float *heading, float *range, const Vec4 *subject,
                  const Vec4 *observer, int kind, float previousAngle)
{
    float x;
    float z;
    float angle;
    float turn;
    float limit;
    float distance;
    float projected;

    z = subject->z - observer->z;
    x = subject->x - observer->x;
    angle = math_atan2_xy(z, x);
    turn = math_wrap_angle(angle - previousAngle);
    if (turn < 0.0f)
        turn *= -1.0f;

    limit = camera_min_distance_scales[kind];
    projected = 500.0f * math_interpolate_table(camera_min_distance_by_turn_table, 9, (int)(4096.0f * turn), 0, 0x3243);
    projected /= 4096.0f;
    limit *= projected;
    if (*range != -1.0f) {
        float step = -250.0f * frame_get_seconds();
        float current = *range;
        float change = limit - current;
        if (change < step)
            change = step;
        limit = current + change;
    }
    *range = limit;

    distance = sh3_fpu_distance_xz(&subject->x, &observer->x);
    if (distance < limit)
        distance = limit - distance;
    else
        distance = 0.0f;
    *heading = angle;
    return distance;
}

static inline float clamp_float(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}
void camera_select_speeds(float **direct, float **ambient, Lighting *obj, float blend, float boost)
{
    extern float camera_look_at_speeds;
    extern float camera_look_at_yaw_acceleration;
    extern float camera_look_at_pitch_max_speed;
    extern float camera_look_at_yaw_max_speed;
    extern float camera_goal_speeds;
    extern float camera_goal_vertical_acceleration;
    extern float camera_goal_horizontal_max_speed;
    extern float camera_goal_vertical_max_speed;
    if (obj->flags & 2) {
        *direct = obj->forced_look_at_speeds;
    } else {
        float *base;
        float x, y, z, w;
        float lift;
        if (map_is_area_12(0))
            base = camera_look_at_area_12_speeds;
        else
            base = camera_look_at_normal_speeds;
        x = camera_look_at_close_speeds;
        y = camera_close_yaw_acceleration;
        z = camera_close_pitch_max_speed;
        w = camera_close_yaw_max_speed;
        camera_look_at_speeds = base[0] + blend * (x - base[0]);
        camera_look_at_yaw_acceleration = base[1] + blend * (y - base[1]);
        camera_look_at_pitch_max_speed = base[2] + blend * (z - base[2]);
        camera_look_at_yaw_max_speed = base[3] + blend * (w - base[3]);
        if (!(scene_get_zoom() <= 1.1f)) {
            float scale = 1.0f - 0.3f * scene_get_zoom();
            float high, low;
            low = 0.1f;
            high = 0.9f;
            scale = sh3_fpu_clamp(scale, low, high);
            x = camera_look_at_speeds * scale;
            y = camera_look_at_yaw_acceleration * scale;
            z = camera_look_at_pitch_max_speed * scale;
            w = camera_look_at_yaw_max_speed * scale;
            camera_look_at_speeds = x;
            camera_look_at_yaw_acceleration = y;
            camera_look_at_pitch_max_speed = z;
            camera_look_at_yaw_max_speed = w;
        } else if (!map_is_area_12(0)) {
            float divisor = 2.0f;
            x = camera_look_at_speeds;
            y = camera_look_at_yaw_acceleration;
            z = camera_look_at_pitch_max_speed;
            w = camera_look_at_yaw_max_speed;
            camera_look_at_speeds = x + base[0] * boost / divisor;
            camera_look_at_yaw_acceleration = y + base[1] * boost / divisor;
            camera_look_at_pitch_max_speed = z + base[2] * boost / divisor;
            camera_look_at_yaw_max_speed = w + base[3] * boost / divisor;
        }
        lift = clamp_float(obj->player_speed, 0.0f, 2.0f);
        camera_look_at_yaw_acceleration += lift;
        *direct = &camera_look_at_speeds;
    }
    if (obj->flags & 1) {
        *ambient = obj->forced_goal_speeds;
    } else {
        float *base;
        float scale;
        if (map_is_area_12(0)) {
            base = camera_goal_area_12_speeds;
            scale = 1.0f;
        } else {
            base = camera_goal_normal_speeds;
            scale = 1.0f + boost;
        }
        camera_goal_speeds = base[0] * scale;
        camera_goal_vertical_acceleration = base[1] * scale;
        camera_goal_horizontal_max_speed = base[2] * scale;
        camera_goal_vertical_max_speed = base[3] * scale;
        *ambient = &camera_goal_speeds;
    }
}

void camera_follow_goal_position(State_1bd730 *state, const float *control)
{
    if (state->flags & 4) {
        float tz = state->goal_position.f.z;
        float cz = state->position.f.z;
        float tx = state->goal_position.f.x;
        float cx = state->position.f.x;
        state->move_heading = math_atan2_xy(tz - cz, tx - cx);
        sh3_copy_quad(&state->position, &state->goal_position);
        sh3_zero_quad(&state->velocity);
    } else {
        float response = 0.4f * control[0];
        float y_rate = control[1];
        Vector current;
        Vector target;
        float seconds;
        const void *velocity, *base;
        void *position;

        sh3_copy_quad(&current, &state->position);
        sh3_copy_quad(&target, &state->goal_position);
        current.f.x /= 500.0f;
        current.f.z /= 500.0f;
        target.f.x /= 500.0f;
        target.f.z /= 500.0f;
        camera_steer_velocity(&state->velocity, &current, &target, 0.1f,
                     control[0], control[2], response, 6000.0f);
        state->velocity.f.y = camera_step_velocity(state->velocity.f.y,
                                         state->position.f.y / 500.0f,
                                         state->goal_position.f.y / 500.0f,
                                         control[1], control[3], y_rate);
        state->move_heading = math_vector_heading(&state->velocity);
        seconds = frame_get_seconds();
        /* Untyped pointers, velocity first: the order only fixes which
           address register each one receives. */
        velocity = &state->velocity;
        position = &state->position;
        base = position;
        sh3_xyz_scale_add(position, velocity, base, seconds);
    }
}

void camera_update_rotation(Limits2 *state, int mode, int source, int adjust)
{
    extern unsigned camera_flags;
    VectorView angles, position, basis[4], first, second;

    camera_get_base_angles(&position, source, state);
    if (position.axis[0] != state->base_angles.axis[0]
        || position.axis[1] != state->base_angles.axis[1]
        || position.axis[2] != state->base_angles.axis[2])
        camera_rebase_angle_offset((Actor_1bddb0 *)state, (Vec4 *)&position);

    sh3_vu_identity4(basis);
    camera_rotate_matrix_by_angles(&state->base_angles, basis);
    sh3_rot_transpose(basis, basis);

    camera_get_look_at_angles((float *)&angles, (float (*)[4][4])basis, (State_1bdf30 *)state);
    if (adjust) {
        float scale;
        if (source == 0)
            scale = camera_framing_height_shift;
        else
            scale = state->descriptor->scale;
        camera_get_framing_angles((float *)&first, (float *)&second, (float (*)[4][4])basis, (float (*)[4])&state->position,
            (float (*)[4])&state->player_position, state->player_low_y + scale, state->player_head_y);
        camera_clamp_to_framing_angles((Angles *)&angles, (Angles *)&first, (Angles *)&second, state);
    }
    if (state->flags & 8) {
        sh3_copy_quad(&state->angle_offset, &angles);
        sh3_zero_quad(&state->angle_velocity);
    } else {
        camera_smooth_rotation(&state->angle_offset, &state->angle_velocity, &angles, mode);
    }
    if ((camera_flags & 3) == 0)
        camera_clamp_yaw_to_region((float *)&state->angle_offset, state->descriptor);
    camera_compose_pose((float (*)[4][4])&state->angles, (float (*)[4][4])&state->result1, (float (*)[4])&position, (float (*)[4])&state->angle_offset, (float (*)[4])&state->position);
    state->angle_offset.axis[0] = math_wrap_angle(state->angle_offset.axis[0]);
    state->angle_offset.axis[1] = math_wrap_angle(state->angle_offset.axis[1]);
    state->angle_offset.axis[2] = math_wrap_angle(state->angle_offset.axis[2]);
}

void camera_rebase_angle_offset(Actor_1bddb0 *actor, const Vec4 *rotation)
{
    Matrix_1bcea0 previous, input, inverse, delta, current;
    Matrix_1bcea0 *previousMatrix;

    sh3_vu_identity4(&delta);
    sh3_vu_identity4(previousMatrix = &previous);
    sh3_vu_identity4(&input);
    sh3_vu_identity4(&current);

    camera_rotate_matrix_by_angles(&actor->base_angles, previousMatrix);
    camera_rotate_matrix_by_angles(rotation, &input);
    sh3_rot_transpose(&input, &inverse);
    camera_rotate_matrix_by_angles(&actor->angle_offset, &current);
    math_matrix_multiply(&delta, &inverse, &previous);
    math_matrix_multiply(&current, &delta, &current);
    camera_matrix_to_angles(&actor->angle_offset, &current);
    sh3_transfer_quad(rotation, &actor->base_angles);
}

void camera_get_look_at_angles(float *angles, const Matrix_1bdf30 *basis, const State_1bdf30 *state)
{
    Vector_1b7560 direction;
    const Vector_1b7560 *target = &state->look_at;
    const Vector_1b7560 *position;
    Vector_1b7560 *delta;

    position = &state->position;
    sh3_displacement3(delta = &direction, position, target);
    sh3_geo_transform_basis(delta, basis, delta);
    camera_vector_to_angles(angles, *delta);
    angles[2] = state->roll;
}

void camera_get_framing_angles(float *first, float *second, const Matrix_1bdf30 *basis,
                  const Vector_1b7560 *origin, const Vector_1b7560 *target,
                  float height_first, float height_second)
{
    Vector_1b7560 delta;
    float *height;
    sh3_xyz_sub(&delta, target, origin);
    height = &delta[1];
    *height = height_first - (*origin)[1];
    sh3_geo_transform_basis(&delta, basis, &delta);
    camera_vector_to_angles(first, delta);

    sh3_xyz_sub(&delta, target, origin);
    *height = height_second - (*origin)[1];
    sh3_geo_transform_basis(&delta, basis, &delta);
    camera_vector_to_angles(second, delta);
}

static inline float limit_delta(float high, float low, float delta)
{
    return sh3_fpu_clamp(delta, low, high);
}
void camera_clamp_to_framing_angles(Angles *angles, const Angles *lower, const Angles *target, const Limits2 *limits)
{
    float dy = math_wrap_angle(target->y - angles->y);
    float left = math_wrap_angle(lower->x - angles->x);
    float right = math_wrap_angle(target->x - angles->x);
    float yLimit = limits->half_view_angle_horizontal;
    float xLimit;
    float dx, remaining, high, low;
    if (dy > yLimit)
        dy = math_wrap_angle(dy - yLimit);
    else if (dy < -yLimit)
        dy = math_wrap_angle(dy + yLimit);
    else
        dy = 0.0f;
    xLimit = limits->half_view_angle_vertical;
    dx = left < -xLimit ? left + xLimit : 0.0f;
    remaining = right - dx;
    if (remaining > xLimit)
        dx += remaining - xLimit;
    dx = limit_delta(high = 0.5235988f, low = -0.5235988f, dx);
    angles->y += dy;
    angles->x += dx;
}

static inline float shake(float magnitude, float phase_b, float phase_a)
{
    return camera_shake_wave(magnitude, phase_a, phase_b);
}
void camera_compose_pose(Matrix_1bdf30 *out, Matrix_1bdf30 *combined, Vector_1b7560 *angles,
                  const Vector_1b7560 *other_angles, const Vector_1b7560 *position)
{
    extern float camera_shake_wave_time;
    extern void camera_rotate_matrix_by_angles(const float *, Matrix_1bdf30 *);
    extern void camera_matrix_to_angles(Matrix_1bdf30 *, const Matrix_1bdf30 *);
    Matrix_1bdf30 first;
    Matrix_1bdf30 second;
    float phase_a, phase_b, magnitude;
    sh3_vu_identity4(&first);
    sh3_vu_identity4(&second);
    if (camera_shake_strength != 0) {
        camera_shake_wave_time += 30.0f * frame_get_seconds();
        (*angles)[0] += (float)camera_shake_strength * shake(magnitude = 0.0026179938577115536f,
                                                phase_b = 1.0471975803375244f,
                                                phase_a = 1.832595705986023f);
        (*angles)[1] += (float)camera_shake_strength * camera_shake_wave(0.001636246219277382f,
                                                        0.5235987901687622f,
                                                        -1.0471975803375244f);
    }
    camera_rotate_matrix_by_angles(*angles, &first);
    camera_rotate_matrix_by_angles(*other_angles, &second);
    math_matrix_multiply(combined, &first, &second);
    sh3_vu_origin(&(*combined)[3]);
    sh3_position_copy(&(*combined)[3], position);
    camera_matrix_to_angles(out, combined);
}

/* Signature and global addresses provisional. */  void camera_set_shake_level(int x) { *(int *)0x1e72150 = x; }

static inline float shake_1be4c0(float phaseA, float phaseB, float magnitude)
{
    return camera_shake_wave(magnitude, phaseA, phaseB);
}
void camera_apply_pose_with_sway(Camera_1be4c0 *camera, int mode)
{
    extern float camera_shake_wave_time;
    extern void camera_rotate_matrix_by_angles(const Vector_1b7560 *, Matrix_1bdf30 *);
    extern void camera_set_pose_matrix(int, const Matrix_1bdf30 *);
    Matrix_1bdf30 result, wobble;
    Vector_1b7560 angles;

    if (mode != 3) {
        camera_set_pose_matrix(0, &camera->pose);
        return;
    }
    camera_shake_wave_time += frame_get_seconds();
    angles[0] = camera_shake_wave(0.0034906585f, 2.443461f, 1.3962634f);
    angles[1] = camera_shake_wave(0.0021816615f, 0.6981317f, -1.3962634f);
    angles[3] = 1.0f;
    angles[2] = 0.0f;
    sh3_vu_identity4(&wobble);
    camera_rotate_matrix_by_angles(&angles, &wobble);
    wobble[0][0] += camera_shake_wave(0.004f, -0.34906584f, 3.1415927f);
    wobble[1][0] += camera_shake_wave(0.004f, -2.0943952f, -1.3962634f);
    wobble[2][0] += camera_shake_wave(0.004f, -2.0943952f, 1.3962634f);
    wobble[0][1] += camera_shake_wave(0.004f, 2.443461f, 2.443461f);
    wobble[1][1] += camera_shake_wave(0.004f, 3.1415927f, 0.6981317f);
    {
        float magnitude, phaseA, phaseB;
        wobble[2][1] += shake_1be4c0(phaseA = -1.2217305f, phaseB = -2.2689281f, magnitude = 0.004f);
    }
    math_matrix_multiply(&result, &camera->pose, &wobble);
    sh3_position_copy(&result[3], &camera->pose[3]);
    camera_set_pose_matrix(0, &result);
}

float camera_shake_wave(float scale, float first, float second)
{
    extern float camera_shake_wave_time;
    first = math_wrap_angle(first * camera_shake_wave_time);
    second = math_wrap_angle(second * camera_shake_wave_time);
    first = math_cos(first);
    second = math_cos(second);
    first = (first + second) / 2.0f;
    first *= scale;
    return first;
}

/* Signed distance from (x, z) to a rectangle, negative inside. Writes the push-back per axis
 * when the point is outside on that axis, or zero. Names are inferred. */
float camera_get_distance_to_rect(float *offsetX, float *offsetZ, int signedDistance,
                   float x, float z, float minX, float maxX, float minZ, float maxZ)
{
    float distanceX, distanceZ;

    if (x > maxX) {
        distanceX = maxX - x;
        *offsetX = distanceX;
        distanceX = -distanceX;
    } else if (x < minX) {
        distanceX = minX - x;
        *offsetX = distanceX;
    } else {
        *offsetX = 0.0f;
        if (!(x < (maxX + minX) / 2.0f))
            distanceX = x - maxX;
        else
            distanceX = minX - x;
    }

    if (z > maxZ) {
        distanceZ = maxZ - z;
        *offsetZ = distanceZ;
        distanceZ = -distanceZ;
    } else if (z < minZ) {
        distanceZ = minZ - z;
        *offsetZ = distanceZ;
    } else {
        *offsetZ = 0.0f;
        if (!(z < (maxZ + minZ) / 2.0f))
            distanceZ = z - maxZ;
        else
            distanceZ = minZ - z;
    }

    if (distanceX >= 0.0f) {
        if (distanceZ >= 0.0f)
            distanceX += distanceZ;
    } else if (distanceZ >= 0.0f) {
        distanceX = distanceZ;
    } else {
        distanceX = sh3_fpu_max(distanceX, distanceZ);
    }
    return signedDistance || distanceX >= 0.0f ? distanceX : 0.0f;
}

void camera_start_zoom(int frames, float target) {
    if (target == 0.0f) {
        camera_zoom_goal_distance = 448.0f;
    } else {
        camera_zoom_goal_distance = target;
    }
    camera_zoom_start_distance = camera_get_screen_distance();
    if (camera_flags_alt & 0x40) {
        camera_flags_alt &= ~0x40;
        frames = 1;
    }
    if (frames < 2) {
        camera_zoom_mode = 2;
    } else {
        camera_zoom_step_alt = (camera_zoom_goal_distance - camera_zoom_start_distance) / (float)frames;
        camera_zoom_mode = 1;
    }
}

void camera_update_zoom(Camera_1be9e0 *camera)
{
    int mode = camera_zoom_mode;
    float angle, limit, origin, step, x, z;
    if (mode == 0) {
        camera_update_screen_matrix();
        return;
    }
    if (mode == 2) {
        camera_zoom_mode = 0;
        angle = camera_zoom_goal_distance;
    } else {
        angle = camera_get_screen_distance();
        step = camera_zoom_step;
        limit = camera_zoom_goal_distance;
        origin = camera_zoom_start_distance;
        angle += step;
        if (!(limit <= origin)) {
            if (!(angle <= limit)) {
                angle = limit;
                camera_zoom_mode = 0;
            }
        } else {
            if (angle < limit) {
                angle = limit;
                camera_zoom_mode = 0;
            }
        }
    }
    camera_set_screen_distance(angle);
    x = camera_get_screen_distance();
    z = camera_get_screen_width();
    camera->half_view_angle_horizontal = math_atan2_xy(x, z) / 2.0f;
    x = camera_get_screen_distance();
    z = camera_get_screen_height();
    camera->half_view_angle_vertical = math_atan2_xy(x, z) / 2.0f;
}

void camera_set_look_at(const VectorView *origin, const VectorView *focus, float roll, float field)
{
    extern VectorView camera_look_at_position;
    Matrix_1beb20 basis, view, rotated;
    VectorView delta, square, up;
    float distance, horizontal;

    camera_set_screen_distance(field);
    sh3_vu_sub4(&delta, focus, origin);
    sh3_geo_square4(&square, &delta);
    distance = sh3_unary_sqrt(square.axis[2] + (square.axis[0] + square.axis[1]));
    if (0.0f == distance)
        return;
    horizontal = sh3_unary_sqrt(square.axis[0] + square.axis[2]);

    sh3_vu_identity4(basis);
    sh3_vu_identity4(rotated);
    if (0.0f != roll) {
        sh3_vu_identity4(view);
        view[0][0] = math_cos(roll);
        view[1][0] = math_sin(roll);
        view[0][1] = -1.0f * view[1][0];
        view[1][1] = view[0][0];
        math_matrix_multiply(rotated, basis, view);
    }

    sh3_vu_identity4(basis);
    basis[1][1] = horizontal / distance;
    basis[2][2] = basis[1][1];
    basis[1][2] = delta.axis[1] / distance;
    basis[2][1] = -1.0f * basis[1][2];
    math_matrix_multiply(view, rotated, basis);

    if (0.0f != horizontal) {
        sh3_vu_identity4(basis);
        basis[0][0] = delta.axis[2] / horizontal;
        basis[0][2] = delta.axis[0] / horizontal;
        basis[2][0] = -1.0f * basis[0][2];
        basis[2][2] = basis[0][0];
        math_matrix_multiply(rotated, view, basis);
        sh3_store_matrix4(rotated, view);
    }
    sh3_vu_scale3(&delta, origin, -1.0f);
    delta.axis[3] = 1.0f;
    sh3_geo_transform_basis(view[3], view, &delta);
    camera_set_view_matrix(view);
    camera_update_world_screen_matrix();
    sh3_rigid_inverse(view, view);
    camera_matrix_to_angles(&up, view);
    camera_previous_motion_is_continuous = camera_motion_is_continuous;
    camera_motion_is_continuous = camera_is_motion_continuous((float *)&camera_view_position, (float *)origin, (float *)&camera_shown_rotation, (float *)&up);
    sh3_copy_quad(&camera_view_position, origin);
    camera_view_position.axis[3] = 1.0f;
    sh3_transfer_quad(&up, &camera_shown_rotation);
    sh3_copy_quad(&camera_look_at_position, focus);
    camera_look_at_position.axis[3] = 1.0f;
}

static inline float projected_range(float angle)
{
    return double_to_float(softfloat_divide_double(0x40722e8ba0000000ULL,
                                   tan(float_to_double(angle))));
}
int camera_is_shot_continuous(const VectorView *start, const VectorView *end,
                 const VectorView *start_reference, const VectorView *end_reference,
                 float start_angle, float end_angle)
{
    VectorView start_direction, end_direction, start_view, end_view;
    float start_range = projected_range(start_angle);
    float end_range = projected_range(end_angle);

    if (!(sh3_unary_abs(start_range - end_range) <= 50.0f))
        return 0;
    sh3_zero_quad(&start_direction);
    sh3_zero_quad(&end_direction);
    sh3_xyz_sub(&start_direction, start_reference, start);
    sh3_xyz_sub(&end_direction, end_reference, end);
    camera_vector_to_angles(&start_view, &start_direction);
    camera_vector_to_angles(&end_view, &end_direction);
    return camera_is_motion_continuous((float *)start, (float *)end, (float *)&start_view, (float *)&end_view);
}

/* Heading of a horizontal displacement, turned back by 15 degrees. */
static inline float backAngle(const float *d)
{
    return math_wrap_angle(math_atan2_xy(d[2], d[0]) - 0.2617994f);
}
void camera_hold_on_player(void)
{
    extern VectorView camera_held_look_at_position;
    extern VectorView camera_player_position;
    extern float camera_held_eye_position;
    extern unsigned char camera_work[];
    extern StagePoint *camera_current_region[];
    VectorView player, angles, anchor, displacement;
    StagePoint **slot;
    StagePoint *point;

    player_get_position(&player);
    player_get_rotation(&angles);
    sh3_transfer_quad(&player, &camera_held_look_at_position);
    sh3_transfer_quad(&player, &camera_player_position);
    camera_collect_regions(10000.0f, (State_1b8a30 *)camera_work, (Segment **)camera_region_lists, 0);
    if ((point = *(slot = camera_current_region))->mode == 8) {
        float distance, angle;
        anchor.axis[0] = point->x;
        anchor.axis[1] = (*slot)->y;
        anchor.axis[2] = (*slot)->z;
        anchor.axis[3] = 0.0f;
        sh3_direction3(&anchor, &player, &displacement);
        distance = sh3_length_xz(displacement.axis);
        distance -= 200.0f;
        angle = backAngle(displacement.axis);
        camera_held_eye_position = anchor.axis[0] + distance * math_sin(angle);
        camera_held_eye_y = player.axis[1] - 1200.0f;
        camera_held_eye_z = anchor.axis[2] + distance * math_cos(angle);
        camera_held_eye_w = 0.0f;
    } else {
        angles.axis[1] = math_wrap_angle(3.1415927f + angles.axis[1]);
        camera_held_eye_position = player.axis[0] + 1500.0f * math_sin(angles.axis[1]);
        camera_held_eye_y = player.axis[1] - 1000.0f;
        camera_held_eye_z = player.axis[2] + 1500.0f * math_cos(angles.axis[1]);
        camera_held_eye_w = 0.0f;
    }
    camera_set_callback(camera_get_held_view, 999999, 1);
}

void camera_get_held_view(Quad *first, int *first_present, Quad *second, int *second_present,
                   int *status)
{
    extern Quad camera_held_eye_position;
    extern Quad camera_held_look_at_position;
    sh3_copy_quad(first, &camera_held_eye_position);
    *first_present = 1;
    sh3_copy_quad(second, &camera_held_look_at_position);
    *second_present = 1;
    *status = 0;
}

void camera_clear_frame_requests(void) {
    extern volatile int camera_flags; camera_entry_view_is_requested=0; camera_flags &= ~32; camera_flags &= ~28; }

void camera_reset_view_flip(int unused, volatile int *p) { if (p[120]) p[120]=0; }

/* Limit the yaw angle to the range selected by the entry's mode. */
void camera_clamp_yaw_to_region(float *angle, const Descriptor *entry)
{
    Descriptor snapshot = *entry;
    float low, high;
    float low_delta, high_delta;

    switch (snapshot.mode) {
    case 0:
        if (!(snapshot.flags & 0x200))
            return;
        low = snapshot.low_default;
        high = snapshot.high_default;
        break;
    case 1:
        low = snapshot.low_default;
        high = snapshot.high_default;
        break;
    case 6:
        low = snapshot.low_override;
        high = snapshot.high_override;
        break;
    default:
        return;
    }

    if (low == -17.451547622680664f && high == 17.451547622680664f)
        return;

    low_delta = math_wrap_angle(angle[1] - low);
    high_delta = math_wrap_angle(angle[1] - high);
    if (!(low_delta < 0.0f) && high_delta <= 0.0f) {
        angle[1] = math_wrap_angle(angle[1]);
    } else {
        /* Outside the range: snap to the nearer limit. */
        low_delta = sh3_unary_abs(low_delta);
        high_delta = sh3_unary_abs(high_delta);
        if (low_delta < high_delta) {
            angle[1] = math_wrap_angle(low);
        } else {
            angle[1] = math_wrap_angle(high);
            return;
        }
    }
}

void camera_flip_view_side(Actor *a0) {
    extern int camera_flags;
    float ang = math_wrap_angle(a0->mode->f74 + a0->flip_yaw_offset);
    float limit = 2.3561945f;
    float delta = math_wrap_angle(a0->player_heading - ang);
    if (sh3_unary_abs(delta) < limit)
        return;
    if (a0->mode->f40 != 1)
        return;
    {
        camera_flags |= 0x1c;
        a0->view_is_flipped = a0->view_is_flipped ? 0 : 1;
        if (a0->view_is_flipped != 0) {
            a0->flip_yaw_offset += 3.1415927f;
        } else {
            a0->flip_yaw_offset -= 3.1415927f;
        }
        switch (a0->f5624) {
        case 0:
            if (-1.5707964f <= ang && ang < 1.5707964f) {
                a0->flip_z_offset += 800.0f;
            } else {
                a0->flip_z_offset -= 800.0f;
            }
            break;
        case 1:
            if (!(ang <= 0.0f)) {
                a0->flip_x_offset += 800.0f;
            } else {
                a0->flip_x_offset -= 800.0f;
            }
            break;
        }
    }
}

void camera_update_height_zoom(Limits **actor, float position)
{
    Limits *p = *actor;
    float distance;

    if (p->state != 3)
        return;
    if (p->mode != 4 && p->mode != 5)
        return;

    distance = sh3_unary_abs(-1375.0f - position);
    p->radius = 448.0f + 1.2f * distance;
    camera_start_zoom(0, (*actor)->radius);
}
