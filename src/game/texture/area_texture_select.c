/* texture/area_texture_select: 0x002432f0 to 0x002433e0. The grouping is likely. */

#include "game/texture/area_texture_select.h"
#include "game/map/room_lookup.h"
#include "game/texture/texture_cache.h"
#include "game/texture/texture_reload_queue.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    unsigned int fC;
    int *f10;
    int (*f14)(void);
} Obj;
typedef struct {
    int f0;
    int f4;
    int f8;
    unsigned char padC[0x14];
} Entry;

extern int area_texture_is_needed(Obj *o);
extern Entry area_texture_table[10];

int area_texture_is_needed(Obj *o) {
    int ret;
    int cur;
    unsigned int i;

    ret = 0;
    switch (o->f4) {
        case 1:
            if (o->f14 != 0) {
                ret = o->f14();
            } else {
                ret = 1;
            }
            break;
        case 3:
            cur = map_get_room();
            for (i = 0; i < o->fC; i++) {
                if (cur == o->f10[i]) {
                    if (o->f14 != 0) {
                        ret = o->f14();
                    } else {
                        ret = 1;
                    }
                    break;
                }
            }
            break;
        case 2:
        case 0:
            break;
    }
    return ret;
}

void area_texture_update(void) {
    int a[8];
    int b[8];
    int na = 0;
    int nb = 0;
    unsigned int i;
    for (i = 0; i < 10; i++) {
        Entry *e = &area_texture_table[i];
        if (area_texture_is_needed((Obj *)e) != 0) {
            a[na++] = e->f0;
            if (e->f8 != 0) {
                b[nb++] = e->f0;
            }
        }
    }
    texture_cache_load_set(a, na);
    texture_reload_queue_set(b, nb);
}
