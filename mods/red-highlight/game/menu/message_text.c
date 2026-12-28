/* menu/message_text: 0x00156bd0 to 0x0015db70. The grouping is likely. */

#include "basic.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-pack-pair-v1.h"
#include "ps2-helpers/ee-select-zero-v1.h"
#include "game/menu/message_text.h"
#include "game/character/character_packet_buffers.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/gs_display.h"
#include "game/input/pad_config.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/memory/scratchpad_dma.h"
#include "game/menu/message_file.h"
#include "game/sound/sd_sound_control.h"

/* Provisional message escape and glyph conversion. Inputs must fit one
   128-word buffer, including the terminating pair. */
typedef unsigned short Code;
typedef unsigned char Byte;
#define NUMBER(ch) do { \
    n=0; \
    while((ch=*p++)!=0){ \
        if(ch<'0' || ch>'9') break; \
        n=ch+n*10-'0'; \
    } \
} while(0)
#define FINISH() do { \
    Byte op=*p++; \
    if(op=='k'||op=='K') end=0x1000; \
    else if(op=='w'||op=='W'){ int n; NUMBER(op); end=n+0x2000; } \
    else if(op=='a'||op=='A'){ int n; NUMBER(op); end=n+0x3000; } \
    else end=0; \
} while(0)
typedef short Symbols[15];
typedef short Uppercase[7];
typedef short Lowercase[6];
typedef unsigned short Extended[4];
/* Inferred text work area, palette and initial glyph list. The glyph
   stream ends with 0xffff and 0xfffd aligns to a row of 25. */

typedef struct { u16 words[64]; } Row;
typedef struct {
    char header[0x60];
    unsigned colors[8];
    char image[0x2002c];
    unsigned flags;
    char unused[22];
    u16 glyphs[0x4b1];
    short page,pos;
    char unknown[0x26];
    Row rows[10];
    char data[0x620];
    short selected;
    int work,x,y,mode,color,first,last,width,height;
    char reserved[16];
    int state,count,offset,other;
} Text;
typedef struct { u16 words[8]; } Template;
typedef struct { u16 words[22]; } Codes;
typedef struct {
    char pad0[0x20f60];
    unsigned char *glyphs;
    unsigned char *scaled_glyphs;
    unsigned char *sprites;
    short glyph_limit;
    short scaled_glyph_limit;
    short sprite_limit;
} Big;
/* Glyph queue layout inferred from atlas coordinates and fixed-point writes. */
typedef struct { short x, y, w, h, u, v; unsigned color0, color1; } Glyph;
typedef struct { Glyph glyph; short w, h; } Scaled;
typedef struct { short w, h; } Size;
typedef struct {
    char header[0x20088];
    int size;
    unsigned top_color, bottom_color;
    char shadow_colors[16];
    unsigned alpha;
    int page_alpha, flags, field;
    short custom_width, custom_height;
    char misc[0x974];
    short glyph_count, scaled, values[3], shadow_color_index;
    char spare[0x528];
    Glyph *glyphs;
    Scaled *scaled_glyphs;
    int sprites;
    unsigned short glyph_limit, scaled_glyph_limit;
} Font;
typedef struct {
    short f0;
    short f2;
    short f4;
    short f6;
    short f8;
    unsigned short fA;
    int fC;
    int f10;
} Entry;
typedef struct {
    short f0;
    short f2;
    short f4;
    short f6;
    short f8;
    unsigned short fa;
    int fc;
    int f10;
} Prim;
typedef struct {
    char data[0x20088];
    int font;
    char header[32];
    unsigned flags;
    u16 x,y,size,spacing;
    short right,bottom,width,height;
    char work[0x978];
    u16 left,max;
    u16 top[4],end[4];
    short count,selected;
    u16 fieldX,values[10][64];
} Text_158d60;
 /* field types inferred from access widths */
typedef struct { Byte data[16],widths[224]; } Font_158d60;
#define NEXT() do { \
    if(bytes){ \
        u16 v=*bytes++; \
        if(v==0xe0){ \
            v=(short)bytes[1]; v=bytes[0]|(unsigned)(u16)(v<<8); \
            bytes+=2; \
        }else if(v>0xe0) v=(v<<8)|*bytes++; \
        code=v; \
    }else code=*p++; \
} while(0)
#define ADVANCE() do { \
    NEXT(); \
    if(code==0xffff && saved){ \
        p=saved; bytes=old; saved=0; \
        NEXT(); \
    } \
} while(0)
#define SUBSTITUTE() do { \
    saved=(u16 *)p; old=bytes; p=t.values[code-0xffe0]; bytes=0; \
} while(0)
#define WIDE ((u16)((short)size+2))
#define SPACE ((u16)(size*5/base+2))
#define GLYPH ((u16)(size*message_font_tables[t.font]->widths[code]/base+2))
typedef struct {
    char data[0x20088];
    int font;
    char header[32];
    unsigned flags;
    u16 x,y,size,spacing;
    short right,bottom,width; u16 height;
    char work[0x978];
    u16 left,max;
    u16 top[4],end[4];
    short count,selected;
    u16 fieldX,values[10][64];
} Text_159d10;
#define SUBSTITUTE_15a540() do { \
    saved=p; old=bytes; p=t.values[code-0xffe0]; bytes=0; \
} while(0)
/* The index selects one of eighteen pairs copied from the reference table. */
typedef struct { int first, second; } Entry_15a930;
typedef struct { Entry_15a930 pairs[18]; } Table;
typedef struct {
    char fields[0x20094];
    int values[616];
    short count, selected;
} Table_15aa10;
typedef struct {
    unsigned char reserved[0x215a0];
    struct { float timer; } cursor_blink_timer;
} ClockState;
/* Inferred font packet batching, including two lists of up to sixteen
 * special marks. The first and second glyph arrays have different strides.
 * The alternate path builds the DMA chain through two 8 KiB halves
 * of the PS2 scratchpad. The caller supplies space for the output. */

typedef struct {
    u16 x,y,w,h,u;
    u16 v;
    unsigned top,bottom;
} Glyph_15ab30;
typedef struct { Glyph_15ab30 g; u16 w,h; } Draw;
typedef struct {
    char fontData[0x20080];
    u64 texture;
    char config[12];
    unsigned colors[5];
    int alpha;
    unsigned flags;
    char area[16];
    short clip;
    short otherMode,mode;
    char more[0x966];
    short count,scaledCount;
    char options[28];
    short selection;
    char work[0x512];
    Glyph_15ab30 *glyphs;
    Draw *scaled;
    char other[0x63c];
    u64 *cursor;
    int dx,dy,z;
} Text_15ab30;
#define ALIGNED ((u64 *)(((unsigned)draw_packet_free_position+63)&~63u))
#define PAIR(x,y) do { *p++=(x); *p++=(y); } while(0)
#define XYZ(x,y) (((u64)z<<32)|((u64)(x)|((u64)(y)<<16)))
#define COUNT(head,num) (((unsigned)p-(unsigned)(head)-16)/8/(num))
#define SCRATCH 0x70000000u
#define QWORDS (((unsigned)p&0x1fff)>>4)
#define CURRENT ((u64 *)((unsigned)dst+((unsigned)p&0x1fff)))
#define SEND() do { \
    scratchpad_dma_start_from(size,bank,dst); \
    dst+=size*2; \
    bank^=0x2000; \
    p=(u64 *)(SCRATCH+(bank&0x3fff)); \
} while(0)
#define CHECK() do { \
    if((unsigned)p>bank+0x70001f00u){ \
        size=QWORDS; \
        SEND(); \
    } \
} while(0)
typedef struct {
    char fontData[0x20080];
    u64 texture;
    char config[12];
    unsigned colors[5];
    int alpha;
    unsigned flags;
    char area[16];
    short clip;
    char more[0x96a];
    short count,scaledCount;
    char work[0x530];
    Glyph_15ab30 *glyphs;
    Draw *scaled;
    char other[0x63c];
    u64 *cursor;
    int dx,dy,z;
} Text_15b830;
/* Text state shared with 00159d10. Reserved ranges and names are provisional. */
typedef struct {
    char reserved[0x20a38];
    u16 left, max;
    u16 top[4], end[4];
    short count, selected;
    char lines[0xb50];
    float cursor_blink_timer;
    u64 *packet_position;
    int draw_offset_x, draw_offset_y;
    unsigned depth;
} Text_15c410;
/* Text state shared with 0015c410. Reserved ranges and names are provisional;
 * this two-choice prompt reads the line arrays as one top/width/bottom set. */
