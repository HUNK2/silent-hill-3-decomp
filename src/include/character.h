#ifndef SH3_CHARACTER_H
#define SH3_CHARACTER_H

#include "basic.h"
#include "vector.h"

/* A character in the world: the player, a person or an enemy. The layout is what
   all users agree on. Names are descriptive, not original, and members called
   unkNN have no known meaning. */

typedef struct Character Character;

/* One bone of the model. */
typedef struct Joint {
    int unk00;
    struct Joint *next;
    int unk08[2];
    Matrix world;
} Joint;

/* The last hit a character took, and its health. */
typedef struct Damage {
    Vector position;
    Vector direction;
    u16 attack;
    u16 type;
    int unk24;
    float amount;
    float force;
    int status;
    u8 attack_hit_states[4];
    u16 hit_state;
    u16 hit_count;
    float recent_amount;
    int unk40[2];
    Character *attacker;
    float health;
} Damage;

struct Character {
    s8 pool_index;
    s8 unk01;
    s16 unk02;
    int flags;
    int update_step;
    u16 kind;
    u16 id;
    u16 pose_variant;
    s16 cutscene_track;
    s16 unk14;
    s16 unk16;
    float scale_y;
    int unk1c;
    Vector position;
    Vector rotation;
    Matrix world_matrix;
    Joint *first_joint;
    int unk84[3];
    Vector body_center;
    int (*callbacks[6])(void);
    int unkb8;
    Character *next;
    int unkc0;
    int type_variant;
    int unkc8;
    int state;
    Vector previous_position;
    Vector previous_rotation;
    Vector frame_step;
    float turn_speed;
    float speed;
    float applied_speed;
    float vertical_speed;
    float move_angle;
    int unk114[3];
    Vector ground_normal;
    float ground_height;
    int unk134[7];
    Damage damage;
    float max_health;
    float health_percent;
    int unk1a8;
    float damage_taken_scale;
    int unk1b0[4];
    u32 status_flags;
};

#endif
