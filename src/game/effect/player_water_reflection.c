/* effect/player_water_reflection: 0x002c3040 to 0x002c3680. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/vu-blend4-v1.h"
#include "game/effect/player_water_reflection.h"
#include "game/stage/scene_environment.h"

/* Camera and entity field names are provisional. A search returns at most 35 candidates. */
typedef struct { char prefix[0xc]; unsigned short kind; char pad[0x12]; float position[4]; } Entity;
typedef struct { float values[16]; } MatrixView;
typedef struct { float values[20]; } Search;
typedef unsigned long long Word;

typedef struct { char pad00[12]; short kind,id; } Actor;
typedef struct { int start_joint,end_joint; float start_size,end_size; } Segment;
typedef struct { Word *cursor; } Packet;
/* Inferred fading sprite. Two orthogonal radius vectors are rotated
   independently, including the original calls with a zero component. */
typedef union {
    unsigned long long tag[2];
    unsigned words[4];
    float stq[4];
    int xyz[4];
} QuadView;

extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0CopyVector(void *, void *);
extern void sceVu0FTOI4Vector(int *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern double float_to_double(float);
extern double fmod(double,double);
extern int character_list_active(Entity **);
extern void character_get_joint_matrix(Matrix *,short,short,int);
extern Packet *effect_packet_open(int,int,int);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern const float *water_get_surface_height(const float *);
extern void effect_get_flashlight(Search *);
extern void player_water_reflection_add_body(Actor *actor,void *projection,const Search *unused3,float angle,float water,float time);
extern QuadView *player_water_reflection_add_sprite(float *center,float *projection,QuadView *out,float size,float age,float angle);
extern const Segment player_water_reflection_joint_segments[];

void player_water_reflection_draw(const float *point, float radius, float amount)
{
    extern void player_water_reflection_add_body(Entity *, const MatrixView *, const Search *, float, float, float);
    struct { int count; Entity *list[35]; } nearby;
    Search search;
    MatrixView model, camera;

    float angle;
    const float *local;
    int i;
    nearby.count = character_list_active(nearby.list);
    effect_get_flashlight(&search);
    scene_get_world_screen_matrix(&model);
    scene_get_view_matrix(&camera);
    angle = math_atan2_xy(camera.values[10], camera.values[2]);
    local = water_get_surface_height(point);
    if (!local) return;
    {
        float value = *local;
        for (i = 0; i < nearby.count; ++i) {
            Entity *entity = nearby.list[i];
            if (player_water_reflection_is_near(entity->position, point, radius)) {
                switch (entity->kind) {
                    case 0x100: player_water_reflection_add_body(entity, &model, &search, angle, value, amount); break;
                }
            }
        }
    }
}

/* The distance uses the EE accumulator on the two xyz triples. */
int player_water_reflection_is_near(const float *a, const float *b, float limit)
{
    float distance = sh3_distance3(a, b);
    if (distance < limit)
        return 1;
    return 0;
}

void player_water_reflection_add_body(Actor *actor,void *projection,const Search *unused3,float angle,float water,float time)
{
    Packet *packet;
    Word *tag;
    Matrix first,second;
    Vector lower,upper,center;
    int count;
    Word *cursor;
    const Segment *segment;
    Word *before;
    int offset,index;
    float lowScale,highScale,weight,y,wave,delta,maxY,radians,limit;
    float *firstY,*secondY,*upperY,*lowerY,*centerZ;

    fmod(float_to_double(time),0.15000000596046448);
    packet=effect_packet_open(1,8,2);
    cursor=packet->cursor;
    *cursor++=0x2000000000000001ULL;
    *cursor++=0xeeeeeeeeULL;
    *cursor++=0x00000001ff001fffULL;
    *cursor++=8;
    *cursor++=0x44;
    *cursor++=0x42;
    tag=cursor;
    *cursor++=0x502f400000008000ULL;
    *cursor++=0x42421;

    count=0;
    for (offset=0; (index=(segment=(const Segment *)((const char *)player_water_reflection_joint_segments+offset))->start_joint)!=-1; offset+=sizeof(Segment)) {
        character_get_joint_matrix(&first,actor->kind,actor->id,index);
        firstY=&first.row[3].v[1];
        limit=2.0f*water;
        *firstY=limit-*firstY;
        character_get_joint_matrix(&second,actor->kind,actor->id,segment->end_joint);
        secondY=&second.row[3].v[1];
        *secondY=limit-*secondY;
        if (!(*firstY<=*secondY)) {
            sceVu0CopyVector(&upper,&first.row[3]);
            sceVu0CopyVector(&lower,&second.row[3]);
            lowScale=segment->end_size;
            highScale=segment->start_size;
        } else {
            sceVu0CopyVector(&lower,&first.row[3]);
            sceVu0CopyVector(&upper,&second.row[3]);
            lowScale=segment->start_size;
            highScale=segment->end_size;
        }
        lower.v[3]=1.0f;
        upper.v[3]=1.0f;
        upperY=&upper.v[1];
        lowerY=&lower.v[1];
        if (*upperY<water)
            continue;
        maxY=400.0f+water;
        if (!(*lowerY<=maxY))
            continue;
        if (*lowerY<water)
            sh3_interpolate4(&lower,&upper,&lower,(water-*upperY)/(*lowerY-*upperY));

        for (y=water;y<maxY && y<*upperY;y+=30.0f) {
            before=cursor;
            if (y<*lowerY)
                continue;
            weight=(y-*lowerY)/(*upperY-*lowerY);
            {
                /* The declaration and assignment order here only selects the
                   address registers of the interpolation. */
                const void *from;
                const void *to;
                void *blended;
                blended=&center;
                to=&upper;
                from=&lower;
                sh3_interpolate4(blended,from,to,weight);
            }
            delta=y-water;
            wave=0.16666667f*delta;
            if (!(wave<=8.5f))
                wave=8.5f;
            centerZ=&center.v[2];
            radians=6.2831855f*(0.013333334f*(*centerZ+(center.v[0]+center.v[1]))+2.0f*time);
            center.v[0]+=wave*math_sin(0.7f*radians);
            *centerZ+=wave*math_sin(radians);
            cursor=(Word *)player_water_reflection_add_sprite((float *)&center,(float *)projection,(QuadView *)cursor,weight*highScale+(1.0f-weight)*lowScale,delta/400.0f,angle);
            if (before!=cursor) ++count;
        }
    }
    *tag|=(long long)count;
    packet->cursor=cursor;
}

QuadView *player_water_reflection_add_sprite(float *center,float *projection,QuadView *out,float size,float age,float angle)
{
    float screen[4],a[4],b[4];
    float opacity,dz,dx,radius,x0,z0,x1,z1;
    if(age<0.2f) opacity=5.0f*(128.0f*age);
    else if(age<0.8f) opacity=70.0f;
    else opacity=(1.0f/(1.0f-0.8f))*(70.0f*(1.0f-age));
    if(age<0.1f) radius=0.5f*size;
    else radius=(0.5f*size)*(1.0f+(1.0f/0.9f)*(0.05f*(age-0.1f)));
    x0=0.0f*math_cos(angle)+radius*math_sin(angle);
    z0=0.0f*-math_sin(angle)+radius*math_cos(angle);
    x1=radius*math_cos(angle)+0.0f*math_sin(angle);
    z1=radius*-math_sin(angle)+0.0f*math_cos(angle);
    sceVu0CopyVector(a,center);
    dx=x0+x1;
    dz=z0+z1;
    a[0]-=dx;
    a[2]-=dz;
    sceVu0ApplyMatrix(screen,projection,a);
    if(screen[3]<200.0f || screen[2]<=0.0f) return out;
    sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
    if(screen[0]<500.0f || screen[0]>3596.0f ||
       screen[1]<500.0f || screen[1]>3596.0f) return out;
    sceVu0FTOI4Vector(out[2].xyz,screen);
    out[2].xyz[3]=0x8800;
    sceVu0CopyVector(b,center);
    b[0]+=dx;
    b[2]+=dz;
    sceVu0ApplyMatrix(screen,projection,b);
    if(screen[3]<200.0f || screen[2]<=0.0f) return out;
    sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
    sceVu0FTOI4Vector(out[4].xyz,screen);
    out[4].xyz[3]=0x800;
    out->words[0]=out->words[1]=out->words[2]=0;
    out->words[3]=opacity;
    out[1].stq[0]=76.0f/512;
    out[1].stq[1]=140.0f/512;
    out[1].stq[2]=1;
    out[3].stq[0]=116.0f/512;
    out[3].stq[1]=180.0f/512;
    out[3].stq[2]=1;
    return out+5;
}