typedef struct {
    char reserved[0x20a3c];
    u16 top, width;
    u16 reserved40[2];
    u16 bottom;
    u16 reserved46[4];
    short selected;
    char lines[0xb50];
    float cursor_blink_timer;
    u64 *packet_position;
    int draw_offset_x, draw_offset_y;
    unsigned depth;
} Text_15c6c0;
/* The packed fields are inferred from the graphics command masks. */
typedef unsigned long long Word;
/* Inferred message state, navigation and timeout. */
typedef struct {
    char data[0x20080];
    unsigned long long active;
    char gap[0x24];
    unsigned flags;
    char fields[18];
    short timer,state;
    char unknown[0x964];
    short pos,pending,other,wait,index;
    char bytes[24];
    short choice;
} Message;
typedef struct {
    unsigned char reserved0[0x200ac];
    volatile unsigned int flags;
    unsigned char reserved1[0x980];
    short is_next_page_caching;
    unsigned char reserved2[0x52a];
    unsigned short *volatile cursor;
} TextState;
typedef struct {
    unsigned char reserved00[0x200ac];
    unsigned int flags;
    unsigned char reserved200b0[0x12];
    short selection;
    short mode;
    unsigned char reserved200c6[0x966];
    short pending;
} Text_15cf40;
typedef struct {
    unsigned char reserved00[0x200c4];
    short mode;
    unsigned char reserved200c6[0x986];
    short choice_count;
    short choice_selected;
} Text_15d010;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: message_get_entry @ 0x0015d150 (68 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): ed6ad55ffa2ef10497d8a7415923b94cae8f506f90b46e537710c05c876da98a
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    unsigned char reserved00[0x200ac];
    unsigned flags;
    unsigned char reserved200b0[0x14];
    short mode;
    unsigned char reserved200c6[0x96a];
    short is_next_page_caching;
    unsigned char reserved20a32[0x522];
    int displayed_text, next_page_text, caching_text;
} Text_15d1d0;
typedef struct {
    unsigned char reserved00[0x200ac];
    unsigned flags;
    unsigned char reserved200b0[0x12];
    short page_timer, mode;
    unsigned char reserved200c6[0x966];
    short pending;
    unsigned char reserved20a2e[0x1e];
    short choice_count;
    unsigned char reserved20a4e[0x506];
    unsigned displayed_text;
    union { unsigned first; unsigned char bytes[4]; } next_page_text;
} Text_15d290;
typedef struct {
    unsigned char reserved[0x20a36];
    short shadow_color_index;
} Text_15d4d0;
/* Pair of font asset names from the pointer table at 00358858. */
typedef struct { const char *name[2]; } Paths;
/* Select a 512 KiB font bank and resolve the first three offsets. */
typedef struct { unsigned off[3]; unsigned char data[0x80000 - 12]; } Bank;

extern void SyncDCache(unsigned,unsigned);
extern void InvalidDCache(unsigned,unsigned);
extern void memcpy(void *,void *,int);
extern void scratchpad_dma_start_from(int,unsigned,u64 *);
extern Code message_sjis_to_glyph(Code raw);
extern Text *message_init(void);
extern int message_cache_glyph(u16);
extern void message_add_glyph(int code, unsigned short x, unsigned short y);
extern int message_draw_page(u16 **source,int positioned);
extern void message_write_glyph_packet(Draw *,int);
extern int message_build_sprite_packet(void);
extern void memory_clear(void *,int);
extern Symbols message_ascii_symbol_glyphs;
extern Uppercase message_ascii_punctuation_glyphs;
extern Lowercase message_ascii_bracket_glyphs;
extern Extended message_ascii_brace_glyphs;
extern short message_font_glyph_heights[];
extern int message_current_font_bank;
extern unsigned char message_upload_packet[];
extern Word message_upload_image_target;
extern void *message_upload_image_source;
extern Word message_upload_palette_target;
extern void *message_upload_palette_source;
extern unsigned char message_restore_packet[];
extern Template message_default_inserted_text;
extern Codes message_initial_cached_glyphs;
extern const Table message_color_presets;
extern Paths message_font_file_paths;
extern u64 *draw_packet_free_position;
extern unsigned char *draw_packet_memory;
extern Code message_convert_buffer_index;
extern Code message_convert_buffers[4][128];
extern char message_fontdata_j_buffer[];
extern unsigned char message_glyph_buffers[];
extern Word message_font_texture_register;
extern int message_font_size_index;
extern int message_top_color;
extern int message_bottom_color;
extern int message_glyph_alpha;
extern int message_page_alpha;
extern int message_state_flags_alt;
extern short message_position_x;
extern short message_position_y;
extern short message_custom_glyph_width;
extern short message_custom_glyph_height;
extern unsigned short message_custom_glyph_height_alt;
extern short message_clip_margin;
extern short message_page_timer;
extern short message_display_state;
extern short message_glyph_count;
extern short message_scaled_glyph_count;
extern short message_shadow_color_index;
extern short message_shadow_color_index;
extern short message_yes_no_cursor_width;
extern short message_selected_choice;
extern unsigned short message_glyph_limit;
extern short message_sprite_count;
extern int message_top_color;
extern int message_bottom_color;
extern Entry *message_glyph_list;
extern int message_font_size_index;
extern int message_glyph_alpha;

Code *message_convert_text(char *text)
{
    int half=0;
    Byte *p=(Byte *)text;
    Code *out=message_convert_buffers[message_convert_buffer_index];
    int end=0,lead=0,n;
    Byte ch=*p++;
    if(!message_get_font_bank()) half=1;
    while(ch){
        if(ch==9||ch==13) goto next;
        if(ch==10){ *out++=0xfffd; goto next; }
        if(ch==32){
            if(!half) *out++=0xfffe;
            else *out++=0;
            goto next;
        }
        if(ch==27){ FINISH(); break; }
        if(ch<=32||ch==127) goto next;
        if(lead){
            *out++=message_sjis_to_glyph((lead<<8)+ch);
            lead=0;
            goto next;
        }
        if(ch>=128){
            if(!half) lead=ch;
            else *out++=ch-32;
            goto next;
        }
        if(ch!='\\'){
            if(!half) *out++=message_ascii_to_glyph(ch);
            else *out++=ch-32;
            goto next;
        }
        ch=*p++;
        if(ch=='n') *out++=0xfffd;
        else if(ch=='+'){ int n; NUMBER(ch); *out++=n+0xfd00; continue; }
        else if(ch=='-'){ int n; NUMBER(ch); *out++=n+0xfc00; continue; }
        else if(ch=='l'||ch=='L') *out++=0xfffc;
        else if(ch=='c'||ch=='C') *out++=0xfffb;
        else if(ch=='a'||ch=='A') *out++=0xfffa;
        else if(ch=='x'||ch=='X'){ int n; NUMBER(ch); *out++=n+0xfa00; continue; }
        else if(ch=='y'||ch=='Y'){ int n; NUMBER(ch); *out++=n+0xf800; continue; }
        else if(ch=='h'||ch=='H') half=1;
        else if(ch=='z'||ch=='Z') half=0;
        else if(ch>='0'&&ch<='9'){
            n=ch-'0';
            ch=*p++;
            if(ch<'0'||ch>'9'){
                *out++=n+0xff00;
                lead=0;
                continue;
            }
            *out++=ch+n*10-'0'+0xff00;
            lead=0;
        }
        else if(ch=='s'||ch=='S') *out++=0xfff9;
        else if(ch=='d'||ch=='D') *out++=0xfff8;
        else if(ch=='b'||ch=='B') *out++=0xfff7;
        else if(ch=='v'||ch=='V'){
            ch=*p++;
            if(ch>='0'&&ch<='9') *out++=ch-'0'+0xffe0;
            else { *out++=0xffe0; continue; }
        }
        else if(ch=='_'){ int n; NUMBER(ch); *out++=n+0xfe00; continue; }
        else if(ch=='p'||ch=='P'){
            int mode;
            *out++=0xffff;
            ch=*p++;
            if(ch=='k'||ch=='K'){ ch=*p++; mode=0x1000; }
            else if(ch=='w'||ch=='W'){ int n; NUMBER(ch); mode=n+0x2000; }
            else if(ch=='a'||ch=='A'){ int n; NUMBER(ch); mode=n+0x3000; }
            else mode=0;
            *out++=mode;
            end=0;
            continue;
        }
        else if(ch=='e'||ch=='E'){ FINISH(); break; }
        else if(ch=='!') half=1;
        else if(ch=='\\'){
            if(!half) *out++=message_ascii_to_glyph(92);
            else *out++=60;
        }
        else if(ch!='|') continue;
next:
        ch=*p++;
    }
    *out++=0xffff;
    *out=0x8000|end;
    out=message_convert_buffers[message_convert_buffer_index++];
    message_convert_buffer_index&=3;
    return out;
}

Code message_sjis_to_glyph(Code raw)
{
    int code=raw;
    Byte hi=code>>8,lo=raw;
    switch(hi){
    case 0: return message_ascii_to_glyph(lo);
    case 0x81: return message_sjis_symbol_to_glyph(lo);
    case 0x82: return message_sjis_latin_hiragana_to_glyph(lo);
    case 0x83: return message_sjis_katakana_to_glyph(lo);
    case 0x84: return message_sjis_cyrillic_to_glyph(lo);
    case 0x87: return message_sjis_nec_to_glyph(lo);
    default:
        if(lo<0x40 || lo==0x7f || lo>0xfc) return 0x7fff;
        if(code>=0x889f && code<=0x9872){
            if(lo>0x7f) --lo;
            return lo+(hi-0x88)*188+0x2a0;
        }
        if(code>=0x989f && code<=0x9ffc){
            if(lo>0x7f) --lo;
            return lo+(hi-0x98)*188+0xe35;
        }
        if(code>=0xe040 && code<=0xeaa4){
            if(lo>0x7f) --lo;
            return lo+(hi-0xe0)*188+0x1415;
        }
        if(code>=0xed40 && code<=0xeeec){
            if(lo>0x7f) --lo;
            return lo+(hi-0xed)*188+0x1bed;
        }
        if(code>=0xfa40 && code<=0xfc4b){
            if(lo>0x7f) --lo;
            return lo+(hi-0xfa)*188+0x1bd1;
        }
        return 0x7fff;
    }
}

