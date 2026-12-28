/* save/save_point_text: 0x00316990 to 0x003169e0. The grouping is a guess. */

#include "game/save/save_point_text.h"

typedef struct { unsigned char place_id, message; } Entry;
#define CHECK(n) ((event_flags_0[(n) >> 5] >> ((n) & 31)) & 1)
#define SET(n) (event_flags_0[(n) >> 5] |= 1u << ((n) & 31))
#define CLEAR(n) (event_flags_0[(n) >> 5] &= ~(1u << ((n) & 31)))

extern const Entry save_point_location_text_table[];
extern unsigned event_flags_0[];
extern unsigned save_point_messages_shown[];

int save_point_get_location_text(int id)
{
    const Entry *entry;
    int i = 0, offset = 0;
    unsigned char key;
    while (entry = (const Entry *)((const unsigned char *)save_point_location_text_table + offset),
           (key = entry->place_id) != 0) {
        if (id == key)
            break;
        offset += sizeof(Entry);
        ++i;
    }
    return save_point_location_text_table[i].message;
}

/* Provisional identifier mappings. */
int save_point_get_message(int id)
{

    if ((save_point_messages_shown[id >> 5] >> (id & 31)) & 1) return -1;
    save_point_messages_shown[id >> 5] |= 1u << (id & 31);
    if (CHECK(25)) {
        SET(2543);
        SET(2544);
        SET(2545);
    }
    if (!CHECK(2543)) {
        SET(2543);
        return id == 2 ? 104 : 8;
    }
    if (!CHECK(2544)) {
        SET(2544);
        return 9;
    }
    if (!CHECK(2545)) {
        SET(2545);
        return 10;
    }
    switch (id) {
    default: break;
    case 6: return 50;
    case 8: return 25;
    case 9: return 48;
    case 13: return 47;
    case 17:
        if (!CHECK(21)) {
            return 155;

        }
        break;
    case 18: return 79;
    case 23: return 26;
    case 26: return 174;
    case 28:
        if (CHECK(1483)) return 102;
        save_point_messages_shown[id >> 5] &= ~(1u << (id & 31));
        break;
    case 29: return 195;
    }
    return -1;
}
