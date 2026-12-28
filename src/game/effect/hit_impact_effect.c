/* effect/hit_impact_effect: 0x00285900 to 0x00286c60. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/hit_impact_effect.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"

typedef struct Particle Particle;
typedef struct Scene Scene;

struct Msg285 {
    int f00;
    int f04;
    int f08;
    int f0c;
    Vec4 v60;
    Vec4 v70;
    Vec4 v80;
};

typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
typedef struct {
    unsigned char pad0[0x14];
    int unk14;
    float unk18;
    int unk1C;
    Qw q20;
    Qw q30;
    short unk40;
    signed char unk42;
} A;
typedef struct {
    unsigned char pad0[0x10];
    Qw q10;
    Qw q20;
    unsigned char pad30[0x8];
    signed char unk38;
} B;
typedef struct {
    float unk0;
    unsigned char pad4[0x18];
} Entry;
typedef int q128 __attribute__((mode(TI)));
typedef struct Tag {
    q128 q;
} Tag;
typedef struct Item {
    int f00;
    int f04;
    char f08;
    unsigned char f09;
    unsigned char f0a;
    unsigned char f0b;
    int f0c;
    q128 f10;
    q128 f20;
    Tag f30;
    Tag f40;
} Item;
typedef struct Obj {
    char pad0[0x1c];
    unsigned int f1c;
    char pad1[0x30];
    Item items[1];
} Obj;
typedef struct Param_285bc0 {
    int f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
} Param_285bc0;
/* Scene and particle field names are inferred from use. */

typedef float MatrixView[4][4];

struct Particle {
    float phase;
    float speed;
    signed char facing;
    unsigned char texture_u;
    unsigned char texture_v;
    signed char orientation;
    Vector position;
    Vector color;
    float size_curve[4];
    float alpha_curve[4];
};
struct Scene {
    int work[7];
    unsigned int count;
    Vector origin;
    Vector axis;
    short age;
    char reserved[14];
    Particle particle[1];
};

typedef union { Quad q; int v[4]; } Position;
/* GIF status packet. The low word comes from the active display buffer. */
typedef union {
    __int128 quadwords[4];
    unsigned long long words[8];
} Header_286b00;
typedef struct {
    Header_286b00 header;
    __int128 end;
} Packet;
/* One GIF packet template of 2 aligned quadwords. */
typedef struct {
    __int128 rows[2];
} Packet_286bf0;
struct Obj286 {
    int f00;
    char pad04[0xc];
    unsigned char f10;
    char pad11[0x3];
    float f14;
    float f18;
    char pad1c[0x4];
    char f20[0x22];
    signed char f42;
};

