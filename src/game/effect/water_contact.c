/* effect/water_contact: 0x002b2620 to 0x002b3770. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "game/effect/water_contact.h"
#include "game/effect/effect_ground_and_light.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

/* Inferred swept segment and water-plane intersections. Midpoint calls use
   only the three spatial components. */
typedef struct {
    int id,pad[3];
    float a[4],b[4],c[4],d[4];
    int first,second,flags;
} Segment;
#define CROSSES(a,b) (((a)[1]>height)^((b)[1]>height))

extern int abs(int);
extern int rand(void);
extern void sceVu0ApplyMatrix(Vec4 *, void *, int);
extern void sceVu0AddVector(float *,float *,float *);
extern void sceVu0SubVector(float *,float *,float *);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0CopyVector(Vector *, const Vector *);
extern void sceVu0ScaleVectorXYZ(void *, const void *, float);
extern float math_atan2_xy(float, float);
extern float math_random_float(void);
extern void character_get_rotation(Vector *, int, int);
extern void water_splash_create_ring(Vector *, Vector *, unsigned short, float, float, float, float, float);
extern void water_contact_get_boss_splash(int *mask, float *scale, int kind, int unused4);
extern void water_contact_spawn_ripple(void *a0, Vector *a1, Vector *a2, int unused4);
extern void water_ripple_create(Vector *, Vector *, float, float, float, float, float, float);
extern int water_contact_crossing_random_tally;
extern float sqrtf(float);

/* SH3_RODATA 0x003c71a0 */
static inline void emit(Vector *origin, Vector *velocity, float scale, float width,
                        float length, float spread, float reach, float angle)
{
    water_ripple_create(origin, velocity, width, angle, spread, length, scale, reach);
}
void water_contact_spawn_ripple(void *a0, Vector *a1, Vector *a2, int unused4) {
    extern unsigned int rand(void);
    float *z;
    float dx, dz, ang, inv, spread, scale;
    Vector vel;
    float dt = frame_get_seconds();
    if (dt == 0.0f)
        dt = 0.0001f;
    else
        dt = frame_get_seconds();
    inv = 1.0f / dt;

    water_get_flow_at(&dx, z = &dz, a1->f.x, a1->f.z);
    ang = math_atan2_xy(*(volatile float *)z, dx);
    vel.f.x = inv * (a1->f.x - a2->f.x);
    vel.f.y = 0.0f;
    vel.f.z = inv * (a1->f.z - a2->f.z);
    switch (rand() & 0xf) {
    case 0:
    case 1:
    case 2:
        emit(a1, &vel, scale = 1.2f, 125.0f, 65.0f, spread = 2.6179938316345215f, 128.0f,
             (ang - 3.1415927410125732f) + 3.83972430229187f * (math_random_float() - 0.5f));
        break;
    case 3:
    case 4:
    case 5:
        emit(a1, &vel, 0.7f, 125.0f, 65.0f, spread = 1.919862151145935f, 70.0f,
             ang + 1.5707963705062866f * (math_random_float() - 0.5f));
        break;
    }
}

void water_contact_test_point(unsigned char *p, int flag) {
    int v = 0;
    if (flag != 0) {
        v = 0x58;
    }
    water_contact_splash_crossing(*(int *)p, *(int *)(p + 0x30), *(int *)(p + 0x34), (const Vector *)(p + 0x10), (const Vector *)(p + 0x20), v);
}

void water_contact_splash_crossing(int kind, int source, int entry,
    const Vector *position, const Vector *previous, int options)
{
    extern void water_contact_get_boss_splash(int *, float *, int, int);
    Vector origin, velocity, color0, color1;
    int hit, mask, random;
    float intensity, timeScale, strength, direction, floor, color;

    timeScale = 1.0f / (frame_get_seconds() == 0.0f ? 0.0001f : frame_get_seconds());
    intensity = 0.0f;
    mask = 65535;
    floor = effect_get_ground_height(&hit, position->f.x, position->f.z);
    if (!hit)
        return;
    if (!(sh3_distance3(&position->f.x, &previous->f.x) < 1000.0f))
        return;
    if (!(position->f.y < floor) && previous->f.y < floor) {
        direction = 700.0f;
        strength = 1.0f;
    } else if (position->f.y < floor && !(previous->f.y < floor)) {
        direction = -700.0f;
        strength = 0.5f;
    } else {
        return;
    }

    sceVu0CopyVector(&origin, position);
    origin.f.y = floor;
    origin.f.w = 1.0f;
    velocity.f.x = (position->f.x - previous->f.x) * 0.5f;
    velocity.f.y = position->f.y - previous->f.y;
    velocity.f.z = (position->f.z - previous->f.z) * 0.5f;
    velocity.f.w = 1.0f;
    if ((float)abs(sh3_fpu_to_int(velocity.f.x)) < 0.00001f &&
        (float)abs(sh3_fpu_to_int(velocity.f.y)) < 0.00001f &&
        (float)abs(sh3_fpu_to_int(velocity.f.z)) < 0.00001f) {
        velocity.f.z = 0.0f;
        velocity.f.y = 0.0f;
        velocity.f.x = 0.0f;
    } else {
        sceVu0ScaleVectorXYZ(&velocity, &velocity, timeScale);
    }
    mask = 65535;
    switch (kind) {
    case 256:
    default:
        water_contact_get_player_splash((unsigned *)&mask, &intensity, source, entry);
        character_get_rotation(&color0, 256, 65535);
        color = color0.f.y;
        break;
    case 531:
        water_contact_get_boss_splash(&mask, &intensity, source, entry);
        character_get_rotation(&color1, 531, 65535);
        color = color1.f.y;
        break;
    }
    random = rand();
    water_splash_create_ring(&origin, &velocity, (unsigned short)(mask & random),
        strength * intensity, 850.0f, direction, 0.3f, color);
}

