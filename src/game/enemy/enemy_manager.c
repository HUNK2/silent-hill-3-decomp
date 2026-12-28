/* enemy/enemy_manager: 0x0022e9b0 to 0x0022fe80. The grouping is well supported. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_manager.h"
#include "game/combat/battle_interface.h"
#include "game/enemy/enemy_aid.h"
#include "game/enemy/enemy_ap2.h"
#include "game/enemy/enemy_apb.h"
#include "game/enemy/enemy_bhr.h"
#include "game/enemy/enemy_ckn.h"
#include "game/enemy/enemy_deb.h"
#include "game/enemy/enemy_ded1.h"
#include "game/enemy/enemy_lie_lix.h"
#include "game/enemy/enemy_nse.h"
#include "game/enemy/enemy_one.h"
#include "game/enemy/enemy_shb.h"
#include "game/item/placed_bait.h"
#include "game/main/frame_time.h"

typedef struct Descriptor Descriptor;
typedef struct Entry2 Entry2;
typedef struct Record Record;
typedef struct Slot Slot;
typedef struct Animation Animation;
typedef struct Entity Entity;

typedef struct { char pad[0x24]; float dead_seconds; char beforeRemaining[0x24]; float health,max_health,health_percent; } Timer;
struct Animation {
    char reserved00[0x150];
    Timer timer;
    char reserved1a8[0x18];
    int status_flags;
};
struct Entity {
    void (*update_callback)(Entity *);
    Animation *character;
    char pad08[344];
    unsigned char slot_number;
    char pad161[15];
};
struct Base22 {
    Entity entries[32];
    short f2e00;
    short f2e02;
    unsigned int f2e04;
};
/* Find the first inactive slot and initialize it with the given value. */
typedef struct {
    char update_callback[4];
    int character;
    char opaque[0x158];
    unsigned char slot_number;
    char tail[0xf];
} Entry;
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register preservation through direct calls is inferred from Ghidra. */
/* Register-based calling conventions are inferred and need review. */
struct Descriptor {
    char unused[12];
    unsigned short kind;
    unsigned short id;
    char beforeFlags[432];
    unsigned int status_flags;
};
struct Entry2 {
    int update_callback;
    Descriptor *character;
    char pad08[344];
    unsigned char slot_number;
    char pad161[15];
};
struct Record {
    unsigned char fields[12];
    unsigned short kind;
    unsigned short id;
    unsigned char reserved[356];
    float dead_seconds;
    char reserved178[0x48];
    unsigned int status_flags;
};
struct Slot {
    int update_callback;
    Record *character;
    unsigned char fields[344];
    unsigned char slot_number;
    unsigned char pad[15];
};
typedef struct{void*update_callback;void*character;}S;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: enemy_get_down_time @ 0x0022f0e0 (72 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): e7701d9334deb341e0427dc5e1cf73daaffd5544afcd90156302d159309f7575
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
/* Gain above the threshold records the aligned event position. */
typedef struct {
    unsigned char reserved[0x2e21];
    unsigned char heard_sound_is_valid;
    unsigned char unknown[0xe];
    float heard_sound_position[4];
    float heard_sound_gain;
} EventState;

typedef struct { char pad[0x160]; unsigned char slot_number; } S_22fa20;
 typedef struct { char pad[0x2e10]; char alert_position[16]; unsigned char alert_owner_slot; } G;
/* The destination and stored position are 16-byte aligned. */
typedef struct {
    unsigned char reserved[0x2e10];
    float alert_position[4];
    unsigned char alert_owner_slot;
} EventState_22fa90;
typedef struct Sub {
    char pad0[0xc];
    unsigned short f0c;
} Sub;
typedef struct Obj {
    char update_callback[0x4];
    Sub *character;
} Obj;

