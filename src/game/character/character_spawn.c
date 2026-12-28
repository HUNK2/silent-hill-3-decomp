/* character/character_spawn: 0x00168e00 to 0x0016ba40. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-word-float-v1.h"
#include "game/character/character_spawn.h"
#include "game/animation/skeleton_pool.h"
#include "game/character/character_objects.h"
#include "game/enemy/enemy_manager.h"
#include "game/inventory/inventory.h"
#include "game/item/placed_bait.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"

typedef struct Slot Slot;
typedef struct Scene Scene;
typedef struct Obj Obj;
typedef struct Item Item;

typedef struct {
    int map;
    void *graph;
} MapEntry;
typedef struct {
    short first;
    short second;
} Edge;
typedef struct {
    signed char a;
    volatile signed char b;
} Pair;
typedef struct { char a[4]; short tag; char unknown[58]; } S;

struct Obj {
    char reserved00[12];
    unsigned short kind;
    unsigned short id;
    char reserved10[16];
    Vector position;
    char reserved30[400];
    unsigned int status_flags;
};
struct Slot {
    Obj *actor;
    unsigned short kind;
    unsigned short b;
    char reserved08[56];
};
typedef struct {
    short kind, id;
    int x, z;
    short y, angle, attributes, reserved12[2], mode;
} Placement;
typedef struct {
    short room;
    signed char variant;
    char reserved;
} Trigger;
struct Scene {
    char reserved00[0x10];
    Placement *placements;
    char reserved14[0x14];
    Trigger *lure_points;
};
typedef struct {
    int reserved00;
    short kind, id;
    int reserved08[2];
    Vector position, rotation;
    int attributes, mode, reserved38[2];
} Spawn;
typedef struct {
    int id;
    unsigned short type, value;
    unsigned char fields[0x38];
} Entry;
struct Item {
    unsigned char pad0[4];
    unsigned short f4;
    unsigned short number;
    unsigned char pad8[56];
};
typedef struct {
    int pad0;
    short f4;
    short f6;
} Obj_16a080;
typedef union { int word; float raw; } Coordinate;
typedef struct {
    short reserved0, id;
    Coordinate x, y;
    char reserved1[6];
    short flags;
} Entry_16b4e0;
typedef float Vector_16b650[4] __attribute__((aligned(16)));
typedef struct {
    short kind, index;
    int x, z;
    short y;
} Location;

typedef struct {
    Quad quad[2];
} Pair_16b7a0;
typedef struct {
    Pair_16b7a0 pair[2];
} MatrixView;
typedef struct {
    short id;
    short pad2;
    union { int coord; float raw; } x, y;
    int padC[3];
} Entry_16b8a0;
typedef struct {
    char pad0[0x10];
    Entry_16b8a0 *entries;
} List;
typedef struct {
    short a;
    short b;
} Pair_16b970;
typedef struct {
    unsigned short id;
    unsigned short value;
} Entry_16ba40;

extern int character_create(void *);
extern void *character_get_player(void);
extern int character_attach_model(void *);
extern void character_list_all(void *);
extern void *character_find(short, short);
extern const Scene *event_get_stage_table(void);
extern int room_graph_get_distance(const Edge *edges, short first, short second, long long visited);
extern void character_place_requested(void);
extern void character_delete_placed_enemy(Obj *a0);
extern int character_is_spawn_allowed(const Obj *object);
extern Obj *character_spawn(Obj_16a080 *o);
extern int character_can_spawn_entry(const Entry_16b4e0 *entry);
extern void event_get_locator_matrices(const MatrixView *[4], Quad *, int);
extern void player_get_position(Vector_16b650 *);
extern int memory_clear(void *, int);
extern int collision_map_is_loaded_at(const Vector *);
extern int character_model_link_character(unsigned short);
extern void character_get_position(float *, unsigned short, unsigned short);
extern void character_set_visible(void *, int);
extern int character_get_bone_count(int);
extern Obj *battle_get_enemy_target(int);
extern int battle_is_character_dead(void *);
extern int battle_is_character_active(int, int);
extern void battle_set_character_suspended(int, int, int);
extern int battle_is_character_suspended(unsigned short, unsigned short);
extern float battle_get_character_health(unsigned short, unsigned short);
extern void effect_request_blood_pool(Vector *, Obj *, int);
extern MapEntry character_area_room_graph_table[];
extern Pair character_enemy_keeping_area_pairs[];
extern int character_limited_spawn_ids[];
extern int character_allowed_placement_ids[];
extern Pair_16b970 character_suspended_enemy_table_alt[];
extern int enemy_room_lure_index;
extern unsigned char character_placement_was_requested;
extern unsigned event_flags_0[];
extern unsigned int event_flags_32;
extern unsigned event_flags_704;
extern unsigned int character_dead_enemy_flags_alt[];
extern const Obj *player_character;
extern unsigned int event_flags_544;

int character_get_room_distance(int a0, int a1) {
    int i;
    float pos[4];
    short r0, r1;
    int dist;
    for (i = 0; character_area_room_graph_table[i].map != 0; i++) {
        if (character_area_room_graph_table[i].map == map_get_area()) {
            break;
        }
    }
    if (character_area_room_graph_table[i].map == 0) {
        return 0;
    }
    character_get_position(pos, a0, a1);
    r0 = map_get_room();
    r1 = map_find_room_at(0, pos[0], pos[2]);
    dist = room_graph_get_distance((const Edge *)(character_area_room_graph_table[i].graph), r0, r1, 0);
    if (dist == -1) {
        return 0x400;
    }
    if (battle_get_character_health(a0, a1) <= 0.0f) {
        dist += 4;
    }
    return dist;
}

/* Shortest number of edges between two nodes, or -1. The list ends at first == 0.
   Each visited bit marks an edge already used on this path. */
