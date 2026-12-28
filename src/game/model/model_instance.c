/* model/model_instance: 0x001d3620 to 0x001d3780. The grouping is a guess. */

#include "game/model/model_instance.h"

typedef struct {
    char before_rows[12];
    int rows;
    char before_columns[60];
    unsigned columns;
} State;
typedef struct {
    int pad0;
    int pad4;
    int off;
    unsigned int count;
    char pad10[0x3C];
    unsigned int count2;
} Src;
typedef struct {
    unsigned int f0;
    int f4;
    char *p8;
    int *pC;
    __int128 f10;
    int f20;
    int f24;
    int pad28;
    int pad2C;
} Dst;

extern void sceVu0CopyMatrix(char *, char *);

unsigned model_instance_get_size(const State *state)
{
    int columns = state->columns;
    int size = 0x30;
    int rows = state->rows;
    int mask = -16;
    int row_bytes, column_bytes;

    column_bytes = columns * 4;
    row_bytes = rows * 64;
    size += row_bytes;
    size = (size + 15) & mask;
    size += column_bytes;
    return (size + 15) & mask;
}

void model_instance_init(unsigned int sourceAddress, unsigned int destinationAddress)
{
    Src *src = (Src *)sourceAddress;
    Dst *dst;

    int off;
    unsigned int cursor;
    unsigned int i;
    unsigned int delta;

    off = 0x30;
    *(volatile unsigned int *)destinationAddress = 0xfffe0003u;
    dst = (Dst *)destinationAddress;
    dst->p8 = (char *)dst + 0x30;
    if (src->off != 0) {
        cursor = (unsigned int)src + src->off;
        for (i = 0, delta = 0; i < src->count; delta += 0x40, ++i) {
            char *chunk = (char *)cursor;
            cursor = (unsigned int)chunk + 0x40;
            sceVu0CopyMatrix((char *)((unsigned int)dst->p8 + delta), chunk);
        }
    }
    off += src->count * 0x40;
    dst->pC = (int *)((char *)dst + ((off + 0xF) & ~0xF));
    for (i = 0, delta = 0; i < src->count2; delta += 4) {
        ++i;
        *(int *)((unsigned int)dst->pC + delta) = 0;
    }
    dst->f10 = 0x00204041;
    dst->f20 = 0;
    dst->f24 = 0;
}

/* Signature provisional. */ int model_instance_get_matrices(int *p) { return p[2]; }

/* Signature provisional. */ int *model_instance_get_cluster_weights(Dst *p) { return p->pC; }