extern void *memset(void *, int, unsigned);
extern int sound_se_play_at(int, const float *, int, int, float, float);
extern int enemy_get_first_room_lure(Vector *);
extern int enemy_get_next_room_lure(Vector *);
extern void player_get_position(void *);
extern float math_wrap_angle(float);
extern float math_vector_heading(const Vector *);
extern void collision_ray_test(int *, void *, void *, void *, int);
extern void character_set_cutscene_callback(void*,void*);
extern void one_init(Obj *);
extern void one_restore_dead_state(Obj *);
extern void one_stop_loop_sound_on_deactivate(unsigned char *);
extern void smb_init(Obj *);
extern void smb_resume_loop_sound(unsigned char *);
extern void smb_suspend_loop_sound(unsigned char *);
extern int enemy_cutscene_callback_none_alt;
extern void enemy_update_death_time(Entity *p);
extern void enemy_init_by_kind(Obj *a0);
extern void enemy_restore_by_kind(Obj *a0);
extern void aid_restore_dead(Obj *);
extern void aid_suspend_loop_sound(unsigned char *);
extern void ckn_init(Obj *);
extern void ckn_restore_dead(Obj *);
extern void ckn_suspend_loop_sound(unsigned char *);
extern void nse_init(Obj *);
extern void nse_restore_dead(Obj *);
extern void deb_init(Obj *);
extern void deb_restore_dead(Obj *);
extern void deb_suspend_loop_sound(unsigned char *);
extern void apb_resume_loop_sound(unsigned char *);
extern void apb_suspend_loop_sound(unsigned char *);
extern void fly_init(Obj *);
extern void fly_resume_loop_sound(unsigned char *);
extern void fly_suspend_loop_sound(unsigned char *);
extern void fly_restore_dead(Obj *);
extern unsigned placed_bait_get_next(void);
extern void ap2_restore_dead(Obj *);
extern void ap2_resume_loop_sound(unsigned char *);
extern void ap2_suspend_loop_sound(unsigned char *);
extern void hpb_init(Obj *);
extern void hpb_resume_loop_sound(unsigned char *);
extern void hpb_suspend_loop_sound(unsigned char *);
extern void shb_restart_loop_sound_on_activate(unsigned char *);
extern void shb_stop_sounds_on_deactivate(unsigned char *);
extern void rod_init(Obj *);
extern void mry_init(Obj *);
extern void bhr_init(Obj *);
extern void bhr_suspend_loop_sound(unsigned char *);
extern void lie_restore_state(Obj *);
extern void lie_suspend_loop_sound(unsigned char *);
extern void lix_restore_state(Obj *);
extern void lix_suspend_loop_sound(unsigned char *);
extern void enemy_20c_init(Obj *);
extern struct Base22 enemy_manager_alt;
extern short enemy_manager_step;
extern short enemy_manager_substep;
extern signed char enemy_heard_sound_is_valid;
extern int enemy_heard_sound_gain;
extern unsigned int enemy_shared_flags;
extern unsigned int enemy_boss_defeated_flags;

void enemy_clear_slots(void)
{
    extern unsigned char enemy_manager[];
    memset(enemy_manager, 0, 0x2e50);
}

void enemy_reset_shared_state(void)
{
    extern signed char enemy_alert_owner_slot;
    enemy_manager_substep = 0;
    enemy_shared_flags = (unsigned int)(0);
    enemy_alert_owner_slot = 0;
    enemy_heard_sound_is_valid = 0;
}

void enemy_reset_shared_signals(void)
{
    extern signed char enemy_alert_owner_slot;
    enemy_shared_flags = (unsigned int)(0);
    enemy_alert_owner_slot = 0;
    enemy_heard_sound_is_valid = 0;
    enemy_heard_sound_gain = 0;
}

void enemy_update_all(void)
{
    short phase = enemy_manager_step;
    struct Base22 *base = &enemy_manager_alt;
    int i;

    switch (phase) {
    case 0:
        ++base->f2e00;
        /* Fall through. */
    case 1:
        switch (base->f2e02) {
        case 0:
            base->f2e04 = 0;
            ++base->f2e02;
            /* Fall through. */
        case 1:
            base->f2e04 &= 0xc0;
            base->f2e04 |= player_is_invulnerable() << 2;
            base->f2e04 |= battle_is_player_downed() << 3;
            base->f2e04 |= battle_is_player_being_knocked_down() << 4;
            base->f2e04 |= player_is_held() << 5;
            i = 0;
            do {
                Entity *entry = (Entity *)base;
                if (entry->slot_number != 0 && (entry->character->status_flags & 0x2000)) {
                    entry->update_callback(entry);
                    enemy_update_death_time(entry);
                }
                ++i;
                base = (struct Base22 *)(entry + 1);
            } while (i < 32);
            enemy_clear_heard_sound();
            break;
        }
        break;
    }
}

