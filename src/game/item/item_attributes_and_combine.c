/* item/item_attributes_and_combine: 0x002a98c0 to 0x002aa6e0. The grouping is well supported. */

#include "game/item/item_attributes_and_combine.h"
#include "game/inventory/inventory.h"
#include "game/save/game_data.h"

struct Info2A9 {
    short f00;
    short f02;
    short f04;
    short f06;
};

extern void debug_printf(char *, unsigned int, unsigned int);
extern int sprintf(char *,char *,...);
extern int strlen(char *);
static long long *item_get_text_record(int i);
extern char item_bad_attribute_text[];
extern const char item_combine_none_text[];
extern const char item_combine_single_text[];
extern const char item_combine_false_text[];
extern const char item_combine_bleach_and_detergent_text[];
extern const char item_combine_oxydol_and_pig_lever_text[];
extern const char item_combine_oxydol_or_lever_and_match_text[];
extern const char item_combine_oxydol_lever_and_match_text[];
extern char item_count_list_format[];
extern char item_count_gun_first_format[];
extern char item_count_ammo_first_format[];
extern unsigned int event_flags_0;
extern unsigned int event_flags_64;
extern unsigned event_flags_160;
extern unsigned event_flags_288;
extern unsigned event_flags_416;
extern unsigned int event_flags_736;
extern long long item_message_number_table[];

static long long *item_get_text_record(int i) {
     return &item_message_number_table[i]; }

int item_is_hard_riddle_level(void)
{
    int result0;

    result0 = game_data_get_riddle_level();
    return ((unsigned)((result0 & 0xff) ^ 2) < 1);
}

short item_get_message_numbers(int a0, int *a1, int *a2, int *a3) {
    struct Info2A9 *s0;
    int s1, s2, s3;
    s0 = (struct Info2A9 *)item_get_text_record(a0);
    s1 = s0->f02;
    s3 = s0->f04;
    s2 = s0->f06;
    switch (a0) {
    case 0x1:
        if ((event_flags_0 >> 5) & 1) {
            s3 = 0xd;
            s2 = 0xf;
        }
        break;
    case 0x24:
        if ((event_flags_64 >> 15) & 1) {
            s2 = 0x54;
        }
        break;
    case 0x2e:
        if (item_is_hard_riddle_level() != 0) {
            s2 = -1;
        }
        break;
    case 0x1f:
        if (((event_flags_0 >> 4) & 1) && !((event_flags_0 >> 7) & 1)) {
            s3 = 0xc8;
            s2 = -1;
        }
        break;
    case 0x47:
        if ((event_flags_736 >> 13) & 1) {
            s3 = 0xad;
        } else if ((event_flags_736 >> 14) & 1) {
            s3 = 0xae;
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
        if (item_is_hard_riddle_level() == 0) {
            s2 = -1;
        }
        break;
    }
    if (a1 != 0) {
        *a1 = s1;
    }
    if (a2 != 0) {
        *a2 = s3;
    }
    if (a3 != 0) {
        *a3 = s2;
    }
    return s0->f00;
}

/* SH3_RODATA 0x003c6ca0 */
unsigned int item_get_attributes(unsigned int a0) {
    unsigned int flags = 0;
    int val;
    switch (a0) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 13:
        flags |= 0x400;
        break;
    case 9: case 10: case 11: case 12:
        flags |= 0x580;
        break;
    case 14: case 15: case 16: case 17:
        flags |= 0x980;
        break;
    case 18: case 19: case 20:
        flags |= 0x1900;
        break;
    case 21:
        flags |= 0x901;
        break;
    case 22: case 24:
    case 82: case 83: case 84: case 85: case 86: case 87: case 88: case 89:
    case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97:
    case 98: case 99: case 100: case 101: case 102: case 103: case 104: case 105:
    case 106: case 107:
        flags |= 0x204;
        break;
    case 26:
        flags |= 0x205;
        break;
    case 27:
        flags |= 0x201;
        break;
    case 32:
        flags |= 0x4000;
    case 33:
        flags |= 0x7900;
        break;
    case 34:
        flags |= 0x204;
        break;
    case 31:
        flags |= 0x20c;
        break;
    case 62: case 72: case 76:
        flags |= 0x200;
        break;
    case 35: case 47: case 60: case 61: case 64: case 66: case 69: case 78:
        flags |= 0x201;
        break;
    case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43:
    case 44: case 45: case 46: case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 63:
    case 65: case 67: case 68: case 70: case 71: case 73: case 74: case 75:
    case 77: case 79: case 80: case 81:
        flags |= 0x203;
        break;
    case 108: case 109: case 110:
        flags |= 0x200;
        break;
    case 0: case 23: case 25: case 28: case 29: case 30:
    default:
        flags |= 0x4000;
        break;
    }
    item_get_message_numbers(a0, 0, 0, &val);
    if (val >= 0) {
        flags |= 0x10;
    }
    switch (a0) {
    case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b:
        if (item_is_hard_riddle_level())
            break;
        /* Fall through: include the same option bit as the direct cases. */
    case 0x19: case 0x24: case 0x4a: case 0x4b:
    case 0x4d: case 0x50: case 0x51:
        flags |= 0x20;
        break;
    }
    switch (a0) {
    case 0x3e: case 0x48: case 0x4c:
        flags |= 0x40;
        break;
    }
    if (!flags || !(flags & 0x4e00)) {
        debug_printf(item_bad_attribute_text, a0, flags);
    }
    return flags;
}

