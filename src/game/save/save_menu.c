/* save/save_menu: 0x00317ab0 to 0x003258b0. The grouping is well supported. */

#include "sprite.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "game/save/save_menu.h"
#include "game/combat/battle_interface.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/mode_stack.h"
#include "game/main/system_config.h"
#include "game/map/room_lookup.h"
#include "game/memory/memory_segments.h"
#include "game/menu/menu_message_resources.h"
#include "game/menu/menu_sounds.h"
#include "game/menu/message_text.h"
#include "game/save/game_data.h"
#include "game/save/memory_card_server.h"
#include "game/save/save_data.h"
#include "game/save/save_file_names.h"
#include "game/save/save_point_text.h"
#include "game/sound/sd_sound_control.h"

typedef struct Menu Menu;
typedef struct Record2 Record2;
typedef struct S12 S12;
typedef struct Date319 Date319;
typedef struct Object Object;
typedef struct Date Date;
typedef struct Item Item;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* GS packet for paired strips. Color and ordering roles provisional. */

#define XYZ(x,y) ((u64)(x) | ((u64)(y) << 16) | 0xfffd00000000ULL)
#define EMIT(value) ((draw_packet_write_cursor += 1)[-1] = (value))
typedef struct {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
} Entry;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    Entry entries[1];
} Packet;
/* Mirrored point pairs. Field signedness and buffer partitioning inferred. */
typedef struct { unsigned short x0, y0, x1, y1; } Line;
typedef struct {
    short id;
    short f2;
    int f4;
} Entry_318510;
/* The local conversion sequence leaves the input ratio in f1. */
/* Field names describe their roles in this selection update. */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register preservation through direct calls is inferred from Ghidra. */
/* Register-based calling conventions are inferred and need review. */
/* Mode-specific menu drawing parameters and an inferred status byte. */
/* Compute dimensions and offsets for the selected display layout. */
/* Two request objects are embedded in the global file state. */
struct Menu {
    int card_request;
    int last_card_request;
    char reserved08[0x2b8];
    int file_buffer;
    char has_sh2_save[0x4];
    char slot_file_plan[648];
    char system_file_plan[648];
    char reserved7d8[0x29];
    unsigned char mode_flags;
    char reserved802[0x26];
    Record2 *cards;
    int icon_file_size;
    int icon_sys_size;
    int icon_file;
    int icon_sys;
    char reserved83c[0x1c];
    float message_seconds;
    float message_delay;
    int message_text;
    char reserved[40];
    short message_lines[4];
    char reserved894[0x8];
    float change_timer;
    float pulse_clock;
    char reserved8a4[0x8];
    unsigned char is_auto_check;
};
/* Card menu choice builder. Inferred names for flags and status.
   Assumes the active record selection exists and the five available
   entries suffice. Earlier helpers preserve the item and option count
   across menu tests in t0/t1. */
struct Item {
    unsigned char fields[38];
    unsigned short state;
};
typedef union {
    unsigned char raw[0xa78];
    struct {
        unsigned char before[0x10]; int active;
        unsigned char inner[0x10]; int mode,overridden,value;
    } info;
} Record;
typedef struct {
    unsigned char prefix[0x554];
    int required;
    unsigned char data[0x2a8];
    union {
        struct {
            unsigned char lower:7,primary:1;
            unsigned char fallback:1,reserved:1,disabled:1;
        } bits;
        struct { unsigned char action_flags,mode_flags; } bytes;
    } status;
    unsigned char reserved[6];
    int selection,count,other,items[5];
    Record *records;
} State;
typedef struct { unsigned char flags:5,index:3,alternate:3; } Selection;
/* Card UI status field offsets are verified. Their meanings are provisional. */
typedef struct {
    unsigned char prefix[0x800];
    unsigned char lower:7, primary:1;
    unsigned char fallback:1, enabled:1, disabled:1, reserved:3, alternate:1, extra:1;
} State_318a10;
typedef struct { unsigned char low:1, active:1, reserved:6; } Selection_318a10;
/* Inferred card UI drawing. Selection and message fields are
   provisional. Assumes page indices in range, small UI coordinates,
   a correctly sized packet arena, and valid initialized display buffers.
   The message metrics scratch size is inferred from available frame space. Static helpers retain the
   selected card and record values in argument registers across calls. */