void enemy_create(char *value)
{
    extern Entry enemy_manager[32];
    int i;
    Entry *entry = enemy_manager;
    for (i = 0; i < 32; ++i, ++entry) {
        if (entry->slot_number == 0) {
            entry->character = (int)value;
            entry->slot_number = i + 1;
            enemy_init_by_kind((Obj *)entry);
            return;
        }
    }
}

void enemy_delete(const Descriptor *desc)
{
    extern Entry2 enemy_manager[32];
    int iVar1;
    Entry2 *entry;

    entry = enemy_manager;
    iVar1 = 0;
    do {
        if (entry->slot_number) {
            if ((entry->character->kind == desc->kind) &&
                  (entry->character->id == desc->id)) {
                enemy_suspend((unsigned)desc->kind,(unsigned)desc->id);
                memset(entry,0,sizeof *entry);
            }
        }
        iVar1 = iVar1 + 1;
        ++entry;
    } while (iVar1 < 0x20);
}

int enemy_count_by_kind(unsigned arg0)
{
    extern unsigned char enemy_manager[];
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = 0;
    iVar3 = (int)enemy_manager;
    iVar2 = 0;
    do {
        if ((*(unsigned char *)(iVar3 + 0x160) != '\0') && (*(unsigned short *)(*(int *)(iVar3 + 4) + 0xc) == arg0)) {
            iVar1 = iVar1 + 1;
        }
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 0x170;
    } while (iVar2 < 0x20);
    return iVar1;
}

Entry2 *enemy_find_by_kind(unsigned model,int nth)
{
    extern Entry2 enemy_manager[];
    Entry2 *slot=enemy_manager;
    int index;
    if(!nth) return 0;
    index=0;
    do {
        if(slot->slot_number && slot->character->kind==model && --nth==0) return slot;
        ++index;
        ++slot;
    } while(index<32);
    return 0;
}

void enemy_restore_all(void)
{
    extern unsigned char enemy_manager[];
    int iVar1;
    int iVar2;

    iVar2 = (int)enemy_manager;
    iVar1 = 0;
    do {
        if (*(unsigned char *)(iVar2 + 0x160) != '\0') {
            enemy_restore_by_kind((Obj *)iVar2);
        }
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x170;
    } while (iVar1 < 0x20);
}

void enemy_resume(int a0, int a1) {
    extern Entry2 enemy_manager[0x20];
    int i;
    Entry2 *e = enemy_manager;
    for (i = 0; i < 0x20; i++, e++) {
        if (e->slot_number != 0 && e->character->kind == a0 && e->character->id == a1) {
            if (!(e->character->status_flags & 0x2000)) {
                battle_set_character_active((unsigned short)a0, (unsigned short)a1, 1);
                enemy_resume_by_kind((unsigned char *)e);
            }
            return;
        }
    }
}

void enemy_suspend(unsigned model,unsigned part)
{
    extern Entry2 enemy_manager[];
    int index=0;
    Entry2 *slot=enemy_manager;
    do {
        if(slot->slot_number && slot->character->kind==model && slot->character->id==part){
            if(slot->character->status_flags&0x2000){
                battle_set_character_active((unsigned short)model,(unsigned short)part,0);
                enemy_suspend_by_kind((unsigned char *)slot);
            }
            return;
        }
        ++index;
        ++slot;
    } while(index<32);
}

int enemy_is_active(int first, int second)
{
    extern Slot enemy_manager[32];
    int i;
    const Slot *slot = enemy_manager;
    for (i = 0; i < 32; ++i, ++slot) {
        if (slot->slot_number && slot->character->kind == first && slot->character->id == second)
            return (slot->character->status_flags & 0x2000) != 0;
    }
    return -1;
}

void enemy_set_update_callback(S*a0,void*a1){a0->update_callback=a1;character_set_cutscene_callback(a0->character,&enemy_cutscene_callback_none_alt);}

void enemy_cutscene_callback_none(void) {}