/* Input is a character code in the supported glyph ranges. */
unsigned short message_ascii_to_glyph(unsigned char raw)
{
    Symbols symbols;
    Uppercase uppercase;
    Lowercase lowercase;
    Extended extended;
    int code = raw;
    __memcpy(&symbols, &message_ascii_symbol_glyphs, 15 * sizeof(short));
    __memcpy(&uppercase, &message_ascii_punctuation_glyphs, 7 * sizeof(short));
    __memcpy(&lowercase, &message_ascii_bracket_glyphs, 6 * sizeof(short));
    __memcpy(&extended, &message_ascii_brace_glyphs, 4 * sizeof(short));
    if (code == ' ')
        return 0;
    if (code <= '0' - 1)
        return 0xe0 + ((const short *)&symbols)[(int)code - 0x21];
    if (code <= '9')
        return code + 0x142;
    if (code <= 'A' - 1)
        return 0xe0 + ((const short *)&uppercase)[(int)code - 0x3a];
    if (code <= 'Z')
        return code + 0x13b;
    if (code <= 'a' - 1)
        return 0xe0 + ((const short *)&lowercase)[(int)code - 0x5b];
    if (code <= 'z')
        return code + 0x135;
    return 0xe0 + ((const unsigned short *)&extended)[(int)code - 0x7b];
}

unsigned short message_sjis_symbol_to_glyph(unsigned char a0) {
    if (a0 < 0x40 || a0 == 0x7f || (a0 >= 0xad && a0 <= 0xb7) || (a0 >= 0xc0 && a0 <= 0xc7) ||
        (a0 >= 0xcf && a0 <= 0xd9) || (a0 >= 0xe9 && a0 <= 0xef) || (a0 >= 0xf8 && a0 <= 0xfb) || a0 >= 0xfd) {
        return 0x7fff;
    }
    if (a0 == 0x40) return 0xfffe;
    if (a0 <= 0x7e) return a0 + 0x9f;
    if (a0 <= 0xac) return a0 + 0x9e;
    if (a0 <= 0xbf) return a0 + 0x93;
    if (a0 <= 0xce) return a0 + 0x8b;
    if (a0 <= 0xe8) return a0 + 0x80;
    if (a0 <= 0xf7) return a0 + 0x79;
    return 0x171;
}

unsigned short message_sjis_latin_hiragana_to_glyph(unsigned char a0) {
    if (a0 < 0x4f || (a0 >= 0x59 && a0 <= 0x5f) || (a0 >= 0x7a && a0 <= 0x80) || (a0 >= 0x9b && a0 <= 0x9e) || a0 >= 0xf2) {
        return 0x7fff;
    }
    if (a0 <= 0x58) return a0 + 0x123;
    if (a0 <= 0x79) return a0 + 0x11c;
    if (a0 <= 0x9a) return a0 + 0x115;
    return a0 + 0x111;
}

unsigned short message_sjis_katakana_to_glyph(unsigned char a0) {
    if (a0 < 0x40 || a0 == 0x7f || (a0 >= 0x97 && a0 <= 0x9e) || (a0 >= 0xb7 && a0 <= 0xbe) || a0 >= 0xd7) {
        return 0x7fff;
    }
    if (a0 <= 0x7e) return a0 + 0x1c3;
    if (a0 <= 0x96) return a0 + 0x1c2;
    if (a0 <= 0xb6) return a0 + 0x1ba;
    return a0 + 0x1b2;
}

unsigned short message_sjis_cyrillic_to_glyph(unsigned char a0) {
    if (a0 < 0x40 || (a0 >= 0x61 && a0 <= 0x6f) || a0 == 0x7f || (a0 >= 0x92 && a0 <= 0x9e) || a0 >= 0xbf) {
        return 0x7fff;
    }
    if (a0 <= 0x60) return a0 + 0x249;
    if (a0 <= 0x7e) return a0 + 0x23a;
    if (a0 <= 0x91) return a0 + 0x239;
    return a0 + 0x22c;
}

unsigned short message_sjis_nec_to_glyph(unsigned char a0) {
    if (a0 < 0x40 || a0 == 0x5e || (a0 >= 0x76 && a0 <= 0x7d) || a0 == 0x7f || a0 >= 0x9d) {
        return 0x7fff;
    }
    if (a0 <= 0x5d) return a0 + 0x2ab;
    if (a0 <= 0x75) return a0 + 0x2aa;
    if (a0 == 0x7e) return 0x320;
    return a0 + 0x2a1;
}

#define t message_work
Text *message_init(void)
{
    extern Text message_work;
    extern char message_dims_screen;
    Template row=message_default_inserted_text;
    int i;
    memory_clear(&t,sizeof(Text));
    t.colors[0]=0;
    message_upload_image_source=t.image;
    message_upload_palette_source=t.colors;
    t.count=0;
    t.colors[1]=0x5fa0a0a0;
    t.state=0;
    t.colors[2]=0x7fa0a0a0;
    t.offset=0;
    t.colors[3]=0x9fa0a0a0;
    t.colors[4]=0xbfa0a0a0;
    t.colors[5]=0xdfa0a0a0;
    t.colors[6]=0xffa0a0a0;
    message_reset_style();
    t.page=-1;
    t.flags=1;
    for(i=0;i<10;i++){
        memcpy(t.rows[i].words,&row,16);
        t.rows[i].words[4]+=(u16)i;
    }
    t.mode=0;
    t.width=32;
    t.height=32;
    t.first=9;
    t.last=10;
    t.selected=-1;
    t.x=0x7000;
    t.y=0x7000;
    t.color=0x50808080;
    {
        Codes initial=message_initial_cached_glyphs;
        u16 *p=initial.words;
        u16 code;
        while((code=*p++)!=0xffff){
            if(code==0xfffd){
                while(t.pos%25!=0){
                    message_cache_glyph(0);
                    t.glyphs[t.pos]=0x7fff;
                }
            }else{
                message_cache_glyph(code);
                t.glyphs[t.pos]=0x7fff;
            }
        }
    }
    message_dims_screen=0;
    return &t;
}
#undef t

void message_reset_style(void)
{
    extern int message_shadow_colors;
    extern short message_shadow_color_count;
    extern int message_state_flags;
    extern signed char message_dims_screen;
    message_scaled_glyph_count = 0;
    message_glyph_count = 0;
    message_set_color_preset(0);
    message_shadow_colors = 0;
    message_shadow_color_count = 1;
    message_clip_margin = 0;
    message_shadow_color_index = 0;
    message_page_alpha = 0x80;
    message_glyph_alpha = 0x80;
    message_font_size_index = 0;
    message_display_state = 0;
    message_state_flags = message_state_flags & 0x70f8 | 1;
    message_set_buffers(0x200,0x180,0x200);
    message_dims_screen = 0;
}

void message_set_buffers(unsigned short a0, unsigned short a1, short a2) {
    extern Big message_work;
    message_work.sprite_limit = a2;
    message_work.glyph_limit = a0;
    message_work.scaled_glyph_limit = a1;
    message_work.glyphs = message_glyph_buffers;
    message_work.scaled_glyphs = message_work.glyphs + a0 * 0x14;
    message_work.sprites = message_work.scaled_glyphs + a1 * 0x18;
}

void message_add_glyph(int code, unsigned short x, unsigned short y)
{
    extern Font message_work;
    extern Size message_font_glyph_sizes[];
    extern int message_cache_glyph(int);
    int tile;
    Glyph *g;
    Scaled *s;
    if (global_flag_is_set(16))
        y = (((unsigned short)y - 2048) * 8) / 7 + 2048;
    if (message_work.flags & 0x800) {
        if (message_work.scaled < message_work.scaled_glyph_limit) {
            tile = message_cache_glyph(code);
            s = &message_work.scaled_glyphs[message_work.scaled];
            s->glyph.x = (short)x * 16;
            s->glyph.y = (short)y * 16;
            s->glyph.u = (tile % 25) * 20;
            s->glyph.v = (tile / 25) * 30;
            s->glyph.color0 = message_work.top_color | message_work.alpha << 24;
            s->glyph.color1 = message_work.bottom_color | (unsigned)message_work.shadow_color_index << 24;
            s->w = message_font_glyph_sizes[message_work.size].w * 16;
            s->h = message_font_glyph_sizes[message_work.size].h * 16;
            s->glyph.w = message_work.custom_width * 16;
            s->glyph.h = message_work.custom_height * 16;
            ++message_work.scaled;
        }
    } else if (message_work.glyph_count < message_work.glyph_limit) {
        tile = message_cache_glyph(code);
        g = &message_work.glyphs[message_work.glyph_count];
        g->x = (short)x * 16;
        g->y = (short)y * 16;
        g->u = (tile % 25) * 20;
        g->v = (tile / 25) * 30;
        g->color0 = message_work.top_color | message_work.alpha << 24;
        g->color1 = message_work.bottom_color | (unsigned)message_work.shadow_color_index << 24;
        g->w = message_font_glyph_sizes[message_work.size].w * 16;
        g->h = message_font_glyph_sizes[message_work.size].h * 16;
        ++message_work.glyph_count;
    }
}