typedef struct { unsigned char raw[0x34]; } Item_318a80;
typedef struct { unsigned char raw[0xa78]; } Record_318a80;
typedef struct {
    char data[0x800];
    unsigned char low:1,save:1,reserved:3,answer:1,pad:1,primary:1;
    unsigned char fallback:1,enabled:1,other:4,alternate:1,nav:1;
    unsigned char spare[0x26];
    Record_318a80 *records;
    char rest[0x24];
    void *messages;
    int mask;
    float timer,unknown;
    char *labels[3];
    char strings[2][16];
    short lines[4],questions[3];
    char extra[10];
    char *scratch;
    int size;
    unsigned char overlay:1;
} State_318a80;
typedef struct { unsigned char changed:1,flags:4,index:3,alternate:3,active:1; } Selection_318a80;
typedef struct { unsigned a:1,b:1,c:1,d:5; } B;
typedef struct { char pad[0x800]; unsigned a:1,b:1,c:1,d:1,e:1,f:1,g:1,h:1; unsigned i:1,j:1; } B_318b10;
typedef union {
    unsigned char raw[0xa78];
    struct { int page, row; } address;
    struct {
        unsigned char before[0x10]; int active;
        unsigned char inner[0x10]; int mode,overridden,value;
    } info;
} Record_318b50;
typedef struct {
    unsigned char prefix[0x554];
    int required;
    unsigned char data[0x2a8];
    union {
        struct {
            unsigned char lower:7,primary:1;
            unsigned char fallback:1,reserved:1,disabled:1;
        } bits;
        struct { unsigned char flags,options; } bytes;
    } status;
    unsigned char reserved[6];
    int selection,count,other,items[5];
    Record_318b50 *records;
} State_318b50;
typedef struct { unsigned char first:1, second:1, flags:3, index:3, alternate:3; } Selection_318b50;
/* Bit 1 is a flag; its semantic meaning is provisional. */
typedef struct { unsigned char unused : 1; unsigned char flag : 1; unsigned char rest : 6; } Flags;
/* Context preserves transient arguments across the page and row accessors. */
struct Record2 {
    int field[3];
    int slots_read_stamp;
    unsigned char gapA[12];
    int card_stamp;
    unsigned char gapB[80];
    int system_read_stamp;
    unsigned char tail[2564];
};
typedef struct { unsigned char flags : 5, selection : 3, alternate : 3; } Selection_318bc0;
typedef struct {
    unsigned char prefix[0x554];
    int required;
    unsigned char data[0x2a8];
    union {
        struct {
            unsigned char low:2,restricted:1,other:4,primary:1;
            unsigned char fallback:1,reserved:1,disabled:1,allow:1;
        } bits;
        struct { unsigned char flags,options; } bytes;
    } status;
    unsigned char reserved[6];
    int selection,count,other,items[5];
    Record *records;
    unsigned char tail[0x28];
    int mask;
} State_318cf0;
/* Companion lookups preserve the record index in a1. */
struct State31B {
    int f00;
    int f04;
    int f08;
    int card_stamp;
    int f10;
    int card_kind;
    int is_formatted;
    int free_space;
};
struct Global31B {
    int card_request;
    char pad04[0x824];
    char *cards;
};
struct Info31B {
    int f00;
    int f04;
    int f08;
    unsigned char reserved[0x5d4];
};
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: save_date_copy @ 0x003193d0 (36 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 963f933c060f600ca477bbbe3c551e52e6b5eb80a81ec19bd6f0ff5f5eba30cc
 */

typedef unsigned long ulong;

typedef int bool;
/* The record lookup preserves the caller index in a0. */
struct S12 {
    short a;
    short b;
    short c;
    short d;
};
struct Date319 {
    unsigned char stat;
    unsigned char sec;
    unsigned char min;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
};
/* Clock field order inferred from the date and time formatters. */
struct Date {
    unsigned char status;
    unsigned char second;
    unsigned char min;
    unsigned char hour;
    unsigned char day;
    unsigned char month;
    unsigned short year;
};
typedef struct {
    unsigned char pad00;
    unsigned char f01;
    unsigned char f02;
    unsigned char f03;
    unsigned char f04;
    unsigned char f05;
    unsigned short f06;
} Info;
typedef struct {
    unsigned char before[0x10];
    int active;
    unsigned char inner[0x10];
    int card_kind, is_formatted, free_space;
    unsigned char rest[0xa48];
} Slot;
typedef struct { unsigned char data[0x828]; Slot *cards; } Manager;
/* Inferred save details layout. Color and message meanings provisional.
   Assumes an aligned item, representable screen coordinates and finite
   timer fitting int, and text strings fitting local buffers. The query
   calls whose results are ignored are present in the executable. Prior
   space helpers preserve a2 during the formatted size calculation. */
typedef struct {
    char header[0x1c];
    int current_play_time,current_player_health;
    unsigned char current_action_level,current_riddle_level;
    unsigned short current_location;
    int current_save_count;
    char rest[8];
} Item_319d40;
typedef struct {
    unsigned char data[0x554];
    int required;
    unsigned char unknown[0x2a8];
    unsigned char show:1,save:1,res:6;
    unsigned char options;
    char rest[0x56];
    float timer;
} State_319d40;
/* Save-menu dispatcher. Inferred option flags, status meanings,
   message and sound identifiers, and helper signatures. Requires the
   game's initialized UI state and a valid workspace for all phases.
   Earlier helpers preserve arguments across the message setup calls.
   Phases that share labels and fallthroughs use the actual table entries. */
typedef struct {
    char data[0x2c4];
    int restore;
    char middle[0x28c];
    int required;
    char header[0x2a8];
    unsigned char show:1,save:1,allow:1,paths:1,prompt:1,answer:1,bit6:1,primary:1;
    unsigned char active:1,load:1,reserved:1,option:1,system:1,game:1,alternate:1,nav:1;
    unsigned char attempts:3,extended:1,special:1,changed:1;
    char rest[13];
    int command;
    char entries[0x44];
    float timer,delay;
    char *labels[3];
    char text[2][16];
    short lines[4],questions[3],message;
} State_319d50;
typedef struct { unsigned char flags:5,index:3,alternate:3,active:1; } Selection_319d50;
typedef struct { short value[4]; } Stamp;
/* Card transfer, inferred path, status and item layout. Earlier helpers
   included to reproduce live size in v1 and transfer length in t0.
   First argument appears to be a record pointer and is unused.
   Assumes valid record, stable selection and transfer buffer. */
typedef struct { char prefix[16]; int size; char extra[12],name[32]; } Entry_319f80;
typedef union {
    unsigned char raw[0xa78];
    struct {
        int work[3],slots_read_stamp,reserved[3],card_stamp,unused,card_kind,is_formatted;
        char extra[0x44];
        int system_read_stamp;
    } info;
} Record_319f80;
typedef struct { char prefix[24]; int count; char rest[0x5d8]; } Result;
typedef struct { char prefix[12]; int size; char rest[0x16]; unsigned short state; char tail[12]; } Item_319f80;
typedef struct {
    int card_request;
    int last_card_request; char file_path[128],search_path[0x38];
    Entry_319f80 found_files[8];
    Item_319f80 *file_buffer; char rest[0x53d];
    unsigned char mode_flags;
    char meta[0x26];
    Record_319f80 *cards;
    int icon_file_size;
} State_319f80;
/* Card transfer, inferred path, status and item layout. Earlier helpers
   included to reproduce live transfer length in t1 across calls.
   Assumes valid record, stable selection and transfer buffer. */
typedef struct { char bytes[64]; } Entry_319fa0;
typedef struct { char prefix[24]; int count; char rest[0x5dc]; } Result_319fa0;
typedef struct { char prefix[8]; int data,size; unsigned check; char rest[0x12]; unsigned short state; char tail[12]; } Item_319fa0;
typedef struct {
    int handle;
    int unused; char path[128],pattern[0x38];
    Entry_319fa0 files[8];
    Item_319fa0 *buffer; char rest[0x53c];
    struct { unsigned char first:1,second:1,rest:6; } flags;
    union {
        unsigned char options;
        struct { unsigned char prefix:4,system:1,game:1; } changes;
    } status;
    char meta[0x26];
    Record_319f80 *records;
    int iconSize,reserved;
    void *icon,*descriptor;
} State_319fa0;
typedef struct { unsigned char changed:1,flags:4,index:3,alternate:3; } Selection_319fa0;
/* Header of a scrambled block. The checksum doubles as the scrambled flag. */
typedef struct {
    int unknown0, unknown4;
    int offset, size;
    int checksum;
    char unknown14[0x12];
    unsigned short version;
} Header;
/* Transfer record and header field names are provisional. */
typedef union {
    unsigned data[13];
    struct {
        char pad00[8];
        int length;
        int alignedLength;
        char pad10[0x18];
        int sequence;
    } info;
} Header_31a220;
typedef struct {
    char pad00[8];
    int length;
    int alignedLength;
    char pad10[4];
    char name[18];
    short state;
} Record_31a220;
typedef struct {
    int handle;
    int length;
    int alignedLength;
    int offset;
    unsigned char pad10[0x16];
    short state;
} Request_31b5f0;
typedef struct { char pad[0x26]; unsigned short stage; } Slot_31a3f0;
/* Request fields and interface types are provisional. */
typedef struct { unsigned char active : 1; unsigned char other : 7; } RequestFlags;
/* Table layout and callback semantics are provisional. */
typedef struct { unsigned char reserved[0x80c]; int option_count; unsigned int sound_suspend_mode; int items[]; } Table;
typedef struct {
    unsigned char prefix[0x554];
    int required;
    unsigned char data[0x2a8];
    union {
        struct {
            unsigned char lower:7,primary:1;
            unsigned char fallback:1,enabled:1,disabled:1,skip:1,rest:4;
            unsigned char low:3,extended:1;
        } bits;
        struct { unsigned char flags,options; } bytes;
    } status;
    unsigned char reserved[5];
    int selection,count,other,items[5];
    Record *records;
} State_31a4b0;
/* The matched helpers below let the compiler see which registers they leave alone. */
struct Object {
    char reserved[38];
    unsigned short current_location;
    char current_save_count[4];
    unsigned int current_flag_word_count;
    char data[];
};
typedef struct Buf {
    float f;
} Buf;
/* Card UI workspace initialization. Flag names and mode meanings
   inferred. The caller must supply a sufficiently large aligned buffer
   including the 0x8c0-byte state, scratch area and following allocations.
   The second argument is not read. */
typedef struct {
    unsigned char work[0x800];
    unsigned char show:1,save:1,allow:1,paths:1,prompt:1,pad0:2,lock:1;
    unsigned char active:1,load:1,pad1:1,option:1,pad2:3,nav:1;
    unsigned char pad3:4,system:1,game:1;
    unsigned char reserved;
    int initialized;
    char fields[8];
    int command;
    char list[20];
    void *records;
    char other[0x6e];
    short message;
    char unk[8];
    char *scratch;
    int size;
    unsigned char mode:1;
    char rest[0x13];
} State_31b880;
typedef struct { unsigned char changed:1,pad:7; unsigned char slot:3,active:1; } Options;
typedef struct {
    unsigned char pad0[0x800];
    unsigned char b0 : 6;
    unsigned char f800_6 : 1;
    unsigned char b1 : 1;
    unsigned char pad801[0x63];
    int f864;
    int f868;
    unsigned char pad86c[0x28];
    short f894;
    short f896;
    short f898;
} State_31c0d0;
typedef struct {
    unsigned char pad0[0x800];
    unsigned char f800_lo : 6; unsigned char f800_6 : 1; unsigned char f800_hi : 1;
    unsigned char pad801[0x4f];
    int f850;
    unsigned char pad854[0x10];
    int f864;
    unsigned char pad868[0x2c];
    short f894[3];
} State_31c1c0;
typedef struct {
    int page,row;
    char rest[0xa70];
} Record_31ca10;
typedef struct {
    unsigned char data[0x800];
    unsigned char low:1,save:1,res:6;
    unsigned char options;
    char unknown[0x26];
    Record_31ca10 *records;
} State_31ca10;
typedef struct {
    unsigned int data[0xf1];
} Buf_31d0c0;
/* The record follows the caller's cursor at the next aligned address. */

typedef struct {
    int f0;
    int f4;
    int f8;
    unsigned char padC[0x20];
    unsigned char f2c;
    unsigned char f2d;
    unsigned char f2e;
    unsigned char f2f;
    unsigned char f30;
    unsigned char f31;
    unsigned char f32;
    unsigned char f33;
    unsigned char f34;
    unsigned char pad35[0xB];
    short f40;
    short f42;
} Rect;
typedef struct {
    unsigned char pad0[0x83C];
    int f83c;
    int f840;
    int f844;
    short f848;
    short f84a;
    int background_picture;
} Mgr;

typedef struct Mat2 {
    Vec4 a;
    Vec4 b;
} Mat2;
typedef struct S31f0a0 {
    char pad00[0x10];
    Vec4 f10;
    Vec4 f20;
    char pad30[0xa44];
    int fa74;
} S31f0a0;
typedef struct G31f0a0 {
    int card_request;
    char pad04[0x824];
    char *cards;
} G31f0a0;
typedef struct Buf31f0a0 {
    char pad00[0x580];
    int f580;
    char pad584[0x5c];
} Buf31f0a0;
/* State and work-buffer fields inferred from their offsets. */
typedef struct {
    int handle;
    char reserved04[0x84];
    char path[0x38];
    char request[0x204];
    int pending;
    char reserved2c8[0x538];
    unsigned char reservedBit : 7;
    unsigned char enabled : 1;
} State_31f240;
typedef struct {
    char reserved[0x18];
    int count;
    char tail[0x5a4];
} Buffer;
/* Card directory scan. */
typedef struct { char prefix[24]; int count; char rest[0x5e0]; } Result_31f420;
typedef struct {
    int card_request;
    char work[0x84],search_path[0x38],header[32];
    Entry_319fa0 files[8];
    char rest[0x521];
    unsigned char mode_flags;
    char meta[0x26];
    Record_319f80 *cards;
} State_31f420;
/* Inferred save resource planning, storage size in bytes. The request
   contains eight names, only the first three used here. Assumes valid
   selection and names fitting 64 bytes. Verified 00318fd0 context keeps
   the original index in a1. */
typedef struct {char *path; int offset,flags,length;} File;
typedef struct {int count,total; char names[8][64]; File files[8];} Request;
/* Provisional two-way menu, input tests, feedback and transition states.
   Bitfields assume little-endian MWCC packing. */
typedef struct {
    char data[0x800];
    unsigned char other:5;
    unsigned char selected:1;
    unsigned char initial:1;
} Menu_320590;
/* Inferred state flag at bit 6 of byte 0x800. */
typedef struct {
    char pad[0x800];
    unsigned int reserved : 6;
    unsigned int flag : 1;
} State_320850;
/* Save-menu input decoding. Inferred flags, button identities and
   action numbers. The repeated reads of buttons 22 and 21 are present
   before the six-button poll. Use multiplication for signed steps. */
typedef struct {
    unsigned char work[0x800];
    unsigned char spare:2,allow:1,rest:5;
    unsigned char low:3,option:1,system:1,game:1,reserved:1,nav:1;
    unsigned char other:5,changed:1;
} State_3208f0;
/* Inferred menu command dispatch. Mode and bit names provisional.
   Bit order follows compiler layouts observed at 0x801 and 0x802. */
typedef struct {
    char work[0x801];
    unsigned char low:3,remap:1,ready:1,accepted:1,reserved:2;
    unsigned char other:5,bypass:1;
} Menu_320f40;
/* Apparent two-phase resource load. Buffer sizes and bitfield meanings
   inferred from offsets. Assumes successful allocation before offsetting. */
typedef struct {
    char work[0x2c0];
    char *part;
    char state[0x53c];
    unsigned char reserved:1;
    unsigned char keepFirst:1;
    unsigned char keepSecond:1;
    char settings[43];
    int a,b;
    char *dest,*block;
    int fields[4];
    char *extra;
    char task[1];
} Loader;
typedef struct {
    int card_request;
    int last_card_request; char file_path[128],search_path[0x38];
    Entry_319fa0 found_files[8];
    Item_319f80 *file_buffer; char rest[0x53d];
    unsigned char mode_flags;
    char meta[0x26];
    Record_319f80 *cards;
} State_321450;
typedef struct {
    int card_request;
    int last_card_request;
    char name[0x820];
    char *cards;
} Menu_322000;
typedef struct Info_3221c0 {
    int f00;
    char pad0[0x10];
    int card_kind;
    int is_formatted;
    int free_space;
} Info_3221c0;
typedef struct Buf_3221c0 {
    int f00;
    int f04;
    int f08;
    char pad0[0x5d4];
} Buf_3221c0;
typedef struct {
    char pad0[0x10];
    int f10;
    char pad14[0x10];
    int card_kind;
    int is_formatted;
    char pad2C[0xA4C];
} Slot_322530;
typedef struct {
    char pad0[0x828];
    Slot_322530 *cards;
} Mgr_322530;
/* The two helpers preserve the low-bit counter in v1. */
typedef struct {
    unsigned char prefix[0x802];
    struct {
        unsigned char count : 3;
        unsigned char active : 1;
    } state;
} State_322a00;
typedef struct { unsigned char low : 5, high : 3; } Bits;

extern int debug_printf(const char *, ...);
extern void sceCdReadClock(Date319 *);
extern Entry_318510 *bsearch(Entry_318510 *, void *, int, int, int (*)(const void *, const void *));
extern void memcpy(unsigned long long *, S12 *, int);
extern void memset(int, int, int);
extern void qsort(void *, int, int, int (*)(const void *, const void *));
extern int sprintf(char *, const char *, ...);
extern void memory_copy_block(void *, void *, int);
extern void memory_copy_block(void *, void *, int);
extern int string_copy_get_length(void *, void *);
extern void string_copy_limited(void *, int *, int);
extern int string_length(char *);
extern void gs_packet_open(u64, u64, unsigned int, unsigned char);
extern unsigned short *message_convert_text(char *);
extern int message_get_line_widths(char *, void *);
extern void message_set_color(int, int, int, int);
extern void player_get_position(float *);
extern int game_data_is_extra_new_game(void);
extern float math_sin(float);
extern void memory_clear(void *, int);
extern void deferred_callback_add(void *, void *, int);
extern void system_config_convert_to_local_time(Date319 *);
extern void mc_server_get_card_state(int,int,void *);
extern void mc_server_get_selection(Result_319fa0 *);
extern int mc_server_get_file_clusters(File *,int);
extern int save_data_unpack_system(void *);
extern char save_menu_draw_strip_packet_alt[];
extern int save_menu_queue_strip(Packet *pkt, int a1, int a2, int a3, int t0, int t1, int count, Entry *src);
extern int save_menu_compare_message_key_alt(const void *, const void *);
static int save_menu_float_to_int(float value);
static float save_menu_int_to_float(int value);
static float save_menu_truncate_float(float value);
static int save_menu_is_auto_mode(void);
static int save_menu_is_auto_check(void);
static int save_menu_needs_system_data(void);
static int save_menu_wrap_index(int position, int step, int first, int last);
static unsigned long long save_menu_is_alt_card_selected(void);
static int save_menu_get_card(void);
static int save_menu_set_card(int i);
static int save_card_get_port_code(int slot);
static int save_menu_get_port_code(void);
static int save_card_get_cursor_page(int i);
static int save_card_set_cursor_page(int i, int value);
static int save_card_get_cursor_row(int i);
static int save_card_set_cursor_row(int i, int value);
static int save_card_get_list_top(int i);
static int save_menu_get_list_top(void);
static int save_card_set_list_top(int i, int value);
static int save_menu_set_list_top(int i);
static int save_slot_index_to_number(int x);
static int save_slot_from_page_and_row(int page, int row);
static int save_card_get_cursor_slot(int i);
static int save_menu_get_cursor_slot(void);
static int save_card_set_cursor_slot(int i, int position);
static int save_menu_set_cursor_slot(int i);
static int save_menu_move_cursor(int step);
static unsigned save_date_bcd_to_int(unsigned x);
extern void save_date_copy(S12 *a0, S12 *a1);
extern int save_date_compare(S12 *arg0, S12 *arg1);
extern void save_date_to_local(Date *a0, Date *a1);
extern int save_date_format_date_only(char *out, const Date *input, int format);
extern int save_date_format_time_only(char *out, const Date *input, int format);
static int save_card_get_free_space(int i);
static int save_card_get_reusable_space(int a,int b);
static int save_card_get_extra_space(int unused);
static int save_card_get_usable_space(int x);
static int save_get_required_space(int i);
static int save_get_new_file_space(void);
static int save_menu_get_save_space(int ignored);
static int save_menu_get_new_file_space(void);
static int save_card_can_fit_game_data(int x);
static int save_card_has_space_to_create(int x);
static int save_menu_has_space_to_create(void);
static Item *save_card_get_slot_info(int recordIndex,int itemIndex);
static Item *save_menu_get_slot_info(int itemIndex);
static Stamp *save_card_get_slot_date(int recordIndex, int itemIndex);
static Stamp *save_menu_get_slot_date(int itemIndex);
static int save_data_get_content_size(int index);
static int save_data_scramble(unsigned *data, int length);
static unsigned save_data_get_checksum(unsigned *words,int size);
static int save_data_seal(Item_319fa0 *header,int index);
extern int save_data_unseal(Header *header, int mode);
static int save_info_copy_header(Header_31a220 *dst, Header_31a220 *src);
static int save_data_get_header_size(void);
extern int save_data_make_block(int track, Header_31a220 *header, int dryRun, int advance);
static int save_info_is_location_valid(int id);
static int save_info_pack_location(int first, int second);
static void save_info_unpack_location(int arg0,int arg1,int arg2);
static int save_menu_get_option_count(void);
static int save_menu_build_slot_options(void);
static int save_menu_get_option_index(void);
static int save_menu_set_option_index(int index);
static int save_menu_get_option(int index);
static int save_menu_get_selected_option(void);
static int save_menu_select_option(int entry);
static int save_flag_bit_to_id(int i);
static int save_flag_id_to_bit(int number);
static int save_flag_get(unsigned int *flags, int number);
static int save_info_has_flag(Object *p,unsigned i);
extern int save_info_set_current(int a0, int a1, int a2, int a3, unsigned char t0, unsigned char t1, int t2, int t3, float f12, int sp20, void *sp28);
extern void save_info_set_location_if_empty(char *a0);
static void save_menu_set_message(short a,short b,short c,short d);
extern void save_date_get_current(Date *d);
extern int save_menu_get_slot_color(Object *object, int flag);
static int save_slot_get_file_range(int index, int *offset, int *size);
extern int save_card_read_slot_info(Record_319f80 *unused,int index);
extern int save_file_list_new_files(Request *request,int index);
extern int save_card_find_save_file(Record_319f80 *unused,int direction);
static int save_menu_try_select_option(int p);
extern int save_file_get_search_path(char *, int);
extern int save_file_is_save_name(Entry_319fa0 *,int,int *);
extern void save_file_is_icon_name(void *, int);
extern void save_file_is_icon_name(void *, int);
extern int save_file_find_icon_index(char *);
extern unsigned short save_menu_slot_state_messages[];
extern Line save_menu_card_edge_table[];
extern char save_menu_japanese_text_prefix[];
extern const char save_date_two_digit_year_format[];
extern const char save_date_year_first_format[];
extern const char save_date_year_last_format[];
extern const char save_date_short_time_format[];
extern const char save_date_short_time_12h_format[];
extern const char save_date_long_time_format[];
extern const char save_date_long_time_12h_format[];
extern const char save_date_time_separator_text[];
extern const char save_menu_play_time_hours_format[];
extern const char save_menu_play_time_minutes_format[];
extern char save_menu_action_level_message_table[];
extern char save_menu_riddle_level_message_table[];
extern int save_flag_bit_id_table[];
extern char save_menu_log_line_format_alt[];
extern int save_menu_log_line_format;
extern int save_menu_slot_color_table[2][2][2];
extern char save_menu_slot_number_format[];
extern char save_menu_slot_location_format[];
extern unsigned char save_file_icon_title_first_line_text[];
extern unsigned char save_file_icon_title_second_line_text[];
extern int save_file_icon_sys_magic;
extern char save_menu_blank_slot_text[];
extern char save_menu_version_error_text[];
extern char save_menu_space_size_format[];
extern char save_menu_card_root_path[];
extern char save_menu_check_files_log_text[];
extern char save_menu_found_sh2_file_log_text[];
extern char save_menu_no_file_cleaning_log_text[];
extern char save_menu_create_system_question_text[];
extern char save_menu_system_broken_text[];
extern char save_menu_delete_system_question_text[];
extern char save_menu_formatted_text[];
extern char save_menu_create_without_system_question_text[];
extern char save_menu_create_game_question_text[];
extern char save_menu_overwrite_without_system_question_text[];
extern char save_menu_version_mismatch_text[];
extern char save_menu_sh2_file_notice_log_text[];
extern u64 *draw_packet_write_cursor;
extern unsigned event_flags_864;
extern char save_menu_action_level_table_is_sorted[];
extern char save_menu_riddle_level_table_is_sorted[];
extern Buf save_info_initial_extra_flags;
extern int save_menu_logged_question_first_text;
extern int save_menu_logged_question_second_text;
extern int save_menu_logged_message_text;
extern unsigned D_01f6c200;
extern int save_menu_right_card_interior_count;
extern int save_menu_right_card_edge_count;
extern int save_menu_left_card_interior_count;
extern int save_menu_left_card_edge_count;
extern RequestFlags save_menu_kept_state_alt;
extern unsigned char save_menu_kept_card_flags;
extern int save_menu_kept_current_info_alt;
extern int save_menu_kept_current_header_size;
extern int save_menu_kept_current_header_size;
extern int save_menu_kept_current_content_offset;
extern int save_menu_kept_current_content_offset;
extern int save_menu_kept_current_content_size;
extern int save_menu_kept_current_content_size;
extern char save_menu_kept_current_date[];
extern int save_menu_kept_current_play_time;
extern int save_menu_kept_current_player_health;
extern unsigned char save_menu_kept_current_action_level;
extern unsigned char save_menu_kept_current_riddle_level;
extern short save_menu_kept_current_location;
extern short save_menu_kept_current_location;
extern int save_menu_kept_current_save_count;
extern int save_menu_kept_current_flag_word_count;
extern int save_menu_kept_current_extra_flags[];
extern char save_menu_kept_system_info_date[];
extern char save_menu_kept_game_save_date[];
extern char save_menu_kept_system_save_date[];
extern unsigned char save_menu_kept_system_save_date_alt[];
extern char save_menu_kept_card[];
extern Line *volatile save_menu_right_card_interior;
extern Line *volatile save_menu_right_card_edges;
extern Line *volatile save_menu_left_card_interior;
extern Line *volatile save_menu_left_card_edges;

static int save_menu_float_to_int(float value)
{
    return sh3_fpu_to_int(value);
}

static float save_menu_int_to_float(int value)
{
    return (float)value;
}

static float save_menu_truncate_float(float value)
{
    return save_menu_int_to_float(save_menu_float_to_int(value));
}

float save_menu_get_pulse(float scale)
{
    extern Menu *save_menu_state;
    float ratio = save_menu_state->pulse_clock / scale;
    return math_sin(3.14159265f * (ratio - save_menu_truncate_float(ratio)));
}

static unsigned long long save_menu_is_alt_card_selected(void)
{
    extern Menu *save_menu_state;
    unsigned char u8 = save_menu_state->mode_flags;
    return ((unsigned long long)u8 << 57) >> 63;
}

static int save_menu_is_auto_check(void)
{
    extern State_318a80 *save_menu_state;
    State_318a80 *s=save_menu_state;
    return s->primary || (s->fallback && s->enabled);
}

static int save_get_required_space(int i) {
    extern Manager *save_menu_state; int result; if(i<0) result=(int)((unsigned)*(int *)(save_menu_state->data+0x554)+1u); else return 0; result=(int)((unsigned)result+1u); if(result<0) result=0; return result; }

static int save_get_new_file_space(void) { return save_get_required_space(-1); }

static int save_menu_get_save_space(int ignored)
{
    return save_get_required_space(-1);
}

static int save_menu_get_new_file_space(void){return save_get_new_file_space();}

static void save_menu_set_message(short a,short b,short c,short d)
{
    extern State_319d50 *save_menu_state;
    save_menu_state->labels[0]=0;
    save_menu_state->lines[0]=a;
    save_menu_state->lines[1]=b;
    save_menu_state->lines[2]=c;
    save_menu_state->lines[3]=d;
}

/* SH3_RODATA 0x003c8670 */
/* SH3_RODATA 0x003c8690 */
/* SH3_RODATA 0x003c86b0 */
/* SH3_RODATA 0x003c86d0 */
/* SH3_RODATA 0x003c8710 */
/* SH3_RODATA 0x003c8730 */
/* SH3_RODATA 0x003c8750 */
/* SH3_RODATA 0x003c87e0 */
static inline void finishSound(void)
{
    extern State_319d50 *save_menu_state;
    int sound=1;
    if(save_menu_is_auto_check() || save_menu_state->show || save_menu_state->changed) sound=2;
    switch(sound){
    case 0: break;
    case 1: screen_fade_start(11,2.4f); break;
    case 2: screen_fade_start(3,2.4f); break;
    }
}
int save_menu_run(void *buffer,int parameter,int mode)
{
    extern State_319d50 *save_menu_state;
    extern int sprintf(char *,char *,...);
    extern Selection_319d50 save_menu_kept_state;
    extern void debug_printf(char *);
    int phase,index,menu=0,force=0,popup=0,erase=0,list=0,existing=0,choice;
    int result=0,draw=1,highlight=0,question=0,details=0,action=0,pending=0;
    mode_stack_push();
    switch(phase=mode_stack_get()){
    case 0:
        save_menu_init((char *)buffer,parameter,mode);
        mode_stack_set(1);
    case 1:
        draw=0;
        if(!save_menu_state->changed && !sound_suspend(save_menu_state->command)) break;
        mode_stack_set(2);
    case 2:
        draw=0;
        if(save_menu_load_files(1) && screen_fade_get_state(0)){
            if(!save_menu_is_auto_check()) sound_stream_play(50001,-1,1,1.0f);
            mode_stack_set(3);
        }
        break;
    case 3: {
        int sound=5;
        if(screen_fade_get_state(7)) sound=13;
        else if(screen_fade_get_state(5)) sound=5;
        else if(screen_fade_get_state(6)) sound=9;
        screen_fade_start(sound,0.8f);
        mc_server_start_poll();
        save_card_start_check();
        mode_stack_set(4);
        break;
    }
    case 4:
        popup=1;
        save_menu_show_alt_card(0);
        save_menu_set_message(64,-1,-1,-1);
        if(save_menu_check_card()){
            if(save_menu_state->allow){
                save_menu_state->attempts=0;
                save_menu_state->extended=0;
                mode_stack_set(6);
            }else mode_stack_set(33);
        }
        break;
    case 5:
        popup=1;
        if(save_menu_is_auto_mode()){
            save_menu_state->attempts=0;
            save_menu_state->extended=0;
        }
        save_menu_show_alt_card(0);
        save_menu_set_message(64,-1,-1,-1);
        save_menu_invalidate_card();
        mode_stack_set(6);
        break;
    case 6: case 7:
        save_menu_set_message(64,-1,-1,-1);
    case 77: case 78:
        popup=1;
        save_menu_show_alt_card(0);
        if(save_card_update_read()){
            save_menu_restart_change_timer();
            save_menu_build_card_options();
            switch(phase){
            case 77: mode_stack_set(26); break;
            case 78: mode_stack_set(28); break;
            default:
                if(save_menu_state->allow) mode_stack_set(8);
                else mode_stack_set(33);
                break;
            }
        }
        break;
    case 8:
        save_menu_show_alt_card(0);
        if(!save_menu_check_card()){
            save_menu_set_message(64,-1,-1,-1);
            popup=1;
            mode_stack_set(7);
            break;
        }
        menu=1;
        highlight=1;
        switch(save_menu_update_options(1)){
        case 0: break;
        default: {
            int card=save_card_find_usable();
            if(card>=0){
                popup=1;
                save_menu_set_card(card);
                mode_stack_set(6);
            }else{
                int label=-1;
                int next=24;
                int needed;
                save_menu_state->attempts=0;
                save_menu_state->extended=0;
                switch(save_card_check_all(1)){
                case 0: default:
                    next=64;
                    finishSound();
                    needed=0;
                    break;
                case 4:
                    menu_play_sound(3);
                    needed=save_menu_get_new_file_space();
                    label=66;
                    next=78;
                    break;
                case 5:
                    menu_play_sound(3);
                    needed=save_menu_get_new_file_space();
                    label=66;
                    break;
                case 1:
                    menu_play_sound(3);
                    needed=save_menu_get_save_space(-1);
                    label=66;
                    break;
                case 2:
                    menu_play_sound(3);
                    needed=save_menu_get_new_file_space();
                    label=66;
                    next=77;
                    break;
                case 3:
                    menu_play_sound(3);
                    needed=save_menu_get_save_space(0);
                    label=66;
                    next=77;
                    break;
                case 6:
                    menu_play_sound(3);
                    needed=save_menu_get_new_file_space();
                    label=67;
                    break;
                case 7:
                    menu_play_sound(3);
                    needed=save_menu_get_new_file_space();
                    label=65;
                    break;
                }
                mode_stack_set(next);
                save_menu_set_message(label,-1,-1,-1);
                if(save_menu_state->primary) save_menu_set_question(62,-1,-1,0);
                else{
                    needed=save_menu_get_save_space(-1);
                    if(save_menu_state->special) save_menu_set_question(117,-1,-1,0);
                    else save_menu_set_question(104,-1,-1,0);
                }
                if(needed) sprintf(save_menu_state->text[0],save_menu_space_size_format,save_menu_get_text_width_prefix(),needed);
                else save_menu_state->text[0][0]=0;
            }
            break;
        }
        case 22: menu_play_sound(10); mode_stack_set(5); break;
        case 3: case 5: menu_play_sound(4); break;
        case 4: case 6: menu_play_sound(5); break;
        case 7: save_menu_restart_change_timer(); menu_play_sound(9); menu=0; mode_stack_set(6); break;
        case 8: save_menu_restart_change_timer(); menu_play_sound(8); menu=0; mode_stack_set(6); break;
        case 9: menu_play_sound(10); save_menu_set_question(113,-1,-1,0); mode_stack_set(15); break;
        case 11: menu_play_sound(10); save_menu_set_question_text((int)0,(int)save_menu_create_system_question_text,0); mode_stack_set(17); break;
        case 13: menu_play_sound(10); save_menu_set_question_text((int)0,(int)save_menu_create_system_question_text,0); mode_stack_set(56); break;
        case 10: mode_stack_set(16); break;
        case 15: mode_stack_set(20); break;
        case 16: mode_stack_set(18); break;
        case 31: mode_stack_set(57); break;
        case 29:
            save_menu_set_question_text((int)save_menu_system_broken_text,(int)save_menu_delete_system_question_text,0);
            save_menu_set_question(75,86,-1,0);
            mode_stack_set(30);
            break;
        case 14: menu_play_sound(10); save_menu_set_question(115,-1,-1,0); mode_stack_set(19); break;
        case 17: mode_stack_set(19); break;
        case 21:
            menu_play_sound(10);
            save_menu_set_question_text((int)0,(int)save_menu_delete_system_question_text,0);
            save_menu_set_question(75,86,-1,0);
            mode_stack_set(30);
            break;
        case 24: menu_play_sound(10); save_menu_set_question(69,-1,-1,0); mode_stack_set(11); break;
        case 25: menu_play_sound(3); break;
        case 23: menu_play_sound(10); mode_stack_set(33); break;
        case 2:
            if(save_menu_is_system_only()) screen_fade_start(3,2.4f);
            else{
                menu_play_sound(11);
                if(save_menu_is_auto_check() || save_menu_state->show || save_menu_state->changed) screen_fade_start(3,2.4f);
                else screen_fade_start(11,2.4f);
            }
            mode_stack_set(64);
            break;
        case 1: case 32: case 33: case 34:
            mode_stack_set(64);
            finishSound();
            break;
        }
        break;
    case 32:
        save_menu_show_alt_card(1);
        save_menu_set_message(64,-1,-1,-1);
        save_menu_invalidate_card();
        mode_stack_set(33);
    case 33:
        popup=1;
        save_menu_show_alt_card(1);
        save_menu_set_message(64,-1,-1,-1);
        if(save_card_update_read()) mode_stack_set(34);
        break;
    case 34:
        popup=1;
        save_menu_show_alt_card(1);
        save_menu_set_message(64,-1,-1,-1);
        switch(save_card_read_slot_list()){
        case 0: list=1; pending=1; break;
        case 2: list=1; save_menu_restart_change_timer(); save_menu_enable_auto_mode(1); mode_stack_set(35); break;
        case 3: list=1; save_menu_restart_change_timer(); save_menu_enable_auto_mode(1); mode_stack_set(35); break;
        case 4: list=1; save_menu_restart_change_timer(); save_menu_enable_auto_mode(1); mode_stack_set(35); break;
        case 5: list=1; save_menu_restart_change_timer(); save_menu_enable_auto_mode(1); mode_stack_set(35); break;
        case 6: mode_stack_set(32); break;
        }
        save_menu_state->timer=0;
        break;
    case 12: case 55: case 58:
        switch(phase){
        case 12: case 58: menu=1; popup=1; break;
        case 55: force=1; popup=1; list=1; break;
        }
        save_menu_set_message(70,-1,-1,-1);
        switch(save_card_format()){
        case 0: break;
        case 1:
            switch(phase){
            case 12: save_menu_set_message_text((int)save_menu_formatted_text); save_menu_set_message_delay(3.0f); mode_stack_set(70); break;
            case 58: mode_stack_set(18); break;
            case 55: mode_stack_set(50); break;
            }
            break;
        case 2: case 3:
            save_menu_set_message(71,-1,-1,-1);
            switch(phase){
            case 12: case 58: mode_stack_set(70); break;
            case 55: mode_stack_set(72); break;
            }
            break;
        }
        break;
    case 35:
        save_menu_show_alt_card(1);
        if(!save_menu_check_card()){
            popup=1;
            save_menu_set_message(64,-1,-1,-1);
            mode_stack_set(33);
            break;
        }
        highlight=1;
        list=highlight;
        details=list;
        switch(choice=save_menu_update_slot_list()){
        case 6: case 8: save_menu_restart_change_timer(); menu_play_sound(4); break;
        case 7: case 9: save_menu_restart_change_timer(); menu_play_sound(5); break;
        case 2: if(!save_menu_state->nav) break;
        case 1:
            if(!save_menu_state->nav){
                if(save_menu_build_slot_options()>0){
                    menu_play_sound(10);
                    mode_stack_set(38);
                }else menu_play_sound(3);
            }else{
                switch(save_menu_get_slot_action(choice==2)){
                case 0: menu_play_sound(3); break;
                case 1: menu_play_sound(10); mode_stack_set(40); break;
                case 2: menu_play_sound(10); mode_stack_set(43); break;
                case 3: menu_play_sound(10); mode_stack_set(50); break;
                case 4: menu_play_sound(10); mode_stack_set(54); break;
                case 5: menu_play_sound(10); save_menu_set_question(76,-1,-1,0); mode_stack_set(48); break;
                case 6: menu_play_sound(10); save_menu_set_question(86,-1,-1,0); mode_stack_set(59); break;
                case 7: menu_play_sound(10); save_menu_set_question(75,86,-1,0); mode_stack_set(61); break;
                }
            }
            break;
        case 3:
            menu_play_sound(11);
            save_menu_build_card_options();
            save_menu_state->attempts=0;
            save_menu_enable_auto_mode(1);
            mode_stack_set(6);
            break;
        case 4: save_menu_restart_change_timer(); menu_play_sound(9); details=0; list=0; mode_stack_set(33); break;
        case 5: save_menu_restart_change_timer(); menu_play_sound(8); details=0; list=0; mode_stack_set(33); break;
        case 10: case 11: case 12: case 13: mode_stack_set(64); finishSound(); break;
        }
        break;
    case 38:
        save_menu_show_alt_card(1);
        if(!save_menu_check_card()){
            popup=1;
            save_menu_set_message(64,-1,-1,-1);
            mode_stack_set(34);
            break;
        }
        force=1;
        highlight=1;
        details=1;
        switch(save_menu_update_options(0)){
        case 0: break;
        case 3: case 5: menu_play_sound(4); break;
        case 4: case 6: menu_play_sound(5); break;
        case 9: menu_play_sound(10); mode_stack_set(40); break;
        case 11: menu_play_sound(10); save_menu_set_question_text((int)save_menu_create_without_system_question_text,(int)0,1); mode_stack_set(42); break;
        case 13: menu_play_sound(10); save_menu_set_question_text((int)save_menu_create_game_question_text,(int)0,0); mode_stack_set(53); break;
        case 12: menu_play_sound(10); mode_stack_set(50); break;
        case 14:
            menu_play_sound(10);
            save_menu_set_question_text((int)save_menu_overwrite_without_system_question_text,(int)0,1);
            save_menu_set_question(76,-1,-1,0);
            mode_stack_set(48);
            break;
        case 18: menu_play_sound(10); mode_stack_set(52); break;
        case 21:
            menu_play_sound(10);
            save_menu_set_question_text((int)0,(int)save_menu_delete_system_question_text,0);
            save_menu_set_question(75,86,-1,0);
            mode_stack_set(30);
            break;
        case 20: menu_play_sound(10); save_menu_set_question(86,-1,-1,0); mode_stack_set(59); break;
        case 2: menu_play_sound(11); mode_stack_set(35); break;
        }
        break;
    case 16: case 40:
        switch(phase){
        case 16: index=-1; menu=1; save_menu_set_message(98,-1,-1,-1); break;
        case 40: force=1; index=save_menu_get_cursor_slot(); save_menu_set_message(81,-1,-1,-1); break;
        }
        popup=1;
        switch(save_card_load_data(index)){
        case 0: break;
        case 7: draw=0; break;
        case 1:
            if(index<0){
                save_menu_kept_state.active=0;
                save_menu_mark_system_data_ready(1);
                save_menu_set_message(99,-1,-1,-1);
                save_menu_kept_state.alternate=save_menu_kept_state.index;
                if(save_menu_is_system_only()){
                    if(save_menu_state->primary) mode_stack_set(41);
                    else if(save_menu_state->save || save_menu_state->show) mode_stack_set(33);
                    else mode_stack_set(44);
                }else mode_stack_set(72);
            }else{
                save_menu_set_message(83,-1,-1,-1);
                save_menu_set_message_delay(3.0f);
                mode_stack_set(41);
            }
            break;
        case 4:
            save_menu_set_message(75,-1,-1,-1);
            if(index<0) mode_stack_set(70);
            else mode_stack_set(73);
            break;
        case 5:
            save_menu_set_message_text((int)save_menu_version_mismatch_text);
            save_menu_set_message(75,-1,-1,-1);
            if(index<0) mode_stack_set(70);
            else mode_stack_set(73);
            break;
        case 2:
            save_menu_set_message(84,-1,-1,-1);
            if(index<0) mode_stack_set(70);
            else mode_stack_set(73);
            break;
        case 3: case 6:
            if(index<0){ save_menu_set_message(100,-1,-1,-1); mode_stack_set(70); }
            else { save_menu_set_message(82,-1,-1,-1); mode_stack_set(73); }
            break;
        }
        break;
    case 18: case 20: case 43: case 45: case 46: case 50: case 52:
        switch(phase){
        case 45:
            erase=1;
            force=1;
            existing=1;
            index=save_menu_get_cursor_slot();
            save_menu_set_message(87,-1,-1,-1);
            break;
        case 20: existing=1;
        case 52: case 50: case 18:
            index=-1;
            menu=1;
            save_menu_set_message(105,-1,-1,-1);
            break;
        case 46: existing=1;
        case 43:
            force=1;
            index=save_menu_get_cursor_slot();
            save_menu_set_message(77,-1,-1,-1);
            break;
        }
        popup=1;
        switch(save_card_write_data(index,existing,erase)){
        case 0:
            if(erase) action=2;
            else action=1;
            break;
        case 3:
            if(index<0){
                save_menu_mark_system_data_ready(1);
                save_menu_kept_state.active=0;
                switch(phase){
                case 52: mode_stack_set(46); break;
                case 50: mode_stack_set(43); break;
                case 20: case 18:
                    save_menu_set_message(106,-1,-1,-1);
                    if(phase==18) save_menu_kept_state.alternate=save_menu_kept_state.index;
                    if(save_menu_is_auto_system_check()){
                        if(save_menu_state->primary) mode_stack_set(44);
                        else if(save_menu_state->save || save_menu_state->show){
                            if(save_menu_state->option){
                                save_menu_set_question(108,-1,-1,1);
                                mode_stack_set(75);
                            }else mode_stack_set(72);
                        }else mode_stack_set(44);
                    }else mode_stack_set(72);
                    break;
                }
            }else{
                if(erase) save_menu_set_message(89,-1,-1,-1);
                else save_menu_set_message(79,-1,-1,-1);
                mode_stack_set(73);
            }
            save_menu_set_message_delay(3.0f);
            break;
        case 4:
            if(index<0){
                save_menu_mark_system_data_ready(1);
                save_menu_kept_state.active=0;
                switch(phase){
                case 52: mode_stack_set(46); break;
                case 50: mode_stack_set(43); break;
                case 20: case 18:
                    save_menu_set_message(106,-1,-1,-1);
                    if(save_menu_state->special){
                        save_menu_set_question(108,-1,-1,1);
                        mode_stack_set(75);
                    }else mode_stack_set(44);
                    break;
                }
            }else{
                save_menu_set_message(79,-1,-1,-1);
                mode_stack_set(44);
            }
            save_menu_set_message_delay(3.0f);
            break;
        case 1:
            if(index<0){
                save_menu_set_question(76,-1,-1,0);
                switch(phase){
                case 52: case 50: mode_stack_set(51); break;
                case 20: case 18: mode_stack_set(19); break;
                }
            }else{
                save_menu_set_question(76,-1,-1,0);
                mode_stack_set(48);
            }
            break;
        case 2:
            sprintf(save_menu_state->text[0],save_menu_space_size_format,save_menu_get_text_width_prefix(),save_menu_get_save_space(index));
            if(index<0){ save_menu_set_message(66,-1,-1,-1); mode_stack_set(8); }
            else { save_menu_set_message(66,-1,-1,-1); mode_stack_set(35); }
            break;
        case 5:
            if(index<0){ mode_stack_set(70); save_menu_set_message(107,-1,-1,-1); }
            else { mode_stack_set(72); save_menu_set_message(78,-1,-1,-1); }
            break;
        case 6:
            save_menu_set_message(75,-1,-1,-1);
            if(index<0) mode_stack_set(70);
            else mode_stack_set(72);
            break;
        case 7:
            if(index<0){ save_menu_set_message(107,-1,-1,-1); mode_stack_set(70); }
            else { save_menu_set_message(78,-1,-1,-1); mode_stack_set(72); }
            break;
        }
        break;
    case 31: case 60:
        switch(phase){
        case 31: index=-1; menu=1; save_menu_set_message(87,-1,-1,-1); break;
        case 60: force=1; index=save_menu_get_cursor_slot(); save_menu_set_message(87,-1,-1,-1); break;
        }
        popup=1;
        switch(save_card_delete_file(index)){
        case 0: break;
        case 1:
            if(index<0){ save_menu_set_message(89,-1,-1,-1); save_menu_set_message_delay(3.0f); mode_stack_set(70); }
            else { save_menu_set_message(89,-1,-1,-1); save_menu_set_message_delay(3.0f); mode_stack_set(73); }
            break;
        case 2: case 3:
            save_menu_set_message(88,-1,-1,-1);
            if(index<0) mode_stack_set(70);
            else mode_stack_set(72);
            break;
        }
        break;
    case 9: case 10: case 11: case 13: case 15: case 17: case 19: case 23: case 30:
    case 36: case 39: case 42: case 48: case 49: case 51: case 53: case 54: case 56:
    case 57: case 59: case 61: case 68: case 76: {
        int yes=phase;
        int cancel=0;
        int retry=-1;
        int yesSound=0,noSound=0;
        char *left=0,*right=0;
        switch(phase){
        case 10: default:
            yes=32;
            cancel=5;
            break;
        case 11: case 13: case 15: case 17: case 19: case 23: case 30: case 56: case 57:
            menu=1;
            retry=5;
            cancel=8;
            switch(phase){
            case 11: yes=12; break;
            case 15: yes=16; if(save_menu_state->primary) cancel=6; break;
            case 17: yes=18; if(save_menu_state->primary) cancel=6; break;
            case 19: save_menu_set_question(115,-1,-1,0); yes=20; break;
            case 23: yes=16; cancel=19; break;
            case 30: yes=31; break;
            case 56: yes=57; break;
            case 57: save_menu_set_question(63,69,-1,0); yes=58; break;
            }
            break;
        case 9:
            menu=1; yes=64; cancel=6; yesSound=1;
            break;
        case 36:
            list=1; yes=64; cancel=34; yesSound=1;
            break;
        case 76:
            if(save_menu_is_auto_check()){
                yesSound=1; yes=66; cancel=64; noSound=1;
            }else{
                list=1; yes=33; cancel=64; noSound=1;
            }
            break;
        case 39: case 42: case 48: case 59: case 61: case 49: case 51: case 53: case 54:
            force=1;
            retry=32;
            if(save_menu_state->nav) cancel=34;
            else cancel=38;
            switch(phase){
            case 39: yes=40; break;
            case 42: yes=43; break;
            case 48: yes=46; break;
            case 59: yes=45; break;
            case 61: yes=31; break;
            case 49: left=save_menu_create_without_system_question_text; right=0; cancel=42; yes=50; break;
            case 51: left=save_menu_overwrite_without_system_question_text; right=0; cancel=48; yes=52; break;
            case 53: yes=54; break;
            case 54:
                save_menu_set_question(63,69,-1,0);
                yes=55;
                if(save_menu_state->primary){
                    cancel=64;
                    noSound=1;
                }
                break;
            }
            break;
        }
        question=1;
        if(retry!=-1 && !save_menu_check_card()){
            if(save_menu_is_auto_mode()){
                switch(retry){
                case 5:
                    save_menu_state->attempts=0;
                    save_menu_state->extended=0;
                    save_menu_show_alt_card(0);
                    save_menu_set_card(0);
                    break;
                }
            }
            mode_stack_set(retry);
            break;
        }
        switch(save_menu_get_question_answer()){
        case 0: break;
        case 5:
            mode_stack_set(yes);
            switch(yesSound){
            case 0: break;
            case 1:
                if(save_menu_is_auto_check() || save_menu_state->show || save_menu_state->changed) screen_fade_start(3,2.4f);
                else screen_fade_start(11,2.4f);
                break;
            }
            break;
        case 6:
            if(save_menu_is_auto_mode()){
                switch(cancel){
                case 8:
                    save_menu_state->attempts=0;
                    save_menu_state->extended=0;
                    cancel=9;
                    if(save_menu_state->primary && phase!=57) save_menu_set_question(62,-1,-1,0);
                    else if(save_menu_state->special) save_menu_set_question(117,-1,-1,0);
                    else save_menu_set_question(104,-1,-1,0);
                    break;
                case 6:
                    cancel=79;
                    if(!save_menu_state->text[0][0])
                        sprintf(save_menu_state->text[0],save_menu_space_size_format,save_menu_get_text_width_prefix(),save_menu_get_new_file_space());
                    switch(save_card_check_all(0)){
                    case 7: save_menu_set_message(114,-1,-1,-1); break;
                    default: save_menu_set_message(68,-1,-1,-1); break;
                    }
                    break;
                }
            }
            switch(noSound){
            case 0: break;
            case 1:
                if(save_menu_is_auto_check() || save_menu_state->show || save_menu_state->changed) screen_fade_start(3,2.4f);
                else screen_fade_start(11,2.4f);
                break;
            }
            if(left) save_menu_set_question_text((int)left,(int)right,0);
            mode_stack_set(cancel);
            break;
        }
        break;
    }
    case 21: case 22: case 24: case 25: case 26: case 27: case 28: case 29:
    case 41: case 44: case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 79: {
        int next=phase;
        int sound=0;
        switch(phase){
        case 79: default: next=6; break;
        case 21: next=19; break;
        case 22: next=23; break;
        case 26: case 28: case 24:
            switch(phase){
            case 26: next=27; break;
            case 28: next=29; break;
            case 24: next=25; break;
            }
            break;
        case 27: case 29: case 25:
            if(save_menu_state->primary) save_menu_set_message(61,-1,-1,-1);
            else save_menu_set_message(save_menu_state->message,-1,-1,-1);
            switch(phase){
            case 27: next=15; break;
            case 29: next=17; break;
            case 25: next=9; break;
            }
            break;
        case 70: next=5; break;
        case 71: next=7; break;
        case 72: next=32; break;
        case 73: force=1; next=34; break;
        case 74:
            force=1;
            if(save_menu_state->nav) next=34;
            else if(save_menu_build_slot_options()>0) next=38;
            else next=34;
            break;
        case 44: force=1; next=64; sound=1; break;
        case 41: force=1; next=62; sound=1; break;
        case 75: next=76; break;
        }
        popup=1;
        if(save_menu_is_any_button_pressed() || ((next==64 || next==62) && save_menu_is_system_only())){
            menu_play_sound(10);
            switch(next){
            case 64: case 62: if(!sound) sound=1; break;
            }
            if(sound && (save_menu_is_auto_check() || save_menu_state->show || save_menu_state->changed)) sound=2;
            switch(phase){
            case 79: save_menu_show_alt_card(0); save_menu_set_card(0); break;
            }
            switch(sound){
            case 0: break;
            case 1: screen_fade_start(11,2.4f); break;
            case 2: screen_fade_start(3,2.4f); break;
            }
            mode_stack_set(next);
        }
        break;
    }
    case 62: case 64: case 66: {
        int done,part;
        draw=0;
        done=0;
        mode_stack_push();
        switch(part=mode_stack_get()){
        case 0:
            mc_server_stop_poll();
            if(phase!=66) save_info_update_location(0);
            if(save_menu_state->primary && save_menu_state->restore){
                debug_printf(save_menu_sh2_file_notice_log_text);
                game_data_set_found_save_flag(0);
            }
            mode_stack_advance();
            break;
        case 2:
            if(phase!=66) sound_resume(save_menu_state->command);
            mode_stack_advance();
            break;
        default:
            if(part<4) mode_stack_advance();
            else done++;
            break;
        }
        mode_stack_pop();
        if(done){
            switch(phase){
            case 62: default: mode_stack_set(63); break;
            case 64: mode_stack_set(65); break;
            case 66: mode_stack_set(67); break;
            }
        }
        break;
    }
    case 63: case 65: case 67:
        draw=0;
        switch(phase){
        case 63: default: result=2; break;
        case 65: result=1; break;
        case 67: result=4; break;
        }
        break;
    }
    if(save_menu_is_auto_check() && force){
        menu=0;
        force=0;
    }
    save_menu_draw(draw,menu,list,highlight,force,details,question,popup,action,pending);
    save_menu_update_timers();
    mode_stack_pop();
    return result;
}

static int save_menu_set_card(int i)
{
    extern Selection save_menu_kept_state;
    int changed;
    if(save_menu_is_alt_card_selected()){
        changed=save_menu_kept_state.alternate!=i;
        if(changed) save_menu_kept_state.alternate=i;
    }else{
        changed=save_menu_kept_state.index!=i;
        if(changed) save_menu_kept_state.index=i;
    }
    return changed;
}

static int save_card_get_cursor_page(int i) {
    extern Menu *save_menu_state; return save_menu_state->cards[i].field[0]; }

static int save_card_set_cursor_page(int i, int value)
{
    extern Menu *save_menu_state;
    int changed = value != save_card_get_cursor_page(i);
    if (changed) save_menu_state->cards[i].field[0] = value;
    return changed;
}

static int save_card_get_cursor_row(int i) {
    extern Menu *save_menu_state; return save_menu_state->cards[i].field[1]; }

static int save_card_set_cursor_row(int i, int value)
{
    extern Menu *save_menu_state;
    int changed = value != save_card_get_cursor_row(i);
    if (changed) save_menu_state->cards[i].field[1] = value;
    return changed;
}

static int save_card_get_list_top(int i) {
    extern Menu *save_menu_state; return save_menu_state->cards[i].field[2]; }

static int save_card_set_list_top(int i, int value)
{
    extern Menu *save_menu_state;
    int changed = value != save_card_get_list_top(i);
    if (changed) save_menu_state->cards[i].field[2] = value;
    return changed;
}

static int save_slot_from_page_and_row(int page, int row) { return row + page * 8; }

static int save_card_get_cursor_slot(int i)
{
    int page = save_card_get_cursor_page(i);
    int row = save_card_get_cursor_row(i);
    return save_slot_from_page_and_row(page, row);
}

static int save_card_set_cursor_slot(int i, int position)
{
    int changed, first;

    /* The return register is only initialized for in-range positions. */
    if (0 <= position && position <= 39) {
        changed = position != save_card_get_cursor_slot(i);
        if (changed) {
            save_card_set_cursor_page(i, position / 8);
            save_card_set_cursor_row(i, position % 8);
            first = save_card_get_list_top(i);
            if (position < first)
                save_card_set_list_top(i, position);
            else if (first < position - 7)
                save_card_set_list_top(i, position - 7);
        }
    }
    return changed;
}

static int save_info_pack_location(int first, int second)
{
    int result = 0;
    if (second == 0) {
        if (first != 0)
            result = first + 10;
    } else {
        result = ((second & 0xff) << 8) | (first & 0xff);
    }
    return result;
}

int save_info_set_current(int a0, int a1, int a2, int a3, unsigned char t0, unsigned char t1, int t2, int t3, float f12, int sp20, void *sp28) {
    if (sp20 > 1) {
        sp20 = 1;
    }
    if (save_menu_kept_state_alt.active = a0 != 0) {
        if (a2 != 0 || a3 != 0) {
            save_menu_kept_current_location = save_info_pack_location(a2, a3);
        }
        if (a1 != 0) {
            save_menu_kept_current_info_alt = a1;
        }
        save_menu_kept_current_save_count = t2;
        save_menu_kept_current_action_level = t0;
        save_menu_kept_current_riddle_level = t1;
        save_menu_kept_current_play_time = t3;
        save_menu_kept_current_player_health = sh3_fpu_trunc_minus_sign(655.36f * f12);
        save_menu_kept_current_flag_word_count = sp20;
        memory_copy_block((void *)save_menu_kept_current_extra_flags, sp28, sp20 << 2);
        {
            int size = save_data_get_header_size();
            save_menu_kept_current_header_size = size;
            save_menu_kept_current_content_offset = (size + 0x3f) & ~0x3f;
        }
        save_menu_kept_current_content_size = save_data_get_content_size(0);
    }
    return sp20;
}

static int save_data_get_content_size(int index)
{
    if(index<0) return 0x34;
    return 0x1520;
}

static int save_info_copy_header(Header_31a220 *dst, Header_31a220 *src)
{
    if (dst && src)
        *dst = *src;
    return sizeof(Header_31a220);
}

static int save_data_get_header_size(void)
{
    return save_info_copy_header(0, 0);
}

int save_data_make_block(int track, Header_31a220 *header, int dryRun, int advance)
{
    extern Menu *save_menu_state;
    extern char save_menu_kept_current_info[];
    extern char save_menu_kept_system_info[];
    extern void memset(Header_31a220 *, int, int);
    Record_31a220 *record;
    int offset;
    int length, alignedLength, total;

    save_menu_get_card();
    length = save_data_get_header_size();
    alignedLength = (length + 0x3f) & -0x40;
    if (track < 0) {
        Record_31a220 *alternate = (Record_31a220 *)save_menu_kept_system_info;
        alternate->state = 10;
        offset = save_data_get_content_size(-1);
        record = alternate;
    } else {
        record = (Record_31a220 *)save_menu_kept_current_info;
        offset = save_data_get_content_size(0);
    }
    save_menu_kept_current_header_size = length;
    save_menu_kept_current_content_offset = alignedLength;
    save_menu_kept_current_content_size = offset;
    save_date_get_current((Date *)record->name);
    total = record->length + record->alignedLength;
    if (!dryRun) {
        int fileOffset = 0;
        if (header) {
            memset(header, 0, total);
            save_info_copy_header(header, (Header_31a220 *)record);
            if (track >= 0 && advance)
                ++header->info.sequence;
            fileOffset = save_menu_state->file_buffer + header->info.length;
        }
        save_data_pack(track, fileOffset);
    }
    return total;
}

static int save_menu_get_card(void)
{
    extern Selection_318bc0 save_menu_kept_state;
    if (save_menu_is_alt_card_selected())
        return save_menu_kept_state.alternate;
    return save_menu_kept_state.selection;
}

/* Advances a bounded index, wrapping it across the inclusive endpoints. */
static int save_menu_wrap_index(int position, int step, int first, int last)
{
    if (first < last) {
        position += step;
        while (position < first) position += last - first + 1;
        while (position > last) position -= last - first + 1;
    }
    return position;
}

static int save_menu_get_list_top(void)
{
    return save_card_get_list_top(save_menu_get_card());
}

static int save_menu_set_list_top(int i)
{
    return save_card_set_list_top(save_menu_get_card(), i);
}

static int save_menu_get_cursor_slot(void)
{
    return save_card_get_cursor_slot(save_menu_get_card());
}

static int save_menu_set_cursor_slot(int i)
{
    return save_card_set_cursor_slot(save_menu_get_card(), i);
}

static int save_menu_move_cursor(int step)
{
    int changed = step != 0;
    int position, first;
    if (changed) {
        position = save_menu_wrap_index(save_menu_get_cursor_slot(), step, 0, 39);
        save_menu_set_cursor_slot(position);
        first = save_menu_get_list_top();
        if (position < first)
            save_menu_set_list_top(position);
        else if (first < position - 7)
            save_menu_set_list_top(position - 7);
    }
    return changed;
}

int save_menu_move_cursor_page(int n) {
    int ret;

    ret = n != 0;
    if (ret) {
        if (n > 0) {
            do {
                save_menu_move_cursor(1);
                n--;
            } while (n > 0 && save_menu_get_cursor_slot() < 0x27);
        } else {
            do {
                save_menu_move_cursor(-1);
                n++;
            } while (n < 0 && save_menu_get_cursor_slot() > 0);
        }
    }
    return ret;
}

static int save_card_get_free_space(int i)
{
    extern Manager *save_menu_state;
    Slot *s = &save_menu_state->cards[i];
    int result;
    if (!s->active || s->card_kind != 2) result = 0;
    else if (!s->is_formatted) result = 0x2000;
    else result = s->free_space;
    if (result < 0) result = 0;
    return result;
}

static int save_card_get_extra_space(int unused) { return 0; }

static int save_card_get_usable_space(int x) { int a=save_card_get_free_space(x); return a+save_card_get_extra_space(x); }

static int save_card_get_reusable_space(int a,int b) { return 0; }

int save_card_can_fit_new_file(int x) { int a=save_get_required_space(-1); return a-save_card_get_reusable_space(x,1)<=save_card_get_free_space(x); }

static int save_card_can_fit_game_data(int x) { int a=save_get_required_space(0); return a-save_card_get_reusable_space(x,1)<=save_card_get_free_space(x); }

static int save_card_has_space_to_create(int x) { int a=save_get_new_file_space(); return a-save_card_get_reusable_space(x,2)<=save_card_get_usable_space(x); }

static int save_info_is_location_valid(int id)
{
    if ((id & 0xff00) != 0) return (id >> 8) < 0x15;
    else {
        int offset=(id & 0xff)-10;
        return offset>=0 && offset<31;
    }
}

static int save_slot_is_empty(Item *item)
{
    int result=save_info_is_location_valid(item->state);
    int known=0;
    if(!result){
        switch(item->state){
        case 2: case 8: case 9: known=1; break;
        }
    }
    return known;
}

static int save_slot_is_card_unusable(Item *item)
{
    int result=save_info_is_location_valid(item->state);
    int known=0;
    if(!result){
        switch(item->state){
        case 8: case 9: known=1; break;
        }
    }
    return known;
}

static int save_slot_can_save(Item *item)
{
    extern State *save_menu_state;
    int result=save_info_is_location_valid(item->state);
    int known=0;
    if(!result){
        switch(item->state){
        case 4: case 6: case 7: known=1; break;
        }
    }
    result=((unsigned long long)save_menu_state->status.bytes.action_flags<<62>>63)!=0;
    if(result) result=!known;
    return result;
}

static int save_slot_can_delete(Item *item)
{
    extern State *save_menu_state;
    int result=save_info_is_location_valid(item->state);
    int known=0;
    if(!result){
        switch(item->state){
        case 2: case 8: case 9: known=1; break;
        }
    }
    result=((unsigned long long)save_menu_state->status.bytes.action_flags<<60>>63)!=0;
    if(result) result=!known;
    return result;
}

/* SH3_RODATA 0x003c8460 */
void save_info_update_current(void) {
    extern int save_menu_kept_current_info;
    extern int save_info_set_current(int, int, int, int, int, int, int, int, float, int, Buf *);
    extern void save_info_set_location_if_empty(int *);
    int r = (unsigned char)game_data_get_action_level();
    int g = (unsigned char)game_data_get_riddle_level();
    int b = game_data_get_save_count();
    int s = (int)game_data_get_play_time();
    unsigned int i;
    Buf buf;
    float f = battle_get_player_health_percent();
    buf = save_info_initial_extra_flags;
    i = 0;
    goto check;
entry:
    {

        int flg = 0;
        switch (i) {
        case 0:
            flg = game_data_is_extra_new_game();
            break;
        case 7:
            flg = game_data_is_extra_available(1);
            break;
        case 4:
            flg = game_data_is_extra_available(2);
            break;
        case 6:
            flg = game_data_is_extra_available(3);
            break;
        case 2:
            flg = game_data_is_extra_available(4);
            break;
        case 5:
            flg = game_data_is_extra_available(5);
            break;
        case 1:
            flg = game_data_is_extra_available(6);
            break;
        case 3:
            flg = game_data_is_extra_available(10);
            break;
        }
        if (flg != 0) {
            save_flag_set((unsigned int *)&buf, i);
        } else {
            save_flag_clear((unsigned int *)&buf, i);
        }
        ++i;
    }
check:
    if (i < 0x20u)
        goto entry;
    save_info_set_current(1, 0, 0, 0, r, g, b, s, f, 1, &buf);
    save_info_set_location_if_empty(&save_menu_kept_current_info);
}

int save_menu_draw_card_panel(char *packet, int menu, int active)
{
    extern Menu *save_menu_state;
    extern int save_menu_queue_strip(char *, unsigned int, unsigned int, int, unsigned int, int, int, const void *);
    unsigned int fill, base;
    int layer, label, position;
    unsigned int border;
    int firstCount;
    const void *firstData;
    int secondCount;
    const void *secondData;
    int palette;
    char *start = packet;

    if (menu != 16) {
        label = 91;
        position = 56;
        firstCount = save_menu_left_card_edge_count;
        firstData = ((void *)save_menu_left_card_edges);
        secondCount = save_menu_left_card_interior_count;
        secondData = ((void *)save_menu_left_card_interior);
    } else {
        label = 92;
        position = 372;
        firstCount = save_menu_right_card_edge_count;
        firstData = ((void *)save_menu_right_card_edges);
        secondCount = save_menu_right_card_interior_count;
        secondData = ((void *)save_menu_right_card_interior);
    }

    switch (active) {
    default:
        fill = 0x80101838u;
        border = 0x80203070u;
        layer = 2;
        base = 0x80010101u;
        save_menu_set_text_color(0x80808080u);
        break;
    case 0:
        fill = 0x80060915u;
        border = 0x80101838u;
        layer = 1;
        base = 0x80010101u;
        save_menu_set_text_color(0x80303030u);
        break;
    }

    if (!save_menu_is_auto_check()) {
        packet += save_menu_queue_strip(packet, border, fill, 0, base,
                               layer, firstCount, firstData);
        packet += save_menu_queue_strip(packet, border, border, 0, 0,
                               layer, secondCount, secondData);
    } else {
        if (!active)
            return 0;
        position = 256;
        position -= save_menu_get_message_width_or_zero(label) / 2;
    }

    palette = 57;
    if (save_menu_state->is_auto_check & 1)
        palette = 106;
    save_menu_draw_message(label, position, palette);
    return packet - start;
}

void save_menu_draw_slot_details(int index,Item_319d40 *item,int x,int y,int width,int height)
{
    extern State_319d40 *save_menu_state;
    extern int save_menu_get_slot_color(Item_319d40 *,int);
    extern Item_319d40 *save_menu_get_slot_info(int);
    extern Date *save_menu_get_slot_date(int);
    int state=item->current_location;
    int tick,full;
    char text[80];
    short difficulty,level;
    save_menu_get_info_column();
    save_menu_lerp_int(save_menu_get_pulse(2.3f),128,96);
    save_menu_lerp_int(save_menu_get_pulse(2.3f),96,80);
    save_menu_get_card();
    tick=(int)save_menu_state->timer/3;
    if(save_menu_get_slot_info(-1)->current_location!=10) full=!save_menu_has_space_to_create();
    else full=0;
    switch(state){
    default: {
        int row;
        int saveWidth;
        for(row=0;row<4;row++){
            int py=y+row*height/4;
            save_menu_set_text_color(0x80808080);
            switch(row){
            case 0:
                save_menu_set_text_color(save_menu_get_slot_color(item,0));
                save_slot_index_to_number(index);
                sprintf(text,save_menu_blank_slot_text);
                message_set_slot_text(0,message_convert_text(text));
                save_menu_draw_message(97, x, py);
                break;
            case 1:
                save_menu_get_action_level_text((void *)(&difficulty), (void *)text, item->current_action_level, 1);
                if(difficulty!=24){
                    int w=save_menu_get_message_width_or_zero(54);
                    if(difficulty==59){
                        text[0]='\\';
                        text[1]='h';
                        if(item->current_action_level==13) text[2]='X';
                        else text[2]=item->current_action_level+45;
                        text[3]=0;
                        message_set_slot_text(0,message_convert_text(text));
                    }
                    save_menu_draw_message(54, x, py);
                    save_menu_draw_message(difficulty, x+w+12, py);
                }
                break;
            case 2:
                save_menu_get_riddle_level_text((void *)(&level), (void *)text, item->current_riddle_level, 1);
                if(level!=24){
                    int w=save_menu_get_message_width_or_zero(55);
                    save_menu_draw_message(55, x, py);
                    save_menu_draw_message(level, x+w+12, py);
                }
                break;
            }
            save_menu_set_text_color(0x80808080);
            switch(row){
            case 1:
                save_date_format_date_and_time((void *)text, (void *)(save_menu_get_slot_date(index)), 0);
                save_menu_draw_raw_text((void *)text, x+width-save_menu_get_message_width(text), py);
                break;
            case 2: {
                int w,length;
                save_menu_format_play_time(text,item->current_play_time);
                w=save_menu_get_message_width_or_zero(95);
                length=save_menu_get_message_width(text);
                save_menu_draw_message(95, x+width-w-4-length, py);
                save_menu_draw_raw_text((void *)text, x+width-length, py);
                break;
            }
            case 3: {
                int right,length;
                saveWidth=save_menu_get_message_width_or_zero(93);
                if(save_menu_is_japanese()) length=save_menu_get_number_width_wide(item->current_save_count);
                else length=save_menu_get_number_width(item->current_save_count);
                right=x+width;
                save_menu_draw_message(93, right-saveWidth-8-length, py);
                if(save_menu_is_japanese()) save_menu_draw_number_wide(item->current_save_count,right-length,py);
                else save_menu_draw_number(item->current_save_count,right-length,py);
                break;
            }
            }
        }
        break;
    }
    case 4: case 6: case 7: {
        int label,row;
        char *string;
        save_menu_set_text_color(0x80808080);
        for(row=0;row<4;row++){
            label=-1;
            string=0;
            switch(row){
            case 1:
                switch(state){
                case 4: case 7:
                    if(save_menu_state->show) label=101;
                    else label=save_menu_slot_state_messages[state];
                    break;
                case 6:
                    string=save_menu_version_error_text;
                    break;
                }
                break;
            }
            if(label>=0){
                int w=save_menu_get_message_width_or_zero(label);
                save_menu_draw_message(label, x+(width-w)/2, y+row*height/4);
            }else if(string){
                int w=save_menu_get_message_width(string);
                save_menu_draw_raw_text((void *)string, x+(width-w)/2, y+row*height/4);
            }
        }
        break;
    }
    case 8: {
        int label,row;
        save_menu_set_text_color(0x80808080);
        for(row=0;row<4;row++){
            label=-1;
            if(save_menu_state->save){
                switch(row){
                case 1:
                    switch(tick%3){
                    case 0: label=65; break;
                    case 1: label=61; break;
                    case 2: label=114; break;
                    }
                    sprintf(text,save_menu_space_size_format,save_menu_get_text_width_prefix(),save_menu_get_save_space(0));
                    message_set_slot_text(0,message_convert_text(text));
                    break;
                }
            }else{
                switch(row){
                case 1: label=65; break;
                }
            }
            if(label>=0){
                int w=save_menu_get_message_width_or_zero(label);
                save_menu_draw_message(label, x+(width-w)/2, y+row*height/4);
            }
        }
        break;
    }
    case 9: {
        int row;
        save_menu_set_text_color(0x80808080);
        for(row=0;row<4;row++){
            int label=-1;
            if(save_menu_state->save){
                switch(row){
                case 1:
                    switch(tick%3){
                    case 0: label=67; break;
                    case 1: label=61; break;
                    case 2: label=68; break;
                    }
                    sprintf(text,save_menu_space_size_format,save_menu_get_text_width_prefix(),save_menu_get_save_space(0));
                    message_set_slot_text(0,message_convert_text(text));
                    break;
                }
            }else{
                switch(row){
                case 1: label=67; break;
                }
            }
            if(label>=0){
                int w=save_menu_get_message_width_or_zero(label);
                save_menu_draw_message(label, x+(width-w)/2, y+row*height/4);
            }
        }
        break;
    }
    case 2: {
        int row;
        save_menu_set_text_color(0x80808080);
        for(row=0;row<4;row++){
            int label=-1;
            if(save_menu_state->save){
                if(full){
                    switch(row){
                    case 1:
                        switch(row){
                        case 1:
                            switch(tick%3){
                            case 0: label=66; break;
                            case 1: label=61; break;
                            case 2: label=68; break;
                            }
                            sprintf(text,save_menu_space_size_format,save_menu_get_text_width_prefix(),save_menu_get_save_space(0));
                            message_set_slot_text(0,message_convert_text(text));
                            break;
                        }
                        break;
                    }
                }else{
                    switch(row){
                    case 1: label=73; break;
                    }
                }
            }else{
                switch(row){
                case 1: label=84; break;
                }
            }
            if(label>=0){
                int w=save_menu_get_message_width_or_zero(label);
                save_menu_draw_message(label, x+(width-w)/2, y+row*height/4);
            }
        }
        break;
    }
    }
}

static int save_menu_get_option_count(void) { return (*(int **)0x01f6cd48)[515]; }

static int save_menu_get_option_index(void) { return (*(int **)0x01f6cd48)[514]; }

static int save_menu_get_option(int index) {
    extern Table *save_menu_state; if (0 <= index && index < save_menu_get_option_count()) return save_menu_state->items[index]; return 0; }

static int save_menu_get_selected_option(void) { return save_menu_get_option(save_menu_get_option_index()); }

static int save_menu_set_option_index(int index)
{
    int changed = (index ^ save_menu_get_option_index()) != 0;
    if (changed)
        (*(int **)0x01f6cd48)[514] = index;
    return changed;
}

static int save_menu_select_option(int entry)
{
    int count = save_menu_get_option_count();
    int index;
    for (index = 0; index < count; ++index) {
        if (entry == save_menu_get_option(index))
            break;
    }
    if (index < count)
        return save_menu_set_option_index(index);
    return 0;
}

static int save_menu_try_select_option(int p) { int v=save_menu_get_selected_option(); return p==v || save_menu_select_option(p)!=0; }

static int save_menu_is_auto_mode(void)
{
    extern State *save_menu_state;
    return (save_menu_state->status.bits.primary || save_menu_state->status.bits.fallback) && !save_menu_state->status.bits.disabled;
}

static int save_menu_needs_system_data(void)
{
    extern State_318b50 *save_menu_state;
    extern Selection_318b50 save_menu_kept_state;
    int allowed = (save_menu_kept_state.second != 0) ^ 1;
    if (allowed)
        allowed = (save_menu_state->status.bits.disabled != 0) ^ 1;
    return allowed;
}

int save_menu_get_auto_action(int active)
{
    int result = 0;
    if (active) {
        if (save_menu_try_select_option(0x1a))
            result = 0x1a;
        else if (save_menu_try_select_option(0x1b))
            result = 0x1b;
        else if (save_menu_try_select_option(0x1d))
            result = 0x1c;

        if (save_menu_is_auto_mode() || save_menu_needs_system_data()) {
            if (save_menu_try_select_option(0x0f))
                result = 0x11;
            else if (save_menu_try_select_option(0x11))
                result = 0x0a;
            else if (save_menu_try_select_option(0x20))
                result = 0x1f;
            else if (save_menu_try_select_option(0x0d))
                result = 0x0f;
            else if (save_menu_try_select_option(0x0e))
                result = 0x10;
            else if (save_menu_try_select_option(0x0f))
                result = 0x11;
            else if (save_menu_try_select_option(0x0c))
                result = 0x0e;
            else if (save_menu_try_select_option(0x1c))
                result = 0x1e;
            else if (save_menu_try_select_option(0x1e))
                result = 0x1e;
            else if (save_menu_try_select_option(0x1f))
                result = 0x1e;
            else if (save_menu_try_select_option(0x13))
                result = 0x1d;
        }
    }
    return result;
}

static Item *save_card_get_slot_info(int recordIndex,int itemIndex)
{
    extern State *save_menu_state;
    Record *record=&save_menu_state->records[recordIndex];
    if(itemIndex<0) return (Item *)&record->raw[0x30];
    return (Item *)(&record->raw[itemIndex*0x34]+0x74);
}

static Item *save_menu_get_slot_info(int itemIndex)
{
    return save_card_get_slot_info(save_menu_get_card(), itemIndex);
}

int save_card_find_usable(void)
{
    extern unsigned char *save_menu_state;
    int ret, result, counter;
    State_322a00 *state = (State_322a00 *)save_menu_state;

    counter = ++state->state.count;
    if (counter > 0) {
        ret = -1;
        if (((State_322a00 *)save_menu_state)->state.active)
            goto done;
    }
    ret = save_menu_get_card();
    ++ret;
    if (ret > 0)
        ret = 0;
    if (counter > 0) {
        if (save_card_check_all(1) == 0) {
            ((State_322a00 *)save_menu_state)->state.count = 0;
            ((State_322a00 *)save_menu_state)->state.active = 1;
            result = save_card_find_last_used();
            if (result >= 0) {
                ret = result;
                goto done;
            }
            result = save_card_find_newest();
            if (result >= 0) {
                ret = result;
                goto done;
            }
            goto done;
        }
        ret = -1;
    }
done:
    return ret;
}

/* SH3_RODATA 0x003c8640 */
int save_card_check_all(int select)
{
    extern State_318cf0 *save_menu_state;
    int i;
    int best=7;
    int usable=0,available=0,hasSave=0;
    int found=0,first=-1;
    int connected=0,candidateIndex=-1,restricted=0,mask=0;
    int statuses[1];
    if(!save_menu_state->status.bits.primary && !save_menu_state->status.bits.allow && save_menu_state->status.bits.restricted)
        restricted=1;
    for(i=0;i<1;i++){
        Record *r=&save_menu_state->records[i];
        Item *item=save_card_get_slot_info(i,-1);
        int priority=7;
        int status;
        if(!r->info.mode) item->state=8;
        else if(r->info.mode!=2) item->state=9;
        else if(!r->info.overridden) item->state=2;
        else if(!r->info.active) item->state=8;
        switch(item->state){
        case 0: case 1: case 3: case 4: case 5: case 6: case 7: default:
            if(!found){
                found=1;
                first=i;
            }
            /* fall through */
        case 2:
            connected=1;
            if(!r->info.overridden || save_card_has_space_to_create(i)){
                available=1;
                status=0;
                usable=1;
                if(candidateIndex<0) candidateIndex=i;
            }else status=5;
            break;
        case 10:
            connected=1;
            if(!hasSave){
                hasSave=1;
                candidateIndex=i;
            }
            if(save_card_can_fit_game_data(i)){
                status=0;
                if(!restricted && !usable) usable=1;
            }else status=3;
            break;
        case 8:
            priority=7;
            status=priority;
            break;
        case 9:
            priority=6;
            status=priority;
            break;
        }
        statuses[i]=status;
        if(priority<best){
            best=priority;
            if(select) save_menu_set_card(i);
        }
    }
    if(connected){
        if(restricted){
            if(hasSave) best=0;
            else if(available) best=0;
            else best=5;
        }else{
            if(hasSave) best=0;
            else if(available) best=0;
            else best=5;
        }
        if(select){
            if(candidateIndex>=0) i=candidateIndex;
            else{
                i=-1;
                if(found) i=first;
            }
            if(i>=0) save_menu_set_card(i);
        }
    }
    for(i=0;i<1;i++){
        if(best==statuses[i]) mask|=1<<i;
    }
    save_menu_state->mask=mask;
    return best;
}

void save_menu_draw_strip_packet(volatile int *r)
{
    u64 color0 = r[0], color1 = r[1], color2 = r[2], color3 = r[3];
    int order = r[4], count = r[5];
    unsigned short *p = (unsigned short *)r;
    unsigned short *start;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0, prevX, prevY, i;
    u64 v0, v1;
    p += 12;
    start = p;
    gs_packet_open(0x1000000000008000ULL, 14, ((256 - order) & 65535) - 65536, 15);
    EMIT(0x30000);
    EMIT(0x47);
    EMIT(12);
    EMIT(0);
    /* The original expects a nonzero first pair so that the cached values are established. */
    for (i = count; i > 0; --i) {
        prevX = x0; prevY = y0;
        x0 = p[0]; y0 = p[1];
        EMIT(color0);
        EMIT(1);
        if (prevX == x0 && prevY == y0) {
            EMIT(v0);
            EMIT(13);
        } else {
            v0 = XYZ(x0, y0);
            EMIT(v0);
            EMIT(5);
        }
        prevX = x1; prevY = y1;
        x1 = p[2]; y1 = p[3];
        p += 4;
        EMIT(color1);
        EMIT(1);
        if (prevX == x1 && prevY == y1) {
            EMIT(v1);
            EMIT(13);
        } else {
            v1 = XYZ(x1, y1);
            EMIT(v1);
            EMIT(5);
        }
    }
    /* The optional passes repeatedly read the original pair in this build. */
    if (color2) {
        EMIT(0x102);
        EMIT(0);
        y0 = x0 = 0;
        for (i = count; i > 0; --i) {
            prevX = x0; prevY = y0;
            x0 = start[0]; y0 = start[1];
            if (prevX != x0 || prevY != y0) {
                v0 = XYZ(x0, y0);
                EMIT(color2);
                EMIT(1);
                EMIT(v0);
                EMIT(5);
            }
        }
    }
    if (color3) {
        EMIT(0x102);
        EMIT(0);
        for (i = count; i > 0; --i) {
            x1 = start[0]; y1 = start[1];
            if (x0 != x1 || y0 != y1) {
                v1 = XYZ(x1, y1);
                EMIT(color3);
                EMIT(1);
                EMIT(v1);
                EMIT(5);
            }
        }
    }
    gs_packet_close();
}

int save_menu_queue_strip(Packet *pkt, int a1, int a2, int a3, int t0, int t1, int count, Entry *src) {
    int i;
    Entry *dst;
    pkt->f0 = a1;
    dst = (Entry *)pkt;
    pkt->f4 = a2;
    dst += 3;
    pkt->f8 = a3;
    pkt->fc = t0;
    pkt->f10 = t1;
    pkt->f14 = count;
    for (i = 0; i < count; i++) {
        dst->f0 = src[i].f0;
        dst->f2 = src[i].f2;
        dst->f4 = src[i].f4;
        dst->f6 = src[i].f6;
        dst++;
    }
    deferred_callback_add(save_menu_draw_strip_packet_alt, pkt, 1);
    return (int)dst - (int)pkt;
}

char *save_menu_init_card_shapes(char *buffer)
{
    int edgeIndex, edgeOffset, jointOffset, jointIndex;
    int edges, joints;

    save_menu_left_card_interior = (Line *)buffer;
    save_menu_left_card_edges = save_menu_card_edge_table;
    save_menu_right_card_edge_count = save_menu_left_card_edge_count = 36;
    save_menu_right_card_interior_count = save_menu_left_card_interior_count = 4;
    save_menu_right_card_edges = (Line *)(buffer = (char *)((Line *)buffer + (joints = 4)));
    save_menu_right_card_interior = (Line *)(buffer = (char *)((Line *)buffer + (edges = 36)));
    buffer = (char *)((Line *)buffer + (joints = 4));
    save_menu_left_card_interior[0].x0 = save_menu_left_card_edges[18].x0;
    save_menu_left_card_interior[0].y0 = save_menu_left_card_edges[18].y0;
    save_menu_left_card_interior[0].x1 = save_menu_left_card_edges[23].x0;
    save_menu_left_card_interior[0].y1 = save_menu_left_card_edges[23].y0;
    save_menu_left_card_interior[1].x0 = save_menu_left_card_edges[15].x0;
    save_menu_left_card_interior[1].y0 = save_menu_left_card_edges[15].y0;
    save_menu_left_card_interior[1].x1 = save_menu_left_card_edges[28].x0;
    save_menu_left_card_interior[1].y1 = save_menu_left_card_edges[28].y0;
    save_menu_left_card_interior[2].x0 = save_menu_left_card_edges[15].x0;
    save_menu_left_card_interior[2].y0 = save_menu_left_card_edges[15].y0;
    save_menu_left_card_interior[2].x1 = save_menu_left_card_edges[29].x0;
    save_menu_left_card_interior[2].y1 = save_menu_left_card_edges[29].y0;
    save_menu_left_card_interior[3].x0 = save_menu_left_card_edges[8].x0;
    save_menu_left_card_interior[3].y0 = save_menu_left_card_edges[8].y0;
    save_menu_left_card_interior[3].x1 = save_menu_left_card_edges[1].x0;
    save_menu_left_card_interior[3].y1 = save_menu_left_card_edges[1].y0;
    for (edgeIndex = 0, edgeOffset = 0; edgeIndex < save_menu_left_card_edge_count; edgeOffset += sizeof(Line)) {
        ++edgeIndex;
        ((Line *)((char *)save_menu_right_card_edges + edgeOffset))->x0 = -(short)((Line *)((char *)save_menu_left_card_edges + edgeOffset))->x0;
        ((Line *)((char *)save_menu_right_card_edges + edgeOffset))->y0 = ((Line *)((char *)save_menu_left_card_edges + edgeOffset))->y0;
        ((Line *)((char *)save_menu_right_card_edges + edgeOffset))->x1 = -(short)((Line *)((char *)save_menu_left_card_edges + edgeOffset))->x1;
        ((Line *)((char *)save_menu_right_card_edges + edgeOffset))->y1 = ((Line *)((char *)save_menu_left_card_edges + edgeOffset))->y1;
    }
    for (jointIndex = 0, jointOffset = 0; jointIndex < save_menu_left_card_interior_count; jointOffset += sizeof(Line)) {
        ++jointIndex;
        ((Line *)((char *)save_menu_right_card_interior + jointOffset))->x0 = -(short)((Line *)((char *)save_menu_left_card_interior + jointOffset))->x0;
        ((Line *)((char *)save_menu_right_card_interior + jointOffset))->y0 = ((Line *)((char *)save_menu_left_card_interior + jointOffset))->y0;
        ((Line *)((char *)save_menu_right_card_interior + jointOffset))->x1 = -(short)((Line *)((char *)save_menu_left_card_interior + jointOffset))->x1;
        ((Line *)((char *)save_menu_right_card_interior + jointOffset))->y1 = ((Line *)((char *)save_menu_left_card_interior + jointOffset))->y1;
    }
    return buffer;
}

/* Field types and callback signatures are inferred from register use. */

int save_menu_compare_message_key(unsigned char * object0, unsigned char * object1)
{
    short value0;
    short value1;

    value0 = *(short *)(object0);
    value1 = *(short *)(object1);
    return (value0 - value1);
}

int save_menu_lookup_message(short id, short *out2, int *out4, int *sorted, void *arr, int count) {
    Entry_318510 key;
    Entry_318510 *found;

    if (*sorted == 0) {
        qsort(arr, count, 8, save_menu_compare_message_key_alt);
        *sorted = 1;
    }
    key.id = id;
    found = bsearch(&key, arr, count, 8, save_menu_compare_message_key_alt);
    if (found != 0) {
        if (out2 != 0) {
            *out2 = found->f2;
        }
        if (out4 != 0) {
            *out4 = found->f4;
        }
    }
    return found != 0;
}

float save_menu_lerp(float a, float b, float t) { return b + t * (a - b); }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int save_menu_lerp_int(float arg0,int arg1,int arg2)
{
    return (int)((float)arg2 + arg0 * ((float)arg1 - (float)arg2));
}

int save_menu_is_button_pressed(int code)
{
    unsigned int primary, alternate, bit;
    int channel, result;

    switch (code) {
    default:
        bit = 1;
        goto ordinary;
    case 0x17:
    case 0x14:
    case 0x16:
    case 0x15:
        break;
    }
    switch (code) {
    default:
        channel = 0;
        goto lookup;
    case 0x17:
        primary = 0x2000;
        alternate = 0x2000000;
        break;
    case 0x14:
        primary = 0x1000;
        alternate = 0x1000000;
        break;
    case 0x16:
        primary = 0x8000;
        alternate = 0x8000000;
        break;
    case 0x15:
        primary = 0x4000;
        alternate = 0x4000000;
        break;
    }
    channel = 0;
lookup:
    result = pad_is_button_on(channel, 1, primary) != 0;
    if (!result)
        result = pad_is_button_on(0, 1, alternate) != 0;
    return result;
ordinary:
    return pad_is_action_on_in_mode(0, 0, bit, bit << code);
}

int save_menu_is_button_held(int code)
{
    unsigned int primary, alternate, bit;
    int channel, result;

    switch (code) {
    default:
        bit = 1;
        goto ordinary;
    case 0x17:
    case 0x14:
    case 0x16:
    case 0x15:
        break;
    }
    switch (code) {
    default:
        channel = 0;
        goto lookup;
    case 0x17:
        primary = 0x2000;
        alternate = 0x2000000;
        break;
    case 0x14:
        primary = 0x1000;
        alternate = 0x1000000;
        break;
    case 0x16:
        primary = 0x8000;
        alternate = 0x8000000;
        break;
    case 0x15:
        primary = 0x4000;
        alternate = 0x4000000;
        break;
    }
    channel = 0;
lookup:
    result = pad_is_button_on(channel, 0, primary) != 0;
    if (!result)
        result = pad_is_button_on(0, 0, alternate) != 0;
    return result;
ordinary:
    return pad_is_action_on_in_mode(0, 0, 0, bit << code);
}

int save_menu_is_button_repeated(int code)
{
    int primary, alternate;
    int result, channel, bank;

    switch (code) {
    default:
        bank = 0;
        goto ordinary;
    case 0x17:
    case 0x14:
    case 0x16:
    case 0x15:
        break;
    }
    switch (code) {
    default:
        channel = 0;
        goto lookup;
    case 0x17:
        primary = 13;
        alternate = 25;
        break;
    case 0x14:
        primary = 12;
        alternate = 24;
        break;
    case 0x16:
        primary = 15;
        alternate = 27;
        break;
    case 0x15:
        primary = 14;
        alternate = 26;
        break;
    }
    channel = 0;
lookup:
    result = pad_is_button_repeated(channel, primary) != 0;
    if (!result)
        result = pad_is_button_repeated(0, alternate) != 0;
    return result;
ordinary:
    return pad_is_action_repeated(bank, 0, code);
}

void save_menu_enable_auto_mode(int enabled)
{
    extern State_318a10 *save_menu_state;
    extern Selection_318a10 save_menu_kept_state;
    if (enabled) {
        State_318a10 *s = save_menu_state;
        if (s->primary || s->fallback || !save_menu_kept_state.active)
            s->disabled = 0;
    }
}

 int save_menu_is_auto_system_check(void) {
    extern char *save_menu_state; B *p=(B *)(save_menu_state+0x801); int r=p->a!=0; if(r) r=(p->c!=0)^1; return r; }

int save_menu_is_system_only(void) {
    extern B_318b10 *save_menu_state; B_318b10 *p=save_menu_state; int r=p->h!=0; if (!r) r=p->j!=0; return r; }

void save_menu_mark_system_data_ready(int x)
{
    extern Flags save_menu_kept_state;
    if (x) save_menu_kept_state.flag = 1;
}

int save_menu_show_alt_card(int value)
{
    extern State_318a10 *save_menu_state;
    int changed;

    value = value != 0;
    changed = save_menu_state->alternate != value;
    if (changed) save_menu_state->alternate = value;
    return changed;
}

static int save_card_get_port_code(int slot)
{
    switch (slot) {
    case 0: return 0;
    case 1: return 16;
    default: return -1;
    }
}

static int save_menu_get_port_code(void)
{
    return save_card_get_port_code(save_menu_get_card());
}

/* Global type and signature provisional. */ int save_menu_get_info_column(void) { return (*(int **)0x1f6cd48)[513]; }

int save_slot_is_valid(int x) {
    if (x < 0) {
        return x == -1;
    }
    return x >= 0 && x < 40;
}

static int save_slot_index_to_number(int x) {
    if (x < 0) {
        return x;
    }
    return x + 1;
}

int save_slot_number_to_index(int x) { if(x<0) return x; return (x+99)%100; }

/* SH3_RODATA 0x003c8410 */
int save_menu_is_japanese(void)
{
    unsigned uVar1;
    int iVar2;

    uVar1 = option_get_language();
    switch(uVar1 & 0xff) {
    case 0:
        iVar2 = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        iVar2 = 0;
        break;
    default:
        iVar2 = 0;
    }
    return iVar2;
}

char *save_menu_get_text_width_prefix(void) {
    extern char save_menu_default_text_prefix[]; if (save_menu_is_japanese()) return save_menu_japanese_text_prefix; return save_menu_default_text_prefix; }

static unsigned save_date_bcd_to_int(unsigned x) { unsigned a=0,b=1; for (; x; x>>=4) { a+=(x&15)*b; b*=10; } return a; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int save_date_int_to_bcd(unsigned arg0)
{
    int iVar1;
    int iVar2;

    iVar1 = 0;
    iVar2 = 1;
    for (; arg0 != 0; arg0 = (unsigned)(int)((arg0 & 0xffffffff) / 10)) {
        iVar1 = iVar1 + (int)(arg0 % 10u) * iVar2;
        iVar2 = iVar2 << 4;
    }
    return iVar1;
}

#define true 1
#define false 0
void save_date_copy(S12 *a0, S12 *a1) {
    *a0 = *a1;
}
#undef true
#undef false

void save_date_clear(int arg0)
{
    memset(arg0, 0, 8);
}

int save_date_compare(S12 *arg0, S12 *arg1) {
    unsigned long long k0;
    unsigned long long k1;
    int result;
    S12 tmp;
    tmp = *arg0;
    *(char *)&tmp = 0;
    memcpy(&k0, &tmp, 8);
    tmp = *arg1;
    *(char *)&tmp = 0;
    memcpy(&k1, &tmp, 8);
    result = k0 > k1;
    if (!result) {
        result = -(k0 < k1);
    }
    return result;
}

void save_date_to_local(Date *a0, Date *a1) {
    extern int save_date_bcd_to_int(unsigned char);
    Date319 d;
    d.year = save_date_int_to_bcd(a1->year % 100);
    d.month = save_date_int_to_bcd(a1->month);
    d.day = save_date_int_to_bcd(a1->day);
    d.hour = save_date_int_to_bcd(a1->hour);
    d.min = save_date_int_to_bcd(a1->min);
    d.sec = save_date_int_to_bcd(a1->second);
    system_config_convert_to_local_time(&d);
    a0->year = (unsigned short)(save_date_bcd_to_int(d.year) + 2000);
    a0->month = save_date_bcd_to_int(d.month);
    a0->day = save_date_bcd_to_int(d.day);
    a0->hour = save_date_bcd_to_int(d.hour);
    a0->min = save_date_bcd_to_int(d.min);
    a0->second = save_date_bcd_to_int(d.sec);
    if (d.year == 0x99 && (a1->year % 100) == 0) {
        a0->year -= 100;
    }
    if (d.year == 0 && (a1->year % 100) == 99) {
        a0->year += 100;
    }
}

int save_date_format_date(char *buf, unsigned int year, int month, int day, int flag) {
    extern int sprintf(char *, const char *, unsigned int, int, int);
    if (flag != 0) {
        year %= 100u;
        switch (system_config_get_date_format()) {
        case 0:
            sprintf(buf, save_date_two_digit_year_format, year, month, day);
            break;
        case 1:
            sprintf(buf, save_date_two_digit_year_format, month, day, year);
            break;
        case 2:
            sprintf(buf, save_date_two_digit_year_format, day, month, year);
            break;
        }
        return 8;
    } else {
        switch (system_config_get_date_format()) {
        case 0:
            sprintf(buf, save_date_year_first_format, year, month, day);
            break;
        case 1:
            sprintf(buf, save_date_year_last_format, month, day, year);
            break;
        case 2:
            sprintf(buf, save_date_year_last_format, day, month, year);
            break;
        }
        return 10;
    }
}

int save_date_format_time(char *a0, int a1, int a2, int a3, int t0) {
    extern void sprintf(char *, const char *, ...);
    if (t0 != 0) {
        if (system_config_get_time_format() == 0) {
            sprintf(a0, save_date_short_time_format, a1, a2);
            return 5;
        }
        sprintf(a0, save_date_short_time_12h_format, ((unsigned int)(a1 + 11) % 12) + 1, a2, ((unsigned int)a1 < 12) ? 'A' : 'P');
        return 9;
    } else {
        if (system_config_get_time_format() == 0) {
            sprintf(a0, save_date_long_time_format, a1, a2, a3);
            return 8;
        }
        sprintf(a0, save_date_long_time_12h_format, ((unsigned int)(a1 + 11) % 12) + 1, a2, a3, ((unsigned int)a1 < 12) ? 'A' : 'P');
        return 12;
    }
}

int save_date_format_date_and_time(char *a0, char *a1, int a2) {
    extern const char save_menu_default_text_prefix[];
    int n = 0;
    Date info;
    save_date_to_local(&info, (Date *)a1);
    n += string_copy_get_length((void *)a0, (void *)save_menu_default_text_prefix);
    n += save_date_format_date(a0 + n, info.year, info.month, info.day, a2);
    n += string_copy_get_length((void *)(a0 + n), (void *)save_date_time_separator_text);
    n += save_date_format_time(a0 + n, info.hour, info.min, info.second, a2);
    return n;
}

int save_date_format_date_only(char *out, const Date *input, int format)
{
    extern char save_menu_default_text_prefix[];
    Date t;
    int length = 0;
    save_date_to_local(&t, (Date *)input);
    length += string_copy_get_length((void *)out, (void *)save_menu_default_text_prefix);
    length += save_date_format_date(out + length, t.year, t.month, t.day, format);
    return length;
}

int save_date_format_time_only(char *out, const Date *input, int format)
{
    extern char save_menu_default_text_prefix[];
    Date t;
    int length = 0;
    save_date_to_local(&t, (Date *)input);
    length += string_copy_get_length((void *)out, (void *)save_menu_default_text_prefix);
    length += save_date_format_time(out + length, t.hour, t.min, t.second, format);
    return length;
}

void save_menu_format_play_time(char *text, int time)
{
    int seconds = time % 60;
    int minutes = (time / 60) % 60;

    if (time / 3600 > 0) {
        time /= 3600;
        sprintf(text, save_menu_play_time_hours_format, time, minutes, seconds);
    } else {
        sprintf(text, save_menu_play_time_minutes_format, minutes, seconds);
    }
    string_length(text);
}

int save_menu_get_action_level_text(short *a, char *unused, short c, int unused4) {
    int tmp; save_menu_lookup_message(c,a,&tmp,(int *)save_menu_action_level_table_is_sorted,save_menu_action_level_message_table,14); return 0; }

int save_menu_get_riddle_level_text(short *a, char *unused, short c, int unused4) {
    int tmp; save_menu_lookup_message(c,a,&tmp,(int *)save_menu_riddle_level_table_is_sorted,save_menu_riddle_level_message_table,4); return 0; }

 int save_menu_can_fit_new_file(void) { return save_card_can_fit_new_file(save_menu_get_card()); }

static int save_menu_has_space_to_create(void) { return save_card_has_space_to_create(save_menu_get_card()); }

static Stamp *save_card_get_slot_date(int recordIndex, int itemIndex)
{
    extern State_318b50 *save_menu_state;
    Record_318b50 *record = &save_menu_state->records[recordIndex];
    if (itemIndex < 0)
        return (Stamp *)&record->raw[0x44];
    return (Stamp *)(&record->raw[itemIndex * 0x34] + 0x88);
}

static Stamp *save_menu_get_slot_date(int itemIndex)
{
    return save_card_get_slot_date(save_menu_get_card(), itemIndex);
}

/* Assumes a word-aligned record, even the shortest payload containing
   at least one complete word. Sum wraps as unsigned. The caller sets a1
   to the slot index even though the helper ignores this argument. */
static int save_data_scramble(unsigned *data, int length)
{
    unsigned word;
    int size;
    int i;

    size = length & ~3;
    word = data[(size >> 2) - 1];
    i = 0;
    goto check;
process:
    word = (word << 5) | (word >> 27);
    word += 0xa493c5d6U;
    word ^= *data;
    *data = word;
    ++data;
    i += 4;
check:
    if (i < size) goto process;
    return i;
}

/* Save block scrambling. Each word is mixed with its rotated neighbour,
 * walking from the last word to the first. Names are provisional.
 */
static int save_data_unscramble(unsigned int *data, unsigned int size)
{
    unsigned int *p;
    unsigned int length;
    int i;

    length = size & ~3;
    p = data + (length / 4 - 1);
    for (i = 0; i < (int)length; i += 4) {
        unsigned int previous;
        if (p == data)
            previous = p[length / 4 - 1];
        else
            previous = p[-1];
        *p ^= ((previous << 5) | (previous >> 27)) + 0xa493c5d6;
        --p;
    }

    return i;
}

static unsigned save_data_get_checksum(unsigned *words,int size)
{
    int i;
    unsigned sum=0;
    for(i=0;i<(size&~3);i+=4) sum+=*words++;
    return sum;
}

static int save_data_seal(Item_319fa0 *header,int index)
{
    unsigned sum;
    header->check=0;
    sum=save_data_get_checksum((unsigned *)header,header->data+header->size);
    header->check=(sum<<1)|1;
    save_data_scramble((unsigned *)((char *)header+header->data),header->size);
    return 1;
}

int save_data_unseal(Header *header, int mode)
{
    int checksum = header->checksum;
    int valid = 1;

    if (checksum != 0) {
        save_data_unscramble((unsigned int *)((char *)header + header->offset), header->size);
        header->checksum = 0;
        valid = (checksum & ~1) == save_data_get_checksum((unsigned *)header, header->offset + header->size) << 1;
    }
    if (valid) {
        if (mode < 0)
            valid = header->version == 10;
        else
            valid = header->version >= 10;
    }
    return valid;
}

int save_data_unpack(int arg0,void *arg1)
{
    if (arg0 < 0) {
        return save_data_unpack_system(arg1);
    }
    else {
        return save_data_restore_game(arg1, 0);
    }
}

int save_data_pack(int arg0,int arg1)
{
    int uVar1;

    if (arg0 < 0) {
        save_data_pack_system((void *)arg1);
        uVar1 = 0x34;
    }
    else {
        save_data_store_game((void *)arg1);
        uVar1 = 0x1520;
    }
    return uVar1;
}

int save_data_load_block(int arg0,int arg1)
{
    int uVar1;

    uVar1 = 0;
    if (arg1 != 0) {
        uVar1 = save_data_unpack(arg0,(char *)arg1 + *(int *)((int)arg1 + 8));
    }
    return uVar1;
}

int save_data_build_block(int arg0, int arg1, int arg2)
{
    return save_data_make_block(arg0, (Header_31a220 *)arg1, 0, arg2);
}

int save_data_get_block_size(int arg0)
{
    return save_data_make_block(arg0, (Header_31a220 *)0, 1, 0);
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */

static void save_info_unpack_location(int arg0,int arg1,int arg2)
{
    unsigned uVar1;
    unsigned uVar2;

    uVar2 = (int)(unsigned)arg0 >> 8 & 0xff;
    uVar1 = (unsigned)arg0 & 0xff;
    if (uVar2 == 0) {
        uVar1 = uVar1 - 10;
    }
    if (arg1 != 0) {
        *(unsigned *)arg1 = uVar1;
    }
    if (arg2 != 0) {
        *(unsigned *)arg2 = uVar2;
    }
}

/* SH3_RODATA 0x003c8430 */
int save_menu_build_card_options(void)
{
    extern State_31a4b0 *save_menu_state;
    extern Item *save_menu_get_slot_info(int);
    extern void *save_menu_get_slot_date(int);
    Record *record=&save_menu_state->records[save_menu_get_card()];
    int count=0;
    if(!save_menu_is_auto_check()) save_menu_state->items[count++]=11;
    if(!record->info.active || !record->info.mode){
        if(save_menu_is_auto_mode()) save_menu_state->items[count++]=26;
        else save_menu_state->items[count++]=10;
    }else if(record->info.mode!=2){
        if(save_menu_is_auto_mode()) save_menu_state->items[count++]=27;
        else save_menu_state->items[count++]=10;
    }else if(!record->info.overridden){
        if(save_menu_is_auto_mode()){
            if(save_menu_state->status.bits.extended) save_menu_state->items[count++]=32;
            else save_menu_state->items[count++]=28;
        }else{
            save_menu_state->items[count++]=10;
            save_menu_state->items[count++]=21;
        }
    }else{
        int state=save_menu_get_slot_info(-1)->state;
        if(state>=10) state=10;
        switch(state){
        case 0: case 1: case 3: case 4: case 5: case 6: case 7: default:
            if(save_menu_is_auto_mode()){
                if(save_menu_state->status.bits.extended) save_menu_state->items[count++]=19;
                else save_menu_state->items[count++]=30;
            }else save_menu_state->items[count++]=18;
            break;
        case 10:
            if(save_menu_is_auto_mode()){
                if(!save_menu_state->status.bits.extended) save_menu_state->items[count++]=31;
                else if(save_menu_state->status.bits.primary) save_menu_state->items[count++]=17;
                else if(!save_date_compare((S12 *)save_menu_kept_system_save_date,(S12 *)(save_menu_get_slot_date(-1)))) save_menu_state->items[count++]=13;
                else if(save_menu_state->status.bits.skip) save_menu_state->items[count++]=13;
                else if(save_menu_needs_system_data()) save_menu_state->items[count++]=15;
                else if(save_date_compare((S12 *)save_menu_kept_system_save_date,(S12 *)(save_menu_get_slot_date(-1)))<0) save_menu_state->items[count++]=15;
                else save_menu_state->items[count++]=12;
            }else{
                if(!save_menu_state->status.bits.primary) save_menu_state->items[count++]=12;
                if(!save_menu_state->status.bits.skip) save_menu_state->items[count++]=16;
            }
            break;
        case 2:
            if(!save_menu_state->records[save_menu_get_card()].info.overridden) save_menu_state->items[count++]=21;
            else if(save_menu_can_fit_new_file()){
                if(save_menu_is_auto_system_check() && save_menu_state->status.bits.extended) save_menu_state->items[count++]=14;
                else if(save_menu_is_auto_mode()) save_menu_state->items[count++]=30;
                else save_menu_state->items[count++]=20;
            }else if(save_menu_is_auto_mode()) save_menu_state->items[count++]=29;
            break;
        case 8: case 9: break;
        }
    }
    if(save_menu_state->status.bits.primary) save_menu_state->items[count++]=25;
    else save_menu_state->items[count++]=24;
    save_menu_state->count=count;
    save_menu_state->selection=0;
    return count;
}

static int save_slot_can_load(Item *item)
{
    extern State *save_menu_state;
    int result=save_info_is_location_valid(item->state);
    return (save_menu_state->status.bytes.action_flags & 1) != 0 && result != 0;
}

static int save_slot_can_offer_option_8(Item *item)
{
    extern State *save_menu_state;
    int result=save_info_is_location_valid(item->state);
    int enabled=((unsigned long long)save_menu_state->status.bytes.action_flags<<59>>63)!=0;
    if(enabled) enabled=result!=0;
    return enabled;
}

static int save_menu_build_slot_options(void)
{
    extern State *save_menu_state;
    Item *item=save_menu_get_slot_info(save_menu_get_cursor_slot());
    Record *record=&save_menu_state->records[save_menu_get_card()];
    Item *system;
    int count=0;
    save_info_is_location_valid(item->state);
    system=save_menu_get_slot_info(-1);
    if(save_slot_can_load(item)) save_menu_state->items[count++]=2;
    if(!save_slot_is_card_unusable(item)){
        if(system->state==4 || system->state==6 || system->state==7)
            save_menu_state->items[count++]=18;
        else if(save_slot_can_save(item)){
            if(!record->info.overridden) save_menu_state->items[count++]=7;
            else if(system->state==2){
                if(save_menu_has_space_to_create()) save_menu_state->items[count++]=5;
                else if(save_menu_is_auto_mode()) save_menu_state->items[count++]=29;
            }else if(save_slot_is_empty(item)) save_menu_state->items[count++]=3;
            else save_menu_state->items[count++]=4;
        }
    }
    if(save_slot_can_offer_option_8(item)) save_menu_state->items[count++]=8;
    if(save_slot_can_delete(item)) save_menu_state->items[count++]=9;
    if(count>0) save_menu_state->items[count++]=1;
    save_menu_state->count=count;
    save_menu_state->selection=0;
    return count;
}

int save_menu_move_option(int step)
{
    int active = step != 0;
    if (active) {
        int position = save_menu_get_option_index();
        int count = save_menu_get_option_count();
        save_menu_set_option_index(save_menu_wrap_index(position, step, 0, count - 1));
    }
    return active;
}

void save_menu_select_default_slot(void)
{
    extern void memset(Stamp *, int, int);
    extern State *save_menu_state;
    Stamp empty, bestStamp;
    Stamp *stamp;
    int i, selected, fallback;
    Item *item;
    unsigned int flags;

    selected = -1;
    fallback = selected;
    memset(&empty, 0, sizeof(empty));
    for (i = 0; i < 40; ++i) {
        item = save_menu_get_slot_info(i);
        stamp = save_menu_get_slot_date(i);
        if (save_slot_can_save(item) || save_slot_can_load(item)) {
            if (save_slot_is_empty(item))
                stamp = &empty;
            else if ((save_menu_state->status.bytes.action_flags & 1) &&
                     save_date_compare((S12 *)save_menu_kept_game_save_date, (S12 *)stamp) == 0) {
                selected = i;
                break;
            }

            flags = save_menu_state->status.bytes.action_flags;
            if (((unsigned long long)flags << 62) >> 63) {
                if (fallback < 0 || save_date_compare((S12 *)stamp, (S12 *)&bestStamp) < 0) {
                    save_date_copy((S12 *)&bestStamp, (S12 *)stamp);
                    fallback = i;
                }
            } else if (flags & 1) {
                if (fallback < 0 || save_date_compare((S12 *)stamp, (S12 *)&bestStamp) > 0) {
                    save_date_copy((S12 *)&bestStamp, (S12 *)stamp);
                    fallback = i;
                }
            }
        }
    }
    if (selected >= 0) {
        save_menu_set_cursor_slot(selected);
        return;
    }
    if (fallback >= 0)
        save_menu_set_cursor_slot(fallback);
    else
        save_menu_set_cursor_slot(0);
}

void save_menu_restart_change_timer(void) {
    extern float *save_menu_state; save_menu_state[551] = 1.0f; }

static int save_flag_bit_to_id(int i) { if(0<=i && i<8) return save_flag_bit_id_table[i]; return i; }

static int save_flag_id_to_bit(int number)
{
    int index, result;

    index = result = 0;
    for (; index < 8; index++) {
        if (save_flag_bit_to_id(index) == number)
            break;
    }
    result = index < 8 ? index : number;
    return result;
}

/* Tests the flag that belongs to a number in a bit set. */
static int save_flag_get(unsigned int *flags, int number)
{
    unsigned int index = save_flag_id_to_bit(number);

    return (flags[index >> 5] & (1u << (index & 0x1f))) != 0;
}

/* Sets the flag that belongs to a number and returns its previous state. */
int save_flag_set(unsigned int *flags, int number)
{
    int previous = save_flag_get(flags, number);

    if (previous == 0) {
        unsigned int index = save_flag_id_to_bit(number);

        flags[index >> 5] |= 1u << (index & 0x1f);
    }
    return previous;
}

/* Clears the flag that belongs to a number. Returns whether it was set. */
int save_flag_clear(unsigned int *flags, int number)
{
    int was_set = save_flag_get(flags, number);

    if (was_set) {
        unsigned int index = save_flag_id_to_bit(number);

        flags[index >> 5] &= ~(1u << (index & 0x1f));
    }
    return was_set;
}

static int save_info_has_flag(Object *p,unsigned i) { if (i<p->current_flag_word_count*32) return save_flag_get((unsigned int *)p->data,i); return 0; }

void save_info_reset(int *arg0,int arg1)
{
    extern int memset(void *, int, int);
    int iVar1;
    int *puVar2;
    int *puVar3;
    int auStack_40 [16];

    iVar1 = 0xd;
    puVar2 = auStack_40;
    puVar3 = arg0;
    do {
        iVar1 = iVar1 + -1;
        *puVar2 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar2 = puVar2 + 1;
    } while (0 < iVar1);
    memset(arg0,0,0x34);
    ((Item *)arg0)->state = arg1;
    *arg0 = auStack_40[0];
    arg0[1] = auStack_40[1];
    arg0[2] = auStack_40[2];
    arg0[3] = auStack_40[3];
}

/* Field names are provisional. */
int save_info_init_system(int handle)
{
    extern Request_31b5f0 save_menu_kept_system_info;
    int length = save_data_get_header_size();
    int alignedLength = (length + 0x3f) & ~0x3f;
    int offset = save_data_get_content_size(-1);
    Request_31b5f0 *record = &save_menu_kept_system_info;
    if (handle)
        record->handle = handle;
    record->state = 10;
    record->length = length;
    record->alignedLength = alignedLength;
    record->offset = offset;
    return 1;
}

void save_info_set_location_if_empty(char *a0) {
    extern unsigned short save_info_pack_location(int, int);
    float pos[4];
    int id;
    int r;

    if (*(unsigned short *)(a0 + 0x26) != 0) {
        return;
    }
    player_get_position(pos);
    id = map_get_area();
    if (id == 0xC) {
        r = map_find_split_number(pos[0], pos[2]);
    } else {
        r = map_room_cell_from_position(pos[0], pos[2]);
    }
    *(unsigned short *)(a0 + 0x26) = save_info_pack_location(r, id);
}

/* SH3_RODATA 0x003c8480 */
void save_menu_init(char *buffer,int unused,int type)
{
    extern Options save_menu_kept_state;
    extern State_31b880 *save_menu_state;
    extern void *memset(void *,int,int);
    int save=0,allow=0,active=0;
    short message=-1;
    int command=0;
    int lock=0,show=0,load=0;
    int paths=0,prompt=0,option=0,system=0,game=0;
    switch(type){
    case 0:
        lock=1;
        active=1;
        load=1;
        allow=1;
        command=-2;
        break;
    case 3:
        active=1;
        load=1;
        allow=1;
        command=-3;
        break;
    case 1:
        active=1;
        load=1;
        allow=1;
        command=-4;
        break;
    case 2:
        active=1;
        load=1;
        allow=1;
        message=110;
        command=-4;
        break;
    case 9:
        active=1;
        load=1;
        allow=1;
        command=-3;
        break;
    case 4:
        show=1;
        paths=1;
        command=-1;
        break;
    case 5:
        save=1;
        paths=1;
        break;
    case 6:
        active=1;
        save=1;
        allow=1;
        paths=1;
        option=1;
        message=103;
        command=-5;
        break;
    case 7:
        active=1;
        load=1;
        allow=1;
        option=1;
        system=1;
        message=103;
        command=-5;
        break;
    case 8:
        save=1;
        paths=1;
        option=1;
        game=1;
        command=-5;
        break;
    case 10:
        save=1;
        show=1;
        allow=1;
        paths=1;
        prompt=1;
        break;
    }
    if(save_menu_kept_state.active && !show){
        active=1;
        allow=1;
    }
    if(active) save_menu_kept_state.active=1;
    save_menu_state=(State_31b880 *)buffer;
    buffer=(char *)((State_31b880 *)buffer+1);
    memset(save_menu_state,0,sizeof(State_31b880));
    save_menu_state->show=show;
    save_menu_state->save=save;
    save_menu_state->allow=allow;
    save_menu_state->paths=paths;
    save_menu_state->lock=lock;
    save_menu_state->active=active;
    save_menu_state->load=load;
    save_menu_state->option=option;
    save_menu_state->prompt=prompt;
    save_menu_state->nav=1;
    save_menu_state->command=command;
    save_menu_state->system=system;
    save_menu_state->game=game;
    save_menu_state->initialized=1;
    if(message<0) message=61;
    save_menu_state->message=message;
    save_menu_state->mode=save_menu_is_auto_check()!=0;
    save_menu_show_alt_card(0);
    save_menu_state->records=save_menu_kept_card;
    if(save) save_info_update_current();
    else save_menu_kept_state.changed=0;
    save_menu_state->scratch=buffer;
    save_menu_init_card_shapes(buffer+(save_menu_state->size=0x800));
    save_info_init_system(0x20021021);
}

void save_menu_update_timers(void)
{
    extern Menu *save_menu_state;
    float delta = frame_get_seconds();

    if ((save_menu_state->change_timer -= 10.0f * delta) < 0.0f)
        save_menu_state->change_timer = 0.0f;
    if ((save_menu_state->message_delay -= delta) < 0.0f)
        save_menu_state->message_delay = 0.0f;
    if ((save_menu_state->pulse_clock += delta) > 86400.0f)
        save_menu_state->pulse_clock -= 86400.0f;
    if ((save_menu_state->message_seconds += delta) > 86400.0f)
        save_menu_state->message_seconds -= 86400.0f;
}

void save_card_invalidate(int index)
{
    extern Menu *save_menu_state;
    save_menu_state->cards[index].card_stamp = 0;
    save_menu_state->cards[index].slots_read_stamp = 0;
    save_menu_state->cards[index].system_read_stamp = 0;
}

 void save_menu_invalidate_card(void) {
    save_card_invalidate(save_menu_get_card()); }

int save_menu_is_request_pending(void) {
    extern Menu *save_menu_state;
    int ret = 0;
    if (save_menu_state->card_request != 0) {
        if (mc_server_is_request_done(save_menu_state->card_request, 0) != 0) {
            save_menu_state->last_card_request = save_menu_state->card_request;
            save_menu_state->card_request = 0;
        } else {
            ret = 1;
        }
    }
    return ret;
}

int save_menu_check_card(void) {
    extern struct Global31B *save_menu_state;
    extern void mc_server_get_card_state(int, int, struct State31B *);
    extern void mc_server_get_selection(struct Info31B *);
    struct Info31B info;
    struct State31B st;
    int ret = 0;
    int record = save_menu_get_card();
    int r = save_menu_get_port_code();
    int s1 = (r >> 4) & 0xf;
    int s2 = r & 0xf;
    struct State31B *s3 = (struct State31B *)(save_menu_state->cards + record * 0xa78 + 0x10);
    if (save_menu_is_request_pending() != 0) {
        goto done;
    }
    mc_server_get_card_state(s1, s2, &st);
    switch (st.f04) {
    case 1:
    case 0:
        break;
    default:
        goto done;
    }
    if (s3->f00 == st.f00) {
        if (s3->card_stamp == st.card_stamp && s3->card_kind == st.card_kind) {
            mc_server_get_selection(&info);
            if (info.f00 != 0) {
                if (info.f04 == s1 && info.f08 == s2) {
                    ret = 1;
                } else {
                    save_menu_state->card_request = mc_server_request_deselect(info.f04, info.f08);
                }
            } else {
                if (s3->f00 != 0 && (s3->card_kind == 2 || s3->is_formatted == 0)) {
                    save_menu_state->card_request = mc_server_request_select(s1, s2);
                } else {
                    ret = 1;
                }
            }
        }
    }
    *s3 = st;
done:
    return ret;
}

void save_menu_set_question_text(int arg0, int arg1, int arg2) {
    extern State_31c0d0 *save_menu_state;
    extern void debug_printf(int *, int);
    if (save_menu_logged_question_first_text != arg0) {
        debug_printf(&save_menu_log_line_format, arg0);
        save_menu_logged_question_first_text = arg0;
    }
    if (save_menu_logged_question_second_text != arg1) {
        debug_printf(&save_menu_log_line_format, arg1);
        save_menu_logged_question_second_text = arg1;
    }
    save_menu_state->f864 = arg0;
    save_menu_state->f868 = arg1;
    save_menu_state->f894 = -1;
    save_menu_state->f896 = -1;
    save_menu_state->f898 = -1;
    save_menu_state->f800_6 = (arg2 != 0);
}

void save_menu_set_question(short a0, short a1, short a2, int a3) {
    extern State_31c1c0 *save_menu_state;
    int ids[3];
    int i, j;
    char buf[0x50];
    save_menu_state->f864 = 0;
    ids[0] = a0;
    ids[1] = a1;
    ids[2] = a2;
    save_menu_state->f894[0] = -1;
    save_menu_state->f894[1] = -1;
    save_menu_state->f894[2] = -1;
    i = 0;
    j = 0;
    while (i < 3 && j < 3) {
        int span;
        if (!save_menu_is_auto_check() && ids[j] >= 0) {
            void *p = message_get_entry((void *)save_menu_state->f850, (unsigned short)ids[j]);
            span = message_get_line_widths(buf, p);
        } else {
            span = 1;
        }
        save_menu_state->f894[i] = (short)ids[j];
        j++;
        while (span > 0 && ids[j] < 0) {
            i++;
            span--;
            j++;
        }
        i += span;
    }
    save_menu_state->f800_6 = (a3 != 0);
}

void save_menu_set_message_text(int mode)
{
    extern Menu *save_menu_state;
    save_menu_state->message_text = mode;
    save_menu_state->message_lines[0] = -1;
    save_menu_state->message_lines[1] = -1;
    save_menu_state->message_lines[2] = -1;
    save_menu_state->message_lines[3] = -1;
    if (save_menu_logged_message_text != mode) {
        debug_printf(save_menu_log_line_format_alt,mode);
        save_menu_logged_message_text = mode;
    }
}

void save_menu_set_message_delay(float x) {
    extern float *save_menu_state; save_menu_state[535] = x; }

int save_menu_is_any_button_pressed(void)
{
    int bVar1;
    int lVar2;

    lVar2 = save_menu_is_button_pressed(0);
    bVar1 = lVar2 != 0;
    if (!bVar1) {
        lVar2 = save_menu_is_button_pressed(1);
        bVar1 = lVar2 != 0;
    }
    if (bVar1 == 0) {
        lVar2 = save_menu_is_button_pressed(2);
        bVar1 = lVar2 != 0;
    }
    if (bVar1 == 0) {
        lVar2 = save_menu_is_button_pressed(0x17);
        bVar1 = lVar2 != 0;
    }
    if (bVar1 == 0) {
        lVar2 = save_menu_is_button_pressed(0x14);
        bVar1 = lVar2 != 0;
    }
    if (bVar1 == 0) {
        lVar2 = save_menu_is_button_pressed(0x16);
        bVar1 = lVar2 != 0;
    }
    if (bVar1 == 0) {
        lVar2 = save_menu_is_button_pressed(0x15);
        bVar1 = lVar2 != 0;
    }
    return bVar1;
}

int save_menu_get_text_width(int arg0) {
    int sp20[20];
    int count;
    int i;
    int max = 0;
    count = message_get_line_widths((char *)sp20, (void *)arg0);
    for (i = 0; i < count; i++) {
        if (max < sp20[i]) {
            max = sp20[i];
        }
    }
    return max;
}

int save_menu_draw_text(int arg0, int arg1, int arg2)
{
    message_draw_string((void *)arg0, arg1, arg2);
    return save_menu_get_text_width(arg0);
}

void save_menu_draw_message(unsigned short message,int x,int y)
{
    extern int save_menu_state;
    int uVar1;

    uVar1 = (int)message_get_entry(*(void **)(save_menu_state + 0x850),message);
    save_menu_draw_text(uVar1,x,y);
}

int save_menu_draw_raw_text(char *arg0, int arg1, int arg2)
{
    int result0;

    result0 = (int)message_convert_text(arg0);
    return save_menu_draw_text(result0, arg1, arg2);
}

void save_menu_draw_number(int arg0,int arg1,int arg2)
{
    extern unsigned char save_menu_number_format[];
    extern int sprintf(void *, int, ...);
    unsigned char auStack_40 [64];

    sprintf(auStack_40,(int)save_menu_number_format,arg0);
    save_menu_draw_raw_text((void *)((int)(int)auStack_40), arg1, arg2);
}

void save_menu_draw_number_wide(int arg0,int arg1,int arg2)
{
    extern unsigned char save_menu_number_wide_format[];
    extern int sprintf(void *, int, ...);
    unsigned char auStack_40 [64];

    sprintf(auStack_40,(int)save_menu_number_wide_format,arg0);
    save_menu_draw_raw_text((void *)((int)(int)auStack_40), arg1, arg2);
}

int save_menu_get_message_width_or_zero(short message)
{
    extern int save_menu_state;
    int iVar1;

    if (message < 0) {
        iVar1 = 0;
    }
    else {
        iVar1 = (int)message_get_entry(*(void **)(save_menu_state + 0x850),message);
        iVar1 = save_menu_get_text_width(iVar1);
    }
    return iVar1;
}

 int save_menu_get_message_width(char *text) {
    return save_menu_get_text_width((int)message_convert_text(text)); }

int save_menu_get_number_width(int x) {
    extern char save_menu_number_format[]; char buf[64]; sprintf(buf,save_menu_number_format,x); return save_menu_get_text_width((int)message_convert_text(buf)); }

int save_menu_get_number_width_wide(int x) {
    extern char save_menu_number_wide_format[]; char buf[64]; sprintf(buf,save_menu_number_wide_format,x); return save_menu_get_text_width((int)message_convert_text(buf)); }

void save_menu_set_text_color_rgba(int arg0, int arg1, int arg2, unsigned int arg3) {
    float v = screen_fade_get_amount();
    int a = (int)save_menu_lerp(0.0f, (float)arg3, v);
    message_set_color(arg0, arg1, arg2, a & 0xFF);
}

void save_menu_set_text_color(int arg0)
{
    save_menu_set_text_color_rgba((((unsigned)arg0 >> 16) & 0xff), (((unsigned)arg0 >> 8) & 0xff), (arg0 & 0xff), (((unsigned)arg0 >> 24) & 0xff));
}

void save_date_get_current(Date *d) {
    Date319 r;
    int year;
    volatile unsigned char *rawYear;
    if (d == 0) {
        return;
    }
    sceCdReadClock(&r);
    system_config_convert_to_local_time(&r);
    rawYear = &r.year;
    year = *rawYear;
    d->year = (unsigned short)(save_date_bcd_to_int(year) + 2000);
    d->month = save_date_bcd_to_int(r.month);
    d->day = save_date_bcd_to_int(r.day);
    d->hour = save_date_bcd_to_int(r.hour);
    d->min = save_date_bcd_to_int(r.min);
    d->second = save_date_bcd_to_int(r.sec);
    if (*rawYear == 0x99 && (year % 100) == 0) {
        d->year -= 100;
    }
    if (*rawYear == 0 && (year % 100) == 99) {
        d->year += 100;
    }
}

int save_menu_get_slot_color(Object *object, int flag)
{
    unsigned index = 0, group = 0;
    int condition = 0, exists = 0;
    if (object) {
        int token = object->current_location;
        save_info_unpack_location(token, (int)&index, (int)&group);
        exists = token >= 10 && save_info_has_flag(object, 0) != 0;
        condition = index == 0x1e && group == 0;
    }

    return save_menu_slot_color_table[condition != 0][exists != 0][flag != 0];
}

/* SH3_RODATA 0x003c84b0 */
void save_menu_draw_slot_row(int index,int x,int y,int width,int dim,Item_319d40 *item,int busy,int action,int pending)
{
    extern State_31ca10 *save_menu_state;
    extern Item_319d40 *save_menu_get_slot_info(int);
    extern Date *save_menu_get_slot_date(int);
    int state=0;
    int start=x;
    int mode,show;
    char text[80];
    char location[80];
    Date current;
    int place=0,area=0;
    short difficulty,level;
    if(item){
        state=item->current_location;
        save_info_unpack_location(state,(int)&place,(int)&area);
    }
    save_menu_set_text_color(save_menu_get_slot_color((Object *)item,dim));
    if(index>=0){
        sprintf(text,save_menu_slot_number_format,save_slot_index_to_number(index));
        x+=save_menu_draw_raw_text((void *)((int)text), x, y);
    }else{
        sprintf(text,save_menu_slot_number_format,0);
        x+=save_menu_get_message_width(text);
    }
    if(item){
        int selected=0;
        int showPending=0;
        if(index==save_menu_get_cursor_slot()){
            if(action) selected=action;
            if(pending) showPending=1;
        }
        if(area && !selected && !showPending){
            sprintf(location,save_menu_slot_location_format,map_get_area_name(area),place);
            save_menu_draw_raw_text((void *)((int)location), x, y);
        }else{
            int label=-1;
            if(selected){
                if(selected==1) label=77;
                else label=87;
            }else if(showPending){
                if(option_get_language()==6) label=118;
                else label=64;
            }else if(state<10){
                switch(state){
                case 6: case 4: case 5: case 7:
                    label=save_menu_slot_state_messages[state];
                    break;
                case 2:
                    if(save_menu_state->save && index==save_menu_get_cursor_slot() && !busy){
                        int system=save_menu_get_slot_info(-1)->current_location;
                        if(system==4 || system==6 || system==7){
                            if(D_01f6c200) D_01f6c200++;
                            label=75;
                        }else if(system!=10){
                            if(save_menu_has_space_to_create()) label=102;
                            else label=80;
                        }else label=102;
                    }
                    break;
                }
            }else label=save_point_get_location_text(place);
            if(label>=0) save_menu_draw_message(label, x, y);
        }
    }
    mode=save_menu_get_info_column();
    if(state<10){
        switch(state){
        case 4: case 5: case 7:
            switch(mode){
            case 5: case 6: case 0: show=1; break;
            default: show=0; break;
            }
            break;
        default: show=0; break;
        }
    }else{
        if(save_info_is_location_valid(state)) show=1;
        else show=0;
    }
    if(show){
        if(dim) save_menu_set_text_color(0x80303030);
        else save_menu_set_text_color(0x80808080);
        switch(mode){
        case 0: case 5: case 6: {
            Date *date;
            if(index<0){
                save_date_get_current(&current);
                date=&current;
            }else date=save_menu_get_slot_date(index);
            switch(mode){
            case 5: default: save_date_format_date_only(text,date,1); break;
            case 6: save_date_format_time_only(text,date,1); break;
            case 0: save_date_format_date_and_time((void *)text, (void *)date, 1); break;
            }
            save_menu_draw_raw_text((void *)((int)text), start+width-save_menu_get_message_width(text), y);
            break;
        }
        case 2: {
            int length=save_menu_get_number_width_wide(item->current_save_count);
            if(save_menu_is_japanese()) save_menu_draw_number_wide(item->current_save_count,start+width-length,y);
            else save_menu_draw_number(item->current_save_count,start+width-length,y);
            break;
        }
        case 1:
            save_menu_format_play_time(text,item->current_play_time);
            save_menu_draw_raw_text((void *)((int)text), start+width-save_menu_get_message_width(text), y);
            break;
        case 7:
            save_menu_get_action_level_text((void *)(&difficulty), (void *)text, item->current_action_level, 0);
            if(difficulty!=24){
                int length=save_menu_get_message_width_or_zero(difficulty);
                if(difficulty==59){
                    if(item->current_action_level==13) text[0]='X';
                    else text[0]=item->current_action_level+45;
                    text[1]=0;
                    message_set_slot_text(0,message_convert_text(text));
                }
                save_menu_draw_message(difficulty, start+width-length, y);
            }
            break;
        case 8:
            save_menu_get_riddle_level_text((void *)(&level), (void *)text, item->current_riddle_level, 0);
            if(level!=24){
                int length=save_menu_get_message_width_or_zero(level);
                save_menu_draw_message(level, start+width-length, y);
            }
            break;
        }
    }
}

int save_file_get_icon_title(int arg0, int mode)
{
    extern int string_copy_get_length(void *, void *);
    int uVar1;

    save_file_get_title_region();
    uVar1 = string_copy_get_length((void *)arg0, (void *)save_file_icon_title_first_line_text);
    string_copy_get_length((void *)((int)arg0 + (int)uVar1), (void *)save_file_icon_title_second_line_text);
    return uVar1;
}

int save_file_make_icon_sys(char *address, int mode, int unused3) {
    extern void memset(void *, int, int);
    unsigned char *arg0 = (unsigned char *)address;
    int arg1 = mode;
    Buf_31d0c0 buf = *(Buf_31d0c0 *)arg0;
    memset(arg0, 0, 0x3C4);
    string_copy_limited(arg0, &save_file_icon_sys_magic, 4);
    *(short *)(arg0 + 6) = save_file_get_icon_title((int)(arg0 + 0xC0), arg1);
    *(int *)(arg0 + 0xC) = buf.data[3];
    memory_copy_block(arg0 + 0x10, &buf.data[4], 0x40);
    memory_copy_block(arg0 + 0x50, &buf.data[20], 0x30);
    memory_copy_block(arg0 + 0x80, &buf.data[32], 0x30);
    memory_copy_block(arg0 + 0xB0, &buf.data[44], 0x10);
    save_file_is_icon_name(arg0 + 0x104, 1);
    save_file_is_icon_name(arg0 + 0x144, 1);
    save_file_is_icon_name(arg0 + 0x184, 1);
    return 0x3C4;
}

int save_menu_draw_backdrop(Sprite *cursor)
{
    Sprite *start = cursor;
    Sprite *record;

    cursor = (Sprite *)((char *)cursor + (-(unsigned int)cursor & 15));
    memory_clear(record = cursor++, sizeof(Sprite));
    record->color[0] = 1;
    record->color[1] = 1;
    record->color[2] = 1;
    record->flags |= 16;
    record->order = 0;
    picture_queue_draw(record);
    return (char *)cursor - (char *)start;
}

int save_menu_draw_background(unsigned char *arg0) {
    extern Mgr *save_menu_state;
    unsigned char *orig = arg0;
    if (save_menu_state->background_picture != 0) {
        Rect *r;
        save_menu_state->f83c = save_menu_state->background_picture;
        arg0 += (-(int)arg0 & 0xF);
        r = (Rect *)arg0;
        arg0 += 0x44;
        save_menu_state->f840 = -1;
        save_menu_state->f844 = -1;
        save_menu_state->f848 = 0xA;
        picture_queue_upload(&save_menu_state->f83c);
        memory_clear(r, 0x44);
        r->f0 = save_menu_state->background_picture;
        r->f4 = -1;
        r->f8 = -1;
        r->f42 |= 1;
        r->f2c = 0x60;
        r->f2d = 0x60;
        r->f2e = 0x60;
        r->f42 |= 0x10;
        r->f2f = 0x80;
        r->f30 = 1;
        r->f31 = 2;
        r->f32 = 2;
        r->f33 = 0;
        r->f34 = 0x80;
        r->f42 |= 0x20;
        r->f40 = 0xB;
        picture_queue_draw((Sprite *)r);
    }
    return (int)(arg0 - orig);
}

int save_menu_draw_rect(char *out, int x0, int y0, int x1, int y1, int a, int b, int c)
{
    short xy[8];
    char *start = out;
    xy[0] = xy[4] = x0;
    xy[1] = xy[3] = y0;
    xy[2] = xy[6] = x1;
    xy[5] = xy[7] = y1;
    out += save_menu_queue_strip((Packet *)out, a, b, 0, 0, c, 2, (Entry *)xy);
    return out - start;
}

void save_menu_get_box_bounds(int index, unsigned short *left, unsigned short *top,
                  unsigned short *right, unsigned short *bottom)
{
    unsigned short lower, upper;
    switch (index) {
    default:
        lower = (int)(16.0f * (float)(index * 27 - 132)) + 0x8000;
        upper = (int)(16.0f * (float)(index * 27 - 106)) + 0x8000;
        break;
    case -1:
        lower = 0x75c0;
        upper = 0x7760;
        break;
    case -2:
        lower = 0x8590;
        upper = 0x8c40;
        break;
    }
    if (left)
        *left = 0x7200;
    if (top)
        *top = lower;
    if (right)
        *right = 0x8e00;
    if (bottom)
        *bottom = upper;
}

void save_menu_get_box_text_area(int mode, int *left, int *width, int *right, int *remaining)
{
    extern Menu *save_menu_state;
    int span, extra;
    switch (mode) {
    default:
        span = 93;
        extra = 24;
        break;
    case -1:
        span = 125 + 27 * mode;
        extra = 24;
        break;
    case -2:
        span = 346;
        if (save_menu_state->is_auto_check & 1)
            span /= 2;
        extra = 451 - span;
        break;
    }

    if (left)
        *left = 36;
    if (width)
        *width = span;
    if (right)
        *right = 440;
    if (remaining)
        *remaining = extra;
}

void save_menu_draw(int draw,int unused,int list,int highlight,int force,int details,int question,int popup,int action,int pending)
{
    extern State_318a80 *save_menu_state;
    extern Selection_318a80 save_menu_kept_state;
    extern Item_319d40 save_menu_kept_current_info;
    char *packet=save_menu_state->scratch;
    int i,x,y,width,height;
    unsigned short x0,y0,x1,y1;
    char info[88];
    message_reset_style();
    if(!draw) return;
    if(!save_menu_state->overlay) message_use_small_font();
    packet+=save_menu_draw_backdrop((Sprite *)packet);
    {
        int mask,card=-1;
        if(!save_menu_is_auto_check() && (!save_menu_state->save || !save_menu_kept_state.active)){
            card=save_menu_get_card();
        }else{
            int found;
            mask=0;
            found=0;
            for(i=0;i<4;i++){
                if(save_menu_state->lines[i]==64){
                    card=save_menu_get_card();
                    break;
                }
            }
            if(card<0){
                if(popup){
                    for(i=0;i<4;i++){
                        switch(save_menu_state->lines[i]){
                        case 66: case 67: case 65: case 114: case 68: case 62:
                        case 104: case 117: case 61: case 110: case 103: case 109:
                            mask=save_menu_state->mask;
                            found=1;
                            goto checked;
                        }
                    }
                }
                else if(question){
                    for(i=0;i<3;i++){
                        switch(save_menu_state->questions[i]){
                        case 66: case 67: case 65: case 114: case 68: case 62:
                        case 104: case 117: case 61: case 110: case 103: case 109:
                            mask=save_menu_state->mask;
                            found=1;
                            goto checked;
                        }
                    }
                }
                else { card=save_menu_get_card(); goto done; }
            checked:
                {
                    if(!found) card=save_menu_get_card();
                    switch(mask){
                    case 1: card=0; break;
                    case 2: card=1; break;
                    case 3: break;
                    }
                }
            }
        done:
            if(!save_menu_is_auto_check() && card<0) card=save_menu_get_card();
        }
        packet+=save_menu_draw_card_panel(packet,0,card==0);
    }
    if(!save_menu_is_auto_check()){
        unsigned bg,bg2;
        bg=bg2=0x80000000;
        for(i=-2;i<8;i++){
            save_menu_get_box_bounds(i,&x0,&y0,&x1,&y1);
            packet+=save_menu_draw_rect(packet,x0,y0,x1,y1,bg,bg2,3);
        }
        packet+=save_menu_draw_background((unsigned char *)packet);
    }
    if(save_menu_state->nav && force){
        list=1;
        highlight=list;
    }
    for(i=-1;i<8;i++){
        int left,top;
        int dim;
        unsigned first=0;
        unsigned second=0;
        float strength=0.0f;
        int index;
        Item_319d40 *item;
        dim=0;
        index=-1;
        item=0;
        if(i<0){
            left=36;
            top=93;
            if(save_menu_kept_state.changed) item=&save_menu_kept_current_info;
        }else{
            left=36;
            top=125+i*27;
            if(list){
                int selected;
                index=i+save_menu_get_list_top();
                selected=index==save_menu_get_cursor_slot();
                if(!highlight || (force && !selected)) dim=1;
                if(selected && (highlight || force)){
                    unsigned v;
                    strength=1.0f;
                    v=save_menu_lerp_int(save_menu_get_pulse(1.7f),120,80);
                    first=v|(v<<8)|0x80100000;
                    v=save_menu_lerp_int(save_menu_get_pulse(1.7f),90,60);
                    second=v|(v<<8)|0x800c0000;
                }
            }
            if(index>=0) item=(Item_319d40 *)save_menu_get_slot_info(index);
        }
        if(item) save_menu_draw_slot_row(index,left,top,440,dim,item,popup||question,action,pending);
        if(strength>0.0f){
            save_menu_get_box_bounds(i,&x0,&y0,&x1,&y1);
            x1=save_menu_lerp_int(strength,(unsigned short)x1,(unsigned short)x0);
            packet+=save_menu_draw_rect(packet,x0,y0,x1,y1,first,second,4);
        }
    }
    if(details || popup || question){
        int count=0;
        char *str;
        short label;
        int rows=0;
        save_menu_get_box_text_area(-2,&x,&y,&width,&height);
        {
            for(i=0;i<2;i++){
                char *p=save_menu_state->strings[i];
                if(*p) message_set_slot_text(i,message_convert_text(p));
            }
        }
        if(popup){
            for(i=0;i<4;i++){
                if(save_menu_state->lines[i]!=-1){
                    label=save_menu_state->lines[i];
                    count++;
                    rows=message_get_line_widths(info,message_get_entry(save_menu_state->messages,(int)label));
                }
            }
            if(count==1){
                int w;
                save_menu_set_text_color(0x80808080);
                w=save_menu_get_message_width_or_zero(label);
                save_menu_draw_message(label, x+(width-w)/2, y+(4-rows)*(height/8));

            }else{
                for(i=0;i<4;i++){
                    str=0;
                    switch(i){
                    case 0: str=save_menu_state->labels[0]; break;
                    }
                    label=save_menu_state->lines[i];
                    if(str || label>=0){
                        save_menu_set_text_color(0x80808080);
                        if(label>=0){
                            int w=save_menu_get_message_width_or_zero(label);
                            save_menu_draw_message(label, x+(width-w)/2, y+i*height/4);
                        }else if(str){
                            int w=save_menu_get_message_width(str);
                            save_menu_draw_raw_text((void *)((int)str), x+(width-w)/2, y+i*height/4);
                        }
                    }
                }
            }
        }
        else if(question){
            for(i=0;i<3;i++){
                if(save_menu_state->questions[i]!=-1){
                    label=save_menu_state->questions[i];
                    count++;
                    rows=message_get_line_widths(info,message_get_entry(save_menu_state->messages,(int)label));
                }
            }
            if(count==1){
                int w;
                save_menu_set_text_color(0x80808080);
                w=save_menu_get_message_width_or_zero(label);
                save_menu_draw_message(label, x+(width-w)/2, y+(3-rows)*(height/6));
            }else{
                for(i=0;i<3;i++){
                    str=0;
                    switch(i){
                    case 0: str=save_menu_state->labels[1]; break;
                    case 1: str=save_menu_state->labels[2]; break;
                    }
                    label=save_menu_state->questions[i];
                    if(str || label>=0){
                        save_menu_set_text_color(0x80808080);
                        if(label>=0){
                            int w=save_menu_get_message_width_or_zero(label);
                            save_menu_draw_message(label, x+(width-w)/2, y+i*height/4);
                        }else if(str){
                            int w=save_menu_get_message_width(str);
                            save_menu_draw_raw_text((void *)((int)str), x+(width-w)/2, y+i*height/4);
                        }
                    }
                }
            }
            {
                int first=save_menu_get_message_width_or_zero(19);
                int second=save_menu_get_message_width_or_zero(20);
                unsigned value=save_menu_lerp_int(save_menu_get_pulse(1.0f),128,48);
                int half,total,center;
                unsigned color;
                save_menu_set_text_color(save_menu_state->answer ? (0x80800030|(value<<8)) : 0x80808080);
                total=first+second;
                half=total/2;
                save_menu_draw_message(19, x+width/2-half-first/2, y+i*height/4);
                save_menu_set_text_color(save_menu_state->answer ? 0x80808080 : (0x80800030|(value<<8)));
                center=x+width/2;
                center+=half;
                save_menu_draw_message(20, center-second/2, y+i*height/4);
                color=0x80001010|((unsigned)save_menu_lerp_int(save_menu_get_pulse(1.7f),96,64)<<16);
                x0=x+width/2;
                y0=y+i*height/4;
                if(save_menu_state->overlay) y1=(short)y0+32;
                else y1=(short)y0+26;
                if(save_menu_state->answer) x1=(short)x0-total;
                else x1=(short)x0+total;
                x0+=0x700; y0+=0x700; x1+=0x700; y1+=0x700;
                x0*=16; y0*=16; x1*=16; y1*=16;
                save_menu_draw_rect(packet,x0,y0,x1,y1,color,color,4);
            }
        }else if(details){
            int selected=save_menu_get_cursor_slot();
            save_menu_draw_slot_details(selected,(Item_319d40 *)save_menu_get_slot_info(selected),x,y,width,height);
        }
    }
    if(!save_menu_state->overlay) message_use_normal_font();
}

#define true 1
#define false 0
int save_card_is_selection_ready(u32 *a0) {
    return a0[3] && a0[9];
}
#undef true
#undef false

int save_card_open_root(void) {
    extern G31f0a0 *save_menu_state;
    extern void mc_server_get_card_state(int, int, Mat2 *);
    extern void mc_server_get_selection(Buf31f0a0 *);
    Buf31f0a0 buf30;
    Mat2 buf610;
    int s0;
    S31f0a0 *s1;
    int v;

    s0 = 0;
    mode_stack_push();
    s1 = (S31f0a0 *)(save_menu_state->cards + save_menu_get_card() * 0xa78);
    if (save_menu_is_request_pending() == 0) {
        v = save_menu_get_port_code();
        mc_server_get_card_state((v >> 4) & 0xf, v & 0xf, &buf610);
        *(Mat2 *)&s1->f10 = buf610;
        switch (v = mode_stack_get()) {
        case 0:
            switch (*(int *)((char *)s1 + 0x24)) {
            case 2:
                if (*(int *)((char *)s1 + 0x28) == 0) {
                    s1->fa74 = 0;
                    mode_stack_set(0x64);
                } else {
                    v = mc_server_request_open_dir(save_menu_card_root_path);
                    if (v != 0) {
                        save_menu_state->card_request = v;
                        mode_stack_advance();
                    }
                }
                break;
            default:
                s1->fa74 = 0;
                mode_stack_set(0x64);
                break;
            }
            break;
        case 1:
            mc_server_get_selection(&buf30);
            if (save_card_is_selection_ready((u32 *)&buf30) == 0) {
                mode_stack_set(-10);
                s0 = 2;
            } else {
                s1->fa74 = buf30.f580;
                s0 = 1;
            }
            break;
        default:
            if (v < 0) {
                s0 = 2;
            } else {
                s0 = 1;
            }
            break;
        }
    }
    mode_stack_pop();
    return s0;
}

int save_card_find_sh2_file(Record_319f80 *unused)
{
    extern State_31f240 *save_menu_state;
    extern void mc_server_get_selection(Buffer *);
    int result = 0;
    int state;
    Buffer buffer;

    mode_stack_push();
    if (!save_menu_state->enabled) {
        result = 1;
    } else if (save_menu_state->pending) {
        result = 1;
    } else if (!save_menu_is_request_pending()) {
        switch (state = mode_stack_get()) {
        case 0:
        case 2:
            if (state == 0)
                state = save_file_get_sh2_search_path(save_menu_state->path);
            else
                state = save_file_get_sh2_alt_search_path(save_menu_state->path);
            debug_printf(save_menu_check_files_log_text, save_menu_state->path);
            if (state >= 0) {
                int handle = mc_server_request_list_files(save_menu_state->path, 0, 1, save_menu_state->request);
                save_menu_state->handle = handle;
                mode_stack_advance();
            } else {
                mode_stack_advance();
                mode_stack_advance();
            }
            break;
        case 1:
        case 3:
            mc_server_get_selection(&buffer);
            if (!save_card_is_selection_ready((u32 *)&buffer)) {
                mode_stack_set(-10);
                result = 2;
            } else if (buffer.count > 0) {
                save_menu_state->pending = 1;
                debug_printf(save_menu_found_sh2_file_log_text);
                mode_stack_set(100);
                result = 1;
            } else {
                mode_stack_advance();
            }
            break;
        case 4:
            mode_stack_advance();
            /* fall through */
        default:
            if (state < 0) {
                result = 2;
            } else {
                result = 1;
            }
            break;
        }
    }
    mode_stack_pop();
    return result;
}

int save_card_find_save_file(Record_319f80 *unused,int direction)
{
    extern State_31f420 *save_menu_state;
    extern void mc_server_get_selection(Result_31f420 *);
    int result=0;
    int phase;
    Result_31f420 info;
    int id;
    mode_stack_push();
    if(!save_menu_is_request_pending()){
        switch(phase=mode_stack_get()){
        case 0: case 1:
            save_file_get_search_path(save_menu_state->search_path, direction);
            save_menu_state->card_request=mc_server_request_list_files(save_menu_state->search_path,phase!=0,8,save_menu_state->header);
            mode_stack_set(2);
            break;
        case 2: {
            int i;
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                result=2;
                mode_stack_set(-10);
                break;
            }
            for(i=0;i<info.count;i++){
                if(save_file_is_save_name(&save_menu_state->files[i],direction,&id) && save_slot_is_valid(save_slot_number_to_index(id))){
                    int end,j;
                    if(direction<=0) j=-1; else j=0;
                    if(direction>=0) end=40; else end=0;
                    for(;j<end;j++){
                        Item *item=save_menu_get_slot_info(j);
                        item->state=3;
                    }
                }
            }
            if(info.count<8){
                int end,j;
                j=direction<=0?-1:0;
                if(direction>=0) end=40; else end=0;
                for(;j<end;j++){
                    Item *item=save_menu_get_slot_info(j);
                    if(item->state==1) item->state=2;
                }
                result=1;
                mode_stack_set(3);
            } else mode_stack_set(1);
            break;
        }
        case 3:
            result=1;
            break;
        default:
            result=2;
            break;
        }
    }
    mode_stack_pop();
    return result;
}

static int save_slot_get_file_range(int index, int *offset, int *size)
{
    int value = 0;
    int length = 0;
    int valid = index >= -1 && index < 41;
    if (valid) {
        if (index < 0) {
            value = 0;
            length = 0x800;
        } else {
            value = (index * 6 + 2) * 0x400;
            if (index < 40)
                length = 0x1800;
        }
    }
    if (offset)
        *offset = value;
    if (size)
        *size = length;
    return valid;
}

/* SH3_RODATA 0x003c84e0 */
int save_card_read_slot_info(Record_319f80 *unused,int index)
{
    extern State_319f80 *save_menu_state;
    extern void mc_server_get_selection(Result *);
    extern Item_319f80 *save_menu_get_slot_info(int);
    extern int save_menu_set_cursor_slot(int);
    int result=0;
    Item_319f80 *item;
    int number=save_slot_index_to_number(index);
    int phase;
    Result info;
    int expected,offset,length;
    item=save_menu_get_slot_info(index);
    mode_stack_push();
    if(!save_menu_is_request_pending()){
        switch(phase=mode_stack_get()){
        case 0:
            switch(item->state){
            case 3:
                save_menu_state->file_path[0]='/';
                if(number>=0){
                    save_menu_set_cursor_slot(index);
                    if(save_menu_get_slot_info(-1)->state!=10){
                        item->state=4;
                        result=1;
                        mode_stack_set(100);
                        break;
                    }
                    save_file_get_slot_name(save_menu_state->file_path+1, number);
                }else save_file_get_system_name(save_menu_state->file_path+1);
                save_menu_state->card_request=mc_server_request_open_dir(save_menu_state->file_path);
                mode_stack_advance();
                break;
            case 2: case 4: case 6: case 7: case 8: case 9:
                result=1;
                break;
            case 0: case 1: case 5: default:
                if(item->state<10) result=2;
                else result=1;
                break;
            }
            break;
        case 1:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                result=2;
                mode_stack_set(-10);
                break;
            }
            save_menu_state->card_request=mc_server_request_list_files(save_menu_state->file_path+1,0,1,save_menu_state->found_files);
            mode_stack_advance();
            break;
        case 2: {
            int size;
            mc_server_get_selection(&info);
            save_slot_get_file_range(40,&expected,0);
            if(!save_card_is_selection_ready((u32 *)&info)){
                result=2;
                mode_stack_set(-10);
                break;
            }
            if(info.count!=1){
                result=1;
                item->state=4;
                mode_stack_set(100);
                break;
            }
            if(save_menu_state->found_files[0].size!=expected){
                result=1;
                item->state=4;
                mode_stack_set(100);
                break;
            }
            size=save_data_get_header_size();
            save_slot_get_file_range(index,&offset,&length);
            save_menu_state->card_request=mc_server_request_read_file(save_menu_state->file_path+1,save_menu_state->file_buffer,offset,size);
            mode_stack_advance();
            break;
        }
        case 3:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                result=2;
                mode_stack_set(-10);
                break;
            }
            save_info_copy_header((Header_31a220 *)item,(Header_31a220 *)save_menu_state->file_buffer);
            if(index>=0 && item->state==2){
                result=1;
                mode_stack_set(100);
                break;
            }
            if(!save_info_is_location_valid(item->state)){
                item->state=7;
                result=1;
                mode_stack_set(100);
                break;
            }
            if(item->size!=save_data_get_content_size(index)){
                item->state=7;
                result=1;
                mode_stack_set(100);
                break;
            }
            if(index>=0){
                result=1;
                mode_stack_set(100);
                break;
            }
            save_file_get_icon_pattern(save_menu_state->file_path);
            save_menu_state->card_request=mc_server_request_list_files(save_menu_state->file_path,0,2,save_menu_state->found_files);
            mode_stack_advance();
            break;
        case 4:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                item->state=4;
                result=2;
                mode_stack_set(-10);
                break;
            }
            if(info.count==2){
                int i,flags=0;
                for(i=0;i<2;i++){
                    int size=save_menu_state->found_files[i].size;
                    switch(save_file_find_icon_index(save_menu_state->found_files[i].name)){
                    case -1: break;
                    case 0: if(size==0x3c4) flags|=1; break;
                    case 1: if(size==save_menu_state->icon_file_size) flags|=2; break;
                    }
                }
                if(flags==3) result=1;
            }
            if(!result) item->state=4;
            result=1;
            mode_stack_set(100);
            break;
        default:
            if(phase<0) result=2;
            else result=1;
            break;
        }
    }
    mode_stack_pop();
    return result;
}