void enemy_update_death_time(Entity *p)
{
    Animation *a=p->character;
    Timer *t=&a->timer;
    t->health_percent=100.0f*(t->health/t->max_health);
    if (t->health<=0.0f && t->dead_seconds<3.0f) t->dead_seconds += frame_get_seconds();
}

unsigned int enemy_test_shared_flags(unsigned int x) {
     return enemy_shared_flags & x; }

 void enemy_set_shared_flag_6(void *unused1) {
     enemy_shared_flags |= 0x40; }

void enemy_clear_shared_flag_6(void *unused1) {
     enemy_shared_flags &= ~0x40u; }

 void enemy_set_shared_flag_7(void *unused1) {
     enemy_shared_flags |= 0x80; }

void enemy_clear_shared_flag_7(void *unused1) {
     enemy_shared_flags &= ~0x80u; }

/* Field types and callback signatures are inferred from register use. */

int enemy_is_down(unsigned char * object0)
{
    int value0;

    value0 = *(int *)(object0 + 0x1c0);
    return (value0 & 8);
}

float enemy_get_death_time(const Record *match)
{
    extern Slot enemy_manager[32];
    int i;
    const Slot *slot = enemy_manager;
    for (i = 0; i < 32; ++i, ++slot) {
        if (slot->slot_number && slot->character->kind == match->kind &&
                           slot->character->id == match->id)
            return slot->character->dead_seconds;
    }
    return -1.0f;
}

#define true 1
#define false 0
float enemy_get_down_time(u8 *a0, float a1) {
    float t = 1.0f - (*(float *)(a0 + 0x19c) / *(float *)(a0 + 0x1a0));
    float r = a1 * (t * t);
    if (r < 2.0f) {
        r = 2.0f;
    }
    return r;
}
#undef true
#undef false

 void enemy_set_boss_defeated(unsigned int n) {
     enemy_boss_defeated_flags |= 1u << n; }

int enemy_is_boss_defeated(unsigned i) {
     return (enemy_boss_defeated_flags & (1u<<i))!=0; }

int enemy_play_heard_sound(int sound, const float *position, int channel, float gain)
{
    extern EventState enemy_manager;
    EventState *state = &enemy_manager;
    if (gain > 0.3f) {
        state->heard_sound_is_valid = 1;
        sh3_copy_quad(state->heard_sound_position, position);
        state->heard_sound_gain = gain;
    }
    return sound_se_play_at(sound, position, 0, channel, gain, 10000.0f);
}

/* Signature and global addresses provisional. */  void enemy_clear_heard_sound(void) { *(char *)0x1f2a581 = 0; }

int enemy_get_heard_sound(float *position, float *gain)
{
    extern EventState enemy_manager;
    EventState *state = &enemy_manager;
    if (state->heard_sound_is_valid) {
        sh3_copy_quad(position, state->heard_sound_position);
        *gain = state->heard_sound_gain;
        return 1;
    }
    return 0;
}

int enemy_is_line_blocked(int arg0, int arg1, int arg2)
{
    int result[16];
    collision_ray_test(result, (void *)arg0, (void *)arg1, (void *)arg2, 0x83e);
    if (result[0] == 0 || result[0] == 3)
        return 0;
    return 1;
}

int enemy_is_in_sector(const Vector *point, const Vector *origin,
                 float heading, float halfAngle, float maxDistance)
{
    Vector difference;
    float angle, upper, lower;

    if (sh3_distance3(point->v, origin->v) <= maxDistance) {
        sh3_vu_sub4(&difference, point, origin);
        angle = math_vector_heading(&difference);
        upper = math_wrap_angle(heading + halfAngle);
        lower = math_wrap_angle(heading - halfAngle);
        if (!(upper < lower)) {
            if (!(angle < lower) && angle <= upper)
                return 1;
        } else {
            if (!(angle < lower) || angle <= upper)
                return 1;
        }
    }
    return 0;
}

int enemy_is_in_ring_sector(const Vector *point, const Vector *origin,
                 float heading, float halfAngle, float minDistance, float maxDistance)
{
    Vector difference;
    float angle, upper, lower;

    float distance = sh3_distance3(point->v, origin->v);

    if (distance <= maxDistance && !(distance < minDistance)) {
        sh3_vu_sub4(&difference, point, origin);
        angle = math_vector_heading(&difference);
        upper = math_wrap_angle(heading + halfAngle);
        lower = math_wrap_angle(heading - halfAngle);
        if (!(upper < lower)) {
            if (!(angle < lower) && angle <= upper)
                return 1;
        } else {
            if (!(angle < lower) || angle <= upper)
                return 1;
        }
    }
    return 0;
}