extern int rand(void);
extern void sceVu0ApplyMatrix(Vector *, MatrixView, const Vector *);
extern void sceVu0MulMatrix(MatrixView, MatrixView, MatrixView);
extern void sceVu0Normalize(Vector *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0SubVector(Vector *, const Vector *, const Vector *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0TransMatrix(MatrixView, MatrixView, const float *);
extern void sceVu0CopyVector(Vec4 *, Vec4 *);
extern void sceVu0FTOI0Vector(Quad *, const float *);
extern void sceVu0UnitMatrix(MatrixView);
extern void sceVu0RotMatrixY(MatrixView, MatrixView, float);
extern void *effect_packet_get_current(int);
extern unsigned char **effect_packet_open(int, int, int);
extern void effect_ramp_init(Tag *, float, float, float);
extern float effect_ramp_get_value(float *, int, float);
extern void effect_make_facing_matrix(void *, const Vector *, const Vector *, const Vector *);
extern void effect_make_axis_rotation_matrix(void *, const Vector *, float);
extern void effect_get_quad_uv_32(Quad *, int, int);
extern void effect_project_point_fixed(void *, Vector *, MatrixView, MatrixView, const Vector *, int);
extern int effect_count_clipped_points(char *, char *, int);
extern int effect_get_world_screen_matrix(void *);
extern void player_get_position(Vector *);
extern void camera_get_position(Vector *);
extern int effect_create(void *);
extern void hit_impact_setup(A *arg0, B *arg1);
extern void hit_impact_init_particles(Obj *a0);
extern void hit_impact_init_layered_particles(Obj *a0);
extern void hit_impact_draw_streak(Scene *scene, void *unused2);
extern void hit_impact_draw_layers(Scene *scene, void *unused2);
extern Entry hit_impact_settings_alt[];
extern float hit_impact_request_offset_distance;
extern q128 hit_impact_streak_particle_color;
extern q128 hit_impact_layers_particle_color;
extern const Vector hit_impact_streak_giftag;
extern const Matrix hit_impact_streak_quad_corners;
extern const Vector hit_impact_layers_giftag;
extern const Matrix hit_impact_layers_quad_corners;
extern const Packet hit_impact_begin_packet;
extern const Packet_286bf0 hit_impact_end_packet;
extern const Vector effect_zero_vector;
extern const Vector effect_up_vector;
extern unsigned int event_flags_704;
extern Tag hit_impact_streak_start_position;
extern Tag hit_impact_layers_start_position;

void hit_impact_request(Vec4 *a0, Vec4 *a1, int unused3) {
    struct Msg285 msg;
    int v1, v2;
    msg.f04 = 0x27;
    msg.f08 = 0;
    msg.f0c = 0;
    sceVu0CopyVector(&msg.v60, a0);
    sceVu0CopyVector(&msg.v70, a1);
    msg.v80.z = 0.0f;
    effect_create(&msg);
    shadow_get_stage_and_room(&v1, &v2);
    if (v1 == 1 && v2 == 0xef) {
        sceVu0CopyVector(&msg.v60, a0);
        sceVu0CopyVector(&msg.v70, a1);
        msg.v60.x = -122000.0f - msg.v60.x;
        msg.v70.x *= -1.0f;
        effect_create(&msg);
    } else if (v1 == 0x10 && v2 == 0x32) {
        int ok = 1;
        if (!((event_flags_704 >> 11) & 1) && ((event_flags_704 >> 12) & 1)) {
            ok = 0;
        }
        if (ok) {
            sceVu0CopyVector(&msg.v60, a0);
            sceVu0CopyVector(&msg.v70, a1);
            msg.v60.z = 122800.0f - msg.v60.z;
            msg.v70.z *= -1.0f;
            effect_create(&msg);
        }
    }
}

void effect_request_hit_impact(const Vector *pos, void *unused2, int unused3)
{
    EffectRequest params;
    Vector offset;
    Vector *direction = &params.direction;

    params.effect_class = 0x27;
    params.object_id = 0;
    params.id_output = 0;
    sceVu0Normalize(direction);
    sceVu0ScaleVector(&offset, direction, hit_impact_request_offset_distance);
    sceVu0AddVector(&params.position, pos, &offset);
    params.variant = 1;
    effect_create(&params);
}

void hit_impact_setup(A *arg0, B *arg1) {
    int idx;
    arg0->unk42 = arg1->unk38;
    idx = arg0->unk42;
    arg0->unk14 = 0;
    arg0->unk18 = 0.033333335f * hit_impact_settings_alt[idx].unk0;
    arg0->unk1C = 5;
    arg0->q20 = arg1->q10;
    arg0->q30 = arg1->q20;
    arg0->unk40 = 0;
    if (arg0->unk42 == 0) {
        hit_impact_init_particles((Obj *)arg0);
    } else {
        hit_impact_init_layered_particles((Obj *)arg0);
    }
}

void hit_impact_init_particles(Obj *a0) {
    extern Param_285bc0 hit_impact_settings;
    Tag q;
    unsigned int i;
    Param_285bc0 *p = &hit_impact_settings;
    q = hit_impact_streak_start_position;
    for (i = 0; i < a0->f1c; i++) {
        Item *s = &a0->items[i];
        s->f00 = 0;
        s->f10 = q.q;
        switch (rand() / 0x1fffffff) {
        case 0:
            s->f09 = 0xc;
            s->f0a = 0;
            break;
        case 1:
            s->f09 = 0xd;
            s->f0a = 0;
            break;
        case 2:
            s->f09 = 0xe;
            s->f0a = 0;
            break;
        case 3:
            s->f09 = 0xf;
            s->f0a = 0;
            break;
        }
        if (rand() / 0x3fffffff != 0) {
            s->f0b = 0;
        } else {
            s->f0b = 2;
        }
        s->f20 = hit_impact_streak_particle_color;
        effect_ramp_init(&s->f40, p->f04, p->f08, p->f0c * (1.0f / 30.0f));
        effect_ramp_init(&s->f30, p->f10, p->f14, p->f18 * (1.0f / 30.0f));
    }
}

void hit_impact_init_layered_particles(Obj *a0) {
    extern Param_285bc0 hit_impact_layers_setting;
    Tag q;
    unsigned int i;
    Param_285bc0 *p = &hit_impact_layers_setting;
    q = hit_impact_layers_start_position;
    for (i = 0; i < a0->f1c; i++) {
        Item *s = &a0->items[i];
        s->f00 = 0;
        s->f10 = q.q;
        switch (rand() / 0x1fffffff) {
        case 0:
            s->f09 = 0xc;
            s->f0a = 0;
            break;
        case 1:
            s->f09 = 0xd;
            s->f0a = 0;
            break;
        case 2:
            s->f09 = 0xe;
            s->f0a = 0;
            break;
        case 3:
            s->f09 = 0xf;
            s->f0a = 0;
            break;
        }
        if (rand() / 0x3fffffff != 0) {
            s->f0b = 0;
        } else {
            s->f0b = 2;
        }
        s->f20 = hit_impact_layers_particle_color;
        effect_ramp_init(&s->f40, p->f04, p->f08, p->f0c * (1.0f / 30.0f));
        effect_ramp_init(&s->f30, p->f10, p->f14, p->f18 * (1.0f / 30.0f));
    }
}

void hit_impact_advance_particles(char *p)
{
    float dt=frame_get_seconds();
    unsigned i;
    int offset;
    for (i=0,offset=0;i<*(unsigned *)(p+0x1c);++i,offset+=0x50)
        *(float *)(p+offset+0x50) += dt;
}

void hit_impact_draw_streak(Scene *scene, void *unused2)
{
    extern const float hit_impact_settings[];
    Vector header = hit_impact_streak_giftag;
    Quad xyz[4];
    Quad rgba;
    Vector projected;
    MatrixView camera, model, mv, projection, mvp;
    Vector up, reverse;
    Quad uv[4];
    Matrix corners = hit_impact_streak_quad_corners;
    Vector shift;
    MatrixView tilt;
    volatile Quad previous[2];
    const float *tuning = hit_impact_settings;
    Quad *volatile *buffer;
    unsigned int i;
    int j;

    if (effect_packet_get_free_bytes(1) < scene->count * 160 + 10)
        return;
    buffer = effect_packet_get_current(1);
    hit_impact_advance_particles((char *)scene);
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    camera_get_position(&up);

    for (i = 0; i < scene->count; ++i) {
        Particle *p = &scene->particle[i];
        float scale, wide;

        {
            const void *src;
            void *out;
            src = &scene->axis;
            out = &reverse;
            /* Separate address locals only fix the order in which registers load. */
            sh3_scale_xyzw(src, out, -1.0f);
        }
        sceVu0UnitMatrix(tilt);
        sceVu0RotMatrixY(tilt, tilt, 1.5707964f);
        sceVu0ApplyMatrix(&reverse, tilt, &reverse);
        effect_make_facing_matrix(model, &scene->origin, &up, &reverse);

        shift.v[1] = -tuning[4] * ((float)(int)i - 2.5f);
        sceVu0UnitMatrix(tilt);
        sceVu0TransMatrix(tilt, tilt, shift.v);
        sceVu0MulMatrix(model, model, tilt);

        scale = effect_ramp_get_value(p->size_curve, 1, p->phase);
        wide = 5.0f * scale;
        sceVu0ScaleVector(model[0], model[0], wide);
        sceVu0ScaleVector(model[1], model[1], scale);
        sceVu0ScaleVector(model[2], model[2], wide);
        sceVu0TransMatrix(model, model, scene->origin.v);
        sceVu0TransMatrix(model, model, p->position.v);
        sceVu0MulMatrix(mv, camera, model);
        sceVu0MulMatrix(mvp, projection, model);

        if (!(p->phase < 0.0f))
            p->color.v[3] = effect_ramp_get_value(p->alpha_curve, 1, p->phase);
        else
            p->color.v[3] = 0.0f;
        if (p->color.v[3] <= 0.0f)
            p->color.v[3] = 0.0f;
        if (scene->age > 0)
            p->color.v[3] = 0.0f;
        sceVu0FTOI0Vector(&rgba, p->color.v);

        j = 0;
        do {
            effect_project_point_fixed(&xyz[j], &projected, mv, mvp, &corners.row[j], 63);
        } while (++j < 4);
        effect_get_quad_uv_32(uv, p->texture_u, p->texture_v);

        if (i == 0) {
            (*buffer)[0] = header.quad;
            (*buffer)[1] = rgba;
            (*buffer)[3] = xyz[0];
            (*buffer)[5] = xyz[1];
            (*buffer)[7] = xyz[2];
            (*buffer)[9] = xyz[3];
        } else {
            (*buffer)[0] = header.quad;
            (*buffer)[1] = rgba;
            (*buffer)[3] = xyz[0];
            (*buffer)[5] = previous[0];
            (*buffer)[7] = xyz[2];
            (*buffer)[9] = previous[1];
        }
        previous[0] = xyz[0];
        previous[1] = xyz[2];

        switch (p->orientation) {
        case 0:
            (*buffer)[2] = uv[0];
            (*buffer)[4] = uv[1];
            (*buffer)[6] = uv[2];
            (*buffer)[8] = uv[3];
            break;
        case 1:
            (*buffer)[2] = uv[2];
            (*buffer)[4] = uv[0];
            (*buffer)[6] = uv[3];
            (*buffer)[8] = uv[1];
            break;
        case 2:
            (*buffer)[2] = uv[3];
            (*buffer)[4] = uv[2];
            (*buffer)[6] = uv[1];
            (*buffer)[8] = uv[0];
            break;
        case 3:
            (*buffer)[2] = uv[1];
            (*buffer)[4] = uv[3];
            (*buffer)[6] = uv[0];
            (*buffer)[8] = uv[2];
            break;
        }
        *buffer += 10;
    }
    ++scene->age;
}

static inline float rotation_angle(float layer, float step, float phase)
{
    float angle = step * layer;
    return angle * phase;
}
void hit_impact_draw_layers(Scene *scene, void *unused2)
{
    extern const float hit_impact_layers_setting[];
    Vector header = hit_impact_layers_giftag;
    const float *tuning = hit_impact_layers_setting;
    Position xyz[4];
    Quad rgba;
    Vector transformed;
    MatrixView camera, model, mv, projection, mvp;
    Vector up, down, inverse, shift;
    MatrixView tilt;
    volatile Position former[2];
    Quad uv[4];
    Matrix corners = hit_impact_layers_quad_corners;
    MatrixView spin;
    Vector axis;
    MatrixView basis;
    Vector look;
    unsigned int buffer;
    int index, layer, j;
    Particle *p;

    if (effect_packet_get_free_bytes(1) < scene->count * 160 + 10)
        return;
    buffer = (unsigned int)effect_packet_get_current(1);
    hit_impact_advance_particles((char *)scene);
    shift.quad = effect_zero_vector.quad;
    down.quad = effect_up_vector.quad;
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    camera_get_position(&up);
    player_get_position(&look);
    sceVu0SubVector(&axis, &up, &look);
    sh3_vu_normalize3(&axis, &axis);

    for (layer = 0; layer < 5; ++layer) {
        for (index = 0; index < scene->count; ++index) {
            float random, phase, scale, wide;
            float half, one;
            p = &scene->particle[index];
            random = (float)rand() / 2147483648.0f;
            half = 0.5f;
            one = 1.0f;
            phase = random - half;
            phase = one + phase;
            effect_make_axis_rotation_matrix(spin, &axis, rotation_angle((float)layer, 1.208305f, phase));
            {
                const void *src;
                void *out;

                /* This assignment order only affects address register choice. */
                src = &down;
                out = &inverse;
                sh3_scale_xyzw(src, out, -1.0f);
            }
            effect_make_facing_matrix(basis, &scene->origin, &up, &up);
            sceVu0UnitMatrix(tilt);
            sceVu0MulMatrix(tilt, basis, tilt);
            sceVu0RotMatrixY(tilt, tilt, 1.5707964f);
            sceVu0ApplyMatrix(&inverse, tilt, &inverse);
            effect_make_facing_matrix(model, &scene->origin, &up, &inverse);
            shift.v[1] = -tuning[4] * (float)index;
            sceVu0UnitMatrix(tilt);
            sceVu0TransMatrix(tilt, tilt, shift.v);
            sceVu0MulMatrix(model, model, tilt);
            sceVu0MulMatrix(model, spin, model);
            scale = effect_ramp_get_value(p->size_curve, 1, p->phase);
            wide = 2.0f * scale;
            sceVu0ScaleVector(model[0], model[0], wide);
            sceVu0ScaleVector(model[1], model[1], scale);
            sceVu0ScaleVector(model[2], model[2], wide);
            sceVu0TransMatrix(model, model, scene->origin.v);
            sceVu0TransMatrix(model, model, p->position.v);
            sceVu0MulMatrix(mv, camera, model);
            sceVu0MulMatrix(mvp, projection, model);

            if (index == scene->age || index == scene->age - 1) {
                if (!(p->phase < 0.0f))
                    p->color.v[3] = effect_ramp_get_value(p->alpha_curve, 1, p->phase);
                else
                    p->color.v[3] = 0.0f;
                if (p->color.v[3] <= 0.0f)
                    p->color.v[3] = 0.0f;
            } else {
                p->color.v[3] = 0.0f;
            }

            sceVu0FTOI0Vector(&rgba, p->color.v);
            for (j = 0; j < 4; ++j)
                effect_project_point_fixed(&xyz[j], &transformed, mv, mvp, &corners.row[j], 63);
            effect_get_quad_uv_32(uv, p->texture_u, p->texture_v);

            if (index == 0) {
                (*(Quad *volatile *)buffer)[0] = header.quad;
                (*(Quad *volatile *)buffer)[1] = rgba;
                (*(Quad *volatile *)buffer)[3] = xyz[0].q;
                (*(Quad *volatile *)buffer)[5] = xyz[1].q;
                (*(Quad *volatile *)buffer)[7] = xyz[2].q;
                (*(Quad *volatile *)buffer)[9] = xyz[3].q;
            } else {
                (*(Quad *volatile *)buffer)[0] = header.quad;
                (*(Quad *volatile *)buffer)[1] = rgba;
                (*(Quad *volatile *)buffer)[3] = xyz[0].q;
                (*(Quad *volatile *)buffer)[5] = former[0].q;
                (*(Quad *volatile *)buffer)[7] = xyz[2].q;
                (*(Quad *volatile *)buffer)[9] = former[1].q;
            }
            former[0].q = xyz[0].q;
            former[1].q = xyz[2].q;
            switch (p->orientation) {
            case 0:
                (*(Quad *volatile *)buffer)[2] = uv[0];
                (*(Quad *volatile *)buffer)[4] = uv[1];
                (*(Quad *volatile *)buffer)[6] = uv[2];
                (*(Quad *volatile *)buffer)[8] = uv[3];
                break;
            case 1:
                (*(Quad *volatile *)buffer)[2] = uv[2];
                (*(Quad *volatile *)buffer)[4] = uv[0];
                (*(Quad *volatile *)buffer)[6] = uv[3];
                (*(Quad *volatile *)buffer)[8] = uv[1];
                break;
            case 2:
                (*(Quad *volatile *)buffer)[2] = uv[3];
                (*(Quad *volatile *)buffer)[4] = uv[2];
                (*(Quad *volatile *)buffer)[6] = uv[1];
                (*(Quad *volatile *)buffer)[8] = uv[0];
                break;
            case 3:
                (*(Quad *volatile *)buffer)[2] = uv[1];
                (*(Quad *volatile *)buffer)[4] = uv[3];
                (*(Quad *volatile *)buffer)[6] = uv[0];
                (*(Quad *volatile *)buffer)[8] = uv[2];
                break;
            }
            *(Quad *volatile *)buffer += 10;
        }
    }
    ++scene->age;
}

int hit_impact_begin(void)
{
    int channel;
    int result;
    unsigned char **cursor;
    Packet packet;

    /* The channel is a packet count, a command field and the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = hit_impact_begin_packet;
    packet.header.words[6] = (unsigned long long)(long long)gs_display_get_zbuf_page() |
                             ((unsigned long long)channel << 32) | 0x0a000000;
    sh3_packet_copy4(*cursor, &packet.header);
    *cursor += sizeof(Header_286b00);
    sh3_packet_copy1(*cursor, &packet.end);
    *cursor += sizeof(packet.end);
    return result;
}

int hit_impact_end(void)
{
    int result;
    int channel;
    Packet_286bf0 **cursor;
    Packet_286bf0 packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_get_current(channel);
    packet = hit_impact_end_packet;
    sh3_packet_copy2(*cursor, &packet);
    ++*cursor;
    return result;
}

int hit_impact_step(unsigned int address, void *a1) {
    extern void hit_impact_draw_streak(struct Obj286 *, void *);
    extern void hit_impact_draw_layers(struct Obj286 *, void *);
    int ret = 1;
    register struct Obj286 *a0 = (struct Obj286 *)address;
    char buf[0x40];
    switch (a0->f10) {
    case 0:
        hit_impact_setup((A *)a0, (B *)a1);
        effect_get_clip_matrix(buf);
        if (effect_count_clipped_points(buf, a0->f20, 1) == 0) {
            if (a0->f42 == 0) {
                hit_impact_draw_streak(a0, a1);
            } else {
                hit_impact_draw_layers(a0, a1);
            }
        }
        a0->f14 += 0.033333335f;
        a0->f10 = 1;
        break;
    case 1:
        if (a0->f14 > a0->f18) {
            a0->f10 = 2;
        }
        effect_get_clip_matrix(buf);
        if (effect_count_clipped_points(buf, a0->f20, 1) == 0) {
            if (a0->f42 == 0) {
                hit_impact_draw_streak(a0, a1);
            } else {
                hit_impact_draw_layers(a0, a1);
            }
        }
        a0->f14 += 0.033333335f;
        break;
    case 2:
    default:
        a0->f00 = 0;
        ret = 0;
        break;
    }
    return ret;
}