/* The status values and index ranges are inferred from the branches. */
int save_card_read_all_slot_info(void *arg)
{
    extern int save_menu_set_cursor_slot(int);
    int ret = 0;
    int state;
    int index;
    int result;

    mode_stack_push();
    state = mode_stack_get();
    index = state - 1;
    if (index >= -1 && index < 0x28) {
        do {
            switch (result = save_card_read_slot_info((Record_319f80 *)arg, index)) {
            case 0:
                break;
            case 1:
                index++;
                mode_stack_advance();
                break;
            case 2:
                save_menu_set_cursor_slot(0);
                ret = 2;
                mode_stack_set(-1);
                break;
            }
        } while (result == 1 && index < 0x28);
    } else {
        ret = 1;
        if (state < 0) {
            ret = 2;
        }
    }
    mode_stack_pop();
    return ret;
}

int save_file_list_new_files(Request *request,int index)
{
    extern Menu *save_menu_state;
    int i;
    char *path;
    File *file;
    int number=save_slot_index_to_number(index);
    int size,pos,flags,length;
    if(index>=0){
        i=0;
    }else{
        for(i=0;i<3;i++){
            pos=0;
            flags=0;
            path=request->names[i];
            length=0;
            file=&request->files[i];
            path[pos++]='/';
            if(number>=0) pos+=save_file_get_slot_name(path+pos, number);
            else pos+=save_file_get_system_name(path+pos);
            switch(i){
            case 4:
                flags=32;
                break;
            case 0:
                path[pos++]='/';
                if(number>=0) pos+=save_file_get_slot_name(path+pos, number);
                else pos+=save_file_get_system_name(path+pos);
                if(save_slot_get_file_range(40,&size,0)) length=size;
                break;
            case 1:
                path[pos++]='/';
                save_file_is_icon_name(path,1);
                length=save_menu_state->icon_file_size;
                break;
            case 2:
                path[pos++]='/';
                save_file_is_icon_name(path,0);
                length=save_menu_state->icon_sys_size;
                break;
            }
            file->path=path;
            file->offset=0;
            file->flags=flags;
            file->length=length;
        }
    }
    request->count=i;
    if(i>0) request->total=mc_server_get_file_clusters(request->files,request->count);
    else request->total=0;
    return i;
}