int room_graph_get_distance(const Edge *edges, short first, short second, long long visited)
{
    int i;
    int best;
    int result;
    int bit;
    short node;

    if (first == second)
        return 0;
    if (first > second) {
        short saved = first;
        first = second;
        second = saved;
    }

    for (i = 0; (node = edges[i].first) != 0; i++) {
        if (first == node && second == edges[i].second)
            return 1;
    }

    best = -1;
    for (i = 0; (node = edges[i].first) != 0; i++) {
        bit = 1 << i;
        if (visited & bit)
            continue;
        if (first == node)
            result = room_graph_get_distance(edges, edges[i].second, second, visited + bit);
        else if (first == edges[i].second)
            result = room_graph_get_distance(edges, node, second, visited + bit);
        else
            result = -1;
        if (result != -1 && (best == -1 || best > result + 1))
            best = result + 1;
    }
    return best;
}

void character_delete_enemies_on_map_change(int first, int second)
{
    int offset;
    Pair *pair;
    int head;
    signed char entryFirst;
    if (first == 0x0b && second == 0x0c && ((event_flags_544 >> 3) & 1u)) {
        if (((event_flags_32 >> 18) & 1u) == 0)
            goto apply;
    }
    offset = 0;
    goto check;
compare:
    entryFirst = (signed char)head;
    if (first == entryFirst && second == pair->b)
        goto done;
    if (first == pair->b && second == entryFirst)
        goto done;
    offset += sizeof(Pair);
check:
    pair = (Pair *)((unsigned char *)character_enemy_keeping_area_pairs + offset);
    head = pair->a;
    if (head != 0)
        goto compare;
apply:
    if (global_flag_is_set(0x0c) == 0)
        character_delete_all_enemies();
done:
    return;
}

int character_ensure_player(void) { S s; int r=(int)character_get_player(); if (!r) { memory_clear(&s,0x40); s.tag=0x100; r=character_create(&s); } return r; }

 void character_update_placement(void) { character_place_requested(); }

void character_request_placement(void) { character_placement_was_requested = 1; }

