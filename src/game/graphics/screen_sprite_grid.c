/* graphics/screen_sprite_grid: 0x001cdc50 to 0x001ce390. The grouping is likely. */

#include "basic.h"
#include "game/graphics/screen_sprite_grid.h"

/* GS sprite batches. The command stream uses pairs of tiles per
 * iteration. Offsets and color inputs inferred from the packed words. */

typedef union { __int128 q; u64 d[2]; } Tag;
#define UV(x,y) ((u64)((x)*16)|((u64)((y)*16)<<16))
#define XY(x,y) ((u64)(dx+(ox+(x)*16))|((u64)(dy+(oy+(y)*16))<<16))
#define DRAW(step,c) do { \
    n++; \
    for(y=0,y2=32;y<height;y+=32,y2+=32) { \
        u64 *start; \
        u64 *p=out[n].d; start=p; \
        for(x=0,x2=step;x<width;x+=2*(step),x2+=2*(step)) { \
            *p++=(c); *p++=UV(x,y); *p++=XY(x,y); *p++=UV(x2,y2); *p++=XY(x2,y2); \
            *p++=(c); *p++=UV(x+(step),y); *p++=XY(x+(step),y); *p++=UV(x2+(step),y2); *p++=XY(x2+(step),y2); \
        } \
        n+=(unsigned)(p-start)>>1; \
    } \
} while(0)
#define HEAD(i) do { \
    out[i].d[0]=(u64)((n-(i)-1)/5)|0xa400000000008000ULL; \
    out[i].d[1]=0x5353153531ULL; \
} while(0)

extern short screen_grid_gray_list_start;
extern short screen_grid_gray_list_end;
extern short screen_grid_gray_7f_list_start;
extern short screen_grid_gray_7f_list_end;

void screen_grid_build(int width,int height,int dx,int dy,unsigned *rgba)
{
    extern Tag screen_grid_packet_buffer[];
    int n=0;
    int x,y,x2,y2;
    int ox,oy;
    Tag *out=screen_grid_packet_buffer;
    u64 color=(u64)rgba[0]|((u64)rgba[1]<<8)|((u64)rgba[2]<<16)|((u64)rgba[3]<<24);
    ox=0x8000-(width/2)*16;
    oy=0x8000-(height/2)*16;
    DRAW(32,color);
    HEAD(0);
    screen_grid_gray_list_start=n;
    DRAW(64,0x80808080ULL);
    HEAD(screen_grid_gray_list_start);
    screen_grid_gray_list_end=n;
    screen_grid_gray_7f_list_start=n;
    DRAW(64,0x7f808080ULL);
    HEAD(screen_grid_gray_7f_list_start);
    screen_grid_gray_7f_list_end=n;
}

void *screen_grid_get_color_list(int *p) {
    extern char screen_grid_packet_buffer; *p=screen_grid_gray_list_start; return &screen_grid_packet_buffer; }

unsigned char * screen_grid_get_gray_list(unsigned char * object0)
{
    extern unsigned char screen_grid_packet_buffer[];
    short value0;
    short value1;
    short value2;

    value0 = screen_grid_gray_list_end;
    value1 = screen_grid_gray_list_start;
    *(int *)(object0) = (value0 - value1);
    value2 = screen_grid_gray_list_start;
    return (screen_grid_packet_buffer + ((unsigned)value2 * 16));
}

unsigned char * screen_grid_get_gray_7f_list(unsigned char * object0)
{
    extern unsigned char screen_grid_packet_buffer[];
    short value0;
    short value1;
    short value2;

    value0 = screen_grid_gray_7f_list_end;
    value1 = screen_grid_gray_7f_list_start;
    *(int *)(object0) = (value0 - value1);
    value2 = screen_grid_gray_7f_list_start;
    return (screen_grid_packet_buffer + ((unsigned)value2 * 16));
}
