/* item/placed_bait: 0x002a2ad0 to 0x002a33d0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "game/item/placed_bait.h"
#include "game/animation/skeleton_pool.h"
#include "game/character/character_core.h"
#include "game/character/character_objects.h"
#include "game/character/character_spawn.h"
#include "game/combat/battle_interface.h"
#include "game/map/room_lookup.h"
#include "game/stage/scene_environment.h"

typedef struct Entry2 Entry2;

typedef struct {
    unsigned short id;
    unsigned char pad2[0x6];
} Entry;
struct Item2A {
    int f00;
    unsigned short f04;
    unsigned short f06;
    char pad08[0x38];
};

/* Active records have a non-sentinel id and a positive value. */
struct Entry2 {
    unsigned short id;
    short unknown;
    float volume;
};
typedef struct {
    unsigned char pad0[4];
    unsigned short flags;
    unsigned short index;
    __int128 data;
    unsigned char pad20[0x20];
} Request;
typedef struct {
    unsigned short character_id;
    float amount;
} Entry_2a2e70;
typedef struct {
    __int128 reserved[2];
    __int128 position;
} Source;

typedef struct {
    unsigned short character_id;
    short unknown;
    float amount;
} Item;

extern void character_list_all(struct Item2A *);
extern Source *character_find(short, short);
extern void *character_spawn(Request *);
extern void player_get_position(Vector *);
extern void memory_clear(void *, int);
extern void memory_clear(void *, int);
extern void character_get_position(Vec4 *, unsigned short, unsigned short);
extern unsigned int character_dead_enemy_flags[];
extern int placed_bait_state_was_loaded;
extern int placed_bait_next_index_alt;

void placed_bait_reset(void)
{
    placed_bait_state_was_loaded = 0;
    placed_bait_clear_all();
}

void placed_bait_clear_all(void) {
    extern Entry inventory_state[64];
    int i;
    Entry *p;
    placed_bait_next_index_alt = 0;
    memory_clear(inventory_state, 0x200);
    p = inventory_state;
    for (i = 0; i < 64; i++, p++) {
        p->id = 0xFFFF;
        if (character_find(0x900, (short)i) != 0) {
            character_delete(0x900, (unsigned short)i);
        }
    }
}

void placed_bait_prune(void)
{
    extern int placed_bait_next_index;
    extern unsigned char inventory_state[];
    Source *lVar1;
    int iVar2;
    unsigned short *puVar3;
    float fVar4;

    placed_bait_state_was_loaded = 0;
    puVar3 = (unsigned short *)(int)inventory_state;
    iVar2 = 0;
    placed_bait_next_index = 0;
    do {
        fVar4 = (float)placed_bait_get_amount((void *)iVar2);
        if ((fVar4 <= 0.0f) || (lVar1 = character_find(0x900,(short)iVar2), lVar1 == 0)) {
            *puVar3 = 0xffff;
            *(int *)(puVar3 + 2) = 0;
        }
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 4;
    } while (iVar2 < 0x40);
}

int placed_bait_free_enemy_slot(void)
{
    struct Item2A items[32];
    Vec4 pos;
    int bestScore;
    int i, offset;
    struct Item2A *it;
    register int location;
    register const unsigned short *number;
    register const unsigned short *category;
    struct Item2A *best;

    if (map_is_area_12(0))
        return 0;

    best = 0;
    bestScore = 0;
    character_list_all(items);
    i = 0;
    offset = 0;
    do {
        unsigned short type;

        it = (struct Item2A *)((char *)items + offset);
        type = it->f04;
        category = &it->f04;
        if (type && ((unsigned short)type >> 8) == 2) {
            number = &it->f06;
            character_get_position(&pos, type, it->f06);
            location = map_get_room();
            if (location != map_find_room_at(0, pos.x, pos.z)) {
                int score = character_get_room_distance(*category, *number);
                if (bestScore < score) {
                    best = it;
                    bestScore = score;
                }
            }
        }
        i++;
        offset += sizeof(*items);
    } while (i < 32);

    if (!best)
        return 0;

    if (battle_get_character_health(best->f04, best->f06) <= 0.0f) {
        int index = best->f06;
        character_dead_enemy_flags[index >> 5] |= 1U << (index & 0x1f);
    }
    character_delete(best->f04, best->f06);
    return 1;
}

int placed_bait_find_free_slot(void) {
    extern Entry2 inventory_state[];
    Entry2 *entries;
    int i, offset;
    if (placed_bait_count() >= 8) {
        return 0xffff;
    }
    if (!character_count_free() || skeleton_pool_get_free_count() < character_get_bone_count(0x900)) {
        if (!placed_bait_free_enemy_slot()) {
            return 0xffff;
        }
    }
    entries = inventory_state;
    i = 0;
    offset = 0;
    for (; i < 0x40; i++, offset += sizeof(Entry2)) {
        Entry2 *e = (Entry2 *)((char *)entries + offset);
        if (e->id == 0xffff)
            break;
        if (e->volume <= 0.0f)
            break;
    }
    if (i == 0x40) {
        return 0xffff;
    }
    return i;
}

