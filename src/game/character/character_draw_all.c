/* character/character_draw_all: 0x001d12f0 to 0x001d15b0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-store-v1.h"
#include "game/character/character_draw_all.h"
#include "game/character/character_packet_buffers.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/billboards_and_beam_blade.h"
#include "game/graphics/character_visibility.h"
#include "game/lighting/character_lights.h"
#include "game/lighting/shadow_light_queue.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/model/character_model_draw.h"
#include "game/model/character_texture_layer.h"
#include "game/model/model_instance.h"
#include "game/texture/noise_texture_layers.h"

typedef struct {
    char pad0[0x28];
    int f28;
} Sub;
typedef struct {
    char pad0[0x2FC];
    Sub *f2FC;
} Item;
typedef struct {
    Item *it;
    int pad;
} Entry;

typedef struct { Quad row[4]; } MatrixView;
typedef struct Node {
    int unknown;
    struct Node *next;
    char reserved[8];
    MatrixView transform;
} Node;
typedef struct {
    char header[0x0c];
    unsigned short kind, id;
    char before_transform[0x30];
    MatrixView world_matrix;
    char before_nodes[0x1e0];
    Node *body_joints;
    char before_draw[0x90];
    int *draw;
    char before_model[8];
    int *model_instance;
} Object;
typedef struct {
    unsigned char prefix[0xc];
    unsigned short event;
} Event;

extern void current_character_set(Event *);
extern int current_character_get_kind(void);
extern void character_model_set_current(void *, Event *);
extern void model_draw_character(Object *, int *, int *, MatrixView *, int);
extern int character_build_draw_list(Entry *);
extern int texture_layer_get_player_type(void);
extern void texture_layer_select_draw_funcs(int *, int, int);

void character_draw_all(void) {
    Entry list[32];
    Item *it;
    Sub *sub;
    int n;
    int i;

    cutscene_effect_run_early();
    noise_layers_update();
    character_draw_begin_frame();
    n = character_build_draw_list(list);
    character_packet_begin_frame();
    character_packet_reset_transfers();
    model_draw_setup_camera();
    for (i = 0; i < n; i++) {
        it = list[i].it;
        sub = it->f2FC;
        character_draw((void *)it, (void *)sub);
        if (sub->f28 != 0) {
            shadow_light_queue_add_current_character();
            shadow_light_queue_add_caster((void *)sub->f28, it);
        }
    }
    character_visibility_clear_hidden();
    effect_update_beam_blade();
}

void character_draw_model(void *argument)
{
    Object *object;
    MatrixView *transform;
    int count;
    Node *node;
    MatrixView *matrices;
    int i;

    transform = &((Object *)argument)->world_matrix;
    object = argument;
    if (object->draw == 0 || object->model_instance == 0) {
        return;
    }
    node = object->body_joints;
    if (node != 0) {
        count = model_data_get_bone_count(object->draw);
        matrices = (MatrixView *)model_instance_get_matrices(object->model_instance);
        for (i = 0; i < count; i++) {
            sh3_store_matrix4(&node->transform, &matrices[i]);
            node = node->next;
        }
        texture_layer_select_draw_funcs(object->draw, object->kind, object->id);
        model_draw_character(object, object->draw, object->model_instance, transform, 0);
    }
}

void character_draw_begin_frame(void)
{
    if (global_flag_is_set(5) != 0) {
        if (texture_layer_is_enabled_by_id(0x100, 0) != 0 && texture_layer_get_player_type() != 2) {
            character_packet_request_mode(3);
        } else {
            character_packet_request_mode(2);
        }
    } else {
        if (texture_layer_is_enabled_by_id(0x100, 0) != 0 || texture_layer_is_enabled_by_id(0x180, 0) != 0) {
            character_packet_request_mode(1);
        } else {
            character_packet_request_mode(0);
        }
        if (map_room_is_town(0) != 0) {
            character_packet_init(0);
        }
    }
    character_visibility_update_view();
    model_draw_load_program();
    character_lights_build_sets();
    shadow_light_queue_reset();
}

void character_draw(void *eventArg, void *contextArg)
{
    Event *event;
    void *context;
    event = eventArg;
    context = contextArg;
    if (event->event != 0x1029 || global_flag_is_set(5) == 0) {
        character_model_set_current(context, event);
        current_character_set(event);
        character_visibility_select_current();
        character_lights_select_set(current_character_get_kind());
        character_draw_model((void *)event);
    }
}