/* SH3_RODATA 0x003c70e0 */
/* Provisional mask and value output types. */
void water_contact_get_player_splash(unsigned *mask, float *value, int id, int mode)
{
    switch (id) {
    default: *value = 50.0f; *mask = 0xffff; break;
    case 0: case 1: *value = 225.0f; *mask = 0x1818; break;
    case 2: case 3: case 4: case 5: *value = 125.0f; *mask = 0x1818; break;
    case 10:
        *value = 100.0f;
        switch (mode) {
        case 8: case 10: *mask = 0x4802; break;
        case 9: case 11: *mask = 0x1420; break;
        case 1: *mask = 0xea57; break;
        default: *mask = 0x57ea; break;
        }
        break;
    case 13:
        *value = 100.0f;
        switch (mode) {
        case 8: case 10: *mask = 0x2014; break;
        case 9: case 11: *mask = 0x428; break;
        case 1: *mask = 0xea57; break;
        default: *mask = 0x57ea; break;
        }
        break;
    case 16:
        *value = 75.0f;
        switch (mode) {
        case 8: case 10: *mask = 0xc004; break;
        case 9: case 11: *mask = 0x320; break;
        case 1: *mask = 0xea57; break;
        default: *mask = 0x57ea; break;
        }
        break;
    case 17:
        *value = 75.0f;
        switch (mode) {
        case 8: case 10: *mask = 0x2003; break;
        case 9: case 11: *mask = 0x4c0; break;
        case 1: *mask = 0xea57; break;
        default: *mask = 0x57ea; break;
        }
        break;
    case 6: *value = 150.0f; *mask = 0x800; break;
    case 7: *value = 150.0f; *mask = 0x1000; break;
    case 8: *value = 150.0f; *mask = 0x10; break;
    case 9: *value = 150.0f; *mask = 0x8; break;
    case 11:
        *value = 100.0f;
        switch (mode) {
        case 8: case 10: default: *mask = 0x1700; break;
        case 9: case 11: *mask = 0xe800; break;
        }
        /* fall through */
    case 14:
        *value = 100.0f;
        switch (mode) {
        case 8: case 10: default: *mask = 0xe8; break;
        case 9: case 11: *mask = 0x17; break;
        }
        break;
    case 12:
        *value = 75.0f;
        switch (mode) {
        case 8: case 10: default: *mask = 0x600; break;
        case 9: case 11: *mask = 0x6000; break;
        }
        break;
    case 15:
        *value = 75.0f;
        switch (mode) {
        case 8: case 10: default: *mask = 0x60; break;
        case 9: case 11: *mask = 0x6; break;
        }
        break;
    case 18: case 19: *value = 50.0f; *mask = 0x1818; break;
    case 20:
        *value = 50.0f;
        switch (mode) {
        case 8: case 10: case 9: case 11: *mask = 0xaa0; break;
        default: *mask = 0xaaaa; break;
        }
        break;
    case 21:
        *value = 50.0f;
        switch (mode) {
        case 8: case 10: case 9: case 11: *mask = 0x550; break;
        default: *mask = 0x5555; break;
        }
        break;
    case 22: case 23: *value = 75.0f; *mask = 0xaaaa; break;
    }
}