/* SH3_RODATA 0x003c6e60 */
/* SH3_RODATA 0x003c6e80 */
int item_get_combine_result(const int *tokens)
{
    extern int debug_printf(const char *, ...);
    int state = 0;
    int first = 0;
    int token;
    while ((token = *tokens++) != 0 && state != 2) {
        switch (state) {
        case 0:
            first = token;
            state = 1;
            break;
        case 1:
            switch (first) {
            case 0x2c:
                if (token == 0x30)
                    state = 3;
                else
                    state = 2;
                break;
            case 0x30:
                if (token == 0x2c)
                    state = 3;
                else
                    state = 2;
                break;
            case 0x39:
                switch (token) {
                case 0x3a: state = 4; break;
                case 0x3b: state = 5; break;
                default: state = 2; break;
                }
                break;
            case 0x3a:
                switch (token) {
                case 0x39: state = 4; break;
                case 0x3b: state = 6; break;
                default: state = 2; break;
                }
                break;
            case 0x3b:
                switch (token) {
                case 0x39: state = 5; break;
                case 0x3a: state = 6; break;
                default: state = 2; break;
                }
                break;
            default:
                state = 2;
                break;
            }
            break;
        case 3:
            state = 2;
            break;
        case 4:
            if (token == 0x3b)
                state = 7;
            else
                state = 2;
            break;
        case 5:
            if (token == 0x3a)
                state = 7;
            else
                state = 2;
            break;
        case 6:
            if (token == 0x39)
                state = 7;
            else
                state = 2;
            break;
        case 7:
            state = 2;
            break;
        }
    }

    switch (state) {
    default:
        first = 0;
        debug_printf(item_combine_none_text);
        break;
    case 1:
        debug_printf(item_combine_single_text, first);
        break;
    case 2:
        first = 0x70;
        debug_printf(item_combine_false_text);
        break;
    case 3:
        first = 0x71;
        debug_printf(item_combine_bleach_and_detergent_text);
        break;
    case 4:
        first = 0x72;
        debug_printf(item_combine_oxydol_and_pig_lever_text);
        break;
    case 5:
    case 6:
        first = 0x73;
        debug_printf(item_combine_oxydol_or_lever_and_match_text);
        break;
    case 7:
        first = 0x74;
        debug_printf(item_combine_oxydol_lever_and_match_text);
        break;
    }
    return first;
}

/* SH3_RODATA 0x003c6ea0 */
int item_get_gun_ammo_pair(int a0, int *a1, int *a2) {
    extern unsigned int inventory_owned_items[];
    int out1;
    int out2;
    int ret;
    if ((inventory_owned_items[a0 >> 5] >> (a0 & 0x1f)) & 1) {
        if (a0 == 0x20) {
            if (item_get_gun_ammo_pair(inventory_get_last_gun(), 0, &out2) != 0) {
                a0 = out2;
            }
        }
        out1 = a0;
        out2 = a0;
        switch (a0) {
        case 9:
            out2 = 0xe;
            break;
        case 10:
            out2 = 0xf;
            break;
        case 11:
            out2 = 0x10;
            break;
        case 12:
            out2 = 0x11;
            break;
        case 14:
            out1 = 9;
            break;
        case 15:
            out1 = 10;
            break;
        case 16:
            out1 = 11;
            break;
        case 17:
            out1 = 12;
            break;
        }
        if (out1 == out2) {
            ret = 0;
        } else if (out1 == a0) {
            ret = 1;
        } else if (out2 == a0) {
            ret = 2;
        } else {
            ret = 0;
        }
    }
    else {
        out2 = 0;
        out1 = 0;
        ret = 0;
    }
    if (ret == 0) {
        out2 = a0;
        out1 = a0;
    }
    if (a1 != 0) {
        *a1 = out1;
    }
    if (a2 != 0) {
        *a2 = out2;
    }
    return ret;
}

