/* effect/amusement_02_screen_effect: 0x00332a20 to 0x00332c20. The grouping is likely. */

#include "game/effect/amusement_02_screen_effect.h"

typedef union { __int128 quad[4]; int words[16]; } Command;
struct Obj332 {
    char pad0[0x10];
    int f10;
    int f14;
    int f18;
    int f1c;
    float f20;
    float f24;
    int f28;
};
struct State332 {
    char pad0[0x38];
    int f38;
};
/* Two corner coordinates and tag encodings inferred from packet construction. */
typedef union {
    __int128 quad;
    unsigned long long halves[2];
    unsigned fields[4];
} Word;
typedef struct Packet { __int128 *cursor; } Packet;

extern void sceVif1PkOpenGifTag(Packet *, __int128);
extern void sceVif1PkCloseGifTag(Packet *);
extern float sinf(float);
extern Packet *effect_packet_get_current(int);
extern float math_random_float(void);
extern float math_normalize_angle(float);
extern int effect_create(Command *);
extern void effect_draw_screen_pulse(const Word *input, struct State332 *unused2);
extern Command effect_screen_pulse_request_template;

void effect_request_screen_pulse(void)
{
    Command copy=effect_screen_pulse_request_template;
    copy.words[1]=33;
    copy.words[2]=0;
    copy.words[3]=0;
    copy.words[14]=0;
    effect_create(&copy);
}

int effect_update_screen_pulse(unsigned int objectAddress, struct State332 *a1) {
    extern void effect_draw_screen_pulse(struct Obj332 *, struct State332 *);
    /* First argument is represented as a 32-bit object address. */
    struct Obj332 *o = (struct Obj332 *)objectAddress;
    struct State332 *s = a1;
    switch (s->f38) {
    case 0:
        o->f10 = 0x40;
        o->f14 = 0x20;
        o->f18 = 0x10;
        o->f20 = 0.0f;
        o->f24 = 0.0f;
        s->f38++;
        o->f28 = 0;
        /* fallthrough */
    case 1:
        o->f28++;
        if (o->f28 % 4 == 0) {
            o->f1c++;
            if (o->f1c >= 0x30) {
                s->f38++;
            }
        }
        effect_draw_screen_pulse(o, s);
        break;
    default:
        o->f1c = (int)(8.0f * sinf(o->f20) * sinf(o->f24)) + 0x30;
        effect_draw_screen_pulse(o, s);
        o->f20 = math_normalize_angle(o->f20 + 0.017453292f * (2.1f + math_random_float()));
        o->f24 = math_normalize_angle(o->f24 + 0.017453292f * (0.4f + math_random_float()));
        break;
    }
    return 1;
}

void effect_draw_screen_pulse(const Word *input, struct State332 *unused2)
{
    Word tag, points[2];
    Packet *packet = effect_packet_get_current(1);
    tag.halves[1] = 0x4410;
    tag.halves[0] = 0x4000000000000000ULL;
    sceVif1PkOpenGifTag(packet, tag.quad);
    points[0].fields[0] = 0x6000;
    points[0].fields[1] = 0x6000;
    points[0].fields[2] = 0xffff0;
    points[0].fields[3] = 0;
    points[1].fields[0] = 0xa000;
    points[1].fields[1] = 0xa000;
    points[1].fields[2] = 0xffff0;
    points[1].fields[3] = 0;
    *packet->cursor = 0x46;
    ++packet->cursor;
    *packet->cursor = input[1].quad;
    ++packet->cursor;
    *packet->cursor = points[0].quad;
    ++packet->cursor;
    *packet->cursor = points[1].quad;
    ++packet->cursor;
    sceVif1PkCloseGifTag(packet);
}