void character_update_placement_by_distance(void)
{
    Slot slots[32];
    Vector eye, point;
    Spawn spawn;
    register int active = 0;
    register int allocated = 0;
    register Obj *actor;
    register const Placement *entry;
    register int i;
    register Obj *farthestPlaced, *farthestOther;
    float nearLimit, farLimit, distance, farthest;

    nearLimit = scene_get_far_distance();
    farLimit = 7500.0f + nearLimit;
    sh3_copy_quad(&eye, &player_character->position);
    if (!map_is_area_12(0))
        return;
    placed_bait_remove_distant();
    character_list_all(slots);

    for (entry = event_get_stage_table()->placements; entry && entry->kind; ++entry) {
        if (!character_placement_can_spawn((short *)entry))
            continue;
        actor = character_find(entry->kind, entry->id);
        if (actor) {
            ++allocated;
            sh3_copy_quad(&point, &actor->position);
            distance = sh3_spatial_distance(point.v, eye.v);
            if (battle_is_character_suspended(actor->kind, actor->id) &&
                distance < farLimit && !battle_is_character_dead(actor))
                battle_set_character_suspended(actor->kind, actor->id, 0);
            if (!collision_map_is_loaded_at(&actor->position) || battle_is_character_suspended(actor->kind, actor->id)) {
                character_suspend_enemy((int)actor);
            } else {
                character_set_visible(actor, 1);
                enemy_resume(actor->kind, actor->id);
                ++active;
            }
        } else {
            if (allocated > 8)
                continue;
            point.v[0] = entry->x;
            point.v[1] = entry->y;
            point.v[2] = entry->z;
            point.v[3] = 0.0f;
            distance = sh3_spatial_distance(point.v, eye.v);
            if (!collision_map_is_loaded_at(&point) || !(distance < farLimit))
                continue;

            memory_clear(&spawn, sizeof(spawn));
            spawn.kind = entry->kind;
            spawn.id = entry->id;
            sh3_transfer_quad(&point, &spawn.position);
            spawn.rotation.v[1] = 6.2831855f * entry->angle / 4096.0f;
            spawn.attributes = entry->attributes;
            spawn.mode = entry->mode;
            actor = character_spawn((Obj_16a080 *)&spawn);
            if (!actor)
                continue;
            character_set_visible(actor, 1);
            enemy_resume(actor->kind, actor->id);
            ++allocated;
            ++active;
            if (!character_is_spawn_allowed(actor)) {
                character_delete(actor->kind, actor->id);
                --allocated;
                --active;
            }
        }

        if ((actor->kind >> 8) == 2 && (actor->status_flags & 6) && (actor->status_flags & 0x2000))
            effect_request_blood_pool(&actor->position, actor, 1);
    }

    character_list_all(slots);
    if (active < 5 && allocated <= 8)
        return;

    farthest = 0.0f;
    farthestOther = 0;
    farthestPlaced = 0;
    for (i = 0; i < 32; ++i) {
        if (!slots[i].kind || (slots[i].kind >> 8) != 2)
            continue;
        actor = slots[i].actor;
        if (!battle_is_character_dead(actor))
            continue;
        sh3_copy_quad(&point, &actor->position);
        distance = sh3_spatial_distance(point.v, eye.v);
        if (!(distance <= farLimit)) {
            if (allocated > 8) {
                character_delete_placed_enemy(actor);
                --active;
                --allocated;
                continue;
            }
            if (active > 4) {
                character_suspend_enemy((int)actor);
                --active;
            }
            if (active == 0)
                break;
        }
        if (farthest < distance) {
            farthest = distance;
            farthestPlaced = actor;
        }
    }

    i = 4;
    actor = battle_get_enemy_target(i);
    if (actor) do {
        sh3_copy_quad(&point, &actor->position);
        distance = sh3_spatial_distance(point.v, eye.v);
        if (allocated > 8) {
            if (!(distance <= farLimit)) {
                character_delete_placed_enemy(actor);
                --active;
                --allocated;
            }
        } else if (active > 4) {
            if (!(distance <= farLimit)) {
                character_suspend_enemy((int)actor);
                --active;
            }
        } else if (farthest < distance) {
            farthest = distance;
            farthestOther = actor;
        }
        actor = battle_get_enemy_target(++i);
    } while (actor);

    if (farthestPlaced) {
        sh3_copy_quad(&point, &farthestPlaced->position);
        distance = sh3_spatial_distance(point.v, eye.v);
        if (!(distance <= nearLimit)) {
            if (allocated > 8) {
                character_delete_placed_enemy(farthestPlaced);
                return;
            }
            if (active > 4) {
                character_suspend_enemy((int)farthestPlaced);
                return;
            }
        }
    }
    if (farthestOther) {
        sh3_copy_quad(&point, &farthestOther->position);
        distance = sh3_spatial_distance(point.v, eye.v);
        if (!(distance <= nearLimit)) {
            if (allocated > 8)
                character_delete_placed_enemy(farthestOther);
            else if (active > 4)
                character_suspend_enemy((int)farthestOther);
        }
    }
}