int placed_bait_spawn(const __int128 *data)
{
    extern Entry_2a2e70 inventory_state[];
    Request request;
    Entry_2a2e70 *entry;
    int index = placed_bait_find_free_slot();
    if (index == 0xffff) {
        return 0xffff;
    }
    memory_clear(&request, sizeof(request));
    request.index = index;
    request.flags = 0x900;
    sh3_copy_quad(&request.data, data);
    if (!character_spawn(&request)) {
        return 0xffff;
    }
    entry = &inventory_state[index];
    entry->character_id = index;
    entry->amount = 100.0f;
    return index;
}

void placed_bait_set_position(int index, const __int128 *position)
{
    extern Entry2 inventory_state[];
    Entry2 *entry;
    Source *source;
    if (index < 0 || index >= 64)
        return;
    entry = &inventory_state[index];
    if (entry->id == 0xffff || entry->volume <= 0.0f)
        return;
    source = character_find(0x900, (short)index);
    sh3_copy_quad(&source->position, position);
}

void placed_bait_get_position(int index, Vector *out)
{
    extern Entry2 inventory_state[64];
    extern void character_get_position(Vector *, int, unsigned short);
    const Entry2 *entry;
    if (!(index >= 0 && index < 64))
        return;
    entry = &inventory_state[index];
    if (entry->id == 0xffff || entry->volume <= 0.0f)
        return;
    character_get_position(out, 0x900, (unsigned short)index);
}

void placed_bait_set_amount(char *index, float volume)
{
    extern Entry2 inventory_state[];
    Entry2 *base;
    int offset;
    Entry2 *entry;
    float *current;

    if (!((int)index >= 0 && (int)index < 64))
        return;

    base = inventory_state;
    offset = (int)index * sizeof(Entry2);
    entry = (Entry2 *)((char *)base + offset);
    if (entry->id == 0xffff || (current = &entry->volume, *current <= 0.0f))
        return;

    if ((*current = volume) <= 0.0f) {
        character_delete(0x900, (unsigned short)(int)index);
        ((Entry2 *)((char *)base + offset))->id = 0xffff;
        *current = 0.0f;
    }
}

float placed_bait_get_amount(char *index)
{
    extern Entry2 inventory_state[64];
    Entry2 *entry;
    float result;
    if (!((int)index >= 0 && (int)index < 64))
        return 0.0f;

    entry = &inventory_state[(int)index];
    if (entry->id == 0xffff)
        goto empty;
    result = entry->volume;
    if (result <= 0.0f) {
empty:
        result = 0.0f;
    }
    return result;
}

/* Signature and global addresses provisional. */  void placed_bait_rewind(void) { *(int *)0x1f5fb10 = 0; }

unsigned short placed_bait_get_next(void)
{
    extern volatile int placed_bait_next_index;
    extern Item inventory_state[64];
    int offset;
    const Item *item;
    int index;
    if (placed_bait_next_index < 0)
        placed_bait_next_index = 0;
    offset = placed_bait_next_index * sizeof(Item);
    goto check;
scan:
    {
        item = (const Item *)((const char *)inventory_state + offset);
        if (item->character_id != 0xffff && !(item->amount <= 0.0f)) {
            const volatile Item *found = &inventory_state[index];
            int next = placed_bait_next_index;
            unsigned short id = found->character_id;
            placed_bait_next_index = next + 1;
            return id;
        }
    }
    offset += sizeof(Item);
    ++placed_bait_next_index;
check:
    index = placed_bait_next_index;
    if (index < 64)
        goto scan;
    return 0xffff;
}

int placed_bait_count(void)
{
    extern Entry2 inventory_state[64];
    int count = 0;
    int i;
    const Entry2 *base = inventory_state;
    int offset;
    for (i = 0, offset = 0; i < 64; ++i, offset += sizeof(Entry2)) {
        const Entry2 *entry = (const Entry2 *)((const unsigned char *)base + offset);
        if (entry->id != 0xffff && !(entry->volume <= 0.0f))
            ++count;
    }
    return count;
}

void placed_bait_remove_distant(void)
{
    extern Entry2 inventory_state[64];
    extern void character_get_position(Vector *, int, unsigned short);
    int index;
    Entry2 *base;
    int offset;
    Vector a, b;

    if (!map_is_area_12(0))
        return;
    {
        index = 0;
        base = inventory_state;
        offset = 0;
        do {
            Entry2 *entry = (Entry2 *)((char *)base + offset);

            if (entry->id != 0xffff && !(entry->volume <= 0.0f)) {
                float limit = 7500.0f + scene_get_far_distance();
                player_get_position(&a);
                character_get_position(&b, 0x900, (unsigned short)index);
                if (!(sh3_spatial_distance(b.v, a.v) < limit))
                    placed_bait_set_amount((void *)index, 0.0f);
            }
            ++index;
            offset += sizeof(Entry2);
        } while (index < 64);
    }
}

/* Signature and global addresses provisional. */  int placed_bait_get_restore_flag(void) { return *(int *)0x1f5fb08; }

/* Signature and global addresses provisional. */  void placed_bait_set_restore_flag(int x) { *(int *)0x1f5fb08 = x; }