int enemy_is_in_clear_sector(const void *scene, const Vector *point, const Vector *origin,
                 float heading, float halfAngle, float minDistance, float maxDistance)
{
    Vector difference;
    float angle, upper, lower;

    float distance = sh3_distance3(point->v, origin->v);

    if (distance <= maxDistance && !(distance < minDistance)) {
        sh3_vu_sub4(&difference, point, origin);
        angle = math_vector_heading(&difference);
        upper = math_wrap_angle(heading + halfAngle);
        lower = math_wrap_angle(heading - halfAngle);
        if (!(upper < lower)) {
            if (!(angle < lower) && angle <= upper && !enemy_is_line_blocked((int)scene, (int)origin, (int)point))
                return 1;
        } else {
            if ((!(angle < lower) || angle <= upper) && !enemy_is_line_blocked((int)scene, (int)origin, (int)point))
                return 1;
        }
    }
    return 0;
}

int enemy_find_nearest_lure(unsigned *index, Vector *result, void *checkContext,
                 const Vector *origin, float x, float y, float z, float limit)
{
    Vector point;
    int found = 0;
    unsigned id;

    if (enemy_get_first_room_lure(&point)) {
        if (enemy_is_in_clear_sector(checkContext, &point, origin, x, y, z, limit)) {
            sh3_copy_quad(result, &point);
            limit = sh3_distance3(result->v, origin->v);
            found = 1;
        }
        while (enemy_get_next_room_lure(&point)) {
            if (enemy_is_in_clear_sector(checkContext, &point, origin, x, y, z, limit)) {
                sh3_copy_quad(result, &point);
                limit = sh3_distance3(result->v, origin->v);
                found = 1;
            }
        }
    }

    placed_bait_rewind();
    while ((id = placed_bait_get_next()) != 0xffff) {
        placed_bait_get_position(id, &point);
        if (enemy_is_in_clear_sector(checkContext, &point, origin, x, y, z, limit)) {
            sh3_copy_quad(result, &point);
            limit = sh3_distance3(result->v, origin->v);
            *index = id;
            found = 2;
        }
    }
    return found;
}

int enemy_find_nearest_bait(unsigned int *selectedId, Vector *selected, const Vector *origin,
                 float heading, float halfAngle, float minDistance, float maxDistance)
{
    extern unsigned int placed_bait_get_next(void);
    Vector point;
    unsigned int id;
    int found;
    placed_bait_rewind();
    found = 0;
    while ((id = placed_bait_get_next()) != 0xffff) {
        placed_bait_get_position(id, &point);
        if (enemy_is_in_ring_sector(&point, origin, heading, halfAngle, minDistance, maxDistance)) {
            sh3_copy_quad(selected, &point);
            maxDistance = sh3_distance3(selected->v, origin->v);
            *selectedId = id;
            found = 1;
        }
    }
    return found;
}

int enemy_consume_bait(void *p,float rate)
{
    float value=placed_bait_get_amount(p);
    value-=rate*frame_get_seconds();
    placed_bait_set_amount(p,value);
    return !(value<=0.0f);
}

void enemy_set_shared_alert(S_22fa20 *p) {
    extern G enemy_manager; G *g=&enemy_manager; if (!g->alert_owner_slot) { g->alert_owner_slot=p->slot_number; player_get_position(g->alert_position); } }

 void enemy_clear_shared_alert(unsigned char *p) {
    extern unsigned char enemy_alert_owner_slot;
    extern unsigned char enemy_manager[]; unsigned char *q=enemy_manager; if (enemy_alert_owner_slot==p[0x160]) q[0x2e20]=0; }

int enemy_get_shared_alert(float *position)
{
    extern EventState_22fa90 enemy_manager;
    EventState_22fa90 *state = &enemy_manager;
    if (state->alert_owner_slot) {
        sh3_copy_quad(position, state->alert_position);
        return 1;
    }
    return 0;
}