void character_delete_placed_enemy(Obj *a0) {
    extern int character_dead_enemy_flags[];
    if (battle_is_character_dead(a0) != 0) {
        character_dead_enemy_flags[a0->id >> 5] |= 1 << (a0->id & 0x1f);
    }
    character_delete(a0->kind, a0->id);
}

void character_suspend_enemy(int arg0)
{
    int iVar1;

    iVar1 = (int)arg0;
    battle_set_character_suspended(*(unsigned short *)(iVar1 + 0xc), *(unsigned short *)(iVar1 + 0xe), 1);
    character_set_visible((void *)arg0, 0);
    enemy_suspend(*(unsigned short *)(iVar1 + 0xc), *(unsigned short *)(iVar1 + 0xe));
}

int character_is_spawn_allowed(const Obj *object)
{
    const int *row;
    int count = 0, id;
    for (row = character_limited_spawn_ids; (id = *row) != 0; ++row) {
        if (character_find(0x200, (short)id))
            ++count;
    }
    for (row = character_limited_spawn_ids; (id = *row) != 0; ++row) {
        if (object->kind == id) {
            int mode;
            if (id == 0x101 || id == 0x102)
                return 1;
            mode = (unsigned char)game_data_get_action_level();
            switch (mode) {
            case 1:
                break;
            case 2:
                if (((event_flags_544 >> 3) & 1) == 0)
                    return 0;
                break;
            default:
                if (mode > 0) {
                    if (((event_flags_544 >> 3) & 1) != 0) {
                        if (count <= 3)
                            continue;
                    }
                    return 0;
                }
                break;
            }
        }
    }
    return 1;
}

int character_has_living_enemy(void)
{
    Entry entries[32];
    int i;
    int offset;
    character_list_all(entries);
    i = 0;
    offset = 0;
    do {
        Entry *entry = (Entry *)((unsigned char *)entries + offset);
        int type = entry->type;
        if (type != 0 && ((int)(unsigned short)type >> 8) == 2) {
            if (battle_is_character_active(type, entry->value) != 0 && battle_is_character_dead((void *)entry->id) == 0)
                return 1;
        }
        ++i;
        offset += sizeof(Entry);
    } while (i < 32);
    return 0;
}

void character_create_weapon_and_mirrors(void)
{
    Item items[32];
    Item item;
    int special, i;
    unsigned flags = event_flags_704;
    if (((flags >> 11) & 1) == 0 && ((flags >> 12) & 1) && map_is_mirror_room(0))
        special = 1;
    else
        special = 0;

    character_list_all(items);
    for (i = 0; i < 32; ++i) {
        int id = items[i].f4;
        if (id == 0x180 || (id >> 8) == 8) {
            if (!special || (id >= 0x800 && id < 0x880))
                character_delete(id, items[i].number);
        }
    }

    memory_clear(&item, sizeof(item));
    if (inventory_get_weapon()) {
        int equipment = inventory_get_weapon_kind();
        unsigned short *id = &item.f4;
        *id = equipment;
        character_spawn((Obj_16a080 *)&item);
        if (map_is_mirror_room(0) && !special) {
            *id = inventory_get_weapon_kind() + 0x80;
            character_spawn((Obj_16a080 *)&item);
        }
    }
    player_set_weapon(inventory_get_weapon_kind());
    if (map_is_mirror_room(0) && !special) {
        item.f4 = 0x180;
        character_spawn((Obj_16a080 *)&item);
    }
}

Obj *character_spawn(Obj_16a080 *o) {
    int r;
    Obj *actor;

    for (;;) {
        if (character_count_free() != 0) {
            r = skeleton_pool_get_free_count();
            if (r > character_get_bone_count(o->f4)) {
                break;
            }
        }
        character_evict_farthest_enemy();
    }
    character_create(o);
    character_model_link_character(o->f4);
    actor = character_find(o->f4, o->f6);
    character_attach_model(actor);
    return actor;
}

void character_evict_farthest_enemy(void) {
    Item items[32];
    Item *best = 0;
    int bestScore = 0;
    int i, offset;
    character_list_all(items);
    for (i = 0, offset = 0; i < 32; i++, offset += sizeof(Item)) {
        Item *it = (Item *)((unsigned char *)items + offset);
        int id = it->f4;
        if (id != 0 && ((unsigned short)id >> 8) == 2) {
            int score = character_get_room_distance((unsigned short)id, it->number);
            if (score > bestScore) {
                best = it;
                bestScore = score;
            }
        }
    }
    if (battle_get_character_health(best->f4, best->number) <= 0.0f) {
        unsigned short idx = best->number;
        character_dead_enemy_flags_alt[idx >> 5] |= 1 << (idx & 0x1f);
    }
    character_delete(best->f4, best->number);
}