static inline void setItemState(int index,int code)
{
    Item *item=save_menu_get_slot_info(index);
    Stamp *detail=save_menu_get_slot_date(index);
    save_info_reset((int *)item,code);
    save_date_clear((int)detail);
}

int save_card_read_system_info(void)
{
    extern State_31f420 *save_menu_state;
    int i;
    int result=0;
    Record_319f80 *r=&save_menu_state->cards[save_menu_get_card()];
    int phase,code;
    mode_stack_push();
    switch(phase=mode_stack_get()){
    case 0:
        result=1;
        switch(r->info.card_kind){
        case 2:
            code=-1;
            if(!r->info.is_formatted){
                result=-4;
                code=2;
                mode_stack_set(result);
            }else if(r->info.system_read_stamp==r->info.card_stamp){
                result=-2;
                mode_stack_set(result);
            }else{
                code=1;
                mode_stack_advance();
            }
            if(code>=0){
                setItemState(-1,code);
                if(r->info.slots_read_stamp!=r->info.card_stamp)
                    for(i=0;i<40;i++) setItemState(i,2);
            }
            break;
        case 0:
            for(i=0;i<40;i++) setItemState(i,8);
            result=-3;
            mode_stack_set(result);
            break;
        default:
            for(i=0;i<40;i++) setItemState(i,9);
            result=-5;
            mode_stack_set(result);
            break;
        }
        break;
    case 1:
        switch(save_card_find_sh2_file(r)){
        case 0: break;
        case 1:
            mode_stack_advance();
            break;
        case 2:
            result=-6;
            r->info.system_read_stamp=0;
            mode_stack_set(result);
            break;
        }
        break;
    case 2:
        switch(save_card_find_save_file(r,-1)){
        case 0: break;
        case 1:
            mode_stack_advance();
            break;
        case 2:
            result=-6;
            r->info.system_read_stamp=0;
            mode_stack_set(result);
            break;
        }
        break;
    case 3:
        switch(save_card_read_all_slot_info(r)){
        case 0: break;
        case 1:
            r->info.system_read_stamp=r->info.card_stamp;
            mode_stack_advance();
            break;
        case 2:
            result=-6;
            r->info.system_read_stamp=0;
            mode_stack_set(result);
            break;
        }
        break;
    case 4:
        result=2;
        break;
    default:
        result=-phase;
        break;
    }
    mode_stack_pop();
    return result;
}