void message_add_box(int arg0, int arg1, int arg2) {
    extern Font message_work;
    if (message_work.glyph_count < (int)message_glyph_limit) {
        Entry *e;
        if (global_flag_is_set(0x10) != 0) {
            arg2 = ((arg2 - 0x800) * 8) / 7 + 0x800;
        }
        e = &message_glyph_list[message_work.glyph_count];
        e->f0 = (short)(arg0 * 0x10);
        e->f2 = (short)(arg2 * 0x10);
        e->f8 = (short)(arg1 * 0x10);
        e->fA = 0xfff7u;
        e->fC = message_top_color | (message_glyph_alpha << 24);
        e->f10 = message_bottom_color | (message_shadow_color_index << 24);
        e->f6 = (short)(message_font_glyph_heights[message_font_size_index * 2] * 0x10);
        ++message_work.glyph_count;
    }
}

void message_add_dash(int a0, int a1, int a2) {
    extern Font message_work;
    Prim *p;
    unsigned int r, g, b, color0, color1;
    if (message_work.glyph_count >= message_glyph_limit) {
        return;
    }
    if (global_flag_is_set(0x10)) {
        a2 = (((a2 - 0x800) * 8) / 7) + 0x800;
    }
    p = (Prim *)((char *)((short *)message_glyph_list) + message_work.glyph_count * 0x14);
    p->f0 = (short)(a0 << 4);
    if (message_state_flags_alt & 0x800) {
        p->f2 = (short)(((a2 + message_custom_glyph_height_alt / 2) >> 1) * 32);
    } else {
        p->f2 = (short)(((a2 + message_font_glyph_heights[message_font_size_index * 2] / 2) >> 1) * 32);
    }

    p->f8 = (short)(((a0 + a1) << 4) - 1);
    p->fa = 0xfe00u;
    color0 = ((unsigned int)message_bottom_color);
    color1 = ((unsigned int)message_top_color);
    r = ((color1 & 0xff) + (color0 & 0xff)) >> 1;
    g = (((color1 >> 8) & 0xff) + ((color0 >> 8) & 0xff)) >> 1;
    b = (((color1 >> 16) & 0xff) + ((color0 >> 16) & 0xff)) >> 1;
    p->fc = ((unsigned)message_glyph_alpha << 24) | ((b << 16) | (r | (g << 8)));
    p->f10 = message_shadow_color_index;
    ++message_work.glyph_count;
}

void message_draw_string(u16 *text, int x, int y) {
    if (text != 0) {
        message_position_x = x;
        message_position_y = y;
        message_draw_page(&text, x >= 0 && y >= 0);
    }
}

void message_draw(u16 *messages, u16 index, int x, int y)
{
    u16 *text;

    text = message_get_entry(messages, index);
    message_draw_string(text, x, y);
}

/* SH3_RODATA 0x003be3c0 */
#define t message_work
#pragma divbyzerocheck on
int message_draw_page(u16 **source,int positioned)
{
    extern Text_158d60 message_work;
    extern Font_158d60 *message_font_tables[];
    extern u16 message_font_glyph_sizes[][2];
    extern Byte message_dims_screen;
    extern void message_add_glyph(u16,u16,u16);
    u16 width,lines;
    u16 x,y,size,code;
    Byte *old;
    u16 *p;
    Byte *bytes;
    u16 maxWidth,spacing,base,*saved;
    int align,left,selection,block;
    int mode,top;
    int rowOffset,boxWidth;
    u16 line;
    int widths[20];
    if(!positioned){
        align=0;
        left=0x800;
        top=-1;
    }else{
        align=2;
        left=t.x+0x700;
        top=t.y+0x700;
    }
    if(t.flags&0x100) align=1;
    if(t.flags&0x200) align=3;
    mode=(t.flags&0x400)?1:0;
    width=maxWidth=0;
    p=*source;
    bytes=0;
    old=0;
    lines=0;
    saved=0;
    block=selection=-1;
    t.selected=0;
    t.count=0;
    t.left=0xffff;
    t.max=0;
    x=0;
    if(!p) return 0;
    if(t.flags&0x800){
        size=t.size;
        spacing=t.spacing;
    }else{
        size=message_font_glyph_sizes[t.font][0];
        spacing=message_font_glyph_sizes[t.font][1];
    }
    base=message_font_glyph_sizes[t.font][0];
    code=*p++;
    while(code!=0xffff){
        if(code<0x7fff){
            if(code==0) width+=SPACE;
            else if(code>=0xe0) width+=WIDE;
            else{
                width+=GLYPH;
                if(t.font==1) width++;
            }
        }else{
            u16 tag=code&0xff00;
            if((Byte)(tag==0xff00U)){
                switch(code){
                case 0xfffe: width+=WIDE; break;
                case 0xfffd: case 0xfff9:
                    widths[lines++]=width-2;
                    if(maxWidth<width) maxWidth=width;
                    width=0;
                    break;
                case 0xfff6: case 0xfff5: widths[lines++]=0; break;
                case 0xfffc: align=0; break;
                case 0xfffb: align=1; break;
                case 0xfffa: mode=1; message_dims_screen=1; break;
                default:
                    if(code>=0xffe0 && code<=0xffe9) SUBSTITUTE();
                }
            }else if(tag==0xfe00) width+=(u16)((code&255)+2);
            else if(tag==0xfd00) width+=code&255;
            else if(tag==0xfc00) width-=code&255;
            else if((code&0xfe00)==0xfa00){ align=2; left=(code&511)+0x700; }
            else if((code&0xfe00)==0xf800) top=(code&511)+0x700;
            else if(code==0x8000) bytes=(Byte *)p;
        }
        ADVANCE();
    }
    if(width!=0){
        widths[lines++]=width-2;
        if(maxWidth<width) maxWidth=width;
    }
    boxWidth=maxWidth;
    t.right=(boxWidth+512)/2+0x700;
    if(mode){
        if(top==-1) y=0x800-lines*spacing/2;
        else y=top-lines*spacing/2;
    }else if(top!=-1) y=top;
    else y=0x8dc-(lines+4)*spacing/2;

    line=0;
    bytes=0;
    p=*source;
    rowOffset=0;
    code=*p++;
    while(code!=0xffff){
        switch(align){
        case 1: x=left-*(int *)((char *)widths+rowOffset)/2; break;
        case 2: x=left; break;
        case 3: x=left-*(int *)((char *)widths+rowOffset); break;
        default: x=left-boxWidth/2;
        }
        if(selection!=-1 && x<t.left) t.left=x;
        while(code!=0xfffd && code!=0xffff && code!=0xfff9 && code!=0xfff6 && code!=0xfff5){
            if(code<0x7fff){
                if(code==0) x+=SPACE;
                else{
                    if(block==-1) message_add_glyph(code,x,y);
                    if(code>=0xe0) x+=WIDE;
                    else{
                        x+=GLYPH;
                        if(t.font==1) x++;
                    }
                }
            }else{
                u16 tag=code&0xff00;
                if((Byte)(tag==0xff00U)){
                    switch(code){
                    case 0xfffe: x+=WIDE; break;
                    case 0xfff8: t.selected=t.count; break;
                    case 0xfff7:
                        if(!(t.flags&128)){
                            if(block==-1) block=x;
                            else{
                                message_add_box(block,x-2,y);
                                block=-1;
                            }
                        }
                        break;
                    default:
                        if(code<0xff64) message_set_color_preset(code-0xff00);
                        else if(code>=0xffe0 && code<=0xffe9){
                            if(code==0xffe0) t.fieldX=x;
                            SUBSTITUTE();
                        }
                    }
                }else if(tag==0xfe00){
                    message_add_dash(x,code&255,y);
                    x+=(u16)((code&255)+2);
                }else if(tag==0xfd00) x+=code&255;
                else if(tag==0xfc00) x-=code&255;
                else if(code==0x8000) bytes=(Byte *)p;
            }
            ADVANCE();
        }
        if(code==0xfffd || code==0xfff9){
            y+=(u16)(short)spacing;
            if(code==0xfff9){
                if(selection!=-1){
                    if(x>t.max) t.max=x;
                    t.end[t.count++]=y;
                }
                t.top[t.count]=y;
                selection=y;
            }
            NEXT();
        }else if(code==0xfff6 || code==0xfff5){
            int advance;
            if(code==0xfff5) t.selected=1;
            advance=spacing;
            y+=advance;
            message_draw_yes_no(y-0x700);
            t.top[0]=y;
            t.end[0]=y+advance;
            t.count=-1;
            NEXT();
        }
        rowOffset+=4;
        line++;
    }
    if(selection!=-1){
        if(x>t.max) t.max=x;
        t.end[t.count++]=(short)y+(short)spacing;
    }
    t.width=maxWidth;
    t.bottom=y;
    t.height=(short)line*(short)spacing;
    if(bytes) p=(u16 *)(((unsigned)bytes+1)&~1);
    code=*p++;
    *source=p;
    if(code&0x8000) t.flags|=1;
    return code;
}
#pragma divbyzerocheck reset
#undef t

void message_draw_yes_no(int arg0)
{
    u16 *text;
    int iVar1;
    int iVar2;

    text = message_get_common_file();
    text = message_get_entry(text,0x13);
    iVar1 = message_draw_aligned_string(text,200,arg0,1,0);
    text = message_get_common_file();
    text = message_get_entry(text,0x14);
    iVar2 = message_draw_aligned_string(text,0x138,arg0,1,0);
    if (iVar2 < iVar1) {
        message_yes_no_cursor_width = (unsigned short)iVar1;
    }
    else {
        message_yes_no_cursor_width = (unsigned short)iVar2;
    }
}