int character_placement_is_needed(short *entry)
{
    if (!character_can_spawn_entry((const Entry_16b4e0 *)entry)) return 0;
    switch (entry[9] & 0x7ff) {
    case 45:
        if (!((event_flags_0[0] >> 1) & 1)) return 0;
        break;
    case 46:
        if (((event_flags_0[0] >> 1) & 1)) return 0;
        break;
    case 94:
        if (!((event_flags_0[23] >> 8) & 1)) return 0;
        break;
    case 95:
        if (((event_flags_0[23] >> 8) & 1)) return 0;
        break;
    case 96:
        if (((event_flags_0[23] >> 8) & 1)) return 0;
        break;
    case 2:
        if (((event_flags_0[0] >> 2) & 1)) return 0;
        break;
    case 3:
        if (((event_flags_0[0] >> 3) & 1)) return 0;
        break;
    case 4:
        if (game_data_is_extra_available(10) || ((event_flags_0[0] >> 3) & 1)) return 0;
        break;
    case 5:
        if (!game_data_is_extra_available(10) || ((event_flags_0[0] >> 3) & 1)) return 0;
        break;
    case 6:
        if (((event_flags_0[0] >> 5) & 1)) return 0;
        break;
    case 8:
        if (((event_flags_0[0] >> 12) & 1)) return 0;
        break;
    case 9:
        if (game_data_is_extra_available(10) || ((event_flags_0[0] >> 12) & 1)) return 0;
        break;
    case 10:
        if (!game_data_is_extra_available(10) || ((event_flags_0[0] >> 12) & 1)) return 0;
        break;
    case 7:
        if (((event_flags_0[0] >> 6) & 1)) return 0;
        break;
    case 32:
        if (!((event_flags_0[79] >> 24) & 1)) return 0;
        break;
    case 33:
        if (((event_flags_0[79] >> 24) & 1)) return 0;
        break;
    case 11:
        if (((event_flags_0[0] >> 24) & 1)) return 0;
        break;
    case 12:
        if (((event_flags_0[0] >> 25) & 1)) return 0;
        break;
    case 13:
        if (game_data_is_extra_available(10) || ((event_flags_0[0] >> 25) & 1)) return 0;
        break;
    case 14:
        if (!game_data_is_extra_available(10) || ((event_flags_0[0] >> 25) & 1)) return 0;
        break;
    case 18:
        if (((event_flags_0[0] >> 31) & 1)) return 0;
        break;
    case 15:
        if (((event_flags_0[0] >> 27) & 1)) return 0;
        break;
    case 16:
        if (game_data_is_extra_available(10) || ((event_flags_0[0] >> 27) & 1)) return 0;
        break;
    case 17:
        if (!game_data_is_extra_available(10) || ((event_flags_0[0] >> 27) & 1)) return 0;
        break;
    case 21:
        if (((event_flags_0[1] >> 16) & 1)) return 0;
        if (!((event_flags_0[0] >> 27) & 1)) return 0;
        break;
    case 22:
        if (((event_flags_0[1] >> 17) & 1)) return 0;
        if (!((event_flags_0[0] >> 27) & 1)) return 0;
        break;
    case 31:
        break;
    case 19:
        if (((event_flags_0[0] >> 28) & 1)) return 0;
        break;
    case 34:
        if (!((event_flags_0[0] >> 5) & 1)) return 0;
        break;
    case 35:
        if (!((event_flags_0[3] >> 27) & 1)) return 0;
        break;
    case 36:
        if (((event_flags_0[5] >> 30) & 1)) return 0;
        break;
    case 37:
        if (!((event_flags_0[5] >> 30) & 1)) return 0;
        break;
    case 39:
        if (((event_flags_0[6] >> 5) & 1)) return 0;
        break;
    case 40:
        if (!((event_flags_0[0] >> 13) & 1)) return 0;
        break;
    case 41:
        if (((event_flags_0[11] >> 1) & 1)) return 0;
        break;
    case 42:
        if (!((event_flags_0[1] >> 19) & 1)) return 0;
        break;
    case 43:
        if (((event_flags_0[12] >> 21) & 1)) return 0;
        break;
    case 44:
        if (!((event_flags_0[12] >> 21) & 1)) return 0;
        break;
    case 24:
        if (((event_flags_0[1] >> 27) & 1)) return 0;
        if (!((event_flags_0[23] >> 8) & 1)) return 0;
        break;
    case 25:
        if (game_data_is_extra_available(10) || ((event_flags_0[1] >> 27) & 1)) return 0;
        if (!((event_flags_0[23] >> 8) & 1)) return 0;
        break;
    case 26:
        if (!game_data_is_extra_available(10) || ((event_flags_0[1] >> 27) & 1)) return 0;
        if (!((event_flags_0[23] >> 8) & 1)) return 0;
        break;
    case 23:
        if (!((event_flags_0[1] >> 27) & 1)) return 0;
        if (((event_flags_0[2] >> 23) & 1)) return 0;
        break;
    case 27:
        if (!((event_flags_0[2] >> 26) & 1)) return 0;
        break;
    case 28:
        if (game_data_is_extra_available(10) || !((event_flags_0[2] >> 26) & 1)) return 0;
        break;
    case 29:
        if (!game_data_is_extra_available(10) || !((event_flags_0[2] >> 26) & 1)) return 0;
        break;
    case 30:
        if (!((event_flags_0[2] >> 23) & 1)) return 0;
        break;
    case 47:
        if (!((event_flags_0[19] >> 9) & 1)) return 0;
        break;
    case 48:
        if (!((event_flags_0[7] >> 10) & 1)) return 0;
        break;
    case 92:
        if (!game_data_is_extra_available(10)) return 0;
        break;
    case 93:
        if (game_data_is_extra_available(10)) return 0;
        break;
    case 97:
        if (!((event_flags_0[3] >> 12) & 1)) return 0;
        break;
    case 98:
        return 0;
    }
    return 1;
}

