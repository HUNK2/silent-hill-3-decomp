/* lighting/light_exposure: 0x001c9cd0 to 0x001ca570. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "game/lighting/light_exposure.h"
#include "game/lighting/light_manager.h"
#include "game/stage/scene_environment.h"

/* Layout and interpretations inferred from access offsets. */
typedef struct {
    float params[5], radius, other[2], center[4];
} Region;

typedef struct Region_1c9f90 {
    float unknown[5], cosine, radius, spare;
    Vector center, axis;
} Region_1c9f90;
typedef struct {
    Vector normal;
    float distance;
    char unused[12];
} Plane;

extern void sceVu0SubVector(Vector *, const Vector *, const Vector *);
extern void sceVu0ScaleVector(Vector *, const Vector *, float);
extern int light_get_directional_character(Plane *, Vector *);
extern void light_get_directional_world(Plane *, Vector *);
extern void light_get_points_simple(Region *, int *);
extern void light_get_points_shadow(Region *, int *);
extern void light_get_spots_character(Region_1c9f90 *, int *);
extern void light_get_spots_world(Region_1c9f90 *, int *);
extern void light_get_spots_simple(Region_1c9f90 *, int *);
extern void light_get_spots_shadow(Region_1c9f90 *, int *);
extern Vector light_exposure_luminance_weights;

int light_exposure_in_point_light(float *p, int extra)
{
    Region regions[6];
    int ids[6];
    int i, n;
    n=light_count_points_character();
    if (n) {
        light_get_points_character(regions, ids);
        for(i=0;i<n;i++)
            if(sh3_distance3(p, regions[i].center)<=regions[i].radius) return 1;
    }
    n=light_count_points_world();
    if (n) {
        light_get_points_character(regions, ids);
        for(i=0;i<n;i++)
            if(sh3_distance3(p, regions[i].center)<=regions[i].radius) return 1;
    }
    n=light_count_points_simple();
    if (n) {
        light_get_points_simple(regions, ids);
        for(i=0;i<n;i++)
            if(sh3_distance3(p, regions[i].center)<=regions[i].radius) return 1;
    }
    if(extra) {
        n=light_count_points_shadow();
        if (n) {
            light_get_points_shadow(regions, ids);
            for(i=0;i<n;i++)
                if(sh3_distance3(p, regions[i].center)<=regions[i].radius) return 1;
        }
    }
    return 0;
}

int light_exposure_in_spot_light(const Vector *position, int include_extra)
{
    Vector direction;
    Region_1c9f90 regions[2];
    int ids[2];
    int count;
    int i;

    {
        count = light_count_spots_character();
        if (count) {
            light_get_spots_character(regions, ids);
            for (i = 0; i < count; ++i) {
                float distance = sh3_distance3(position->v, regions[i].center.v);
                if (distance <= regions[i].radius) {
                    sceVu0SubVector(&direction, position, &regions[i].center);
                    sceVu0ScaleVector(&direction, &direction, 1.0f / distance);
                    if (!(sh3_fpu_dot3(direction.v, regions[i].axis.v) < regions[i].cosine))
                        return 1;
                }
            }
        }
    }
    {
        count = light_count_spots_world();
        if (count) {
            light_get_spots_world(regions, ids);
            for (i = 0; i < count; ++i) {
                float distance = sh3_distance3(position->v, regions[i].center.v);
                if (distance <= regions[i].radius) {
                    sceVu0SubVector(&direction, position, &regions[i].center);
                    sceVu0ScaleVector(&direction, &direction, 1.0f / distance);
                    if (!(sh3_fpu_dot3(direction.v, regions[i].axis.v) < regions[i].cosine))
                        return 1;
                }
            }
        }
    }
    {
        count = light_count_spots_simple();
        if (count) {
            light_get_spots_simple(regions, ids);
            for (i = 0; i < count; ++i) {
                float distance = sh3_distance3(position->v, regions[i].center.v);
                if (distance <= regions[i].radius) {
                    sceVu0SubVector(&direction, position, &regions[i].center);
                    sceVu0ScaleVector(&direction, &direction, 1.0f / distance);
                    if (!(sh3_fpu_dot3(direction.v, regions[i].axis.v) < regions[i].cosine))
                        return 1;
                }
            }
        }
    }
    if (include_extra) {
        count = light_count_spots_shadow();
        if (count) {
            light_get_spots_shadow(regions, ids);
            for (i = 0; i < count; ++i) {
                float distance = sh3_distance3(position->v, regions[i].center.v);
                if (distance <= regions[i].radius) {
                    sceVu0SubVector(&direction, position, &regions[i].center);
                    sceVu0ScaleVector(&direction, &direction, 1.0f / distance);
                    if (!(sh3_fpu_dot3(direction.v, regions[i].axis.v) < regions[i].cosine))
                        return 1;
                }
            }
        }
    }
    return 0;
}

int light_exposure_has_directional(void)
{
    Plane planes[3];
    Vector direction, origin;
    int count, i;

    direction = light_exposure_luminance_weights;
    count = light_count_directional_character();
    if (count != 0) {
        light_get_directional_character(planes, &origin);
        i = 0;
        if (0 < count) {
            do {
                if (!(sh3_fpu_dot3(planes[i].normal.v, direction.v) < 0.1f))
                    return 1;
                ++i;
            } while (i < count);
        }
    }

    count = light_count_directional_world();
    if (count != 0) {
        light_get_directional_world(planes, &origin);
        i = 0;
        if (0 < count) {
            do {
                if (!(sh3_fpu_dot3(planes[i].normal.v, direction.v) < 0.1f))
                    return 1;
                ++i;
            } while (i < count);
        }
    }
    return 0;
}

int light_exposure_is_lit(int a0, int a1) {
    float col[4];

    scene_get_ambient_color(col);
    if (col[0] + col[1] + col[2] >= 1.1f) {
        return 1;
    }
    if (light_exposure_in_point_light((float *)a0, a1) != 0) {
        return 1;
    }
    if (light_exposure_has_directional() != 0) {
        return 1;
    }
    return light_exposure_in_spot_light((const Vector *)a0, a1) != 0;
}
