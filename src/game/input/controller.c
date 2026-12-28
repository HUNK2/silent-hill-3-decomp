/* input/controller: 0x00193840 to 0x00193ee0. The grouping is well supported. */

#include "basic.h"
#include "game/input/controller.h"

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: controller_is_stable @ 0x001938a0 (28 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 489fb099a2e0ed910d12718bbeff860985a4397d898acc3b1273a7cd79946734
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
/* Button mapping and analog axis conversion inferred from threshold tests. */
typedef struct {
    int index, button, axis;
    float fallback;
    int mode;
    float threshold;
} Mapping;
typedef struct {
    unsigned char previous[256],current[256];
    int active,fields[3];
    unsigned char capabilities[104];
    int port,state[2];
    unsigned buttons;
    float value[28];
} Pad;
typedef struct {
    char pad0[0x200];
    int f200;
    char pad204[0x2C];
    unsigned char f230[0x14];
    int f244;
    int f248;
    int f24C;
    char pad250[0x28];
    int f278;
} Obj;
/* Store request fields and the optional 16-byte name. */
typedef struct {
    int parameter[4];
    char name[16];
    int pending, unknown, busy;
} Fields;
typedef struct {
    char prefix[0x254];
    Fields fields;
} Request;
struct Obj193 {
    char pad0[0x100];
    char f100[0x100];
    int f200;
    char pad204[0xc];
    char f210[0x14];
    int f224;
    char pad228[0x8];
    char f230[0x14];
    int f244;
    char pad248[0x8];
    int f250;
    char pad254[0x24];
    int f278;
    int f27c;
    int f280;
    int marker;
    float values[28];
};
struct S { char a[0x288]; float values[]; };

extern char *strncpy(char *, const char *, unsigned);
extern void scePad2Init(int);
extern int scePad2CreateSocket(void *, void *);
extern int scePad2Read(int, char *);
extern int scePad2GetButtonProfile(int, char *);
extern int scePad2GetState(int);
extern int pad_get_button_value(int,void *,int);
extern int sceVibGetProfile(int, char *);
extern int sceVibSetActParam(int, int, unsigned char *, int, volatile unsigned int *);
extern void sceDbcInit(void);
static void controller_reset_values(int arg0);
extern void controller_map_inputs(Pad *pad);
extern int controller_send_vibration(Obj *o);
extern Mapping controller_input_mapping_table[];

/* A nonnegative bit index is expected, with -1 as the absent-bit sentinel. */
int controller_has_input(const unsigned char *flags, int index)
{
    int result = 0;
    if (index != -1) {
        unsigned char mask = (unsigned char)(1 << (index % 8));
        if (flags[index / 8] & mask)
            result = 1;
    }
    return result;
}

#define true 1
#define false 0
s32 controller_is_stable(u8 *a0) {
    s32 ret = 0;
    if (*(s32 *)(a0 + 0x280) == 2) {
        ret = 1;
    }
    return ret;
}
#undef true
#undef false

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

static void controller_reset_values(int arg0)
{
    unsigned uVar1;
    int iVar2;
    int iVar3;

    uVar1 = 0;
    iVar2 = 0;
    do {
        iVar3 = arg0 + iVar2;
        uVar1 = uVar1 + 8;
        *(int *)(iVar3 + 0x288) = 0xbf800000;
        *(int *)(iVar3 + 0x28c) = 0xbf800000;
        iVar2 = iVar2 + 0x20;
        *(int *)(iVar3 + 0x290) = 0xbf800000;
        *(int *)(iVar3 + 0x294) = 0xbf800000;
        *(int *)(iVar3 + 0x298) = 0xbf800000;
        *(int *)(iVar3 + 0x29c) = 0xbf800000;
        *(int *)(iVar3 + 0x2a0) = 0xbf800000;
        *(int *)(iVar3 + 0x2a4) = 0xbf800000;
    } while (uVar1 < 0x14);
    iVar2 = uVar1 * 4;
    for (; uVar1 < 0x1c; uVar1 = uVar1 + 1) {
        *(int *)(arg0 + iVar2 + 0x288) = 0xbf800000;
        iVar2 = iVar2 + 4;
    }
    *(int *)(arg0 + 0x284) = 0;
}

void controller_map_inputs(Pad *pad)
{
    unsigned i;
    pad->buttons=0;
    if(pad->active<=0) return;
    for(i=0;i<28;i++){
        int index;
        unsigned mask;
        Mapping *map=&controller_input_mapping_table[i];
        float *out,sign,v;
        index=map->index;
        mask=1u<<index;
        if(controller_has_input((const unsigned char *)pad->capabilities,map->button) &&
           pad_get_button_value(pad->port,pad->current,map->button)>0)
            pad->buttons|=mask;
        if(controller_has_input((const unsigned char *)pad->capabilities,map->axis))
            pad->value[index]=(1.0f/255.0f)*pad_get_button_value(pad->port,pad->current,map->axis);
        else
            pad->value[index]=map->fallback;

        out=&pad->value[index];
        sign=1.0f;
        v=*out;
        switch(map->mode){
        case 1:
            if(pad->buttons&mask) *out=map->threshold;
            break;
        case 2:
            if(v>=map->threshold) pad->buttons|=mask;
            break;
        case 4:
            sign=-1.0f;
            /* fall through */
        case 3:
            {
            float threshold=map->threshold;
            v-=0.5f;
            v*=sign;
            if(v>=threshold){
                pad->buttons|=mask;
                v=(v-threshold)/(0.5f-threshold);
            }else{
                v=0;
            }
            *out=v;
            }
            break;
        case 0:
            break;
        }
    }
}

/* Field types and callback signatures are inferred from register use. */

void controller_clear_motor_levels(unsigned char * object0)
{
    *(int *)(object0 + 0x248) = 0;
    *(int *)(object0 + 0x24c) = 0;
}

int controller_send_vibration(Obj *o)
{
    int ret;
    unsigned int i;
    volatile unsigned int flags;

    ret = 0;
    if (o->f200 < 0)
        goto finish;
    if (o->f244 <= 0)
        goto finalize;
    if ((o->f230[0] & 3) == 0)
        goto finish;
    flags = 0;
    i = 0;
    flags |= o->f248 & 1;
    flags |= (unsigned int)o->f24C << 1;
    goto retry;
next:
    ++i;
    if (i >= 400u)
        goto check;
retry:
    if (sceVibSetActParam(o->f278, o->f244, o->f230, 2, &flags) <= 0)
        goto next;
check:
    if (i < 400u)
        ret = 1;
finish:
finalize:
    controller_clear_motor_levels((unsigned char *)o);
    return ret;
}

int controller_init_library(void)
{
    sceDbcInit();
    scePad2Init(0);
    return 1;
}

int controller_is_ready(char *arg0)
{
    int uVar1;

    uVar1 = 0;
    if (*(int *)((int)arg0 + 0x27c) != 0) {
        uVar1 = controller_is_stable((unsigned char *)arg0);
    }
    return uVar1;
}

int controller_set_open_parameters(Request *p, int a, int b, int c, int d, const char *name)
{
    int result = 0;
    if (p->fields.busy == 0) {
        Fields *fields = &p->fields;
        p->fields.pending = 1;
        fields->parameter[0] = a;
        fields->parameter[1] = b;
        fields->parameter[2] = c;
        fields->parameter[3] = d;
        if (name != 0)
            strncpy(fields->name, name, sizeof(fields->name));
        result = 1;
    }
    return result;
}

int controller_open(Request *request)
{
    int result = 0;
    if (request->fields.busy == 0) {
        Fields *fields = 0;
        if (request->fields.pending != 0)
            fields = &request->fields;
        request->fields.unknown = scePad2CreateSocket(fields, request);
        result = 1;
        request->fields.busy = 1;
    }
    return result;
}

int controller_update(struct Obj193 *object)
{
    int result = 0;
    if (object->f27c != 0) {
        int status = scePad2GetState(object->f278);
        object->f250 = status;
        switch (status) {
        case 1:
            if (object->f280 == 0)
                object->f280 = 1;
            break;
        case 0:
        case 2:
        case 3:
            object->f280 = 0;
            break;
        default:
            object->f280 = 0;
            break;
        }
        switch (object->f280) {
        case 1:
            if ((object->f224 = scePad2GetButtonProfile(object->f278, object->f210)) < 0)
                break;
            object->f244 = sceVibGetProfile(object->f278, object->f230);
            object->f280 = 2;
        case 2:
            object->f200 = scePad2Read(object->f278, object->f100);
            controller_send_vibration((Obj *)object);
            controller_map_inputs((Pad *)object);
            result = 1;
            break;
        default:
        case 0:
            controller_reset_values((int)object);
            controller_clear_motor_levels((unsigned char *)object);
            break;
        }
    }
    return result;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int controller_get_buttons(struct Obj193 *object)
{
    int result = 0;
    if (object->f27c != 0) {
        result = object->marker;
    }
    return result;
}

 float controller_get_value(struct S *p,int i) { float r=-1.0f; if (*(int *)((char *)p+0x27c)) r=p->values[i]; return r; }

int controller_set_motor_level(unsigned char *p,unsigned i,int x) { int r=0; if (*(int *)(p+0x27c)) { unsigned off=i*4; off+=(unsigned)p; r=1; *(int *)(off+0x248)=x; } return r; }