/* SH3_RODATA 0x003c8510 */
int save_card_read_slot_list(void)
{
    extern State_31f420 *save_menu_state;
    int i,end;
    int result=0;
    Record_319f80 *r=&save_menu_state->cards[save_menu_get_card()];
    int code,slot,start;
    mode_stack_push();
    switch(mode_stack_get()){
    case 0:
        result=1;
        if(!save_menu_check_card()) break;
        switch(r->info.card_kind){
        case 2:
            code=-1;
            slot=save_menu_get_port_code();
            mc_server_get_card_state((slot>>4)&15,slot&15,&r->raw[0x10]);
            if(!r->info.is_formatted){
                code=2;
                result=4;
                mode_stack_set(5);
            }else if(r->info.system_read_stamp==r->info.card_stamp && r->info.slots_read_stamp==r->info.card_stamp){
                result=2;
                mode_stack_set(3);
            }else{
                code=1;
                save_menu_set_cursor_slot(0);
                mode_stack_advance();
            }
            if(code>=0){
                start=r->info.system_read_stamp!=r->info.card_stamp ? -1 : 0;
                if(r->info.slots_read_stamp!=r->info.card_stamp) end=40; else end=0;
                for(i=start;i<end;i++) setItemState(i,code);
            }
            break;
        case 0:
            for(i=-1;i<40;i++) setItemState(i,8);
            result=3;
            mode_stack_set(6);
            break;
        default:
            for(i=-1;i<40;i++) setItemState(i,9);
            result=5;
            mode_stack_set(7);
            break;
        }
        break;
    case 1:
        switch(save_card_find_save_file(r,r->info.system_read_stamp!=r->info.card_stamp ? 0 : 1)){
        case 0: break;
        case 1:
            mode_stack_advance();
            break;
        case 2:
            result=6;
            r->info.slots_read_stamp=0;
            r->info.system_read_stamp=0;
            mode_stack_set(4);
            break;
        }
        break;
    case 2:
        switch(save_card_read_all_slot_info(r)){
        case 0: break;
        case 1:
            r->info.slots_read_stamp=r->info.system_read_stamp=r->info.card_stamp;
            save_menu_select_default_slot();
            mode_stack_advance();
            break;
        case 2:
            result=6;
            r->info.system_read_stamp=0;
            r->info.slots_read_stamp=0;
            mode_stack_set(4);
            break;
        }
        break;
    case 3: result=2; break;
    case 4: result=6; break;
    case 5: result=4; break;
    case 6: result=3; break;
    case 7: result=5; break;
    }
    mode_stack_pop();
    return result;
}

