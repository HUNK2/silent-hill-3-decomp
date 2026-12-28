/* character/character_model_register: 0x001d1630 to 0x001d1b00. The grouping is likely. */

#include "game/character/character_model_register.h"
#include "game/character/character_data_load.h"

typedef struct Sub Sub;

#define AT(type,p,o) ((type *)((char *)(p) + (o)))

typedef struct {
    int id;
    char pad4[0xc];
    int file;
    char pad14[0x24];
    int opaque_group_count;
    char pad3c[0x1c];
    int transparent_group_count;
    char pad5c[0x3c];
    int f98[];
} S1d1630;
/* Model section runs inferred from packed offsets and consecutive index changes. */
typedef struct { unsigned size; unsigned info[4]; unsigned offset; } Part;
typedef struct { unsigned next; int data[13]; unsigned key; } Item;
typedef struct { int value, flags; } Key;
typedef struct { int data[8]; unsigned first; int offset, second, secondOffset, info[3], keys; } List;
typedef struct { int data[2], offset, info[2], count; } Group;
typedef struct { int header; unsigned short id, flags; unsigned transfer_id, channel, end, list; } Model;
typedef struct {
    int data[4]; Model *file;
    char reserved[28];
    unsigned char has_transparent_parts;
    char flags[7];
    int opaque_group_count, a;
    short opaque_group_starts[6], opaque_group_textures[6];
    int transparent_group_count, b;
    short transparent_group_starts[2], transparent_group_textures[2];
    int info[12], parts[1];
} Output;
struct Sub {
    int pad00;
    int f04;
    char reserved08[0xc];
    int f14;
};
typedef struct {
    int id;
    int pad04[3];
    Sub *file;
    Sub *file_copy;
    int header;
} Node;
typedef struct Node_1d1a80 {
    char pad0[0xC];
    unsigned short kind;
    char padE[0xAE];
    struct Node_1d1a80 *next;
    char padC0[0x23C];
    Node *model_record;
} Node_1d1a80;
/* Address-based names and inferred types are provisional. */
typedef struct Node_1d1b00 { char pad[0xc]; unsigned short kind; char unknown[0xae]; struct Node_1d1b00 *next; char body[0x23c]; void *model_record; } Node_1d1b00;

extern Node_1d1a80 *character_get_first(void);
extern void *texture_create(Part *, Part *, Model *, int);
extern void *texture_free(void *);
extern Node *character_model_find_or_add(int);
extern void *character_model_find(int);
extern void *character_model_remove(S1d1630 *);
extern void character_model_build_texture_groups(Output *out);
extern Node *character_model_attach_file(Sub *a0, int a1);

int character_model_free(unsigned address)
{
    register S1d1630 *state = (S1d1630 *)address;
    int index, offset;
    if (state->id == 0)
        return 0;
    index = 0;
    offset = 0;
    goto check;
    do {
        texture_free((void *)(((S1d1630 *)((char *)state + offset))->f98[0]));
        offset += 4;
        ++index;
    check:
        ;
    } while (index < (int)((unsigned)state->opaque_group_count + (unsigned)state->transparent_group_count));
    state->id = 0;
    character_model_remove(state);
    state->file = 0;
    return 1;
}

int character_model_unregister(int arg0)
{
    int lVar1;
    int uVar2;

    lVar1 = (int)character_model_find(arg0);
    if ((lVar1 == 0) || (*(int *)((int)lVar1 + 0x18) == 0)) {
        uVar2 = -1;
    }
    else {
        uVar2 = character_model_free(lVar1);
    }
    return uVar2;
}

