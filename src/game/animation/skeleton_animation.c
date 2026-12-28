/* animation/skeleton_animation: 0x0013ded0 to 0x00140330. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-prefetch-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transpose-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-blend4-v1.h"
#include "ps2-helpers/vu-copy-v1.h"
#include "ps2-helpers/vu-dot-volatile-v1.h"
#include "ps2-helpers/vu-point-v1.h"
#include "ps2-helpers/vu-quantized-v1.h"
#include "ps2-helpers/vu-quaternion-v1.h"
#include "ps2-helpers/vu-sqrt-normalize-v1.h"
#include "ps2-helpers/vu-squared-volatile-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-weighted-pair-v1.h"
#include "game/animation/skeleton_animation.h"
#include "game/main/frame_time.h"

typedef struct Object Object;

typedef struct { unsigned int w[4]; } Q13d;
typedef struct {
    unsigned char pad0[0x4];
    short f4;
    unsigned char pad6[4];
    unsigned char fa;
} Info;
typedef struct {
    unsigned char pad0[0x18];
    int f18;
    int f1c;
    unsigned char pad20[4];
    short f24;
    short f26;
    short f28;
    short f2a;
    short f2c;
    short f2e;
    signed char f30;
    unsigned char pad31[0x13];
    Info *info;
} Obj;

/* Offset 0x50 and 0xc0 hold the pose of the older key, 0xa0 and 0xb0
 * that of the newer one. */
typedef struct Joint {
    struct Joint *parent;
    struct Joint *next;
    char reserved08[8];
    Vector matrix[4];
    Vector oldPosition;
    char reserved60[0x40];
    Vector newPosition;
    Vector newRotation;
    Vector oldRotation;
    int positionConverted;
    int keepPose;
} Joint;

struct Object {
    Object *parent;
    Object *next;
    unsigned char reserved08[8];
    Matrix transform;
    Vector oldPosition;
    unsigned char reserved60[64];
    Vector newPosition;
    Vector newRotation;
    Vector oldRotation;
    unsigned int keepPosition;
    unsigned int keepPose;
};
typedef struct {
    Object *first;
    unsigned char reserved04[0x18];
    int currentTime;
    int previousTime;
} Animation;
typedef struct {
    Object *first;
    unsigned char reserved04[0x18];
    int currentTime;
    int previousTime;
    unsigned char reserved24[0x2c];
    Vector joint6Angles;
    Vector joint11And15Angles;
    Vector rootAngles;
    Vector rootAngleOffset;
} Animation_13ed00;
typedef struct {
    Joint *first;
} JointList;
typedef struct {
    unsigned char p0[0x10];
    unsigned char f10[0x30];
    float f40, f44, f48, f4c;
    float f50, f54, f58, f5c;
    unsigned char f60[0x10];
} A;

typedef struct Node Node;
struct Node {
    int type;
    Node *next;
    char reserved[8];
    Matrix transform;
    Vector position;
};
typedef struct { Node *head; } Chain;
typedef struct { Matrix transform; Vector reserved[2]; } ScratchRecord;
typedef struct Node_140060 Node_140060;
struct Node_140060 {
    int kind;
    Node_140060 *next;
    char pad08[0xcc];
    int disabled;
};
typedef struct {
    Node_140060 *upper_joints;
    char pad04[0x6c];
    Vector torso_follow_angles;
} Model;

