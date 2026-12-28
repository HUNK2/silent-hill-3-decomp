/* effect/draw_callback_effect: 0x002fdfc0 to 0x002fdfd0. The grouping is a guess. */

#include "game/effect/draw_callback_effect.h"

typedef struct {
    int active;
    char pad4[0xC];
    int state;
    float t;
} Obj;
typedef struct {
    char pad0[0x38];
    int f38;
} Param;

extern void deferred_callback_add(void *, void *, int);
extern char fog_draw;

/* Signature provisional. */ int effect_fog_draw_init(int *p) { p[5] = 0; return 1; }

int effect_fog_draw_step(Obj *o, Param *p) {
    int ret;

    ret = 1;
    switch (o->state) {
    case 0:
        effect_fog_draw_init((int *)o);
        o->state = 1;
        break;
    case 1:
        deferred_callback_add(&fog_draw, (void *)p->f38, 0);
        break;
    case 2:
    default:
        o->active = 0;
        ret = 0;
        break;
    }
    o->t += 1.0f / 30.0f;
    return ret;
}