#define t message_work
#pragma divbyzerocheck on
int message_draw_aligned_string(u16 *p,int left,int top,int align,int mode)
{
    extern Text_159d10 message_work;
    extern Font_158d60 *message_font_tables[];
    extern u16 message_font_glyph_sizes[][2];
    extern void message_add_glyph(u16,u16,u16);
    u16 width,lines;
    u16 x,y,size,code;
    Byte *bytes;
    u16 maxWidth,spacing,base;
    u16 *source;
    int rowOffset;
    u16 line;
    int widths[20];
    width=maxWidth=0;
    bytes=0;
    lines=0;
    source=p;
    if(!p) return 0;
    if(t.flags&0x800){
        size=t.size;
        spacing=t.spacing;
    }else{
        size=message_font_glyph_sizes[t.font][0];
        spacing=message_font_glyph_sizes[t.font][1];
    }
    base=message_font_glyph_sizes[t.font][0];
    code=*p++;
    while(code!=0xffff){
        if(code<0x7fff){
            if(code==0) width+=SPACE;
            else if(code>=0xe0) width+=WIDE;
            else{
                width+=GLYPH;
                if(t.font==1) width++;
            }
        }else{
            u16 tag=code&0xff00;
            if((Byte)(tag==0xff00U)){
                switch(code){
                case 0xfffe: width+=WIDE; break;
                case 0xfffd:
                    widths[lines++]=width-2;
                    if(maxWidth<width) maxWidth=width;
                    width=0;
                    break;
                }
            }else if(tag==0xfd00) width+=code&255;
            else if(tag==0xfc00) width-=code&255;
            else if(code==0x8000) bytes=(Byte *)p;
        }
        NEXT();
    }
    if(width!=0){
        widths[lines++]=width-2;
        if(maxWidth<width) maxWidth=width;
    }
    if(mode) y=top+0x700-lines*spacing/2;
    else y=top+0x700;
    line=0;
    p=source;
    bytes=0;
    code=*p++;
    rowOffset=0;
    while(code!=0xffff){
        switch(align){
        case 1: x=left+0x700-*(int *)((char *)widths+rowOffset)/2; break;
        case 2: x=left+0x700-maxWidth/2; break;
        case 3: x=left+0x700-*(int *)((char *)widths+rowOffset); break;
        default: x=left+0x700;
        }
        while(code!=0xfffd && code!=0xffff){
            if(code<0x7fff){
                if(code==0) x+=SPACE;
                else{
                    message_add_glyph(code,x,y);
                    if(code>=0xe0) x+=WIDE;
                    else{
                        x+=GLYPH;
                        if(t.font==1) x++;
                    }
                }
            }else{
                u16 tag=code&0xff00;
                if((Byte)(tag==0xff00U)){
                    switch(code){
                    case 0xfffe: x+=WIDE; break;
                    default:
                        if(code<0xff64) message_set_color_preset(code-0xff00);
                    }
                }else if(tag==0xfd00) x+=code&255;
                else if(tag==0xfc00) x-=code&255;
                else if(code==0x8000) bytes=(Byte *)p;
            }
            NEXT();
        }
        if(code==0xfffd){
            y+=(u16)(short)spacing;
            NEXT();
        }
        rowOffset+=4;
        line++;
    }
    t.height=line*spacing;
    if(bytes) p=(u16 *)(((unsigned)bytes+1)&~1);
    code=*p++;
    if(code && !(code&0x8000)){
        int drawn,prior;
        prior=maxWidth;
        drawn=t.height;
        maxWidth=message_draw_aligned_string(p,left,y+spacing+spacing/2-0x700,align,mode);
        t.height+=(u16)(drawn+spacing);
        if(maxWidth<prior) maxWidth=prior;
    }
    return maxWidth;
}
#pragma divbyzerocheck reset
#undef t

#define t message_work
#pragma divbyzerocheck on
int message_get_line_widths(int *widths,u16 *p)
{
    extern Text_158d60 message_work;
    extern Font_158d60 *message_font_tables[];
    extern u16 message_font_glyph_sizes[][2];
    u16 code,size,base,width,lines,*saved;
    Byte *bytes,*old;
    if(!p) return 0;
    width=0;
    bytes=0;
    saved=0;
    old=0;
    lines=0;
    if(t.flags&0x800) size=t.size;
    else size=message_font_glyph_sizes[t.font][0];
    base=message_font_glyph_sizes[t.font][0];
    code=*p++;
    while(code!=0xffff){
        if(code<0x7fff){
            if(code==0) width+=SPACE;
            else if(code>=0xe0) width+=WIDE;
            else{
                width+=GLYPH;
                if(t.font==1) width++;
            }
        }else{
            u16 tag=code&0xff00;
            if((Byte)(tag==0xff00U)){
                switch(code){
                case 0xfffe: width+=WIDE; break;
                case 0xfffd:
                    widths[lines++]=width-2;
                    width=0;
                    break;
                default:
                    if(code>=0xffe0 && code<0xffea) SUBSTITUTE_15a540();
                    break;
                }
            }else if(tag==0xfd00) width+=code&255;
            else if(tag==0xfc00) width-=code&255;
            else if(code==0x8000) bytes=(Byte *)p;
        }
        ADVANCE();
    }
    if(width!=0) widths[lines++]=width-2;
    return lines;
}
#pragma divbyzerocheck reset
#undef t

void message_set_color_preset(int index)
{
    Table values = message_color_presets;
    message_top_color = values.pairs[index].first;
    message_bottom_color = values.pairs[index].second;
}

void message_set_color(unsigned char a,unsigned char b,unsigned char c,unsigned char d) {
     unsigned v=a | (b<<8) | (c<<16); message_glyph_alpha=d; message_bottom_color=v; message_top_color=v; }

void message_set_bottom_color(int arg0, int arg1, int arg2)
{
    message_bottom_color = (((unsigned)(arg2 & 0xff) << 16) | ((arg0 & 0xff) | ((unsigned)(arg1 & 0xff) << 8)));
}

void message_set_alpha(unsigned char x) {
     message_glyph_alpha = (int)(x); }

void message_set_shadow_color(unsigned low, unsigned middle, unsigned high)
{
    extern Table_15aa10 message_work;
    extern int message_shadow_colors[];
    extern volatile short message_shadow_color_count;
    int lower = low & 0xff;
    int upper = high & 0xff;
    int mid = middle & 0xff;
    int color = (lower | (mid << 8)) | (upper << 16);
    Table_15aa10 *table = &message_work;
    unsigned int count_address = 0x20a34;
    int count;
    int i = 0;
    int offset = 0;
    int index, current;

    count_address = (unsigned int)table + count_address;
    count = *(volatile short *)count_address;
    goto check;
scan:
    current = ((volatile Table_15aa10 *)((char *)table + offset))->values[0];
    if (current != color)
        goto next;
    message_shadow_color_index = i;
    return;
next:
    offset += sizeof(int);
    ++i;
check:
    if (i < count)
        goto scan;
    message_shadow_color_index = count;
    index = message_shadow_color_count++;
    message_shadow_colors[index] = color;
}

void message_step_cursor_blink(void)
{
    extern ClockState message_work;
    float step = frame_get_seconds();
    float *clock = &message_work.cursor_blink_timer.timer;
    float timer;
    timer = *clock + step;
    *clock = timer;
    if (!(timer < 1.0f))
        message_work.cursor_blink_timer.timer -= 1.0f;
}

