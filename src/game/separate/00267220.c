/* SH3_RODATA 0x003c5d50 */
/* SH3_RODATA 0x003c5d80 */
/* SH3_RODATA 0x003c5db0 */
/* SH3_RODATA 0x003c5dd0 */
/* SH3_RODATA 0x003c5e00 */
/* Inferred hit response state and field names. */
typedef struct { float v[4]; } Vector;
typedef struct {
    Vector origin, direction;
    unsigned short type, subtype;
    int flags;
    float damage, force;
    int status;
    unsigned char flagsA, flagsB, data[22];
    float health, maximum;
} Hit;
typedef struct {
    int data[8];
    Vector position, rotation;
    int data40[68];
    Hit hit;
} Entity;
typedef struct {
    int data;
    Entity * entity;
    unsigned char unknown8[8];
    Vector position;
    unsigned char unknown20[56];
    float stagger;
    unsigned char unknown5c[28];
    float factor;
    unsigned char unknown7c[48];
    float delay;
    unsigned char unknownb0[4];
    float threshold;
    float decay;
    float recovery;
    unsigned char unknownc0[8];
    float time;
    float impact;
    float force;
    unsigned char unknownd4[12];
    float interval;
    unsigned char unknowne4[12];
    short dx;
    short dz;
    unsigned short count;
    unsigned char unknownf6[2];
    unsigned short last;
    unsigned char unknownfa[58];
    unsigned char cycles;
    unsigned char unknown135[27];
    float chance;
    unsigned char unknown154[2];
    unsigned short state;
    unsigned char unknown158[2];
    unsigned short action;
    unsigned short actionTime;
} Controller;
extern void battle_collect_hits(Entity *);
extern int battle_attack_get_hit_type(unsigned short);
extern void enemy_set_state(Controller *,int), enemy_set_action(Controller *,int);
extern void effect_request_hit_impact(Hit *,Vector *,int);
extern void player_get_position(Vector *), enemy_clear_hit_result(Hit *);
extern float frame_get_seconds(void), math_vector_heading(Vector *), math_wrap_angle(float), cosf(float);
extern void sound_se_play_at(int,Vector *,int,int,float,float);
extern void deb_clear_shared_flag_6(Controller *), deb_set_alert_hurt(Controller *);
extern int deb_check_stagger(Controller *);
extern void deb_spawn_blood(Controller *,Hit *,Vector *,Entity *,int);

extern void enemy_clear_flags(Entity *,int);
extern int map_get_room(void), game_data_get_costume(void);

static inline int canRecover(Controller *ctrl)
{
    return ctrl->entity->hit.maximum > ctrl->entity->hit.health;
}

static inline int overLimit(Controller *ctrl)
{
    return ctrl->entity->hit.maximum < ctrl->entity->hit.health;
}

static inline void recover(Controller *ctrl, float value)
{
    float *health;
    int result;
    result = canRecover(ctrl);
    health = &ctrl->entity->hit.health;
    if (result) {
        *health += value;
        result = overLimit(ctrl);
        health = &ctrl->entity->hit.health;
        if (result) *health = ctrl->entity->hit.maximum;
    }
}

static inline void emit(Entity *actor, int id)
{
    float range = 10000.0f;
    sound_se_play_at(id,&actor->position,0,0,1.0f,range);
}

