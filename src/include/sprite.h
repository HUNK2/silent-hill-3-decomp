#ifndef SH3_SPRITE_H
#define SH3_SPRITE_H

#include "basic.h"

/* A 2D picture on the screen (menus, map, titles). */
typedef struct Sprite {
    int texture;
    int unk04;
    int clut;
    s16 corner[4][2];
    int coordinate[4];
    u8 color[4];
    s8 blend[4];
    u8 blend_fix;
    u8 unk35[8];
    u8 mask;
    u8 unk3e[2];
    s16 order;
    s16 flags;
} Sprite;

#endif