void character_model_build_texture_groups(Output *out)
{
    List *list;
    Model *model = out->file;
    int i;
    list = AT(List,model,model->list);
    if (model->channel == model->end) {
        Group *group = AT(Group,model,model->channel);
        Part *part = AT(Part,group,group->offset);
        for (i = 0; i < group->count; ++i) {
            Part *next = AT(Part,part,part->offset);
            out->parts[i] = (int)texture_create(part, next, model, model->id);
            part = AT(Part,next,next->size + 48);
        }
    }
    out->opaque_group_count = 0;
    out->a = 0;
    out->transparent_group_count = 0;
    out->b = 0;
    if (model->transfer_id > 1) {
        /* Declaration order here only affects register choice. */
        char *keys;
        int n;
        int key;
        char *index;
        Item *it;
        int previous;
        int i;

        it = AT(Item,list,list->offset);
        previous = 65535;
        n = list->first;
        for (i = 0; i < n; ++i) {
            index = (char *)it;
            keys = (char *)list;
            index += it->key;
            keys += list->keys;
            key = ((Key *)keys)[*(short *)index].value;
            if (key != previous) {
                previous = key;
                out->opaque_group_starts[out->opaque_group_count] = i;
                out->opaque_group_textures[out->opaque_group_count++] = key;
            }
            it = AT(Item,it,it->next);
        }
        out->opaque_group_starts[out->opaque_group_count] = n;
        out->opaque_group_textures[out->opaque_group_count] = -1;
        if (model->transfer_id > out->opaque_group_count) {
            int j;

            out->has_transparent_parts = 1;
            n = list->second;
            it = AT(Item,list,list->secondOffset);
            for (j = 0; j < n; ++j) {
                index = (char *)it;
                keys = (char *)list;
                index += it->key;
                keys += list->keys;
                key = ((Key *)keys)[*(short *)index].value;
                if (key != previous) {
                    previous = key;
                    out->transparent_group_starts[out->transparent_group_count] = j;
                    out->transparent_group_textures[out->transparent_group_count++] = key;
                }
                it = AT(Item,it,it->next);
            }
        } else {
            out->has_transparent_parts = 0;
        }
        out->transparent_group_starts[out->transparent_group_count] = n;
        out->transparent_group_textures[out->transparent_group_count] = -1;
    } else {
        out->opaque_group_starts[out->opaque_group_count++] = 0;
        out->opaque_group_starts[out->opaque_group_count] = list->first;
        out->has_transparent_parts = 0;
    }
}

Node *character_model_attach_file(Sub *a0, int a1) {
    int id = (a1 != 0) ? a1 : a0->f04;
    Node *n = character_model_find_or_add(id);
    n->file = a0;
    n->file_copy = n->file;
    n->header = (int)((char *)n->file_copy + n->file_copy->f14);
    n->id = id;
    return n;
}

int
character_model_register(char *arg0, char *arg1, int arg2, char *arg3, int arg4)
{
    int uVar1;
    int iVar2;

    uVar1 = (int)character_model_attach_file((Sub *)arg0,arg4);
    character_model_build_texture_groups((Output *)uVar1);
    iVar2 = (int)uVar1;
    *(int *)(iVar2 + 0x1c) = (int)arg1;
    *(int *)(iVar2 + 0x20) = arg2;
    *(int *)(iVar2 + 0x28) = (int)arg3;
    return uVar1;
}

int character_model_link_character(int a0) {
    Node_1d1a80 *n;

    for (n = character_get_first(); n != 0; n = n->next) {
        if (n->kind == a0 && (int)character_data_find_loaded(n->kind, -1) != 0) {
            n->model_record = character_model_find_or_add(a0);
            return 1;
        }
    }
    return 0;
}

void character_model_link_all(void)
{
    extern Node_1d1b00 *character_get_first(void);
    extern void *character_model_find_or_add(int);
    Node_1d1b00 *iVar1;
    int lVar2;
    void *uVar3;

    for (iVar1 = character_get_first(); iVar1 != 0; iVar1 = iVar1->next) {
        lVar2 = (int)character_data_find_loaded(iVar1->kind, -1);
        if (lVar2 != 0) {
            uVar3 = character_model_find_or_add(iVar1->kind);
            iVar1->model_record = uVar3;
        }
        else {
            iVar1->model_record = 0;
        }
    }
}
