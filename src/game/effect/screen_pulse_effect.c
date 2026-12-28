/* effect/screen_pulse_effect: 0x00311410 to 0x003115b0. The grouping is likely. */

#include "game/effect/screen_pulse_effect.h"

typedef union { __int128 quad[4]; int words[16]; } Command;
typedef struct {
    unsigned char pad0[0x10];
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    float unk20;
    float unk24;
} S0;
typedef struct {
    unsigned char pad0[0x38];
    int unk38;
} S1;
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
extern void effect_draw_tint_pulse(const Word *input, S1 *request);
extern Command effect_tint_pulse_request_template;

void effect_request_tint_pulse(void)
{
    Command copy=effect_tint_pulse_request_template;
    copy.words[1]=29;
    copy.words[2]=0;
    copy.words[3]=0;
    copy.words[14]=0;
    effect_create(&copy);
}

int effect_update_tint_pulse(unsigned int arg0, S1 *arg1) {
    register S1 *s1 = arg1;
    register S0 *s0 = (S0 *)arg0;
    switch (s1->unk38) {
    case 0:
        s0->unk10 = 0x70;
        s0->unk14 = 0x80;
        s0->unk18 = 0x60;
        s0->unk20 = 4.1887903f;
        s0->unk24 = 1.2915436f;
        s1->unk38++;
        break;
    }
    s0->unk1C = (int)(8.0f * sinf(s0->unk20) * sinf(s0->unk24)) + 0x30;
    effect_draw_tint_pulse((const Word *)s0, s1);
    s0->unk20 = math_normalize_angle(s0->unk20 + 0.017453292f * (2.1f + math_random_float()));
    s0->unk24 = math_normalize_angle(s0->unk24 + 0.017453292f * (0.4f + math_random_float()));
    return 1;
}

void effect_draw_tint_pulse(const Word *input, S1 *request)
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
