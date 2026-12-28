/* effect/hospital_turning_00_splashes: 0x00332d10 to 0x00332dd0. The grouping is likely. */

#include "vector.h"
#include "game/effect/hospital_turning_00_splashes.h"
#include "game/effect/water_splash_effect.h"
#include "game/effect/water_surface_29ac70.h"

extern float math_random_float(void);
extern char hospital_turning_00_splash_positions;
extern Vec3 hospital_turning_00_splash_velocity;
extern Vec3 hospital_turning_00_splash_position;
extern void OVL_01f6e230(int);

void hospital_turning_00_reset_splashes(void)
{
    extern unsigned int hospital_turning_00_splash_effects[11];
    FUN_00332d60(hospital_turning_00_splash_effects);
}
void FUN_00332d60(unsigned int *record)
{
    int index;
    for (index = 0; index < 11; ++index)
        record[index] = 0;
}

void hospital_turning_00_start_splashes(void) {
    extern char hospital_turning_00_splash_effects; hospital_turning_00_spawn_splashes((int *)&hospital_turning_00_splash_effects, (const Vec3 *)&hospital_turning_00_splash_positions); water_set_flow_scale(200.0f); }

static inline short is_middle(int i)
{
    if (i > 2 && i < 8) {
        return 1;
    }
    return 0;
}
void hospital_turning_00_spawn_splashes(int *effects, const Vec3 *positions)
{
    int i;
    short special;
    float phase, rate;

    for (i = 0; i < 11; i++) {
        OVL_01f6e230(i + 1);
        hospital_turning_00_splash_position.x = 100.0f + positions[i].x;
        hospital_turning_00_splash_position.y = positions[i].y;
        hospital_turning_00_splash_position.z = positions[i].z;
        hospital_turning_00_splash_velocity.x = -50.0f;
        special = is_middle(i);
        phase = rate = 2.5f;
        rate = 3.0f * math_random_float();
        water_flow_splash_create(&effects[i], &hospital_turning_00_splash_position, &hospital_turning_00_splash_velocity, special, 150.0f, phase, rate);
    }
}