int character_placement_can_spawn(short *entry)
{
    int *id;
    if (!character_placement_is_needed(entry)) return 0;
    if ((entry[0] >> 8) != 2) {
        for (id = character_allowed_placement_ids; *id; ++id)
            if (*id == entry[1]) goto check_code;
        return 0;
    } else if ((entry[0] >> 8) == 2) {
        if ((event_flags_0[79] >> 20) & 1) return 0;
        switch (map_get_area()) {
        case 7:
            if ((event_flags_0[12] >> 21) & 1) return 0;
            break;
        case 14:
            if ((event_flags_0[1] >> 15) & 1) return 0;
            break;
        default:
            if (map_is_area_12(0)) {
                if ((event_flags_0[79] >> 21) & 1) return 0;
            }
            break;
        }
    }
check_code:
    switch (entry[9] & 0x7ff) {
    case 1:
    case 96:
        return 0;
    case 32:
        if (!((event_flags_0[79] >> 24) & 1)) return 0;
        break;
    case 33:
        if (((event_flags_0[79] >> 24) & 1)) return 0;
        break;
    case 34:
        if (!((event_flags_0[0] >> 5) & 1)) return 0;
        break;
    case 35:
        if (!((event_flags_0[3] >> 27) & 1)) return 0;
        break;
    case 36:
        if (((event_flags_0[5] >> 30) & 1)) return 0;
        break;
    case 37:
        if (!((event_flags_0[5] >> 30) & 1)) return 0;
        break;
    case 38:
        if (!((event_flags_0[5] >> 30) & 1) || ((event_flags_0[6] >> 3) & 1)) return 0;
        break;
    case 39:
        if (((event_flags_0[6] >> 5) & 1)) return 0;
        break;
    case 40:
        if (!((event_flags_0[0] >> 13) & 1)) return 0;
        break;
    case 41:
        if (((event_flags_0[11] >> 1) & 1)) return 0;
        break;
    case 42:
        if (!((event_flags_0[1] >> 19) & 1)) return 0;
        break;
    case 43:
        if (((event_flags_0[12] >> 21) & 1)) return 0;
        break;
    case 44:
        if (!((event_flags_0[12] >> 21) & 1)) return 0;
        break;
    case 48:
        if (!((event_flags_0[7] >> 10) & 1)) return 0;
        break;
    case 52:
        if (((event_flags_0[7] >> 14) & 1)) return 0;
        break;
    case 50:
        if (!((event_flags_0[7] >> 8) & 1)) return 0;
        break;
    case 51:
        if (!((event_flags_0[7] >> 12) & 1)) return 0;
        break;
    case 53:
        if (!((event_flags_0[7] >> 17) & 1) || ((event_flags_0[7] >> 14) & 1)) return 0;
        break;
    case 55:
        if (((event_flags_0[8] >> 19) & 1)) return 0;
        break;
    case 56:
        if (!((event_flags_0[8] >> 19) & 1)) return 0;
        break;
    case 57:
        if (!((event_flags_0[8] >> 27) & 1)) return 0;
        break;
    case 58:
        if (!((event_flags_0[8] >> 29) & 1)) return 0;
        break;
    case 59:
        if (((event_flags_0[5] >> 11) & 1)) return 0;
        break;
    case 60:
        if (!((event_flags_0[5] >> 11) & 1)) return 0;
        break;
    case 63:
        if (((event_flags_0[17] >> 3) & 1)) return 0;
        break;
    case 64:
        if (!((event_flags_0[17] >> 3) & 1)) return 0;
        break;
    case 66:
        if (!((event_flags_0[16] >> 6) & 1)) return 0;
        break;
    case 68:
    case 69:
        if (!((event_flags_0[16] >> 29) & 1)) return 0;
        break;
    case 70:
        if (!((event_flags_0[21] >> 21) & 1)) return 0;
        break;
    case 71:
        if (!((event_flags_0[21] >> 11) & 1)) return 0;
        break;
    case 73:
        if (!((event_flags_0[21] >> 19) & 1)) return 0;
        break;
    case 74:
        if (!((event_flags_0[12] >> 19) & 1)) return 0;
        break;
    case 76:
        if (!((event_flags_0[23] >> 28) & 1)) return 0;
        break;
    case 77:
        if (((event_flags_0[23] >> 16) & 1)) return 0;
        break;
    case 78:
        if (((event_flags_0[23] >> 15) & 1)) return 0;
        break;
    case 79:
        if (!((event_flags_0[23] >> 15) & 1)) return 0;
        break;
    case 81:
        if (((event_flags_0[25] >> 28) & 1)) return 0;
        break;
    case 82:
        if (!((event_flags_0[25] >> 28) & 1)) return 0;
        break;
    case 84:
        if (!((event_flags_0[26] >> 7) & 1)) return 0;
        break;
    case 85:
        if (!((event_flags_0[25] >> 31) & 1)) return 0;
        break;
    case 83:
        if (!((event_flags_0[26] >> 8) & 1)) return 0;
        break;
    case 87:
        if (((event_flags_0[22] >> 1) & 1)) return 0;
        break;
    case 88:
        if (((event_flags_0[22] >> 3) & 1)) return 0;
        break;
    case 89:
        if (((event_flags_0[8] >> 30) & 1)) return 0;
        break;
    case 91:
        return 0;
    case 90:
    case 86:
    case 75:
    case 72:
    case 65:
    case 61:
    case 62:
    case 54:
    case 67:
    case 80:
        break;
    case 97:
        return 0;
    case 98:
        return 0;
    }
    return 1;
}