/* SH3_RODATA 0x003c7140 */
void water_contact_get_boss_splash(int *mask, float *scale, int kind, int unused4)
{
    *mask = 0xffff;
    *scale = 75.0f;
    switch (kind) {
    case 0:
        *scale = 350.0f;
        *mask = rand() & 0x3ffc;
        break;
    case 1: case 2:
        *scale = 375.0f;
        *mask = rand() & 0x3c3c;
        break;
    case 3: case 4:
        *scale = 250.0f;
        *mask = rand() & 0x3e7c;
        break;
    case 5: case 6: case 9: case 10:
        *scale = 175.0f;
        *mask = rand() & 0x5555;
        break;
    case 7: case 8:
        *scale = 135.0f;
        *mask = rand() & 0x3e7c;
        break;
    case 11:
        *scale = 100.0f;
        *mask = rand() & 0x1c00;
        break;
    case 12:
        *scale = 100.0f;
        *mask = rand() & 0x38;
        break;
    case 13: case 14: case 15: case 16:
        *scale = 100.0f;
        *mask = rand() & 0x7e7e;
        break;
    case 17: case 18:
        *scale = 150.0f;
        *mask = rand() & 0x3c3c & rand();
        break;
    case 19: case 20:
        *scale = 125.0f;
        *mask = rand() & 0xbcbc;
        break;
    case 21: case 22:
        *scale = 75.0f;
        *mask = rand() & 0x366c;
        break;
    }
}

void water_contact_test_segment(Segment *s, int unused2)
{
    extern void water_contact_spawn_ripple(Segment *,float *,float *,int);
    int found;
    float height=effect_get_ground_height(&found,s->a[0],s->a[2]);
    if(found){
        int first=0,second=0;
        if(CROSSES(s->a,s->b)) first=1;
        if(CROSSES(s->c,s->d)) second=1;
        if(first && second){
            float a[4],b[4],start[4],end[4],delta[4];
            water_contact_get_crossing(a,s->a,height,s->b);
            water_contact_get_crossing(b,s->c,height,s->d);
            water_contact_spawn_ripple(s,a,b,'L');
            if(frame_get_seconds()!=0){
                float limit;
                water_contact_crossing_random_tally+=rand()&1;
                limit=1000.0f*frame_get_seconds();
                sceVu0AddVector(delta,s->a,s->b);
                sceVu0SubVector(delta,delta,s->c);
                sceVu0SubVector(delta,delta,s->d);
                sceVu0ScaleVector(delta,delta,0.25f);
                if(sqrtf(delta[0]*delta[0]+delta[2]*delta[2])>limit){
                    float maxY=375.0f*frame_get_seconds();
                    sceVu0ScaleVectorXYZ(delta,delta,1.0f/limit);
                    if(delta[1]>maxY) delta[1]=maxY;
                    if(delta[1]<-maxY) delta[1]=-maxY;
                    sceVu0AddVector(start,a,delta);
                    sceVu0SubVector(end,a,delta);
                    water_contact_splash_crossing(s->id,s->first,s->flags,(const Vector *)start,(const Vector *)end,0);
                    water_contact_project_point((int)a,'S');
                }
            }
            return;
        }
        {
            int left=0,right=0;
            if(CROSSES(s->a,s->c)) left=1;
            if(CROSSES(s->b,s->d)) right=1;
            if(left && right){
                float m[4],n[4];
                m[0]=0.5f*(s->a[0]+s->b[0]);
                m[1]=0.5f*(s->a[1]+s->b[1]);
                m[2]=0.5f*(s->a[2]+s->b[2]);
                n[0]=0.5f*(s->c[0]+s->d[0]);
                n[1]=0.5f*(s->c[1]+s->d[1]);
                n[2]=0.5f*(s->c[2]+s->d[2]);
                water_contact_splash_crossing(s->id,s->first,s->flags,(const Vector *)m,(const Vector *)n,'C');
            }
            if(left) water_contact_splash_crossing(s->id,s->first,s->flags,(const Vector *)s->a,(const Vector *)s->c,'1');
            if(right) water_contact_splash_crossing(s->id,s->second,s->flags,(const Vector *)s->b,(const Vector *)s->d,'2');
        }
    }
}

int water_contact_get_crossing(float *out,const float *a,float height,const float *b)
{
    int result;
    float ratio;

    if ((!(a[1] <= height) && !(b[1] <= height)) || (a[1] < height && b[1] < height)) {
        result = 0;
    }
    else {
        out[3] = 1.0f;
        result = abs((int)(a[1] - b[1]));
        if ((float)result < 0.005f) {
            out[0] = (a[0] + b[0]) * 0.3f;
            out[1] = height;
            out[2] = (a[2] + b[2]) * 0.3f;
        }
        else {
            ratio = (height - b[1]) / (a[1] - b[1]);
            out[0] = a[0] * ratio + b[0] * (1.0f - ratio);
            out[1] = height;
            out[2] = a[2] * ratio + b[2] * (1.0f - ratio);
        }
        result = 1;
    }
    return result;
}

void water_contact_project_point(int arg0, signed char arg1) {
    char sp20[0x40];
    Vec4 sp60;
    if (arg1 != 0) {
        scene_get_world_screen_matrix(sp20);
        sceVu0ApplyMatrix(&sp60, sp20, arg0);
        if (sp60.w >= 100.0f) {
            sp60.x /= sp60.w;
            sp60.y /= sp60.w;
            sp60.x += -1796.0f;
            sp60.y += -1796.0f;
        }
    }
}