int item_get_count_text(int item,int *ids,int *counts,int *size,char *text)
{
    extern unsigned inventory_owned_items[];
    char tmp[16];
    int tempids[4],tempcounts[4];
    int n=0,len;
    char *format;
    int flags=item_get_attributes(item);
    if(!ids) ids=tempids;
    if(!counts && text) counts=tempcounts;
    if(!text) text=tmp;
    if(!flags){
        text[0]=0;
        len=0;
    }else if(!(flags&256)){
        if((inventory_owned_items[item>>5]>>(item&31))&1){
            text[0]=0;
            len=0;
            counts[0]=1;
        }else{
            text[0]='X';
            text[1]=0;
            counts[0]=0;
            len=1;
        }
        ids[n++]=item;
    }else{
        switch(item_get_gun_ammo_pair(item,ids,ids+1)){
        case 0:
            switch(item){
            case 18: case 19: case 20: case 21:
                ids[n++]=item;
                break;
            case 33:
                if((inventory_owned_items[0]>>18)&1) ids[n++]=18;
                if((inventory_owned_items[0]>>19)&1) ids[n++]=19;
                if((inventory_owned_items[0]>>20)&1) ids[n++]=20;
                break;
            }
            format=item_count_list_format+(3-n)*3;
            break;
        case 1: n=2; format=item_count_gun_first_format; break;
        case 2: n=2; format=item_count_ammo_first_format; break;
        }
        if(counts){
            int i;
            for(i=0;i<n;i++) counts[i]=inventory_get_item_count(ids[i]);
            sprintf(text,format,counts[0],counts[1],counts[2]);
        }else text[0]=0;
        len=strlen(text);
    }
    if(size) *size=n;
    return len;
}

int item_is_use_effective(int mode)
{
    int allowed;
    switch (mode) {
    case 0:
        allowed = 0;
        break;
    default:
        return 1;
    case 0x35:
        allowed = !((event_flags_288 >> 8) & 1);
        break;
    case 0x71:
        allowed = (event_flags_160 >> 27) & 1;
        break;
    }
    return allowed;
}

/* Provisional grouped identifier ranges. */
int item_get_text_page(int id, int offset)
{
    if (offset < 0) id = -1;
    else {
        switch (id) {
        default:
            if (offset > 0) id = -1;
            break;
        case 15: case 16:
            id += offset;
            if (id > 16) id = -1;
            break;
        case 33: case 34:
            id += offset;
            if (id > 34) id = -1;
            break;
        case 81: case 82: case 83:
            id += offset;
            if (id > 83) id = -1;
            break;
        case 84: case 85: case 86: case 87:
            id += offset;
            if (id > 87) id = -1;
            break;
        case 92: case 93:
            id += offset;
            if (id > 93) id = -1;
            break;
        case 100: case 101: case 102:
            id += offset;
            if (id > 102) id = -1;
            break;
        case 109: case 110:
            id += offset;
            if (id > 110) id = -1;
            break;
        case 120: case 121:
            id += offset;
            if (id > 121) id = -1;
            break;
        case 0: case 1:
            id += offset;
            if (id > 1) id = -1;
            break;
        case 3: case 4:
            id += offset;
            if (id > 4) id = -1;
            break;
        case 5: case 6:
            id += offset;
            if (id > 6) id = -1;
            break;
        case 7: case 8:
            id += offset;
            if (id > 8) id = -1;
            break;
        case 9: case 10:
            id += offset;
            if (id > 10) id = -1;
            break;
        }
    }
    return id;
}

int item_get_use_failure_message(int id)
{
    int result = 0x113;
    switch (id) {
    case 0x39:
    case 0x3a:
    case 0x73:
        result = 5;
        break;
    case 0x3b:
        result = 3;
        break;
    case 0x72:
        if ((event_flags_416 >> 5) & 1)
            result = 9;
        else
            result = 7;
        break;
    }
    return result;
}
