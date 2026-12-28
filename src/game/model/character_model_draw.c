/* model/character_model_draw: 0x001d2e20 to 0x001d3480. The grouping is likely. */

#include "vector.h"
#include "game/model/character_model_draw.h"
#include "game/character/character_model_access.h"
#include "game/character/character_ordering_table.h"
#include "game/character/character_packet_buffers.h"
#include "game/character/current_character.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/graphics/character_visibility.h"
#include "game/model/character_texture_layer.h"
#include "game/model/model_draw_setup.h"
#include "game/model/model_vu1_chain_renderer.h"
#include "game/model/model_vu1_renderer.h"
#include "game/stage/scene_environment.h"

/* The conversion emits one selected byte in each four-byte lane. */

typedef struct { unsigned char data[16]; } Packed;
/* Camera projection fields and viewport extents inferred. */
typedef struct { float a[4], b[4]; } View;
typedef struct { char data[0x6040]; View projection_vectors, screen_clip_vectors, full_clip_vectors; } Buffer;
typedef struct { unsigned long a; unsigned long b; } Q16;
typedef struct {
    Q16 q[12];
} Pkt1d3360;
typedef struct { int pool_index; int flags; } RenderSettings;

extern void FlushCache(int);
extern void sceVu0InversMatrix(float *,float *);
extern void sceVu0FTOI0Vector(Packed *, const Vector *);
extern void *cluster_anim_copy_weights(void *, void *);
extern void character_ot_add(int, void *);
extern void model_normal_morph_apply(void *, void *);
extern void model_vertex_morph_apply(void *, void *);
extern void *model_instance_get_cluster_weights(void *);
extern void model_draw_upload_textures(void *);
extern void model_draw_setup_bone_matrices(void *, void *, void *, int);
extern void model_draw_setup_blend_matrices(void *, void *);
extern Pkt1d3360 model_draw_state_packet;
extern unsigned long model_draw_state_pixel_test;
extern unsigned long model_draw_state_alpha_correction;
extern int model_draw_alpha_test_reference;
extern int model_draw_masked_alpha_reference;
extern float model_draw_eye_position[];
extern float model_draw_camera_matrices[];
extern float model_draw_world_screen_matrix[];
extern float model_draw_inverse_view_matrix[];
extern int model_normal_morph_base_normals;
extern int model_normal_morph_delta_entries;
extern int model_draw_fog_color;
extern Buffer *model_draw_work;
extern int model_draw_work_alt;
extern int model_draw_fog_color;

unsigned model_get_packed_fog_color(void)
{
    Vector vector;
    Packed result;
    scene_get_fog_color(&vector);
    sceVu0FTOI0Vector(&result, &vector);
    return result.data[0] | ((unsigned)result.data[4] << 8) | ((unsigned)result.data[8] << 16);
}

