/* save/save_data: 0x00316c40 to 0x00316ea0. The grouping is well supported. */

#include "game/save/save_data.h"
#include "game/character/character_objects.h"
#include "game/event/event_flags.h"
#include "game/inventory/inventory.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"

typedef struct {
    char f0;
    char f1;
    char f2;
    char f3;
    char pad4[4];
    char data_block[0xC8];
    char character_block[0xE40];
    char event_flag_block[0x390];
    char f12A0[0x280];
} SaveData;
typedef struct { unsigned char type; char pad[3]; int data; } S;

extern void memcpy(void *, void *, int);
extern void character_save_all(void *);
extern void event_flags_save(void *);
extern void inventory_save_state(void *);
extern void game_data_copy_to_save(void *);
extern void system_data_copy_to_save(unsigned char *);
extern void system_data_restore_from_save(int *);
extern int game_data_get_ending(void);
extern void memory_clear(void *, int);
extern unsigned char save_data_get_request_type(void);
extern char save_data_game_data_block[];
extern char save_data_character_block[];
extern char save_data_event_flag_block[];
extern char save_data_inventory_block[];

/* Address and signature provisional. */ void save_data_clear_continue(void) { *(char *)0x1f6a938 = 0; }

void save_data_store_game(void *dst) {
    extern signed char save_data_continue_is_available;
    extern SaveData save_data_game_content;
    extern int save_data_get_request_type(void);
    if (dst != 0 && save_data_get_request_type() == 5) {
        save_data_continue_is_available = 0;
    } else {
        save_data_continue_is_available = 1;
    }
    memory_clear(&save_data_game_content, 0x1520);
    save_data_game_content.f0 = 4;
    game_data_copy_to_save(&save_data_game_content.data_block);
    save_data_game_content.f1 = 1;
    character_save_all(&save_data_game_content.character_block);
    save_data_game_content.f2 = 7;
    event_flags_save(&save_data_game_content.event_flag_block);
    save_data_game_content.f3 = 1;
    inventory_save_state(&save_data_game_content.f12A0);
    if (dst != 0) {
        memcpy(dst, &save_data_game_content, 0x1520);
    }
}

int save_data_restore_game(unsigned char *a0, int a1) {
    extern char save_data_game_content[];
    extern unsigned char save_data_continue_is_available;
    if (a0 != 0) {
        if (a0[0] != 4 || a0[1] != 1 || a0[2] != 7 || a0[3] != 1) {
            return 0;
        }
        memcpy(save_data_game_content, a0, 0x1520);
        global_flag_clear(0xd);
    }
    game_data_restore_from_save(save_data_game_data_block);
    character_restore_from_save(save_data_character_block);
    event_flags_load(save_data_event_flag_block);
    inventory_load_state(save_data_inventory_block);
    if (game_data_get_ending() != 0) {
        save_data_continue_is_available = 0;
    } else {
        save_data_continue_is_available = 1;
    }
    if (a1 != 0) {
        game_data_add_continue();
        save_data_store_game((void *)0);
    }
    map_update_room_from_player();
    return 1;
}

/* Address and signature provisional. */ unsigned char save_data_can_continue(void) { return *(unsigned char *)0x1f6a938; }

void save_data_pack_system(unsigned char * object0)
{
    *(signed char *)(object0) = 4;
    system_data_copy_to_save((object0 + 4));
}

int save_data_unpack_system(S *p) { if (p->type!=4) return 0; system_data_restore_from_save(&p->data); return 1; }

/* Address and signature provisional. */ void save_data_set_request_type(char x) { *(char *)0x1f6a930 = x; }

/* Address and signature provisional. */ unsigned char save_data_get_request_type(void) { return *(unsigned char *)0x1f6a930; }