int save_menu_update_yes_no(void)
{
    extern Menu_320590 *save_menu_state;
    int result=0,step;
    mode_stack_push();
    switch(mode_stack_get()){
    case 0:
        save_menu_state->initial=!!save_menu_state->initial;
        save_menu_state->selected=save_menu_state->initial;
        mode_stack_set(1);
        break;
    case 1:
        if(save_menu_is_button_pressed(0)){
            menu_play_sound(10);
            mode_stack_set(2);
        } else if(save_menu_is_button_pressed(1)){
            if(save_menu_state->selected){
                menu_play_sound(5);
                result=1;
                save_menu_state->selected=0;
            } else {
                menu_play_sound(11);
                mode_stack_set(2);
            }
        } else {
            step=0;
            if(save_menu_is_button_repeated(22) || save_menu_is_button_repeated(20)) step++;
            if(save_menu_is_button_repeated(21) || save_menu_is_button_repeated(23)) step--;
            if(step){
                if(step>0){
                    if(!save_menu_state->selected){
                        menu_play_sound(5);
                        save_menu_state->selected=1;
                        result=1;
                    }
                } else if(save_menu_state->selected){
                    menu_play_sound(4);
                    result=2;
                    save_menu_state->selected=0;
                }
            }
        }
        break;
    case 2:
        if(save_menu_state->selected==save_menu_state->initial) mode_stack_set(3);
        else mode_stack_set(4);
        break;
    case 3:
        result=3;
        break;
    case 4:
        result=4;
        break;
    }
    mode_stack_pop();
    return result;
}