extern void sceVu0MulMatrix(Matrix *, const Matrix *, const Matrix *);
extern void sceVu0RotMatrix(unsigned char *, unsigned char *);
extern int player_get_leg_joint_angles(Q13d *, int);
static float animation_decode_half_float(const unsigned short *src);
extern void skeleton_rotate_joint(void *unused, Object *object, const Vector *angles);
extern int player_get_weapon(void);
extern void math_matrix_rotate_x(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern void memory_clear(void *, unsigned);
extern int cutscene_character_get_bone_keys(ScratchRecord *, int, int, int);
extern void cutscene_bone_build_matrices(ScratchRecord *, int);
extern const Matrix skeleton_identity_matrix;
extern Q13d skeleton_initial_leg_angles;
extern const short player_action_blend_speed_table[];
extern const Vector skeleton_zero_root_angles;
extern Matrix skeleton_joint_rotation_matrix;
extern Vector skeleton_joint_new_position;
extern Matrix skeleton_parent_transform_matrix;
extern int player_previous_upper_action;
extern int player_previous_lower_action;

int player_get_animation_blend_speed(int mode)
{
    switch (mode) {
    case 0: return 512;
    case 1: return player_action_blend_speed_table[player_previous_upper_action];
    case 2: return player_action_blend_speed_table[player_previous_lower_action];
    default: return 0;
    }
}

void skeleton_apply_joint_override(int s1, int s0, int a2) {
    Q13d q = skeleton_initial_leg_angles;
    if (player_get_leg_joint_angles(&q, a2) != 0) {
        skeleton_rotate_joint((void *)s1, (Object *)s0, (const Vector *)&q);
    }
}

void skeleton_advance_anim_time(Obj *arg0, int arg1, int arg2) {
    int delta = frame_get_step();
    int cur;
    if (arg0->f30 != -1) {
        arg0->f28 = (short)(delta * (arg0->info->f4 + arg0->f24));
        arg0->f18 += arg0->f28;
    }
    cur = arg0->f18;
    if (arg0->info->fa == 1) {
        if (cur < 0) {
            cur += ((arg2 - arg1 + 1) << 12);
        } else {
            int len = (arg2 - arg1 + 1) << 12;
            if (cur >= len)
                cur -= len;
        }
    } else if (cur <= 0) {
        arg0->f1c = 0;
        arg0->f2c = arg1;
        cur = 0;
        arg0->f30 = -1;
    } else {
        int max = (arg2 - arg1) << 12;
        if (cur >= max) {
            cur = max;
            arg0->f1c = 0xfff;
            arg0->f2c = arg2;
            arg0->f2e = arg2;
            arg0->f30 = -1;
        }
    }
    arg0->f18 = cur;
}

/* The observed bias adjustment is applied before testing for zero.
   This is a format-specific conversion, not a general IEEE half decoder. */
static float animation_decode_half_float(const unsigned short *src)
{
    unsigned sign, fraction, exponent;
    union { unsigned bits; float value; } result;
    sign = (*src >> 15) & 1;
    exponent = (*src >> 10) & 31;
    fraction = *src & 1023;
    if ((exponent + 112) == 0 && (fraction << 13) == 0) return 0.0f;
    result.bits = (sign << 31) | ((exponent + 112) << 23) | (fraction << 13);
    return result.value;
}

static inline unsigned read_word(const unsigned short *source)
{
    unsigned high = source[1];
    unsigned low = source[0];

    high <<= 16;
    return low | high;
}
static inline float read_float(const unsigned short *source)
{
    union { unsigned bits; float value; } word;

    word.bits = read_word(source);
    return word.value;
}
static inline float read_fixed(const unsigned short *source)
{
    union { int bits; float value; } word;

    word.bits = (short)source[0];
    return word.value;
}
/* Rebuild W of a unit quaternion from XYZ and the stored hemisphere,
 * then copy the result to its destination. */
static inline void recover_w(Vector *from, Vector *to, float sign)
{
    float remaining = 1.0f - sh3_qvec_squared3_volatile(from);
    const Vector *source;

    if (remaining < 0.0f)
        remaining = 0.0f;
    /* This second name for from was chosen to fit the registers. */
    source = from;
    from->v[3] = sign * sh3_unary_sqrt(remaining);
    sh3_vector_copy(source, to);
}
const unsigned short *skeleton_decode_old_key(const unsigned short *source, Joint *joint)
{
    /* The declaration order of these locals was chosen to fit the registers. */
    Vector packed;
    Joint ignored;
    Vector positive;
    Vector negative;
    const unsigned short *input;
    unsigned header;
    int count;

    input = source;
    header = read_word(input);
    input += 2;
    count = 8;
    while (joint) {
        unsigned kind;

        if (count-- == 0) {
            header = read_word(input);
            input += 2;
            count = 7;
        }
        kind = header & 7;
        header >>= 4;
        joint->positionConverted = 0;
        if (kind) {
            Joint *next;

            sh3_prefetch_read(input);
            next = joint->next;
            if (next) {
                sh3_prefetch_read(next);
                sh3_prefetch_read((const char *)next + 64);
                sh3_prefetch_read((const char *)next + 128);
                sh3_prefetch_read((const char *)next + 192);
            }
            if (joint->keepPose) {
                ignored.next = joint->next;
                ignored.parent = joint->parent;
                joint = &ignored;
            }
            switch (kind) {
            case 2:
                /* Only a root joint stores full-precision floats. */
                if (joint->parent) {
                    joint->oldPosition.v[0] = animation_decode_half_float(input);
                    joint->oldPosition.v[1] = animation_decode_half_float(input + 1);
                    joint->oldPosition.v[2] = animation_decode_half_float(input + 2);
                    joint->oldPosition.v[3] = 0.0f;
                    input += 3;
                    joint->positionConverted = 1;
                } else {
                    joint->oldPosition.v[0] = read_float(input);
                    joint->oldPosition.v[1] = read_float(input + 2);
                    joint->oldPosition.v[2] = read_float(input + 4);
                    input += 6;
                    joint->oldPosition.v[3] = 0.0f;
                }
                /* Translation is followed by a quaternion with positive W. */
            case 1:
                packed.v[0] = read_fixed(input);
                packed.v[1] = read_fixed(input + 1);
                packed.v[2] = read_fixed(input + 2);
                input += 3;
                sh3_qvec_decode15(&packed, &positive);
                recover_w(&positive, &joint->oldRotation, 1.0f);
                sh3_quat_rotation(joint->matrix, &joint->oldRotation, 1);
                break;
            case 6:
                /* Only a root joint stores full-precision floats. */
                if (joint->parent) {
                    joint->oldPosition.v[0] = animation_decode_half_float(input);
                    joint->oldPosition.v[1] = animation_decode_half_float(input + 1);
                    joint->oldPosition.v[2] = animation_decode_half_float(input + 2);
                    joint->oldPosition.v[3] = 0.0f;
                    input += 3;
                    joint->positionConverted = 1;
                } else {
                    joint->oldPosition.v[0] = read_float(input);
                    joint->oldPosition.v[1] = read_float(input + 2);
                    joint->oldPosition.v[2] = read_float(input + 4);
                    input += 6;
                    joint->oldPosition.v[3] = 0.0f;
                }
                /* Translation is followed by a quaternion with negative W. */
            case 5:
                packed.v[0] = read_fixed(input);
                packed.v[1] = read_fixed(input + 1);
                packed.v[2] = read_fixed(input + 2);
                input += 3;
                sh3_qvec_decode15(&packed, &negative);
                recover_w(&negative, &joint->oldRotation, -1.0f);
                sh3_quat_rotation(joint->matrix, &joint->oldRotation, 1);
                break;
            }
        }
        joint = joint->next;
    }
    return input;
}

const unsigned short *skeleton_decode_new_key(const unsigned short *source, Joint *joint)
{
    /* The declaration order of these locals was chosen to fit the registers. */
    Vector packed;
    Joint ignored;
    Vector positive;
    Vector negative;
    const unsigned short *input;
    unsigned header;
    int count;

    input = source;
    header = read_word(input);
    input += 2;
    count = 8;
    while (joint) {
        unsigned kind;

        if (count-- == 0) {
            header = read_word(input);
            input += 2;
            count = 7;
        }
        kind = header & 7;
        header >>= 4;
        joint->positionConverted = 0;
        if (kind) {
            Joint *next;

            sh3_prefetch_read(input);
            next = joint->next;
            if (next) {
                sh3_prefetch_read(next);
                sh3_prefetch_read((const char *)next + 64);
                sh3_prefetch_read((const char *)next + 128);
                sh3_prefetch_read((const char *)next + 192);
            }
            if (joint->keepPose) {
                ignored.next = joint->next;
                ignored.parent = joint->parent;
                joint = &ignored;
            }
            switch (kind) {
            case 2:
                /* Only a root joint stores full-precision floats. */
                if (joint->parent) {
                    joint->newPosition.v[0] = animation_decode_half_float(input);
                    joint->newPosition.v[1] = animation_decode_half_float(input + 1);
                    joint->newPosition.v[2] = animation_decode_half_float(input + 2);
                    joint->newPosition.v[3] = 0.0f;
                    input += 3;
                    joint->positionConverted = 1;
                } else {
                    joint->newPosition.v[0] = read_float(input);
                    joint->newPosition.v[1] = read_float(input + 2);
                    joint->newPosition.v[2] = read_float(input + 4);
                    input += 6;
                    joint->newPosition.v[3] = 0.0f;
                }
                /* Translation is followed by a quaternion with positive W. */
            case 1:
                packed.v[0] = read_fixed(input);
                packed.v[1] = read_fixed(input + 1);
                packed.v[2] = read_fixed(input + 2);
                input += 3;
                sh3_qvec_decode15(&packed, &positive);
                recover_w(&positive, &joint->newRotation, 1.0f);
                break;
            case 6:
                /* Only a root joint stores full-precision floats. */
                if (joint->parent) {
                    joint->newPosition.v[0] = animation_decode_half_float(input);
                    joint->newPosition.v[1] = animation_decode_half_float(input + 1);
                    joint->newPosition.v[2] = animation_decode_half_float(input + 2);
                    joint->newPosition.v[3] = 0.0f;
                    input += 3;
                    joint->positionConverted = 1;
                } else {
                    joint->newPosition.v[0] = read_float(input);
                    joint->newPosition.v[1] = read_float(input + 2);
                    joint->newPosition.v[2] = read_float(input + 4);
                    input += 6;
                    joint->newPosition.v[3] = 0.0f;
                }
                /* Translation is followed by a quaternion with negative W. */
            case 5:
                packed.v[0] = read_fixed(input);
                packed.v[1] = read_fixed(input + 1);
                packed.v[2] = read_fixed(input + 2);
                input += 3;
                sh3_qvec_decode15(&packed, &negative);
                recover_w(&negative, &joint->newRotation, -1.0f);
                break;
            }
        }
        joint = joint->next;
    }
    return input;
}

/* The cache is cleared for every joint, so the parent matrix is always copied. */
static inline void resetCachedParent(const Object **cachedParent)
{
    *cachedParent = 0;
}
void skeleton_blend_pose(Animation *animation, int sampleMode, unsigned steps)
{
    Matrix workspace;
    Vector rotation;
    Object *joint;
    int numerator;
    int denominator;
    float blend;

    unsigned defaultStep = (0U < steps) ^ 1U;
    if (defaultStep != 0)
        denominator = 4096;
    else
        denominator = steps << 12;
    /* The caller supplies one of these three sampling modes. */
    switch (sampleMode) {
    case 3:
        numerator = animation->previousTime;
        break;
    case 1:
        numerator = animation->currentTime;
        break;
    case -1:
        numerator = 0;
        break;
    }
    memory_clear(&workspace, sizeof(workspace));
    blend = (float)numerator / (float)denominator;
    joint = animation->first;
    goto check;
visit:
    {
        const unsigned char *next = (const unsigned char *)joint->next;

        if (next != 0) {
            sh3_prefetch_read(next);
            sh3_prefetch_read(next + 0x40);
            sh3_prefetch_read(next + 0x80);
            sh3_prefetch_read(next + 0xc0);
        }
        if (joint->keepPose == 0) {
            const Object *cachedParent;
            const Object *parent;

            {
                const void *b;
                const void *a;

                /* This assignment order only affects address register choice. */
                a = &joint->newRotation;
                b = &joint->oldRotation;
                sh3_weighted_pair4(a, b, blend, 1.0f - blend, &rotation);
            }
            sh3_sqrt_normalize(&rotation, &rotation, 1);
            sh3_quat_rotation(&skeleton_joint_rotation_matrix, &rotation, 1);
            if (joint->parent == 0 || joint->keepPosition != 0) {
                const void *from;
                const void *to;
                void *out;

                /* This assignment order only affects address register choice. */
                out = &skeleton_joint_new_position;
                to = &joint->newPosition;
                from = &joint->oldPosition;
                sh3_interpolate4(out, from, to, blend);
            } else
                sh3_copy_quad(&skeleton_joint_new_position, &joint->newPosition);
            parent = joint->parent;
            resetCachedParent(&cachedParent);
            joint->transform.row[3].v[3] = 1.0f;
            if (parent == 0) {
                sh3_copy_matrix4(&joint->transform, &skeleton_joint_rotation_matrix);
                joint->transform.row[3].v[0] = skeleton_joint_new_position.v[0];
                joint->transform.row[3].v[1] = skeleton_joint_new_position.v[1];
                joint->transform.row[3].v[2] = skeleton_joint_new_position.v[2];
            } else {
                if (cachedParent != parent)
                    sh3_store_matrix4(&parent->transform, &skeleton_parent_transform_matrix);
                skeleton_joint_new_position.v[3] = 1.0f;
                sceVu0MulMatrix(&joint->transform, &skeleton_parent_transform_matrix, &skeleton_joint_rotation_matrix);
                {
                    const void *point;
                    const void *matrix;

                    /* This assignment order only affects address register choice. */
                    matrix = &skeleton_parent_transform_matrix;
                    point = &skeleton_joint_new_position;
                    sh3_transform_point3(matrix, point, &joint->transform.row[3]);
                }
            }
        }
        joint->transform.row[3].v[3] = 1.0f;
        joint = joint->next;
    }
check:
    if (joint != 0)
        goto visit;
}

void skeleton_blend_player_pose(Animation_13ed00 *animation, int sampleMode, int poseMode, unsigned steps)
{
    int jointIndex = 0;
    Object *joint;
    int numerator;
    int denominator;
    float blend;
    Matrix workspace;
    Vector rotation;
    Vector position;
    Matrix basis;

    if ((0U < steps) ^ 1U)
        denominator = 4096;
    else
        denominator = steps << 12;
    /* The caller supplies one of these three sampling modes. */
    switch (sampleMode) {
    case 3:
        numerator = animation->previousTime;
        break;
    case 1:
        numerator = animation->currentTime;
        break;
    case -1:
        numerator = 0;
        break;
    }
    memory_clear(&workspace, sizeof(workspace));
    blend = (float)numerator / (float)denominator;
    joint = animation->first;
    goto check;
visit:
    {
        const unsigned char *next = (const unsigned char *)joint->next;

        if (next != 0) {
            sh3_prefetch_read(next);
            sh3_prefetch_read(next + 0x40);
            sh3_prefetch_read(next + 0x80);
            sh3_prefetch_read(next + 0xc0);
        }
        if (joint->keepPose == 0) {
            const Object *cachedParent;
            const Object *parent;

            {
                const void *b;
                const void *a;

                /* This assignment order only affects address register choice. */
                a = &joint->newRotation;
                b = &joint->oldRotation;
                sh3_weighted_pair4(a, b, blend, 1.0f - blend, &rotation);
            }
            sh3_sqrt_normalize(&rotation, &rotation, 1);
            sh3_quat_rotation(&basis, &rotation, 1);
            if (joint->parent == 0) {
                {
                    const void *from;
                    const void *to;
                    void *out;

                    /* This assignment order only affects address register choice. */
                    out = &position;
                    to = &joint->newPosition;
                    from = &joint->oldPosition;
                    sh3_interpolate4(out, from, to, blend);
                }
            } else
                sh3_copy_quad(&position, &joint->newPosition);
            parent = joint->parent;
            resetCachedParent(&cachedParent);
            joint->transform.row[3].v[3] = 1.0f;
            if (parent == 0) {
                sh3_copy_matrix4(&joint->transform, &basis);
                if (poseMode == 1) {
                    joint->transform.row[3].v[0] = joint->next->transform.row[3].v[0];
                    joint->transform.row[3].v[1] = joint->next->transform.row[3].v[1];
                    joint->transform.row[3].v[2] = joint->next->transform.row[3].v[2];
                } else {
                    joint->transform.row[3].v[0] = position.v[0];
                    joint->transform.row[3].v[1] = position.v[1];
                    joint->transform.row[3].v[2] = position.v[2];
                }
                if (poseMode == 1 && jointIndex == 0) {
                    Vector angles = skeleton_zero_root_angles;
                    angles.v[0] = animation->rootAngles.v[0] + animation->rootAngleOffset.v[0];
                    angles.v[1] = animation->rootAngles.v[1] + animation->rootAngleOffset.v[1];
                    skeleton_rotate_joint((void *)animation, joint, &angles);
                }
            } else {
                if (cachedParent != parent)
                    sh3_store_matrix4(&parent->transform, &skeleton_parent_transform_matrix);
                position.v[3] = 1.0f;
                sceVu0MulMatrix(&joint->transform, &skeleton_parent_transform_matrix, &basis);
                {
                    const void *point;

                    /* This local only affects address register choice. */
                    point = &position;
                    sh3_transform_point3(&skeleton_parent_transform_matrix, point, &joint->transform.row[3]);
                }
                if (poseMode == 1) {
                    if (jointIndex == 6)
                        skeleton_rotate_joint((void *)animation, joint, &animation->joint6Angles);
                    switch (player_get_weapon()) {
                    case 1:
                    case 15:
                        if (jointIndex == 11 || jointIndex == 15)
                            skeleton_rotate_joint((void *)animation, joint, &animation->joint11And15Angles);
                        break;
                    }
                } else {
                    skeleton_apply_joint_override((int)animation, (int)joint, jointIndex);
                }
            }
        }
        joint->transform.row[3].v[3] = 1.0f;
        ++jointIndex;
        joint = joint->next;
    }
check:
    if (joint != 0)
        goto visit;
}

/* Bring the newer rotation of every joint into the hemisphere of the older. */
void skeleton_align_key_rotations(JointList *list)
{
    Joint *joint = list->first;

    while (joint != 0) {
        if (joint->keepPose == 0) {
            /* These two pointers were named to fit the registers. */
            const Vector *reference = &joint->oldRotation;
            Vector *rotation = &joint->newRotation;

            if (sh3_dot4_volatile(reference, rotation) < 0.0f)
                sh3_vu_scale4(rotation, rotation, -1.0f);
        }
        joint = joint->next;
    }
}

/* Field types and callback signatures are inferred from register use. */

void skeleton_set_joint_list(unsigned char * object0, int arg1)
{
    *(int *)(object0) = arg1;
    *(int *)(object0 - 0x90) = arg1;
}

void skeleton_set_joint_pose(A *a, Vec3 *v, void *unused3) {
    a->f48 = 0.0f;
    a->f44 = 0.0f;
    a->f40 = 0.0f;
    sceVu0RotMatrix(a->f10, a->f60);
    a->f40 = v->x;
    a->f44 = v->y;
    a->f48 = v->z;
    a->f50 = v->x;
    a->f54 = v->y;
    a->f58 = v->z;
}

void skeleton_rotate_joint(void *unused, Object *object, const Vector *angles)
{
    Vector translation;
    Matrix transposed;
    Matrix rotated;
    float x, y;

    sh3_copy_quad(&translation, &object->transform.row[3]);
    memory_clear((unsigned char *)&object->transform.row[3], sizeof(Vector));
    x = -angles->v[0];
    y = -angles->v[1];
    math_matrix_rotate_z(&rotated, &skeleton_identity_matrix, -angles->v[2]);
    math_matrix_rotate_y(&rotated, &rotated, y);
    math_matrix_rotate_x(&rotated, &rotated, x);
    sh3_transpose4(&transposed, &rotated);
    sceVu0MulMatrix(&object->transform, &transposed, &object->transform);
    sh3_copy_quad(&object->transform.row[3], &translation);
}

/* Work records are built in scratchpad memory. */
void skeleton_apply_cutscene_pose(Chain *chain, int id, int count)
{
    int first;
    Node *node = chain->head;
    int batch;
    int i;

    for (first = 1; first < count + 1; first += batch) {
        batch = count + 1 - first > 170 ? 170 : count + 1 - first;
        cutscene_character_get_bone_keys(((ScratchRecord *)0x70000000), id, first, batch);
        cutscene_bone_build_matrices(((ScratchRecord *)0x70000000), batch);
        for (i = 0; i < batch; i++) {
            sh3_copy_matrix4(&node->transform, &((ScratchRecord *)0x70000000)[i].transform);
            sh3_copy_quad(&node->position, &((ScratchRecord *)0x70000000)[i].transform.row[3]);
            node = node->next;
        }
    }
}

void skeleton_rotate_selected_joints(Model *model)
{
    Vector scale;
    Node_140060 *node;

    sh3_copy_quad(&scale, &model->torso_follow_angles);
    scale.v[0] *= 4.0f;
    scale.v[1] *= 2.0f;
    node = model->upper_joints;
    for (; node; node = node->next) {
        if (!node->disabled)
            skeleton_rotate_joint((void *)model, (Object *)node, &scale);
    }
}

void skeleton_select_lower_joints(int *state)
{
    state[0x2594 / sizeof(int)] = 1;
    state[0x24b4 / sizeof(int)] = 1;
    state[0x23d4 / sizeof(int)] = 1;
    state[0x22f4 / sizeof(int)] = 1;
    state[0x2214 / sizeof(int)] = 1;
    state[0x2134 / sizeof(int)] = 1;
    state[0x2054 / sizeof(int)] = 1;
    state[0x1e94 / sizeof(int)] = 1;
    state[0x1cd4 / sizeof(int)] = 1;
    state[0x1bf4 / sizeof(int)] = 1;
    state[0x1b14 / sizeof(int)] = 1;
    state[0x1a34 / sizeof(int)] = 1;
    state[0x1954 / sizeof(int)] = 1;
    state[0x1794 / sizeof(int)] = 1;
    state[0x16b4 / sizeof(int)] = 1;
    state[0x15d4 / sizeof(int)] = 1;
    state[0x14f4 / sizeof(int)] = 1;
    state[0x1414 / sizeof(int)] = 1;
    state[0x1254 / sizeof(int)] = 1;
    state[0x1174 / sizeof(int)] = 1;
    state[0x1094 / sizeof(int)] = 1;
    state[0xdf4 / sizeof(int)] = 1;
    state[0xa74 / sizeof(int)] = 1;
    state[0x8b4 / sizeof(int)] = 1;
    state[0x614 / sizeof(int)] = 1;
    state[0x454 / sizeof(int)] = 1;
    state[0x294 / sizeof(int)] = 1;
    state[0xd4 / sizeof(int)] = 1;
    state[0x1f74 / sizeof(int)] = 0;
    state[0x1db4 / sizeof(int)] = 0;
    state[0x1874 / sizeof(int)] = 0;
    state[0x1334 / sizeof(int)] = 0;
    state[0xfb4 / sizeof(int)] = 0;
    state[0xed4 / sizeof(int)] = 0;
    state[0xd14 / sizeof(int)] = 0;
    state[0xc34 / sizeof(int)] = 0;
    state[0xb54 / sizeof(int)] = 0;
    state[0x994 / sizeof(int)] = 0;
    state[0x7d4 / sizeof(int)] = 0;
    state[0x6f4 / sizeof(int)] = 0;
    state[0x534 / sizeof(int)] = 0;
    state[0x374 / sizeof(int)] = 0;
    state[0x1b4 / sizeof(int)] = 0;
}

void skeleton_select_upper_joints(int *state)
{
    state[0x1f74 / sizeof(int)] = 1;
    state[0x1db4 / sizeof(int)] = 1;
    state[0x1874 / sizeof(int)] = 1;
    state[0x1334 / sizeof(int)] = 1;
    state[0xfb4 / sizeof(int)] = 1;
    state[0xed4 / sizeof(int)] = 1;
    state[0xd14 / sizeof(int)] = 1;
    state[0xc34 / sizeof(int)] = 1;
    state[0xb54 / sizeof(int)] = 1;
    state[0x994 / sizeof(int)] = 1;
    state[0x7d4 / sizeof(int)] = 1;
    state[0x6f4 / sizeof(int)] = 1;
    state[0x534 / sizeof(int)] = 1;
    state[0x374 / sizeof(int)] = 1;
    state[0x1b4 / sizeof(int)] = 1;
    state[0x2594 / sizeof(int)] = 0;
    state[0x24b4 / sizeof(int)] = 0;
    state[0x23d4 / sizeof(int)] = 0;
    state[0x22f4 / sizeof(int)] = 0;
    state[0x2214 / sizeof(int)] = 0;
    state[0x2134 / sizeof(int)] = 0;
    state[0x2054 / sizeof(int)] = 0;
    state[0x1e94 / sizeof(int)] = 0;
    state[0x1cd4 / sizeof(int)] = 0;
    state[0x1bf4 / sizeof(int)] = 0;
    state[0x1b14 / sizeof(int)] = 0;
    state[0x1a34 / sizeof(int)] = 0;
    state[0x1954 / sizeof(int)] = 0;
    state[0x1794 / sizeof(int)] = 0;
    state[0x16b4 / sizeof(int)] = 0;
    state[0x15d4 / sizeof(int)] = 0;
    state[0x14f4 / sizeof(int)] = 0;
    state[0x1414 / sizeof(int)] = 0;
    state[0x1094 / sizeof(int)] = 0;
    state[0xdf4 / sizeof(int)] = 0;
    state[0xa74 / sizeof(int)] = 0;
    state[0x8b4 / sizeof(int)] = 0;
    state[0x614 / sizeof(int)] = 0;
    state[0x454 / sizeof(int)] = 0;
    state[0x294 / sizeof(int)] = 0;
    state[0xd4 / sizeof(int)] = 0;
}

void skeleton_select_rotated_joints(int *state)
{
    state[0xfb4 / sizeof(int)] = 0;
    state[0xed4 / sizeof(int)] = 0;
    state[0xc34 / sizeof(int)] = 0;
    state[0xb54 / sizeof(int)] = 0;
    state[0x2594 / sizeof(int)] = 1;
    state[0x24b4 / sizeof(int)] = 1;
    state[0x23d4 / sizeof(int)] = 1;
    state[0x22f4 / sizeof(int)] = 1;
    state[0x2214 / sizeof(int)] = 1;
    state[0x2134 / sizeof(int)] = 1;
    state[0x2054 / sizeof(int)] = 1;
    state[0x1f74 / sizeof(int)] = 1;
    state[0x1e94 / sizeof(int)] = 1;
    state[0x1db4 / sizeof(int)] = 1;
    state[0x1cd4 / sizeof(int)] = 1;
    state[0x1bf4 / sizeof(int)] = 1;
    state[0x1b14 / sizeof(int)] = 1;
    state[0x1a34 / sizeof(int)] = 1;
    state[0x1954 / sizeof(int)] = 1;
    state[0x1874 / sizeof(int)] = 1;
    state[0x1794 / sizeof(int)] = 1;
    state[0x16b4 / sizeof(int)] = 1;
    state[0x15d4 / sizeof(int)] = 1;
    state[0x14f4 / sizeof(int)] = 1;
    state[0x1414 / sizeof(int)] = 1;
    state[0x1334 / sizeof(int)] = 1;
    state[0x1254 / sizeof(int)] = 1;
    state[0x1174 / sizeof(int)] = 1;
    state[0x1094 / sizeof(int)] = 1;
    state[0xdf4 / sizeof(int)] = 1;
    state[0xd14 / sizeof(int)] = 1;
    state[0xa74 / sizeof(int)] = 1;
    state[0x994 / sizeof(int)] = 1;
    state[0x8b4 / sizeof(int)] = 1;
    state[0x7d4 / sizeof(int)] = 1;
    state[0x6f4 / sizeof(int)] = 1;
    state[0x614 / sizeof(int)] = 1;
    state[0x534 / sizeof(int)] = 1;
    state[0x454 / sizeof(int)] = 1;
    state[0x374 / sizeof(int)] = 1;
    state[0x294 / sizeof(int)] = 1;
    state[0x1b4 / sizeof(int)] = 1;
    state[0xd4 / sizeof(int)] = 1;
}

void skeleton_select_all_joints(int *state)
{
    state[0x2594 / sizeof(int)] = 0;
    state[0x24b4 / sizeof(int)] = 0;
    state[0x23d4 / sizeof(int)] = 0;
    state[0x22f4 / sizeof(int)] = 0;
    state[0x2214 / sizeof(int)] = 0;
    state[0x2134 / sizeof(int)] = 0;
    state[0x2054 / sizeof(int)] = 0;
    state[0x1f74 / sizeof(int)] = 0;
    state[0x1e94 / sizeof(int)] = 0;
    state[0x1db4 / sizeof(int)] = 0;
    state[0x1cd4 / sizeof(int)] = 0;
    state[0x1bf4 / sizeof(int)] = 0;
    state[0x1b14 / sizeof(int)] = 0;
    state[0x1a34 / sizeof(int)] = 0;
    state[0x1954 / sizeof(int)] = 0;
    state[0x1874 / sizeof(int)] = 0;
    state[0x1794 / sizeof(int)] = 0;
    state[0x16b4 / sizeof(int)] = 0;
    state[0x15d4 / sizeof(int)] = 0;
    state[0x14f4 / sizeof(int)] = 0;
    state[0x1414 / sizeof(int)] = 0;
    state[0x1334 / sizeof(int)] = 0;
    state[0x1254 / sizeof(int)] = 0;
    state[0x1174 / sizeof(int)] = 0;
    state[0x1094 / sizeof(int)] = 0;
    state[0xdf4 / sizeof(int)] = 0;
    state[0xd14 / sizeof(int)] = 0;
    state[0xa74 / sizeof(int)] = 0;
    state[0x994 / sizeof(int)] = 0;
    state[0x8b4 / sizeof(int)] = 0;
    state[0x7d4 / sizeof(int)] = 0;
    state[0x6f4 / sizeof(int)] = 0;
    state[0x614 / sizeof(int)] = 0;
    state[0x534 / sizeof(int)] = 0;
    state[0x454 / sizeof(int)] = 0;
    state[0x374 / sizeof(int)] = 0;
    state[0x294 / sizeof(int)] = 0;
    state[0x1b4 / sizeof(int)] = 0;
    state[0xd4 / sizeof(int)] = 0;
}