int character_can_spawn_entry(const Entry_16b4e0 *entry)
{
    extern unsigned character_dead_enemy_flags[];
    float x, y;
    int current, id;
    x = sh3_word_float(entry->x.raw);
    y = sh3_word_float(entry->y.raw);
    current = map_get_room();

    if (current != map_find_room_at(0, x, y))
        return 0;
    id = entry->id;
    if ((character_dead_enemy_flags[id >> 5] >> (id & 31)) & 1)
        return 0;
    switch ((unsigned char)game_data_get_action_level()) {
    case 1:
        if (entry->flags & 0x1000)
            break;
        return 0;
    case 2:
        if (entry->flags & 0x2000)
            break;
        return 0;
    case 3:
        if (entry->flags & 0x4000)
            break;
        return 0;
    default:
        if ((unsigned char)game_data_get_action_level() > 3) {
            if (entry->flags & 0x4000)
                break;
            return 0;
        } else {
            if (entry->flags & 0x1000)
                break;
            return 0;
        }
    }
    return 1;
}

int character_placement_is_near_player(const Location *location)
{
    extern unsigned int character_dead_enemy_flags[];
    Vector_16b650 position, target;
    if (map_is_area_12(0)) {
        int cell;
        int index;
        unsigned int word, mask;
        register const float *reference;
        player_get_position(&position);
        target[0] = location->x;
        target[1] = location->y;
        target[2] = location->z;
        target[3] = 0.0f;
        cell = map_find_split_number(position[0], position[2]);
        index = location->index;
        word = character_dead_enemy_flags[index >> 5];
        mask = (word >> (index & 31)) & 1;
        if (mask)
            return 0;
        if (!(sh3_spatial_distance(target, reference = position) <= 6000.0f)) {
            if (cell != map_find_split_number(target[0], target[2]))
                return 0;
        }
    }
    return 1;
}

