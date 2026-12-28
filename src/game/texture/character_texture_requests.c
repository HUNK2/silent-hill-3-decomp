/* texture/character_texture_requests: 0x001d1b70 to 0x001d1c90. The grouping is likely. */

#include "game/texture/character_texture_requests.h"
#include "game/texture/texture_upload.h"

typedef struct {unsigned short id;unsigned char state;int first,second;} Rec;
typedef struct { short value; char rest[10]; } ShortSlot;
typedef struct { unsigned char value; char rest[11]; } ByteSlot;
typedef struct { int value; char rest[8]; } WordSlot;
typedef struct {
    unsigned short request_model_ids;
    signed char request_slots;
    signed char pad3;
    int request_images;
    int request_palettes;
} Req;
typedef struct {
    unsigned int count;
    Req reqs[1];
} Queue;
typedef struct {
    char pad0[0x98];
    int items[1];
} Obj;

extern void texture_file_get_image_and_palette(void *, int *, int *);
extern Obj *character_model_find(int);
extern Queue character_texture_requests_alt;
extern ByteSlot character_texture_request_slots[];
extern WordSlot character_texture_request_images[];
extern WordSlot character_texture_request_palettes[];
extern int character_texture_requests;

void character_texture_request_set(unsigned short id, unsigned char state, char *ix){
    extern Rec character_texture_request_model_ids[];int first,second,i;texture_file_get_image_and_palette((void *)ix, &first, &second);i=character_texture_requests;character_texture_request_model_ids[i].id=id;character_texture_request_model_ids[i].state=state;character_texture_request_model_ids[i].first=first;character_texture_request_model_ids[i].second=second;++character_texture_requests;}

/* Four known field positions in twelve-byte records. */
void character_texture_request_reset(short code, unsigned char flags)
{
    extern ShortSlot character_texture_request_model_ids[];
    int index = character_texture_requests;
    character_texture_request_model_ids[index].value = code;
    character_texture_request_slots[index].value = flags;
    character_texture_request_images[index].value = 0;
    character_texture_request_palettes[index].value = 0;
    ++character_texture_requests;
}

void character_texture_apply_requests(void) {
    unsigned int i;
    Obj *o;
    Req *r;
    unsigned int offset;
    Queue *group;

    for (offset = 0, i = 0; i < character_texture_requests_alt.count; offset += sizeof(Req), i++) {
        group = (Queue *)((unsigned int)&character_texture_requests_alt + offset);
        r = &group->reqs[0];
        o = character_model_find(group->reqs[0].request_model_ids);
        if (group->reqs[0].request_images == 0) {
            texture_restore_pixels((void *)(o->items[r->request_slots]));
            texture_restore_palette((void *)(o->items[r->request_slots]));
        } else {
            texture_set_pixels((void *)(o->items[r->request_slots]), r->request_images);
            texture_set_palette((void *)(o->items[r->request_slots]), r->request_palettes);
        }
    }
    character_texture_requests_alt.count = 0;
}