/* SH3_RODATA 0x003c4b00 */
void enemy_init_by_kind(Obj *a0) {
    switch (a0->character->f0c) {
    case 514: aid_init(a0); break;
    case 512: one_init(a0); break;
    case 513: ckn_init(a0); break;
    case 515: nse_init(a0); break;
    case 516: deb_init(a0); break;
    case 517: fly_init(a0); break;
    case 528: smb_init(a0); break;
    case 531: hpb_init(a0); break;
    case 520: ded1_init(a0); break;
    case 529: apb_init(a0); break;
    case 518: ap2_init(a0); break;
    case 532: shb_init(a0); break;
    case 519: rod_init(a0); break;
    case 521: mry_init(a0); break;
    case 533: bhr_init(a0); break;
    case 522: lie_init(a0); break;
    case 524: enemy_20c_init(a0); break;
    case 523: lix_init(a0); break;
    }
}

/* SH3_RODATA 0x003c4b60 */
void enemy_restore_by_kind(Obj *a0) {
    switch (a0->character->f0c) {
    case 514: aid_restore_dead(a0); break;
    case 512: one_restore_dead_state(a0); break;
    case 518: ap2_restore_dead(a0); break;
    case 522: lie_restore_state(a0); break;
    case 513: ckn_restore_dead(a0); break;
    case 517: fly_restore_dead(a0); break;
    case 515: nse_restore_dead(a0); break;
    case 516: deb_restore_dead(a0); break;
    case 523: lix_restore_state(a0); break;
    }
}

void enemy_resume_by_kind(unsigned char * object0)
{
    unsigned char * value0;
    unsigned short value1;

    value0 = *(unsigned char * *)(object0 + 4);
    value1 = *(unsigned short *)(value0 + 12);
    switch (value1) {
    case 0x202:
        aid_resume_loop_sound(object0);
        break;
    case 0x200:
        one_restart_loop_sound_on_activate(object0);
        break;
    case 0x201:
        ckn_resume_none(object0, value1);
        break;
    case 0x203:
        nse_resume_none(object0, value1);
        break;
    case 0x204:
        deb_resume_none(object0, value1);
        break;
    case 0x211:
        apb_resume_loop_sound(object0);
        break;
    case 0x206:
        ap2_resume_loop_sound(object0);
        break;
    case 0x214:
        shb_restart_loop_sound_on_activate(object0);
        break;
    case 0x20a:
        lie_resume_loop_sound(object0);
        break;
    case 0x20b:
        lix_resume_loop_sound(object0);
        break;
    case 0x205:
        fly_resume_loop_sound(object0);
        break;
    case 0x210:
        smb_resume_loop_sound(object0);
        break;
    case 0x213:
        hpb_resume_loop_sound(object0);
        break;
    case 0x215:
        bhr_resume_none(object0, value1);
        break;
    }
}

void enemy_suspend_by_kind(unsigned char * object0)
{
    unsigned char * value0;
    unsigned short value1;

    value0 = *(unsigned char * *)(object0 + 4);
    value1 = *(unsigned short *)(value0 + 12);
    switch (value1) {
    case 0x202:
        aid_suspend_loop_sound(object0);
        break;
    case 0x200:
        one_stop_loop_sound_on_deactivate(object0);
        break;
    case 0x201:
        ckn_suspend_loop_sound(object0);
        break;
    case 0x203:
        nse_suspend(object0);
        break;
    case 0x204:
        deb_suspend_loop_sound(object0);
        break;
    case 0x211:
        apb_suspend_loop_sound(object0);
        break;
    case 0x206:
        ap2_suspend_loop_sound(object0);
        break;
    case 0x214:
        shb_stop_sounds_on_deactivate(object0);
        break;
    case 0x20a:
        lie_suspend_loop_sound(object0);
        break;
    case 0x20b:
        lix_suspend_loop_sound(object0);
        /* fall through */
    case 0x205:
        fly_suspend_loop_sound(object0);
        break;
    case 0x210:
        smb_suspend_loop_sound(object0);
        break;
    case 0x213:
        hpb_suspend_loop_sound(object0);
        break;
    case 0x215:
        bhr_suspend_loop_sound(object0);
        break;
    }
}