int enemy_get_first_room_lure(char *arg0)
{
    enemy_room_lure_index = 0;
    return enemy_get_next_room_lure((Quad *)arg0);
}

/* The resolver supplies an aligned matrix, and the output is quadword aligned. */
int enemy_get_next_room_lure(Quad *out)
{
    extern Scene *event_get_stage_table(void);
    int room;
    register unsigned int base;
    register unsigned int offset;
    struct {
        const MatrixView *source[4];
        Quad context;
        MatrixView transform;
    } local;

    if (!event_get_stage_table())
        return 0;
    base = (unsigned int)event_get_stage_table()->lure_points;
    if (!base)
        return 0;
    offset = (unsigned int)enemy_room_lure_index << 2;
    room = *(const short *)(base + offset);
    if (!room || room != map_get_room())
        return 0;

    event_get_locator_matrices(local.source, &local.context, ((const Trigger *)(offset + base))->variant);
    {
        const MatrixView *input = local.source[0];
        MatrixView *destination = &local.transform;
        sh3_store_matrix4(input, destination);
    }
    sh3_copy_quad(out, &local.transform.pair[1].quad[1]);
    ++enemy_room_lure_index;
    return 1;
}

int character_placement_is_in_room(int id)
{
    extern List *event_get_stage_table(void);
    int current;
    Entry_16b8a0 *entry;
    register float x, y;
    entry = event_get_stage_table()->entries;
    goto check;
next:
    x = sh3_word_float(entry->x.raw);
    y = sh3_word_float(entry->y.raw);
    current = map_get_room();
    if (current == map_find_room_at(0, x, y)) {
        if (entry->id == id)
            return 1;
    }
    ++entry;
check:
    if (entry != 0 && entry->id != 0)
        goto next;
    return 0;
}

 int character_clear_suspended_enemies(void) {
    extern char character_suspended_enemy_table;
     return memory_clear(&character_suspended_enemy_table, 0x80); }

void character_suspend_active_enemies(void)
{
    Slot list[32];
    int i, inputOffset, outputOffset;
    character_clear_suspended_enemies();
    character_list_all(list);
    i = 0;
    inputOffset = 0;
    outputOffset = 0;
    do {
        Slot *item;
        unsigned short *second;
        unsigned short *first;
        int type;
        Pair_16b970 *destination;
        item = (Slot *)((unsigned char *)list + inputOffset);
        type = item->kind;
        first = &item->kind;
        if ((type >> 8) != 2)
            goto next;
        second = &item->b;
        if (enemy_is_active((unsigned short)type, item->b) != 1)
            goto next;
        enemy_suspend(*first, *second);
        type = *first;
        destination = (Pair_16b970 *)((unsigned char *)character_suspended_enemy_table_alt + outputOffset);
        outputOffset += sizeof(Pair_16b970);
        destination->a = type;
        type = *second;
        destination->b = type;
next:
        ++i;
        inputOffset += sizeof(Slot);
    } while (i < 32);
}

void character_resume_suspended_enemies(void)
{
    extern Entry_16ba40 character_suspended_enemy_table[];
    int index;
    int offset;

    offset = 0;
    index = 0;
    do {
        Entry_16ba40 *entry = (Entry_16ba40 *)((unsigned char *)character_suspended_enemy_table + offset);
        int id = entry->id;
        if (id != 0)
            enemy_resume((unsigned short)id, entry->value);
        ++index;
        offset += sizeof(Entry_16ba40);
    } while (index < 32);
    character_clear_suspended_enemies();
}
