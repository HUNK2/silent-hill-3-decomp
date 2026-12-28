typedef struct Sub {
    int f00;
    char pad0[0x10];
    int f14;
    char pad1[0x8];
    int f20;
} Sub;
typedef struct Obj {
    char pad0[8];
    int f08;
    char pad1[0x3c];
    Sub s;
} Obj;

void adxdec_entry_mono(int, int, int, int);
void adxdec_start(int);

void adxb_start_adx_mono(Obj *a0, int a1) {
    Sub *s = &a0->s;
    int ctx = a0->f08;
    adxdec_entry_mono(ctx, s->f00, a1, s->f14 + s->f20 * 2);
    adxdec_start(ctx);
}
