/* Inferred motion-compensation setup. Each slot holds up to four predictions
   and the reference macroblocks they read. A prediction may straddle a
   macroblock boundary, so "next" is the block in the macroblock below. */
typedef struct {
    unsigned char y[16][16], cb[8][8], cr[8][8];
} Macroblock;
typedef struct {
    short y[16][16], c[16][8];
} Residual;
typedef struct {
    short *dst;
    int x, rows, spill, stride;
    void *src, *next; /* pixel addresses, pointee type uncertain */
} Op;
typedef void (*Filter)(Op *);
typedef struct {
    Macroblock *work, *reference;
    void *first[4], *second[4];
    Filter luma[4], chroma[4];
    Op y[4], c[4];
    unsigned output;
    int count, skip, flags, ready, extra;
} Slot;
typedef struct { int header[0x590/4]; Slot slots[2]; int index, state[2]; Residual *dest; } Context;
typedef struct { Macroblock *base; int state[3], stride; } Frame;
extern Filter D_0034cee0[], D_0034cf00[];

void mpeg_mc_add_prediction(Context *c, Frame *f, int line, int destLine, int offset, int height,
                  int x, int y, int mx, int my, int field, int blend)
{
    Residual *dest = c->dest;
    int type, block;
    int i = c->slots[c->index].count;
    Op *a = &c->slots[c->index].y[i];
    Op *b = &c->slots[c->index].c[i];
    Macroblock *work, *chromaWork;
    int pos, offset2, height2, hx, hy, rx, ry, bx, by, cx, cy, fx, fy;

    rx = (mx >> 1) + x;
    if (field) {
        pos = ((my >> 1) << 1) + y;
        ry = pos + (offset + line);
    } else {
        pos = (my >> 1) + y;
        ry = pos + (offset + line);
    }
    bx = rx >> 4;
    by = ry >> 4;
    block = bx * f->stride + by;
    ry -= by << 4;
    a->x = rx - (bx << 4);
    fy = my & 1;
    fx = mx & 1;
    a->dst = dest->y[destLine + offset];
    if (fy) {
        if (ry + (height << field) >= 16) {
            a->rows = (16 >> field) - (ry >> field) - 1;
            a->spill = height - a->rows;
        } else { a->rows = height; a->spill = 0; }
    } else {
        if (ry + (height << field) > 16) {
            a->rows = (16 >> field) - (ry >> field);
            a->spill = height - a->rows;
        } else { a->rows = height; a->spill = 0; }
    }
    work = &c->slots[c->index].work[i * 4];
    a->src = work[0].y[ry];
    a->next = work[2].y[ry];
    a->stride = 16 << field;
    type = (blend << 2) | (fx << 1) | fy;
    hx = mx / 2;
    hy = my / 2;
    offset2 = offset >> 1;
    height2 = height >> 1;
    rx = (hx >> 1) + (x >> 1);
    if (field) {
        pos = ((hy >> 1) << 1) + (y >> 1);
        ry = pos + (offset2 + line);
    } else {
        pos = (hy >> 1) + (y >> 1);
        ry = pos + (offset2 + line);
    }
    cx = rx >> 3;
    cy = ry >> 3;
    ry -= cy << 3;
    fx = hx & 1;
    fy = hy & 1;
    b->x = rx - (cx << 3);
    b->dst = dest->c[destLine + offset2];
    if (fy) {
        if (ry + (height2 << field) >= 8) {
            b->rows = (8 >> field) - (ry >> field) - 1;
            b->spill = height2 - b->rows;
        } else { b->rows = height2; b->spill = 0; }
    } else {
        if (ry + (height2 << field) > 8) {
            b->rows = (8 >> field) - (ry >> field);
            b->spill = height2 - b->rows;
        } else { b->rows = height2; b->spill = 0; }
    }
    chromaWork = &work[(cx - bx) * 2 + (cy - by)];
    b->src = chromaWork[0].cb[ry];
    b->next = chromaWork[2].cb[ry];
    b->stride = 8 << field;
    c->slots[c->index].luma[i] = D_0034cee0[type];
    c->slots[c->index].first[i] = f->base + block;
    c->slots[c->index].second[i] = f->base + (block + f->stride);
    c->slots[c->index].chroma[i] = D_0034cf00[(blend << 2) | (fx << 1) | fy];
    c->slots[c->index].count++;
}