int save_menu_get_question_answer(void)
{
    extern State_320850 *save_menu_state;
    int state = save_menu_update_yes_no();
    switch (state) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        if (save_menu_state->flag)
            state = 5;
        else
            state = 6;
        break;
    case 4:
        state = save_menu_state->flag;
        if (state) {
            state = 6;
            break;
        }
        state = 5;
        break;
    }
    return state;
}

int save_menu_update_slot_list(void)
{
    extern State_3208f0 *save_menu_state;
    extern int save_menu_move_cursor(int);
    int result=0;
    int step;
    if(save_menu_is_button_pressed(2) || (save_menu_is_auto_system_check() && save_menu_is_button_pressed(1))){
        if(save_menu_state->option){
            int mode;
            mode=(save_menu_state->system || save_menu_state->changed ? 0 : 2)+(save_menu_state->game ? 0 : 1);
            switch(mode){
            default: result=10; break;
            case 1: result=11; break;
            case 2: case 3:
                if(save_menu_state->changed) result=10;
                else result=3;
                break;
            }
        }else result=10;
    }else if(save_menu_is_button_pressed(1)){
        if(!save_menu_state->allow) result=10;
        else result=3;
    }else if(save_menu_is_button_pressed(0)) result=1;
    else if(save_menu_state->nav && (save_menu_is_button_pressed(27) || save_menu_is_button_pressed(26) || save_menu_is_button_pressed(24) || save_menu_is_button_pressed(25))) result=2;
    else{
        step=0;
        if(save_menu_is_button_repeated(20)) step--;
        if(save_menu_is_button_repeated(23)) step++;
        if(save_menu_is_button_held(30) || save_menu_is_button_held(31) || save_menu_is_button_held(28) || save_menu_is_button_held(29)) step*=8;
        if(step){
            save_menu_move_cursor(step);
            if(step>0) result=6;
            else result=7;
        }else{
            int step;
            int leftA,leftB,rightA,rightB,up,down;
            save_menu_is_button_repeated(22);
            save_menu_is_button_repeated(21);
            step=0;
            up=save_menu_is_button_repeated(22);
            down=save_menu_is_button_repeated(21);
            leftA=save_menu_is_button_repeated(30);
            leftB=save_menu_is_button_repeated(31);
            rightA=save_menu_is_button_repeated(28);
            rightB=save_menu_is_button_repeated(29);
            if(up || leftA || leftB) step--;
            if(down || rightA || rightB) step++;
            if(step){
                save_menu_move_cursor_page(step*8);
                if(step>0) result=6;
                else result=7;
            }
        }
    }
    return result;
}