#define t message_work
unsigned message_build_packet(void)
{
    extern Text_15ab30 message_work;
    u64 *p;
    int i;
    unsigned a;
    int alpha;
    Draw *d;
    int j;
    Glyph_15ab30 *g;
    unsigned bank;
    u64 *dst;
    int size;
    int x,y;
    u64 *mark;
    int z;
    int glyphCount,scaledCount;
    u64 *first,*head;
    int nb,nl;
    unsigned addr;
    u64 *start;
    Glyph_15ab30 *boxes[16],*lines[16];
    Draw q;
    nl=0;
    nb=0;
    if(!t.texture||(t.flags&8)||(!t.count&&!t.scaledCount)){
        p=ALIGNED;
        start=p;
        PAIR(0x70000000,0);
        draw_packet_free_position=p;
        return (unsigned)start&0xfffffff;
    }
    dst=start=ALIGNED;
    bank=0;
    p=(u64 *)SCRATCH;
    alpha=t.alpha;
    g=t.glyphs;
    z=t.z;

    scratchpad_dma_wait_to(0);
    scratchpad_dma_wait_from(0);
    addr=(unsigned)start&0xfffffff;
    SyncDCache(addr,(unsigned)(draw_packet_memory+0x82000));
    InvalidDCache(addr,(unsigned)(draw_packet_memory+0x82000));
    PAIR(0,0);
    if(t.mode==4){
        t.cursor=p;
        if(t.selection==-1) message_write_yes_no_cursor();
        else message_write_choice_cursor();
        p=t.cursor;
    }
    PAIR(0x10ae40000000000aULL,14);
    PAIR(0,0x3f);
    PAIR(t.texture,6);
    PAIR(5,8);
    PAIR(0x44,0x42);
    PAIR(0,0x49);
    PAIR(0x30000,0x47);
    PAIR(0,0x14);
    PAIR(0x13a0001c0ULL,0x4e);
    PAIR(1,0x46);
    PAIR(((u64)t.clip<<32)|0x1ff0000|((u64)(511-t.clip)<<48),0x40);
    first=(u64 *)((unsigned)start+((unsigned)p&0x1fff));
    PAIR(0xa400000000008000ULL,0x53531d3d31ULL);
    for(i=t.count;i>0;i--,g++){
        unsigned char index;
        u16 v;
        CHECK();
        v=g->v;
        t.cursor=p;
        if(v==0xfff7) boxes[nb++]=g;
        else if(v==0xfe00) lines[nl++]=g;
        else {
            a=(((g->top>>24)*alpha)>>7)<<24;
            q.w=q.g.w=g->w;
            q.h=q.g.h=g->h;
            q.g.u=g->u;
            q.g.v=v;
            index=g->bottom>>24;
            if(index<4){
                q.g.x=(short)g->x+16;
                q.g.y=(short)g->y+24;
                q.g.top=q.g.bottom=t.colors[index]|a;
                message_write_glyph_packet(&q,-1);
            }
            q.g.x=g->x;
            q.g.y=(short)g->y+8;
            q.g.top=(g->top&0xffffff)|a;
            q.g.bottom=(g->bottom&0xffffff)|a;
            message_write_glyph_packet(&q,0);
        }
        p=t.cursor;
    }
    size=QWORDS;
    if(size>0) SEND();
    glyphCount=((unsigned)dst-(unsigned)first-16)/8/10;
    if(!glyphCount) dst-=2;
    scaledCount=0;
    if(t.scaledCount){
        d=t.scaled;
        PAIR(0x10ae400000000001ULL,14);
        PAIR(0xffffffff00000061ULL,0x14);
        head=CURRENT;
        PAIR(0xa400000000008000ULL,0x53531d3d31ULL);
        for(j=t.scaledCount;j>0;j--,d++){
            unsigned char index;
            unsigned shade;
            CHECK();
            t.cursor=p;
            shade=d->g.top>>24;
            shade=(shade*alpha)>>7;
            a=shade<<24;
            q.w=d->w;
            q.h=d->h;
            q.g.u=d->g.u;
            q.g.v=d->g.v;
            q.g.w=d->g.w;
            q.g.h=d->g.h;
            index=d->g.bottom>>24;
            if(index<4){
                q.g.x=(short)d->g.x+16;
                q.g.y=(short)d->g.y+16;
                q.g.top=q.g.bottom=t.colors[index]|a;
                message_write_glyph_packet(&q,-1);
            }
            q.g.x=d->g.x;
            q.g.y=d->g.y;
            q.g.top=(d->g.top&0xffffff)|a;
            q.g.bottom=(d->g.bottom&0xffffff)|a;
            message_write_glyph_packet(&q,0);
            p=t.cursor;
        }
        size=QWORDS;
        if(size>0) SEND();
        scaledCount=((unsigned)dst-(unsigned)head-16)/8/10;
        if(!scaledCount) dst-=2;
    }
    if(nb){
        mark=p;
        PAIR(0xc400000000008000ULL,0x55d10551dd10ULL);
        for(i=0;i<nb;i++){
            u16 x1,y1;
            unsigned char index;
            g=boxes[i];
            a=((alpha*((g->top>>24)*160))>>14)<<24;
            x=(u16)g->x+16+t.dx;
            y=(u16)g->y+48+t.dy;
            x1=(short)g->u-32+t.dx;
            y1=y+(short)g->h-64;

            *p++=0x4c;
            *p++=(g->top&0xffffff)|a;
            *p++=XYZ(x,y);
            *p++=XYZ(x1,y);
            *p++=(g->bottom&0xffffff)|a;
            *p++=XYZ(x,y1);
            *p++=XYZ(x1,y1);
            *p++=0x42;
            index=g->bottom>>24;
            if(index<4) *p++=t.colors[index]|a;
            else *p++=0;
            *p++=XYZ(x+16,y1);
            *p++=XYZ(x1,y1);
            *p++=XYZ(x1,y+16);
        }
        *mark|=COUNT(mark,12);
        if((unsigned)p&15) *p++=0;
    }
    if(nl){
        mark=p;
        PAIR(0x7400000000008000ULL,0x5d15d10);
        for(i=0;i<nl;i++){
            u16 x1;
            g=lines[i];
            a=((g->top>>24)*alpha*10)>>10;
            if(a>255) a=255;
            x=(u16)g->x+t.dx;
            y=(u16)g->y+t.dy;
            x1=(short)g->u+t.dx;
            *p++=0x46;
            if(g->bottom<4) *p++=t.colors[g->bottom]|(a<<24);
            else *p++=0;
            *p++=XYZ(x+16,y+32);
            *p++=XYZ(x1+16,y+48);
            *p++=(g->top&0xffffff)|(a<<24);
            *p++=XYZ(x,y);
            *p++=XYZ(x1,y+32);
        }
        *mark|=COUNT(mark,7);
        if((unsigned)p&15) *p++=0;
    }
    size=QWORDS;
    if(size>0){
        scratchpad_dma_start_from(size,bank,dst);
        dst+=size*2;
    }
    i=((char *)dst-(char *)start)/16;
    scratchpad_dma_wait_from(0);
    i--;
    ((unsigned *)start)[0]=i|0x70000000;
    ((unsigned *)start)[3]=i|0x50000000;
    if(glyphCount) *first|=(u64)glyphCount;
    if(scaledCount) *head|=(u64)scaledCount;
    draw_packet_free_position=dst;
    return addr;
}
#undef t

#define t message_work
void *message_build_movie_packet(void)
{
    extern Text_15b830 message_work;
    int i,alpha;
    Draw *d;
    int j;
    Glyph_15ab30 *g;
    int nb,nl;
    int x,y;
    unsigned a;
    u64 *mark;
    u64 *p;
    int glyphCount;
    u64 *head,*first;
    int z;
    unsigned addr;
    u64 *start;
    Glyph_15ab30 *boxes[16],*lines[16];
    Draw q;
    nl=0;
    nb=0;
    if(!t.texture||(t.flags&8)||(!t.count&&!t.scaledCount)){
        p=ALIGNED;
        start=p;
        PAIR(0x70000000,0);
        draw_packet_free_position=p;
        return (void *)((unsigned)start&0xfffffff);
    }
    p=start=ALIGNED;
    alpha=t.alpha;
    g=t.glyphs;
    z=t.z;

    addr=(unsigned)p&0xfffffff;
    SyncDCache(addr,(unsigned)(draw_packet_memory+0x82000));
    InvalidDCache(addr,(unsigned)(draw_packet_memory+0x82000));
    PAIR(0,0);
    PAIR(0x10ae40000000000aULL,14);
    PAIR(0,0x3f);
    PAIR(t.texture,6);
    PAIR(5,8);
    PAIR(0x44,0x42);
    PAIR(0,0x49);
    PAIR(0x30000,0x47);
    PAIR(0,0x14);
    PAIR(0x13a0001c0ULL,0x4e);
    PAIR(1,0x46);
    PAIR(((u64)t.clip<<32)|0x1ff0000|((u64)(511-t.clip)<<48),0x40);
    first=p;
    PAIR(0xa400000000000000ULL,0x53531d3d31ULL);
    for(i=t.count;i>0;i--,g++){
        unsigned char index;
        u16 v=g->v;
        t.cursor=p;
        if(v==0xfff7) boxes[nb++]=g;
        else if(v==0xfe00) lines[nl++]=g;
        else {
            a=(((g->top>>24)*alpha)>>7)<<24;
            q.w=q.g.w=g->w;
            q.h=q.g.h=g->h;
            q.g.u=g->u;
            q.g.v=v;
            index=g->bottom>>24;
            if(index<4){
                q.g.x=(short)g->x+16;
                q.g.y=(short)g->y+24;
                q.g.top=q.g.bottom=t.colors[index]|a;
                message_write_glyph_packet(&q,-1);
            }
            q.g.x=g->x;
            q.g.y=(short)g->y+8;
            q.g.top=(g->top&0xffffff)|a;
            q.g.bottom=(g->bottom&0xffffff)|a;
            message_write_glyph_packet(&q,0);
        }
        p=t.cursor;
    }
    glyphCount=COUNT(first,10);
    if(!glyphCount) p-=2;
    if(t.scaledCount){
        d=t.scaled;
        PAIR(0x10ae400000000001ULL,14);
        PAIR(0xffffffff00000061ULL,0x14);
        head=p;
        PAIR(0xa400000000008000ULL,0x53531d3d31ULL);
        t.cursor=p;
        for(j=t.scaledCount;j>0;j--,d++){
            unsigned char index;
            a=(((d->g.top>>24)*alpha)>>7)<<24;
            q.w=d->w;
            q.h=d->h;
            q.g.u=d->g.u;
            q.g.v=d->g.v;
            q.g.w=d->g.w;
            q.g.h=d->g.h;
            index=d->g.bottom>>24;
            if(index<4){
                q.g.x=(short)d->g.x+16;
                q.g.y=(short)d->g.y+16;
                q.g.top=q.g.bottom=t.colors[index]|a;
                message_write_glyph_packet(&q,-1);
            }
            q.g.x=d->g.x;
            q.g.y=d->g.y;
            q.g.top=(d->g.top&0xffffff)|a;
            q.g.bottom=(d->g.bottom&0xffffff)|a;
            message_write_glyph_packet(&q,-1);
        }
        p=t.cursor;
        i=COUNT(head,10);
        if(!i) p-=2;
        else *head|=(u64)i;
    }
    if(nb){
        mark=p;
        PAIR(0xc400000000008000ULL,0x55d10551dd10ULL);
        for(i=0;i<nb;i++){
            u16 x1,y1;
            unsigned char index;
            g=boxes[i];
            a=((alpha*((g->top>>24)*160))>>14)<<24;
            x=(u16)g->x+16+t.dx;
            y=(u16)g->y+48+t.dy;
            x1=(short)g->u-32+t.dx;
            y1=y+(short)g->h-64;

            *p++=0x4c;
            *p++=(g->top&0xffffff)|a;
            *p++=XYZ(x,y);
            *p++=XYZ(x1,y);
            *p++=(g->bottom&0xffffff)|a;
            *p++=XYZ(x,y1);
            *p++=XYZ(x1,y1);
            *p++=0x42;
            index=g->bottom>>24;
            if(index<4) *p++=t.colors[index]|a;
            else *p++=0;
            *p++=XYZ(x+16,y1);
            *p++=XYZ(x1,y1);
            *p++=XYZ(x1,y+16);
        }
        *mark|=COUNT(mark,12);
        if((unsigned)p&15) *p++=0;
    }
    if(nl){
        mark=p;
        PAIR(0x7400000000008000ULL,0x5d15d10);
        for(i=0;i<nl;i++){
            u16 x1;
            g=lines[i];
            a=((g->top>>24)*alpha*10)>>10;
            if(a>255) a=255;
            x=(u16)g->x+t.dx;
            y=(u16)g->y+48+t.dy;
            x1=(short)g->u+t.dy;
            *p++=0x46;
            if(g->bottom<4) *p++=t.colors[g->bottom]|(a<<24);
            else *p++=0;
            *p++=XYZ(x+16,y+32);
            *p++=XYZ(x1+16,y+48);
            *p++=(g->top&0xffffff)|(a<<24);
            *p++=XYZ(x,y);
            *p++=XYZ(x1,y+32);
        }
        *mark|=COUNT(mark,7);
        if((unsigned)p&15) *p++=0;
    }
    i=((char *)p-(char *)start)/16;
    i--;
    ((unsigned *)start)[0]=i|0x70000000;
    ((unsigned *)start)[3]=i|0x50000000;
    if(glyphCount) *first|=(u64)glyphCount;
    draw_packet_free_position=p;
    return (void *)addr;
}
#undef t

