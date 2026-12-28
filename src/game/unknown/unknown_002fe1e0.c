/* unknown/unknown_002fe1e0: 0x002fe1e0 to 0x002fe300. The grouping is a guess. */

#include "vector.h"
#include "game/unknown/unknown_002fe1e0.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/lighting/flashlight.h"

/* Camera query layout and output fields are inferred from their offsets. */

typedef struct {
    Vector basis[2];
    Vector position;
    float reserved[3];
    float distance;
} CameraQuery;
typedef struct {
    float amount;
    char reserved[12];
    Vector lamp_direction, lamp_position;
} Output;

extern float sceVu0InnerProduct(const Vector *, const Vector *);
extern void sceVu0CopyVector(Vector *, const Vector *);
extern int light_get_points_world(CameraQuery *, float *);
extern void lens_flare_set_flashlight_lamp(void *, int);
extern float lens_flare_set_cutscene_lamp(Output *output, int mode);
extern const Vector lens_flare_cutscene_lamp_luminance_weights;
extern const Vector lens_flare_cutscene_lamp_direction;

float lens_flare_set_cutscene_lamp(Output *output, int mode)
{
    extern unsigned char lens_flare_lamp_is_overridden;
    float frame = cutscene_effect_get_frame();
    if (!(frame < 338.0f) && frame < 404.0f) {
        Vector direction = lens_flare_cutscene_lamp_direction;
        CameraQuery query;
        light_get_points_world(&query, &query.distance);
        query.position.v[3] = 1.0f;
        query.position.v[2] -= 5.0f;
        sceVu0CopyVector(&output->lamp_position, &query.position);
        sceVu0CopyVector(&output->lamp_direction, &direction);
        output->amount = 0.6f;
        lens_flare_lamp_is_overridden = 1;
        return sceVu0InnerProduct(&lens_flare_cutscene_lamp_luminance_weights, &query.basis[0]);
    } else {
        lens_flare_set_flashlight_lamp(output, mode);
        return flashlight_get_color_luminance();
    }
}

/* Address and signature provisional. */ unsigned char lens_flare_is_lamp_overridden(void) { return *(unsigned char *)0x1f6a188; }

float lens_flare_update_cutscene_lamp(char *arg0, int arg1)
{
    extern signed char lens_flare_lamp_is_overridden;
    int result0;

    lens_flare_lamp_is_overridden = 0;
    result0 = cutscene_effect_get_scene();
    switch (result0) {
    case 2:
    case 0x33:
        return lens_flare_set_cutscene_lamp((Output *)arg0, arg1);
    default:
        lens_flare_set_flashlight_lamp(arg0, arg1);
        return flashlight_get_color_luminance();
    }
}