int save_menu_get_slot_action(int a0) {
    int ret = 0;
    save_menu_build_slot_options();
    if (a0 == 0) {
        if (save_menu_try_select_option(0x12)) {
            ret = 7;
        } else if (save_menu_try_select_option(3)) {
            ret = 2;
        } else if (save_menu_try_select_option(5)) {
            ret = 3;
        } else if (save_menu_try_select_option(7)) {
            ret = 4;
        } else if (save_menu_try_select_option(4)) {
            ret = 5;
        } else if (save_menu_try_select_option(2)) {
            ret = 1;
        } else if (save_menu_try_select_option(9)) {
            ret = 6;
        }
    } else {
        if (save_menu_try_select_option(0x12)) {
            ret = 7;
        } else if (save_menu_try_select_option(9)) {
            ret = 6;
        }
    }
    return ret;
}

/* SH3_RODATA 0x003c8530 */
int save_menu_update_options(int mode)
{
    extern Menu_320f40 *save_menu_state;
    int result=save_menu_get_auto_action(mode);
    if(!result){
        if(mode==1 && save_menu_is_button_pressed(2)) result=1;
        else if(save_menu_is_button_pressed(1)){
            if(save_menu_select_option(1)) result=3;
            else if(save_menu_select_option(24) || save_menu_select_option(25)) result=3;
            else result=2;
        } else if(save_menu_is_button_pressed(0)){
            switch(save_menu_get_selected_option()){
            case 2: case 16: result=9; break;
            case 17: result=10; break;
            case 3: case 20: result=11; break;
            case 7: case 21: result=13; break;
            case 5: result=12; break;
            case 4: case 12: result=14; break;
            case 13: result=15; break;
            case 14: result=16; break;
            case 15: result=17; break;
            case 6: result=18; break;
            case 8: result=19; break;
            case 9: result=20; break;
            case 18: result=21; break;
            case 1: case 24: case 25: result=2; break;
            case 11: result=23; break;
            case 22: result=24; break;
            case 23: result=25; break;
            case 10: result=22; break;
            case 26: result=26; break;
            case 27: result=27; break;
            case 29: result=28; break;
            case 30: case 31: result=30; break;
            case 32: result=31; break;
            }
        } else {
            int step=0;
            if(save_menu_is_button_repeated(20)) step--;
            if(save_menu_is_button_repeated(23)) step++;
            if(step){
                save_menu_move_option(step);
                if(step>0) result=3;
                else result=4;
            }
        }
    }
    if(save_menu_state->remap) switch(result){
    case 2:
        if(!mode) break;
        /* fall through */
    case 1: {
        switch((save_menu_state->accepted?0:1)+(save_menu_state->ready || save_menu_state->bypass ? 0:2)){
        case 0: break;
        case 1: result=32; break;
        case 2: result=33; break;
        case 3: result=34; break;
        }
        break;
    }
    }
    return result;
}

int save_menu_load_files(int load)
{
    extern Loader *save_menu_state;
    extern char save_file_icon_ico_path[];
    extern char save_file_icon_sub_path[];
    int done=0;
    char *a,*b;
    int first,second;
    mode_stack_push();
    switch(mode_stack_get()){
    case 0:
        mode_stack_advance();
        /* fall through */
    case 1:
        if(!menu_load_card_messages(save_menu_state->task)) break;
        if(!load){
            mode_stack_advance();
            break;
        }
        picture_forget_loaded();
        save_menu_state->block=picture_get_buffer(4);
        save_menu_state->dest=save_menu_state->block+0x3c4;
        save_menu_state->part=save_menu_state->block+0x3c4;
        if(save_menu_is_auto_check()) save_menu_state->extra=0;
        else {
            picture_load_to_buffer(119, 0);
            save_menu_state->extra=picture_get_buffer(0);
        }
        a=save_file_icon_ico_path;
        b=save_file_icon_sub_path;
        first=0;
        if(fsserve_file_exists(a)){
            first=fsserve_get_file_size(a);
            a=0;
        }
        save_menu_state->a=first;
        second=0;
        if(fsserve_file_exists(b)){
            second=fsserve_get_file_size(b);
            if(!save_menu_state->keepFirst && !save_menu_state->keepSecond) b=0;
        }
        save_menu_state->b=second;
        if(a) file_server_read_file(a,0,save_menu_state->dest);
        if(b) file_server_read_file(b,0,save_menu_state->block+12);
        mode_stack_advance();
        break;
    case 2:
        if(file_server_is_request_done(0,1)) mode_stack_advance();
        break;
    default:
        done=1;
        break;
    }
    mode_stack_pop();
    return done;
}

/* SH3_RODATA 0x003c85c0 */
int save_card_load_data(int index)
{
    extern Item_319f80 *save_menu_get_slot_info(int x);
    extern void *save_menu_get_slot_date(int x);
    extern State_321450 *save_menu_state;
    extern Selection_319fa0 save_menu_kept_state;
    extern Item_319f80 save_menu_kept_current_info;
    extern Item_319f80 save_menu_kept_system_info;
    int result=0;
    Item_319f80 *item;
    int number=save_slot_index_to_number(index);
    Record_319f80 *record;
    int slot,phase;
    Result_319fa0 info;
    int offset,size;
    mode_stack_push();
    if(!save_menu_is_request_pending()){
        item=save_menu_get_slot_info(index);
        record=&save_menu_state->cards[save_menu_get_card()];
        slot=save_menu_get_port_code();
        mc_server_get_card_state((slot>>4)&15,slot&15,&record->raw[0x10]);
        switch(phase=mode_stack_get()){
        case 0:
            if(!save_menu_check_card()){
                mode_stack_set(-3);
                break;
            }
            if(!save_info_is_location_valid(item->state)){
                switch(item->state){
                case 2: result=2; mode_stack_set(-2); break;
                case 5: result=4; mode_stack_set(-4); break;
                case 0: case 1: case 3: case 4: case 6: case 7:
                default: result=4; mode_stack_set(-4); break;
                }
                break;
            }
            if(item->size!=save_data_get_content_size(index)){
                result=4;
                mode_stack_set(-4);
                break;
            }
            save_menu_state->file_path[0]='/';
            if(number>=0) save_file_get_slot_name(save_menu_state->file_path+1, number);
            else save_file_get_system_name(save_menu_state->file_path+1);
            save_menu_state->card_request=mc_server_request_open_dir(save_menu_state->file_path);
            mode_stack_advance();
            break;
        case 1: {
            int length;
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-3);
                break;
            }
            length=save_data_get_block_size(index);
            save_slot_get_file_range(index,&offset,&size);
            save_menu_state->card_request=mc_server_request_read_file(save_menu_state->file_path+1,save_menu_state->file_buffer,offset,length);
            mode_stack_advance();
            break;
        }
        case 2:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-3);
                break;
            }
            if(!save_data_unseal((Header *)save_menu_state->file_buffer,index)){
                item->state=7;
                mode_stack_set(-4);
                break;
            }
            if(save_data_load_block(index,(int)save_menu_state->file_buffer)){
                void *detail=save_menu_get_slot_date(index);
                if(index>=0){
                    if(!((event_flags_864>>26)&1)){
                        game_data_add_save();
                        save_data_store_game(0);
                    }
                    save_info_copy_header((Header_31a220 *)&save_menu_kept_current_info,(Header_31a220 *)item);
                    save_date_copy((S12 *)save_menu_kept_game_save_date,(S12 *)detail);
                    save_menu_kept_state.changed=1;
                    mode_stack_set(100);
                }else{
                    save_info_copy_header((Header_31a220 *)&save_menu_kept_system_info,(Header_31a220 *)item);
                    save_date_copy((S12 *)save_menu_kept_system_save_date,(S12 *)detail);
                    screen_fade_start(14,0.0f);
                    mode_stack_advance();
                }
            }else{
                item->state=6;
                mode_stack_set(-5);
            }
            break;
        case 3:
            result=7;
            if(save_menu_load_files(0)){
                screen_fade_start(1,0.0f);
                mode_stack_set(100);
            }
            break;
        default:
            if(phase<0) result=-phase;
            else result=1;
            break;
        }
    }
    mode_stack_pop();
    return result;
}

/* The initialization path expects caller mode 0 or 1. */
int save_file_load_icon(int mode)
{
    extern Menu *save_menu_state;
    extern char save_file_icon_ico_path[];
    extern char save_file_icon_sub_path[];
    int ret = 0;
    const char *data;
    void *dest;

    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        switch (mode) {
        case 0:
            data = save_file_icon_ico_path;
            dest = (void *)save_menu_state->icon_file;
            break;
        case 1:
            data = save_file_icon_sub_path;
            dest = (void *)(save_menu_state->icon_sys + 0xc);
            break;
        }
        file_server_read_file(data, 0, dest);
        mode_stack_advance();
        break;
    case 1:
        if (!file_server_is_request_done(0, 1)) {
            break;
        }
        mode_stack_advance();
        /* fall through */
    case 2:
        ret = 1;
        break;
    }
    mode_stack_pop();
    return ret;
}

/* SH3_RODATA 0x003c85e0 */
int save_card_write_data(int index,int existing,int erase)
{
    extern Item_319fa0 *save_menu_get_slot_info(int x);
    extern void *save_menu_get_slot_date(int x);
    extern State_319fa0 *save_menu_state;
    extern Item_319fa0 save_menu_kept_current_info;
    extern Item_319fa0 save_menu_kept_system_info;
    extern void debug_printf(char *);
    int result=0;
    Record_319f80 *record=&save_menu_state->records[save_menu_get_card()];
    int update;
    Item_319fa0 *item;
    int phase;
    int number=save_slot_index_to_number(index);
    int slot;
    Result_319fa0 info;
    int offset,size;
    if(index>=0) existing=1;
    update=((event_flags_864>>26)&1) ? 0 : 1;
    mode_stack_push();
    if(!save_menu_is_request_pending()){
        slot=save_menu_get_port_code();
        mc_server_get_card_state((slot>>4)&15,slot&15,&record->raw[0x10]);
        item=save_menu_get_slot_info(index);
        switch(phase=mode_stack_get()){
        case 0:
            if(!save_menu_check_card()){
                result=5;
                mode_stack_set(-10);
                break;
            }
            if(existing && !save_info_is_location_valid(item->state) && index<0){
                result=5;
                mode_stack_set(-10);
                break;
            }
            if(erase && item->state==2){
                debug_printf(save_menu_no_file_cleaning_log_text);
                mode_stack_set(100);
                break;
            }
            save_menu_state->path[0]='/';
            if(number>=0) save_file_get_slot_name(save_menu_state->path+1, number);
            else save_file_get_system_name(save_menu_state->path+1);
            if(existing){
                save_menu_state->handle=mc_server_request_open_dir(save_menu_state->path);
                mode_stack_set(12);
            }else{
                save_menu_state->handle=mc_server_request_create_dir(save_menu_state->path);
                mode_stack_advance();
            }
            break;
        case 1:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-10);
                break;
            }
            save_menu_state->handle=mc_server_request_open_dir(save_menu_state->path);
            mode_stack_advance();
            break;
        case 2: case 12: {
            int length,i;
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-10);
                break;
            }
            offset=0;
            if(existing){
                if(erase){
                    save_menu_state->buffer->state=2;
                    length=save_data_get_header_size();
                }else{
                    length=save_data_build_block(index,(int)save_menu_state->buffer,update);
                    save_data_seal(save_menu_state->buffer,index);
                }
                save_slot_get_file_range(index,&offset,&size);
            }else{
                length=save_data_build_block(-1,(int)save_menu_state->buffer,update);
                save_data_seal(save_menu_state->buffer,-1);
                for(i=0;i<40;i++){
                    if(save_slot_get_file_range(i,&offset,&size)){
                        Item_319fa0 *entry=(Item_319fa0 *)((char *)save_menu_state->buffer+offset);
                        entry->state=2;
                    }
                }
                if(save_slot_get_file_range(40,&size,0)){
                    length=size;
                    offset=0;
                }
            }
            save_menu_state->handle=mc_server_request_write_file(save_menu_state->path+1,save_menu_state->buffer,offset,length,!existing);
            mode_stack_advance();
            break;
        }
        case 3: case 13:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-10);
                break;
            }
            if(phase<10){
                if(save_file_load_icon(0)){
                    save_file_is_icon_name(save_menu_state->path,1);
                    save_menu_state->handle=mc_server_request_create_file(save_menu_state->path,save_menu_state->icon,0,save_menu_state->iconSize);
                    mode_stack_advance();
                }
            }else mode_stack_advance();
            break;
        case 4: {
            int length;
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-10);
                break;
            }
            save_file_is_icon_name(save_menu_state->path,0);
            length=save_file_make_icon_sys(save_menu_state->descriptor,index,0);
            save_menu_state->handle=mc_server_request_create_file(save_menu_state->path,save_menu_state->descriptor,0,length);
            mode_stack_advance();
            break;
        }
        case 5:
            mc_server_get_selection(&info);
            if(!save_card_is_selection_ready((u32 *)&info)){
                mode_stack_set(-10);
                break;
            }
            mode_stack_advance();
            break;
        case 6: case 14: {
            void *detail=save_menu_get_slot_date(index);
            if(index>=0){
                if(erase){
                    item->state=2;
                }else{
                    save_date_copy((S12 *)detail,(S12 *)save_menu_kept_current_date);
                    if(update){
                        game_data_add_save();
                        save_data_store_game(0);
                    }
                    save_info_update_current();
                    save_info_copy_header((Header_31a220 *)item,(Header_31a220 *)&save_menu_kept_current_info);
                    save_date_copy((S12 *)save_menu_kept_game_save_date,(S12 *)detail);
                    save_menu_state->status.changes.game=1;
                }
            }else{
                save_date_copy((S12 *)detail,(S12 *)save_menu_kept_system_info_date);
                save_info_copy_header((Header_31a220 *)item,(Header_31a220 *)&save_menu_kept_system_info);
                save_date_copy((S12 *)save_menu_kept_system_save_date,(S12 *)detail);
                save_menu_state->status.changes.system=1;
            }
            mode_stack_advance();
            break;
        }
        case 7: case 15:
            if(save_card_open_root()) mode_stack_advance();
            break;
        default:
            if(phase<0){
                if(phase< -10) result=7;
                else result=5;
            }else{
                if(!save_menu_is_system_only()){
                    result=3;
                    if(!save_menu_state->flags.second && !save_menu_state->flags.first) result=4;
                }else result=4;
            }
            break;
        }
    }
    mode_stack_pop();
    return result;
}

int save_card_delete_file(int command)
{
    extern Menu_322000 *save_menu_state;
    unsigned char info[0x5c0];
    int result = 0;
    Item *action;
    int slot = save_slot_index_to_number(command);
    int key, port, unit;
    char *record;
    mode_stack_push();
    key = save_menu_get_port_code();
    port = (key >> 4) & 15;
    unit = key & 15;
    if (save_menu_is_request_pending() != 0)
        goto done;

    record = save_menu_state->cards + save_menu_get_card() * 0xa78;
    action = save_menu_get_slot_info(command);
    mc_server_get_card_state(port, unit, record + 0x10);

    switch (key = mode_stack_get()) {
    case 0:
        if (save_menu_check_card() == 0) {
            result = 2;
            mode_stack_set(-10);
            break;
        }
        save_menu_state->name[0] = '/';
        if (slot >= 0)
            save_file_get_slot_name(save_menu_state->name + 1, slot);
        else
            save_file_get_system_name(save_menu_state->name + 1);
        save_menu_state->card_request = mc_server_request_delete_dir(save_menu_state->name);
        mode_stack_advance();
        break;
    case 1:
        mc_server_get_selection((Result_319fa0 *)info);
        if (save_card_is_selection_ready((u32 *)info) == 0) {
            mode_stack_set(-10);
        } else {
            action->state = 2;
            mode_stack_set(100);
        }
        break;
    default:
        if (key < 0) {
            if (key < -10) {
                result = 3;
                break;
            }
            result = 2;
        } else {
            result = 1;
        }
        break;
    }

done:
    mode_stack_pop();
    return result;
}

/* Buffer and status fields are provisional. */
int save_card_run_format_request(int type, int (*handler)(void))
{
    extern int *save_menu_state;
    extern void mc_server_get_card_state(int, int, Info_3221c0 *);
    extern void mc_server_get_selection(Buf_3221c0 *);
    Buf_3221c0 buf;
    Info_3221c0 info;
    int ret = 0;
    int token, slot, channel, state, handle;

    mode_stack_push();
    token = save_menu_get_port_code();
    slot = (token >> 4) & 15;
    channel = token & 15;
    if (!save_menu_is_request_pending()) {
        save_menu_get_card();

        switch (state = mode_stack_get()) {
        case 0:
            if (!save_menu_check_card()) {
                mode_stack_set(-1);
                break;
            }
            mc_server_get_card_state(slot, channel, &info);
            mc_server_get_selection(&buf);
            if (!info.f00) {
                mode_stack_set(-1);
                break;
            }
            if (info.card_kind != 2) {
                mode_stack_set(-1);
                break;
            }
            if (info.is_formatted != type) {
                mode_stack_set(-1);
                break;
            }
            if (buf.f04 == slot && buf.f08 == channel) {
                handle = handler();
                if (handle > 0) {
                    *save_menu_state = handle;
                    mode_stack_advance();
                }
            } else {
                mode_stack_set(-1);
            }
            break;
        case 1:
            mc_server_get_selection(&buf);
            if (!save_card_is_selection_ready((u32 *)&buf)) {
                mode_stack_set(-10);
            } else {
                mode_stack_set(100);
            }
            break;
        default:
            if (state < 0) {
                if (state < -10) {
                    ret = 3;
                } else {
                    ret = 2;
                }
            } else {
                ret = 1;
            }
            break;
        }
    }
    mode_stack_pop();
    return ret;
}

int save_card_format(void)
{
    return save_card_run_format_request(0,mc_server_request_format);
}

/* SH3_RODATA 0x003c8620 */
int save_card_update_read(void)
{
    extern void mc_server_get_card_state(int,int,int *);
    extern void mc_server_get_selection(int *);
    int snapshot[376],entry[8],r=0;
    mode_stack_push();
    if (save_menu_check_card()) {
        int key;
        save_menu_get_card();
        key=save_menu_get_port_code();
        mc_server_get_card_state((key>>4)&0xf,key&0xf,entry);
        switch (entry[1]) {
        case 1:
        case 0:
            mc_server_get_selection(snapshot);
            if (snapshot[0]==0) {
                r=1;
            } else {
                switch (mode_stack_get()) {
                case 0:
                    if (save_card_open_root()) mode_stack_advance();
                    break;
                case 1:
                    switch (save_card_read_system_info()) {
                    case 2: case 3: case 4: case 5: case 6:
                        save_menu_build_card_options();
                        mode_stack_advance();
                        break;
                    case 0: case 1:
                        break;
                    }
                    break;
                case 2:
                    r=1;
                    break;
                }
            }
            break;
        }
    }
    mode_stack_pop();
    return r;
}

int save_card_start_check(void)
{
    extern Menu *save_menu_state;
    save_menu_state->card_request = mc_server_request_check();
    save_file_list_new_files((Request *)save_menu_state->system_file_plan, -1);
    return save_file_list_new_files((Request *)save_menu_state->slot_file_plan, 0);
}

int save_card_find_newest(void) {
    extern Mgr_322530 *save_menu_state;
    S12 r;
    int ret;
    int i;
    Item *info;
    Slot_322530 *s;
    Stamp *h;

    ret = -1;
    for (i = 0; i <= 0; i++) {
        info = save_card_get_slot_info(i, -1);
        s = &save_menu_state->cards[i];
        if (s->f10 != 0 && s->card_kind != 0 && s->card_kind == 2 && s->is_formatted != 0 && info->state == 0xA) {
            h = save_card_get_slot_date(i, -1);
            if (ret >= 0) {
                if (save_date_compare((S12 *)h, &r) <= 0)
                    continue;
            }
            ret = i;
            save_date_copy(&r, (S12 *)h);
        }
    }
    return ret;
}

int save_card_find_last_used(void) {
    extern Mgr_322530 *save_menu_state;
    S12 r;
    int ret = -1;
    int i = 0;
    Item *info;
    Slot_322530 *s;
    const S12 *source = (const S12 *)save_menu_kept_system_save_date_alt;
    r = *source;
    for (; i <= 0; i++) {
        info = save_card_get_slot_info(i, -1);
        s = &save_menu_state->cards[i];
        if (s->f10 != 0 && s->card_kind != 0 && s->card_kind == 2 && s->is_formatted != 0 && info->state == 0xA) {
            if (save_date_compare((S12 *)(save_card_get_slot_date(i, -1)), &r) == 0) {
                ret = i;
                break;
            }
        }
    }
    return ret;
}

void save_info_set_location(int arg0, int arg1)
{
    int result0;

    result0 = save_info_pack_location(arg0, arg1);
    save_menu_kept_current_location = result0;
}

int save_menu_run_mode(int arg0)
{
    int uVar1;
    int uVar2;

    uVar1 = (int)memory_segment_get_address(9);
    uVar2 = memory_segment_get_size(9);
    return save_menu_run((void *)uVar1,uVar2,arg0);
}

int save_menu_run_load(int x) { if (x) return save_menu_run_mode(0); else return save_menu_run_mode(4); }

int save_menu_run_save(int x) { if (x) return save_menu_run_mode(6); else return save_menu_run_mode(5); }

int save_menu_run_clear_save(int x) { if (x) return save_menu_run_mode(8); else return save_menu_run_mode(7); }

int save_menu_run_system_save(int mode)
{
    switch (mode) {
    case 0:
    default:
        return save_menu_run_mode(1);
    case 1:
        return save_menu_run_mode(2);
    case 2:
        return save_menu_run_mode(3);
    case 3:
        return save_menu_run_mode(9);
    }
}

void save_info_update_location(int a0) {
    float pos[4];
    int id;
    int r;

    if (a0 != 0) {
        save_info_set_location(a0, 0);
        return;
    }
    player_get_position(pos);
    id = map_get_area();
    if (id == 0xC) {
        r = map_find_split_number(pos[0], pos[2]);
    } else {
        r = map_room_cell_from_position(pos[0], pos[2]);
    }
    save_info_set_location(r, id);
}