/* Draws the pulsing highlight behind the selected answer. */
void message_write_choice_cursor(void)
{
    extern Text_15c410 message_work;
    unsigned depth;
    unsigned left, top, right, bottom;
    int alpha;
    u64 start, end;
    u64 *packet;
    Text_15c410 *text = &message_work;

    packet = text->packet_position;
    left = (message_work.left << 4) + message_work.draw_offset_x;
    right = (message_work.max << 4) + message_work.draw_offset_x;
    if (global_flag_is_set(16)) {
        top = message_work.draw_offset_y
            + ((message_work.top[message_work.selected] - 0x800) * 8 / 7 + 0x801) * 16;
        bottom = message_work.draw_offset_y
            + ((message_work.end[message_work.selected] - 0x800) * 8 / 7 + 0x801) * 16;
    } else {
        top = ((message_work.top[message_work.selected] + 1) << 4) + message_work.draw_offset_y;
        bottom = ((message_work.end[message_work.selected] + 1) << 4) + message_work.draw_offset_y;
    }
    depth = message_work.depth;
    message_step_cursor_blink();
    if (!(message_work.cursor_blink_timer <= 0.5f)) {
        alpha = sh3_fpu_to_int(64.0f * ((1.0f - message_work.cursor_blink_timer) / 0.5f));
    } else {
        alpha = sh3_fpu_to_int(64.0f * (message_work.cursor_blink_timer / 0.5f));
    }

    start = sh3_pack_words(sh3_pack_halves(left, top), depth);
    end = sh3_pack_words(sh3_pack_halves(right, bottom), depth);
    *packet++ = 0x1023400000008003ULL;
    *packet++ = 0xe;
    *packet++ = 0x44;
    *packet++ = 0x42;
    *packet++ = 0x30000;
    *packet++ = 0x47;
    *packet++ = 0;
    *packet++ = 0x49;
    *packet++ = 0x3400000000008001ULL;
    *packet++ = 0x551;
    *packet++ = ((u64)(alpha + 16) << 24) | 0x1020c0;
    *packet++ = start;
    *packet++ = end;
    *packet++ = 0;
    message_work.packet_position = packet;
}

/* Draws the pulsing highlight behind the selected side-by-side answer. */
void message_write_yes_no_cursor(void)
{
    extern Text_15c6c0 message_work;
    unsigned depth;
    unsigned left, top, right, bottom;
    int halfWidth;
    int alpha;
    u64 start, end;
    u64 *packet;
    Text_15c6c0 *text = &message_work;

    packet = text->packet_position;
    if (message_work.selected == 0)
        left = 0x7c80;
    else
        left = 0x8380;
    left += message_work.draw_offset_x;
    halfWidth = (message_work.width / 2 + 4) * 16;
    right = left + halfWidth;
    left -= halfWidth;
    if (global_flag_is_set(16)) {
        top = message_work.draw_offset_y
            + ((message_work.top - 0x800) * 8 / 7 + 0x801) * 16;
        bottom = message_work.draw_offset_y
            + ((message_work.bottom - 0x800) * 8 / 7 + 0x801) * 16;
    } else {
        top = ((message_work.top + 1) << 4) + message_work.draw_offset_y;
        bottom = ((message_work.bottom + 1) << 4) + message_work.draw_offset_y;
    }
    depth = message_work.depth;
    message_step_cursor_blink();
    if (!(message_work.cursor_blink_timer <= 0.5f)) {
        alpha = sh3_fpu_to_int(64.0f * ((1.0f - message_work.cursor_blink_timer) / 0.5f));
    } else {
        alpha = sh3_fpu_to_int(64.0f * (message_work.cursor_blink_timer / 0.5f));
    }
    start = sh3_pack_words(sh3_pack_halves(left, top), depth);
    end = sh3_pack_words(sh3_pack_halves(right, bottom), depth);
    *packet++ = 0x1023400000008003ULL;
    *packet++ = 0xe;
    *packet++ = 0x44;
    *packet++ = 0x42;
    *packet++ = 0x30000;
    *packet++ = 0x47;
    *packet++ = 0;
    *packet++ = 0x49;
    *packet++ = 0x3400000000008001ULL;
    *packet++ = 0x551;
    *packet++ = ((u64)(alpha + 16) << 24) | 0x1020c0;
    *packet++ = start;
    *packet++ = end;
    *packet++ = 0;
    message_work.packet_position = packet;
}

void *message_build_upload_packet(int first, int second)
{
    message_upload_image_target = ((Word)first << 32) | 0x1408000000000000ULL;
    message_upload_palette_target = ((Word)second << 32) | 0x0001000000000000ULL;
    message_font_texture_register = (Word)first | 0x665420000ULL | ((Word)second << 37) | 0x2000000000000000ULL;
    return message_upload_packet;
}

void * message_get_restore_packet(void)
{
    return message_restore_packet;
}

#define msg message_work
void message_update(void)
{
    extern Message message_work;
    extern signed char message_dims_screen;
    if(!msg.active) return;
    if(message_dims_screen) screen_fade_request_dim();
    if(msg.wait) message_cache_page_glyphs();
    else if(msg.pos<400) message_cache_glyph(++msg.index);
    if(msg.flags&2) msg.flags&=~2;
    else if(!(msg.flags&32)){
        if(msg.choice==-1){
            if(pad_config_is_action_pressed(22)) message_select_previous_choice();
            if(pad_config_is_action_pressed(21)) message_select_next_choice();
        }else{
            if(pad_config_is_action_repeated(20)) message_select_previous_choice();
            if(pad_config_is_action_repeated(23)) message_select_next_choice();
        }
        if(pad_is_action_on_in_mode(0,0,1,1)){
            if(msg.choice!=-1 || (!pad_is_action_on_in_mode(0,0,0,0x400000) &&
               !pad_is_action_on_in_mode(0,0,0,0x100000) && !pad_is_action_on_in_mode(0,0,0,0x800000) &&
               !pad_is_action_on_in_mode(0,0,0,0x200000))) message_confirm();
        }
        if(pad_is_action_on_in_mode(0,0,1,2)) message_skip_wait();
    }
    if((msg.state&7) && msg.state!=4){
        if(msg.timer>0 && !(msg.flags&16)){
            if((msg.timer-=(short)frame_get_step())<0) msg.timer=0;
        }
        if(!msg.timer){
            message_dims_screen=0;
            if(msg.state&8){
                msg.pending=0;
                msg.choice=0;
                msg.state=0;
            }else message_next_page();
        }
    }
}
#undef msg

