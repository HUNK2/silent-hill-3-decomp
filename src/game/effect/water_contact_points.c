/* effect/water_contact_points: 0x003027e0 to 0x00302ac0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-length-v1.h"
#include "game/effect/water_contact_points.h"
#include "game/character/character_objects.h"
#include "game/main/frame_time.h"

typedef struct { int data[20]; } Entry;
/* Inferred moving segments and point samples. Unknown final argument of the segment update. */
typedef struct {
    int id, fields[3];
    float a[4], b[4], olda[4], oldb[4];
    int first, second, flags, data;
} Segment;
typedef struct {
    int id, fields[3];
    float pos[4], old[4];
    int joint, flags, data[2];
    float weight, more[3];
} Point;
typedef int q128 __attribute__((mode(TI)));

extern void sceVu0ApplyMatrix(void *, float *, Vec4 *);
extern void sceVu0SubVector(float *,float *,float *);
extern void sceVu0CopyVector(float *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern void camera_get_position(float *);
extern float *water_get_surface_height(float *);
extern void water_contact_test_point(Point *, int);
extern void water_contact_test_segment(Segment *,int);
extern Segment water_contact_boss_segments[6];
extern Vec4 water_contact_boss_joint_offset;
extern int water_contact_boss_history_is_stale;
extern float water_contact_camera_water_height;

void water_contact_reset_boss_points(void)
{
    extern Entry water_contact_boss_points[];
    int i;
    for(i=0;i<12;++i) water_contact_boss_points[i].data[17]=0;
}

void water_contact_update_boss(int flags, int unused2)
{
    extern Point water_contact_boss_points[12];
    float pos[4], *height, rate;
    int j, i;
    camera_get_position(pos);
    height=water_get_surface_height(pos);
    if(height) water_contact_camera_water_height=*height;
    else water_contact_camera_water_height=0;
    if (frame_get_seconds()!=0.0f) rate=1.0f/frame_get_seconds();
    else rate=0.0f;
    for(i=0;i<6;i++) {
        Segment *s=&water_contact_boss_segments[i];
        sceVu0CopyVector(s->olda,s->a);
        sceVu0CopyVector(s->oldb,s->b);
        water_contact_get_boss_point((void *)s->a,s->first);
        water_contact_get_boss_point((void *)s->b,s->second);
        if(water_contact_boss_history_is_stale) {
            sceVu0CopyVector(s->olda,s->a);
            sceVu0CopyVector(s->oldb,s->b);
        }
        s->flags=flags;
        water_contact_test_segment(s,0);
    }
    for(j=0;j<12;j++) {
        Point *p=&water_contact_boss_points[j];
        sceVu0CopyVector(p->old,p->pos);
        water_contact_get_boss_point((void *)p->pos,p->joint);
        if(water_contact_boss_history_is_stale) sceVu0CopyVector(p->old,p->pos);
        p->flags=flags;
        water_contact_test_point(p, 0);
        if(p->weight!=0.0f){
            float d[4],len;
            sceVu0SubVector(d,p->pos,p->old);
            sceVu0ScaleVectorXYZ(d,d,1.3f*rate);
            len=sh3_length_xyz(d);
            if(len>1250.0f) sceVu0ScaleVectorXYZ(d,d,1250.0f/len);
        }
    }
    water_contact_boss_history_is_stale=0;
}

/* SH3_RODATA 0x003c7c90 */
void water_contact_get_boss_point(void *a0, unsigned int a1) {
    float mtx[16];
    Vec4 v;
    int id;
    v = water_contact_boss_joint_offset;
    switch (a1) {
    case 0:
    default:
        v.x = 60.0f;
        id = 0xf;
        break;
    case 2:
        v.x = 125.0f;
        id = 3;
        break;
    case 1:
        id = 2;
        break;
    case 3:
        id = 4;
        break;
    case 4:
        id = 5;
        break;
    case 5:
        v.x = 130.0f;
        id = 4;
        break;
    case 6:
        v.x = 130.0f;
        id = 5;
        break;
    case 9:
        v.x = 60.0f;
        id = 4;
        break;
    case 10:
        v.x = 60.0f;
        id = 5;
        break;
    case 7:
        v.x = 165.0f;
        id = 4;
        break;
    case 8:
        v.x = 165.0f;
        id = 5;
        break;
    case 11:
        id = 0x12;
        break;
    case 12:
        id = 0x13;
        break;
    case 13:
        id = 0x14;
        break;
    case 14:
        id = 0x17;
        break;
    case 15:
        v.x = 125.0f;
        id = 0x14;
        break;
    case 16:
        v.x = 125.0f;
        id = 0x17;
        break;
    case 17:
        v.x = 75.0f;
        id = 0x18;
        break;
    case 18:
        v.x = 150.0f;
        id = 0x19;
        break;
    case 19:
        v.x = 50.0f;
        id = 0x1a;
        break;
    case 20:
        v.x = 50.0f;
        id = 0x1b;
        v.y = -100.0f;
        v.z = 210.0f;
        break;
    case 21:
        v.x = 135.0f;
        id = 0x1a;
        break;
    case 22:
        v.x = 150.0f;
        id = 0x1b;
        v.y = -240.0f;
        v.z = 260.0f;
        break;
    }
    character_get_joint_matrix(mtx, 0x213, -1, id);
    sceVu0ApplyMatrix(a0, mtx, &v);
}