/* Signature provisional. */ int model_data_get_bone_count(int *p) { return p[3]; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */

int model_data_get_bone_parents(int arg0)
{
    int iVar1;
    unsigned char bVar2;
    unsigned uVar3;
    unsigned char *pbVar4;

    iVar1 = arg0 + *(int *)(arg0 + 0x10);
    if ((*(unsigned *)(arg0 + 100) & 1) == 0) {
        for (uVar3 = 0; pbVar4 = (unsigned char *)(iVar1 + uVar3), uVar3 < *(unsigned *)(arg0 + 0xc);
                uVar3 = uVar3 + 1) {
            bVar2 = *pbVar4;
            if (bVar2 < 0xfe) {
                bVar2 = (unsigned)bVar2 >> 1;
            }
            *pbVar4 = bVar2;
        }
        *(unsigned *)(arg0 + 100) = *(unsigned *)(arg0 + 100) | 1;
    }
    return iVar1;
}

/* Signature provisional. */ int model_data_get_cluster_count(int *p) { return p[19]; }

void model_draw_load_program(void) { model_vu1_upload_program(); }

void model_draw_setup_camera(void)
{
    float *matrix = model_draw_camera_matrices + 16;
    float near = scene_get_near_distance();
    float far = scene_get_far_distance();
    float scale;
    Buffer *src;
    int i, count;
    View *v;
    scene_get_screen_distance();
    scene_get_eye_position(model_draw_eye_position);
    model_draw_eye_position[3] = 1.0f;
    scene_get_view_matrix(model_draw_camera_matrices);
    scene_get_screen_matrix(matrix);
    scene_get_world_screen_matrix(model_draw_world_screen_matrix);
    sceVu0InversMatrix(model_draw_inverse_view_matrix, model_draw_camera_matrices);
    model_draw_fog_color = model_get_packed_fog_color();
    model_draw_set_clip_range(scene_get_depth_max(), scene_get_depth_min());
    scale = 1.0f / (far - near);
    character_packet_use_main_pool();
    model_draw_work = character_packet_get_work_at(0);
    v = &model_draw_work->projection_vectors;
    v->a[0] = matrix[0];
    v->a[1] = matrix[5];
    v->a[2] = matrix[14];
    v->a[3] = scene_get_fog_scale();
    v->b[0] = matrix[8];
    v->b[1] = matrix[9];
    v->b[2] = matrix[10];
    v->b[3] = scene_get_fog_offset();
    v = &model_draw_work->screen_clip_vectors;
    v->a[0] = 2.0f * matrix[0] / 512.0f;
    v->a[1] = 2.0f * matrix[5] / 448.0f;
    v->a[2] = scale * (far + near);
    v->a[3] = 1.0f;
    v->b[0] = 0.0f;
    v->b[1] = 0.0f;
    v->b[2] = scale * (-2.0f * (far * near));
    v->b[3] = 0.0f;
    v = &model_draw_work->full_clip_vectors;
    v->a[0] = 2.0f * matrix[0] / 4080.0f;
    v->a[1] = 2.0f * matrix[5] / 4080.0f;
    v->a[2] = scale * (far + near);
    v->a[3] = 1.0f;
    v->b[0] = 0.0f;
    v->b[1] = 0.0f;
    v->b[2] = scale * (-2.0f * (far * near));
    v->b[3] = 0.0f;
    count = character_packet_count_work();
    for (i = 1; i < count; ++i) {
        src = model_draw_work;
        model_draw_work = character_packet_get_work_at(i);
        model_draw_work->projection_vectors = src->projection_vectors;
        model_draw_work->screen_clip_vectors = src->screen_clip_vectors;
        model_draw_work->full_clip_vectors = src->full_clip_vectors;
    }
    {
        int count, i;
        count = character_packet_count_extra_work();
        character_packet_use_extra_pool();
        for (i = 0; i < count; ++i) {
            Buffer *src = model_draw_work;
            model_draw_work = character_packet_get_work_at(i);
            model_draw_work->projection_vectors = src->projection_vectors;
            model_draw_work->screen_clip_vectors = src->screen_clip_vectors;
            model_draw_work->full_clip_vectors = src->full_clip_vectors;
        }
    }
    character_packet_use_main_pool();
    FlushCache(0);
}

void model_draw_add_state_packets(void) {
    Pkt1d3360 *s0 = character_ot_alloc_packet(12);
    if (character_packet_is_mode_2() || texture_layer_has_layered_transparent()) {
        model_draw_state_pixel_test = 0x5000d;
    } else {
        model_draw_state_pixel_test = ((long)model_draw_alpha_test_reference << 4) | 0x5000d;
    }
    if (cutscene_effect_uses_alpha_mask()) {
        model_draw_state_alpha_correction = current_character_is_not_mry();
        model_draw_state_pixel_test = ((long)model_draw_masked_alpha_reference << 4) | 0x5000b;
    } else {
        model_draw_state_alpha_correction = 0;
    }
    *s0 = model_draw_state_packet;
    *(unsigned long *)((char *)s0 + 0x60) = ((unsigned int)model_draw_fog_color);
    character_ot_add(0, s0);
    character_ot_add(0xfff, (char *)s0 + 0x70);
}

void model_draw_character(char *settingsAddr, char *drawAddr, char *modelAddr, char *mode, int unused5)
{
    void *draw = (void *)(int)drawAddr;
    void *model = (void *)(int)modelAddr;
    RenderSettings *settings = (RenderSettings *)(int)settingsAddr;
    int flags = (int)mode;
    void *extra;
    if (character_is_on_screen(settings, draw, model, flags)) {
        (void)*(volatile unsigned int *)0x10000000;
        character_packet_next_packet();
        character_packet_wait_packet();
        model_draw_work_alt = character_packet_next_work();
        model_draw_fog_color = model_get_packed_fog_color();
        model_normal_morph_delta_entries = 0;
        model_normal_morph_base_normals = 0;
        model_draw_setup_bone_matrices(draw, model, (void *)flags, settings->flags & 0x2000);
        model_draw_upload_textures(draw);
        model_draw_setup_blend_matrices(draw, model);
        if (current_character_get_cluster_animation()) {
            if (character_model_get_cluster_count()) {
                extra = model_instance_get_cluster_weights(model);
                cluster_anim_copy_weights(current_character_get_cluster_table(), extra);
            }
            model_vertex_morph_apply(draw, model);
            if (character_model_uses_normal_morph())
                model_normal_morph_apply(draw, model);
        }
        model_draw_opaque_parts(draw, model);
        if (character_model_has_transparent_parts()) {
            character_ot_begin();
            model_draw_transparent_parts(draw, model);
            if (character_ot_is_empty()) {
                character_ot_send_empty();
                character_packet_set_ot_transfer(0);
            } else {
                model_draw_add_state_packets();
                character_ot_finish();
                character_ot_kick();
            }
        }
        (void)*(volatile unsigned int *)0x10000000;
    }
}
