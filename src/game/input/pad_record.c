/* input/pad_record: 0x00336ac0 to 0x00336ba0. The grouping is likely. */

#include "game/input/pad_record.h"
#include "game/input/pad_state.h"

/* The original compiler checks division by zero. Verify with --div-check. */

typedef struct {
    int enabled;
    char *buf;
    unsigned int cap;
    unsigned int idx;
    int seq;
} Ring;
typedef struct {
    int f00;
    int f04;
    float vals[0x1c];
    int pad78[4];
} Frame;
typedef struct {
    int active;
    Frame *frames;
    unsigned int cap;
    unsigned int idx;
    int count;
} Anim;

extern int pad_state_get_buttons(void *, int);
extern float pad_state_get_value(void *, int);

#pragma divbyzerocheck on
void pad_record_store_frame(char *arg0, Ring *r)
{
    int iVar1;
    int *puVar2;
    unsigned uVar3;

    if (r->enabled != 0) {
        puVar2 = (int *)(r->buf + r->idx * 0x88);
        *puVar2 = r->seq;
        iVar1 = pad_state_get_buttons((void *)arg0, 0);
        puVar2[1] = iVar1;
        uVar3 = 0;
        iVar1 = 0;
        do {
            *(float *)((int)puVar2 + iVar1 + 8) = pad_state_get_value((void *)arg0, uVar3);
            uVar3++;
            iVar1 += 4;
        } while (uVar3 < 0x1c);
        r->idx++;
        r->idx %= r->cap;
        r->seq++;
    }
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
void pad_record_replay_frame(void *a0, Anim *a1) {
    Frame *f;
    unsigned int i;
    if (a1->active == 0) {
        return;
    }
    f = &a1->frames[a1->idx];
    pad_state_inject_buttons(a0, f->f04);
    for (i = 0; i < 0x1c; i++) {
        pad_state_inject_value(a0, i, f->vals[i]);
    }
    a1->idx++;
    a1->idx %= a1->cap;
    a1->count++;
    if (a1->idx >= a1->cap) {
        a1->idx = 0;
        a1->count = 0;
        a1->active = 0;
    }
}
#pragma divbyzerocheck reset