void message_cache_page_glyphs(void) {
    extern TextState message_work;
    unsigned short *words;
    unsigned char *bytes;
    int printed;

    printed = 0;
    words = message_work.cursor;
    if (message_work.flags & 0x40)
        bytes = (unsigned char *)words;
    else
        bytes = 0;
    message_work.flags &= ~4u;
    while (1) {
        unsigned short code;
        if (bytes != 0) {
            int c = *bytes++;
            if (c == 0xe0) {
                short b1 = bytes[1];
                unsigned char b0 = bytes[0];
                bytes += 2;
                c = (unsigned short)(b0 | (unsigned short)(b1 << 8));
            } else if (c > 0xe0) {
                c = (unsigned short)((c << 8) | *bytes++);
            }
            code = c;
        } else {
            code = *words++;
        }
        if (code < 0x7fff && code != 0) {
            message_cache_glyph(code);
            if (message_work.flags & 4) {
                break;
            }
            printed++;
            if (printed > 19) {
                break;
            }
        } else if (code == 0x8000) {
            bytes = (unsigned char *)words;
            message_work.flags |= 0x40;
        } else if (code == 0xffff) {
            if (bytes != 0) {
                words = (unsigned short *)(((unsigned int)(bytes + 1)) & ~1u);
                bytes = 0;
                message_work.flags &= ~0x40;
            }
            code = *words++;
            if (code == 0 || code >= 0x8000) {
                if (--message_work.is_next_page_caching == 0) {
                    return;
                }
            }
        }
    }
    if (bytes != 0) {
        words = (unsigned short *)bytes;
    }
    message_work.cursor = words;
}

/* SH3_TAIL_ENTRY 0x0015cf10 */

typedef struct { unsigned short words[64]; } ScriptBuffer;
typedef struct {
    unsigned char reserve[0x20a52];
    ScriptBuffer scripts[1];
} ScriptStore;

void message_set_slot_text(int index, const unsigned short *source)
{
    extern ScriptStore message_work;
    FUN_0015cf10(message_work.scripts[index].words, source);
}

void FUN_0015cf10(unsigned short *destination, const unsigned short *source)
{
    unsigned short word;
    do {
        word = *source;
        *destination = word;
        ++source;
        ++destination;
    } while (word != 0xffff);
}

void message_confirm(void)
{
    extern Text_15cf40 message_work;
    short *field = &message_work.mode;
    short mode = *field;
    if (mode == 4) {
        message_work.pending = 0;
        message_work.mode = 5;
        sound_se_play(0x2712, 1.0f, 0.0f);
    } else if ((mode & 7) != 2 && (message_work.flags & 0x10) == 0) {
        message_work.selection = 0;
    }
}

void message_skip_wait(void)
{
    extern int message_state_flags;
    if (((message_display_state & 7) != 2) && ((message_state_flags & 0x10) == 0)) {
        message_page_timer = 0;
    }
}

static inline void play_with_pan(float volume, float pan)
{
    sound_se_play(10000, volume, pan);
}
void message_select_previous_choice(void)
{
    extern Text_15d010 message_work;
    if (message_work.mode == 4) {
        float pan, volume;
        short *limit = &message_work.choice_count;
        if (*limit == -1) {
            message_work.choice_selected = 0;
        } else {
            short *counter = &message_work.choice_selected;
            short current;
            current = --*counter;
            if (current < 0)
                message_work.choice_selected = message_work.choice_count - 1;
        }
        play_with_pan(volume = 1.0f, pan = 0.0f);
    }
}

void message_select_next_choice(void)
{
    extern Text_15d010 message_work;
    if (message_work.mode == 4) {
        float pan, volume;
        short limit = message_work.choice_count;
        if (limit == -1) {
            message_work.choice_selected = 1;
        } else {
            short *counter = &message_work.choice_selected;
            short current;
            current = ++*counter;
            if (current >= limit)
                message_work.choice_selected = 0;
        }
        play_with_pan(volume = 1.0f, pan = 0.0f);
    }
}

#define true 1
#define false 0
u16 *message_get_entry(u16 *a0, u16 a1) {
    if (a0 == NULL) return NULL;
    if (a1 >= a0[0]) return NULL;
    return a0 + a0[a1 + 1];
}
#undef true
#undef false

void message_show(u16 *messages, u16 index)
{
    message_show_text((int)message_get_entry(messages, index));
}

void message_show_text(int input)
{
    extern Text_15d1d0 message_work;
    if (!input) {
        message_work.displayed_text = 0;
    } else {
        short phase;
        short *waiting;
        {
            int *current = &message_work.next_page_text;
            unsigned *flags = &message_work.flags;
            *current = input;
            *flags &= ~1u;
        }
        message_next_page();
        waiting = &message_work.is_next_page_caching;
        if (*waiting == 0) {
            phase = message_work.mode;
            if (phase > 0 && phase < 8) {
                message_work.is_next_page_caching = 1;
                message_work.caching_text = message_work.next_page_text;
                message_work.flags &= ~0x40u;
            }
        }
    }
}

void message_next_page(void)
{
    extern Text_15d290 message_work;
    unsigned encoded;
    unsigned *flags = &message_work.flags;
    unsigned *source;
    short *mode;

    message_work.pending = 0;
    if (*flags & 1) {
        message_work.displayed_text = 0;
        return;
    }
    message_set_color_preset(0);
    source = &message_work.next_page_text.first;
    message_work.flags &= ~8u;
    message_work.displayed_text = *source;
    encoded = (unsigned short)message_draw_page((unsigned short **)message_work.next_page_text.bytes, 0);
    if (message_work.choice_count) {
        message_work.mode = 4;
        message_work.page_timer = -1;
    } else {
        unsigned syllable;
        mode = &message_work.mode;
        *mode = (short)(encoded >> 12);
        syllable = message_work.mode & 7;
        if (syllable == 1 || syllable == 0)
            message_work.page_timer = -1;
        else {
            int scanMode = global_flag_is_set(0x10);
            unsigned rate = sh3_select_zero(scanMode, 60, 50);
            message_work.page_timer = (short)(((encoded & 0xfff) * rate) / 60);
        }
    }
    message_work.flags |= 2;
}

 int message_get_choice(void) { if (message_display_state==5) return message_selected_choice; return message_glyph_count == 0 ? -2 : -1; }

void message_set_font_size(int arg0, int arg1)
{
    extern int message_state_flags;
    int value0;

    message_custom_glyph_width = arg0;
    message_custom_glyph_height = arg1;
    value0 = message_state_flags;
    message_state_flags = (value0 | 0x800);
}

void message_clear_font_size(void) {
    extern unsigned int message_state_flags; message_state_flags &= ~0x800u; }

void message_set_centered(void) {
    extern unsigned int message_state_flags; message_state_flags |= 0x100; }

void message_clear_centered(void) {
    extern unsigned int message_state_flags; message_state_flags &= ~0x100u; }

void message_enable_shadow(void)
{
    extern Text_15d4d0 message_work;
    short *count = &message_work.shadow_color_index;
    if (*count >= 4)
        message_work.shadow_color_index -= 4;
}

void message_disable_shadow(void)
{
    extern Text_15d4d0 message_work;
    short *count = &message_work.shadow_color_index;
    if (*count < 4)
        message_work.shadow_color_index += 4;
}

void message_use_small_font(void) {
     message_font_size_index = (int)(1); }

/* Signature and global addresses provisional. */ void message_use_normal_font(void) { *(int *)0x1d2f038 = 0; }

/* Signature and global addresses provisional. */ void message_clear_sprites(void) { *(short *)0x1d30526 = 0; }

int message_has_glyphs(void)
{
    extern unsigned int message_state_flags;
    if ((message_state_flags & 8) == 0) {
        if (message_glyph_count != 0)
            goto pending;
        if (message_scaled_glyph_count != 0)
            goto pending;
    }
    return 0;

pending:
    return 1;
}

int message_has_sprites(void)
{
    extern int message_state_flags;
    if ((message_state_flags & 0x1000) || !message_sprite_count) return 0;
    return 1;
}

int message_load_font_files(void)
{
    extern char message_font_file_buffers[];
    Paths paths = message_font_file_paths;
    int last;
    file_server_read_file(paths.name[0], 0, message_font_file_buffers);
    last = file_server_read_file(paths.name[1], 0, message_fontdata_j_buffer);
    file_server_wait_request(last, 0);
    return 1;
}

/* Signature and global addresses provisional. */ int message_get_font_bank(void) { return *(int *)0x3585b0; }

int message_set_font_bank(int index)
{
    extern Bank message_font_file_buffers[];
    extern unsigned char *message_font_tables[3];
    Bank *bank = &message_font_file_buffers[index];
    message_font_tables[0] = (unsigned char *)bank + bank->off[0];
    message_font_tables[1] = (unsigned char *)bank + bank->off[1];
    message_font_tables[2] = (unsigned char *)bank + bank->off[2];
    message_current_font_bank = index;
    message_init();
    return index;
}

void message_render(void)
{
    int lVar1;
    int uVar2;

    character_packet_wait_all();
    lVar1 = message_has_glyphs();
    if ((lVar1 != 0) || (lVar1 = message_has_sprites(), lVar1 != 0)) {
        message_update();
        uVar2 = gs_display_get_font_base();
        uVar2 = (int)message_build_upload_packet(uVar2,0x3600);
        dma_server_queue_packet(1, (void *)uVar2);
        uVar2 = message_build_packet();
        dma_server_queue_packet(1, (void *)uVar2);
        uVar2 = message_build_sprite_packet();
        dma_server_queue_packet(1, (void *)uVar2);
        uVar2 = (int)message_get_restore_packet();
        dma_server_queue_packet(1, (void *)uVar2);
    }
    message_clear_sprites();
}
