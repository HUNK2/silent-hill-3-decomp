/* lighting/flashlight_mirror: 0x00192550 to 0x00192550. The grouping is a guess. */

#include "game/lighting/flashlight_mirror.h"

extern float flashlight_light_position[4][4];
extern float flashlight_mirrored_vectors[4][4];
extern unsigned short player_mirror_axis;
extern float player_mirror_plane_position;

void flashlight_reflect_in_mirror(void)
{
    float plane;
    switch (player_mirror_axis) {
    case 1:
        plane = player_mirror_plane_position;
        flashlight_mirrored_vectors[0][0] = plane + (plane - flashlight_light_position[0][0]);
        flashlight_mirrored_vectors[0][1] = flashlight_light_position[0][1];
        flashlight_mirrored_vectors[0][2] = flashlight_light_position[0][2];
        flashlight_mirrored_vectors[0][3] = 1.0f;
        flashlight_mirrored_vectors[2][0] = plane + (plane - flashlight_light_position[2][0]);
        flashlight_mirrored_vectors[2][1] = flashlight_light_position[2][1];
        flashlight_mirrored_vectors[2][2] = flashlight_light_position[2][2];
        flashlight_mirrored_vectors[2][3] = 1.0f;
        flashlight_mirrored_vectors[1][0] = -flashlight_light_position[1][0];
        flashlight_mirrored_vectors[1][1] = flashlight_light_position[1][1];
        flashlight_mirrored_vectors[1][2] = flashlight_light_position[1][2];
        flashlight_mirrored_vectors[3][0] = -flashlight_light_position[3][0];
        flashlight_mirrored_vectors[3][1] = flashlight_light_position[3][1];
        flashlight_mirrored_vectors[3][2] = flashlight_light_position[3][2];
        break;
    case 2:
        plane = player_mirror_plane_position;
        flashlight_mirrored_vectors[0][0] = flashlight_light_position[0][0];
        flashlight_mirrored_vectors[0][1] = plane + (plane - flashlight_light_position[0][1]);
        flashlight_mirrored_vectors[0][2] = flashlight_light_position[0][2];
        flashlight_mirrored_vectors[0][3] = 1.0f;
        flashlight_mirrored_vectors[2][0] = flashlight_light_position[2][0];
        flashlight_mirrored_vectors[2][1] = plane + (plane - flashlight_light_position[2][1]);
        flashlight_mirrored_vectors[2][2] = flashlight_light_position[2][2];
        flashlight_mirrored_vectors[2][3] = 1.0f;
        flashlight_mirrored_vectors[1][0] = flashlight_light_position[1][0];
        flashlight_mirrored_vectors[1][1] = -flashlight_light_position[1][1];
        flashlight_mirrored_vectors[1][2] = flashlight_light_position[1][2];
        flashlight_mirrored_vectors[3][0] = flashlight_light_position[3][0];
        flashlight_mirrored_vectors[3][1] = -flashlight_light_position[3][1];
        flashlight_mirrored_vectors[3][2] = flashlight_light_position[3][2];
        break;
    case 3:
        plane = player_mirror_plane_position;
        flashlight_mirrored_vectors[0][0] = flashlight_light_position[0][0];
        flashlight_mirrored_vectors[0][1] = flashlight_light_position[0][1];
        flashlight_mirrored_vectors[0][2] = plane + (plane - flashlight_light_position[0][2]);
        flashlight_mirrored_vectors[0][3] = 1.0f;
        flashlight_mirrored_vectors[2][0] = flashlight_light_position[2][0];
        flashlight_mirrored_vectors[2][1] = flashlight_light_position[2][1];
        flashlight_mirrored_vectors[2][2] = plane + (plane - flashlight_light_position[2][2]);
        flashlight_mirrored_vectors[2][3] = 1.0f;
        flashlight_mirrored_vectors[1][0] = flashlight_light_position[1][0];
        flashlight_mirrored_vectors[1][1] = flashlight_light_position[1][1];
        flashlight_mirrored_vectors[1][2] = -flashlight_light_position[1][2];
        flashlight_mirrored_vectors[3][0] = flashlight_light_position[3][0];
        flashlight_mirrored_vectors[3][1] = flashlight_light_position[3][1];
        flashlight_mirrored_vectors[3][2] = -flashlight_light_position[3][2];
        break;
    }
}