void deb_handle_damage(Controller *ctrl)
{
    Entity *actor;
    Hit *hit;
    float value;
    int result;
    actor = ctrl->entity;
    battle_collect_hits(actor);
    hit = &actor->hit;
    ctrl->interval += frame_get_seconds();
    switch (ctrl->state) {
    case 0:
        value = frame_get_seconds();
        value = ctrl->decay * value;
        if (ctrl->stagger > value) {
            ctrl->stagger -= value;
        }
        else {
            ctrl->stagger = 0;
        }
        recover(ctrl, ctrl->recovery * frame_get_seconds());
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 4:
        result = battle_attack_get_hit_type(hit->type);
        switch (result) {
        case 1:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->last = hit->type;
            ctrl->force += hit->force;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xd);
                }
                else {
                    enemy_set_action(ctrl,0xe);
                }
                enemy_set_state(ctrl,1);
                deb_set_alert_hurt(ctrl);
                if (hit->type == 0x25) {
                    ctrl->dx = 64000;
                    ctrl->dz = 64000;
                    hit->health -= hit->damage * 3.0f;
                    ctrl->stagger += hit->force;
                }
                else {
                    ctrl->dx = -1024;
                    ctrl->dz = -1280;
                }
                ctrl->delay = ctrl->factor * 10.0f;
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
                break;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 2:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->force += hit->force;
            ctrl->last = hit->type;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if ((ctrl->state == 4) ||
                      (ctrl->stagger < ctrl->threshold)) break;
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xd);
                }
                else {
                    enemy_set_action(ctrl,0xe);
                }
                enemy_set_state(ctrl,4);
                deb_set_alert_hurt(ctrl);
                ctrl->dx = -1024;
                ctrl->dz = -1280;
                ctrl->delay = ctrl->factor * 10.0f;
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 3:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->force += hit->force;
            ctrl->last = hit->type;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                enemy_set_state(ctrl,1);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x11);
                    ctrl->dx = -1024;
                }
                else {
                    enemy_set_action(ctrl,0x12);
                    ctrl->dx = -1024;
                }
                ctrl->dz = -1280;
                ctrl->delay = ctrl->factor * 10.0f;
                deb_set_alert_hurt(ctrl);
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 4:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->force += hit->force;
            ctrl->last = hit->type;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x14);
                }
                else {
                    enemy_set_action(ctrl,0x13);
                }
                enemy_set_state(ctrl,1);
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                ctrl->dx = -1024;
                ctrl->delay = ctrl->factor * 10.0f;
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                emit(actor,0x4291);
                ctrl->interval = 0.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 5:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->force += hit->force;
            ctrl->last = hit->type;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f && ctrl->state != 2) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,2);
                }
                else {
                    if ((value >= 0.0f) || (ctrl->state == 3)) break;
                    enemy_set_action(ctrl,0x13);
                    enemy_set_state(ctrl,3);
                }
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                ctrl->dx = -1280;
                ctrl->delay = ctrl->factor * 10.0f;
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 6:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->force += hit->force;
            ctrl->last = hit->type;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,0x15);
                enemy_set_state(ctrl,1);
                deb_set_alert_hurt(ctrl);
                if ((hit->type == 0x21) || (hit->type == 0x24)) {
                    ctrl->dz = 64000;
                    ctrl->dx = -1280;
                }
                else {
                    ctrl->dz = -1280;
                    ctrl->dx = -1024;
                }
                ctrl->delay = ctrl->factor * 10.0f;
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 7:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->force += hit->force;
            ctrl->last = hit->type;
            result = deb_check_stagger(ctrl);
            if (result != 0) {
                if (ctrl->state == 4) break;
                enemy_set_action(ctrl,0x15);
                enemy_set_state(ctrl,4);
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                ctrl->dx = -1280;
                ctrl->delay = ctrl->factor * 10.0f;
                player_get_position(&ctrl->position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            break;
        case 8:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->last = hit->type;
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            value = cosf(value);
            if (value <= 0.0f) {
                enemy_set_action(ctrl,0xf);
            }
            else {
                enemy_set_action(ctrl,0x10);
            }
            enemy_set_state(ctrl,5);
            deb_set_alert_hurt(ctrl);
            ctrl->dz = -1280;
            player_get_position(&ctrl->position);
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            ctrl->count++;
            ctrl->delay = ctrl->factor * 10.0f;
            if (ctrl->interval > 0.5f) {
                emit(actor,0x4292);
                ctrl->interval = 0.0f;
            }
        }
        break;
    case 0xb:
        result = battle_attack_get_hit_type(hit->type);
        switch (result) {
        case 2:
        case 5:
        case 7:
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            hit->health -= hit->damage;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            if (ctrl->interval > 0.5f) {
                emit(actor,0x4292);
                ctrl->interval = 0.0f;
            }
            break;
        case 4:
        case 6:
            hit->health -= hit->damage;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 0:
            break;
        case 1:
            hit->health -= hit->damage;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
            break;
        default:
            hit->health -= hit->damage;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
            break;
        }
        break;
    case 5:
        if (hit->type == 6 || hit->type == 0x32 || hit->type == 0x33 || hit->type == 0x34 ||
            hit->type == 0x35 || hit->type == 0x49 || hit->type == 0x4b || hit->type == 0x4c ||
            hit->type == 0x30 || hit->type == 0x31) {
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->stagger += hit->force;
            ctrl->last = hit->type;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xf);
                }
                else {
                    enemy_set_action(ctrl,0x10);
                }
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                player_get_position(&ctrl->position);
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 7:
        recover(ctrl, ctrl->recovery * frame_get_seconds() * 4.0f);
        result = battle_attack_get_hit_type(hit->type);
        switch (result) {
        case 1:
        case 2:
            ctrl->impact *= 1.5f;
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                emit(actor,0x4292);
                ctrl->interval = 0.0f;
            }
            break;
        case 3:
        case 4:
        case 6:
            ctrl->impact *= 1.5f;
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 9:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->position);
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 5:
        case 7:
            deb_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.5f;
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->position);
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 8:
            deb_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.2f;
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1d);
                enemy_set_state(ctrl,8);
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                player_get_position(&ctrl->position);
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            break;
        }
        break;
    case 8:
        if (hit->type == 6 || hit->type == 0x32 || hit->type == 0x33 || hit->type == 0x34 ||
            hit->type == 0x35 || hit->type == 0x49 || hit->type == 0x4b || hit->type == 0x4c ||
            hit->type == 0x30 || hit->type == 0x31) {
            deb_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.2f;
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1f);
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                player_get_position(&ctrl->position);
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 9:
        recover(ctrl, ctrl->recovery * frame_get_seconds() * 4.0f);
        result = battle_attack_get_hit_type(hit->type);
        switch (result) {
        case 1:
        case 2:
            ctrl->impact *= 1.5f;
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 3:
        case 4:
        case 6:
            ctrl->impact *= 1.5f;
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 9:
            deb_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->position);
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 5:
        case 7:
            deb_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.5f;
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->position);
            deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 8:
            deb_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.2f;
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1e);
                enemy_set_state(ctrl,10);
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                player_get_position(&ctrl->position);
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            break;
        }
        break;
    case 10:
        if (hit->type == 6 || hit->type == 0x32 || hit->type == 0x33 || hit->type == 0x34 ||
            hit->type == 0x35 || hit->type == 0x49 || hit->type == 0x4b || hit->type == 0x4c ||
            hit->type == 0x30 || hit->type == 0x31) {
            deb_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.2f;
            hit->health -= hit->damage;
            ctrl->last = hit->type;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x20);
                deb_set_alert_hurt(ctrl);
                ctrl->dz = -1280;
                player_get_position(&ctrl->position);
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 0xf:
        result = battle_attack_get_hit_type(hit->type);
        if (result != 0) {
            if (battle_attack_get_hit_type(hit->type) == 3 || battle_attack_get_hit_type(hit->type) == 4 ||
                battle_attack_get_hit_type(hit->type) == 6) {
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            else if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            enemy_set_action(ctrl,0x21);
            enemy_set_state(ctrl,0xb);
            ctrl->impact = 0;
            enemy_clear_flags(actor,8);
            ctrl->dz = -1280;
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
        }
        break;
    case 0x10:
        result = battle_attack_get_hit_type(hit->type);
        if (result != 0) {
            if (battle_attack_get_hit_type(hit->type) == 3 || battle_attack_get_hit_type(hit->type) == 4 ||
                battle_attack_get_hit_type(hit->type) == 6) {
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            else if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            enemy_set_action(ctrl,0x22);
            enemy_set_state(ctrl,0xb);
            ctrl->impact = 0;
            enemy_clear_flags(actor,8);
            ctrl->dz = -1280;
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
        }
        break;
    case 0x11:
        result = battle_attack_get_hit_type(hit->type);
        if (result != 0) {
            if (battle_attack_get_hit_type(hit->type) == 3 || battle_attack_get_hit_type(hit->type) == 4 ||
                battle_attack_get_hit_type(hit->type) == 6) {
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x4291,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            else if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x4292,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            enemy_set_action(ctrl,0x23);
            enemy_set_state(ctrl,0xb);
            ctrl->impact = 0;
            enemy_clear_flags(actor,8);
            ctrl->dz = -1280;
            player_get_position(&ctrl->position);
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
        }
        break;
    case 0xc:
        result = battle_attack_get_hit_type(hit->type);
        if (((result != 0) && (ctrl->actionTime != 0)) && (4 < ctrl->cycles)) {
            ctrl->cycles = 0;
            deb_clear_shared_flag_6(ctrl);
            ctrl->chance *= 0.5f;
            if (ctrl->action == 0x28) {
                enemy_set_action(ctrl,0x2a);
            }
            else {
                if (ctrl->action == 0x29) {
                    enemy_set_action(ctrl,0x2b);
                }
            }
            if (hit->type == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                deb_spawn_blood(ctrl,hit,&hit->direction,actor,0);
            }
        }
        break;
    }
    if ((ctrl->state == 0 || ctrl->state == 0x12) &&
        (hit->flagsA == 1 || hit->flagsB == 1) &&
        map_get_room() == 0x7f && (game_data_get_costume() & 0xff) == 3) {
        sound_se_play_at(0x345c,&actor->position,0,0,1.0f,10000.0f);
    }
    enemy_clear_hit_result(hit);
    ctrl->time += frame_get_seconds();
    hit->status = 0;
}

