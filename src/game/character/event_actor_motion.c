/* character/event_actor_motion: 0x00143100 to 0x001433a0. The grouping is likely. */

#include "game/character/event_actor_motion.h"
#include "game/character/character_core.h"
#include "game/map/room_lookup.h"

/* Provisional actor layout and clip lookup. */
typedef struct {
    int head[2], update_step;
    unsigned short kind;
    char pad[18];
    float pos[3], state[25], target[3], params[66], health_percent;
} Actor;
/* Indexed animation descriptor and repeat mode. */
typedef struct { int words[3]; } Entry;

extern void event_actor_update(Actor *);
extern void skeleton_reset_rest_pose(Actor *, float);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(Actor *));
extern void character_set_cutscene_callback(void *, void (*)(Actor *));
extern void character_start_animation(void *, int, int, void *, void *);
extern Entry event_actor_animation_table[];
extern char event_actor_101e_start_clip[];
extern char event_actor_101f_room_d0_start_clip[];
extern char event_actor_101f_room_c5_start_clip[];
extern char event_actor_101f_start_clip[];
extern char event_actor_1038_start_clip[];
extern char event_actor_103d_start_clip[];
extern char event_actor_1020_start_clip[];
extern char event_actor_103e_start_clip[];
extern char event_actor_1043_start_clip[];
extern char event_actor_1024_start_clip[];
extern char event_actor_1033_start_clip[];
extern char event_actor_104e_start_clip[];
extern char event_actor_104f_start_clip[];
extern char event_actor_101c_start_clip[];

int event_actor_disable_animation(int arg0)
{
    character_set_animation_disabled((void *)arg0, 1);
    return 0;
}

void event_actor_update(Actor *actor)
{
    char *clip;
    int found = 1;
    switch (actor->update_step) {
    case 0:
        switch (actor->kind) {
        case 0x101e: clip = event_actor_101e_start_clip; break;
        case 0x101f:
            switch (map_get_room()) {
            case 0xc5: clip = event_actor_101f_room_c5_start_clip; break;
            case 0xd0: clip = event_actor_101f_room_d0_start_clip; break;
            case 0xc7:
            default: clip = event_actor_101f_start_clip; break;
            }
            break;
        case 0x1038: clip = event_actor_1038_start_clip; break;
        case 0x1020: clip = event_actor_1020_start_clip; break;
        case 0x103e: clip = event_actor_103e_start_clip; break;
        case 0x103d: clip = event_actor_103d_start_clip; break;
        case 0x1043: clip = event_actor_1043_start_clip; break;
        case 0x1024: clip = event_actor_1024_start_clip; break;
        case 0x1033: clip = event_actor_1033_start_clip; break;
        case 0x104e: clip = event_actor_104e_start_clip; break;
        case 0x104f: clip = event_actor_104f_start_clip; break;
        case 0x101c: clip = event_actor_101c_start_clip; break;
        default: found = 0; break;
        }
        if (found) character_start_animation(actor, 0, 0, clip, character_get_animation_data(actor));
        else {
            event_actor_disable_animation((int)actor);
            skeleton_reset_rest_pose(actor, 1.0f);
        }
        actor->update_step++;
        break;
    case 1:
        switch (actor->kind) {
        case 0x103d:
            actor->target[0] = actor->pos[0];
            actor->target[1] = -900.0f;
            actor->target[2] = actor->pos[2] - 400.0f;
            actor->health_percent = 100.0f;
            break;
        }
        break;
    }
}

void event_actor_install_callbacks(char *arg0)
{
    character_set_update_callback((void *)arg0, event_actor_update);
    character_set_cutscene_callback((void *)arg0, 0);
}

void event_actor_play_animation(void *actor, unsigned short id, int repeat)
{
    Entry *e = &event_actor_animation_table[id - 10000];
    void *v = character_get_animation_data(actor);
    character_start_animation(actor, 0, repeat ? 4 : 2, e, v);
}
