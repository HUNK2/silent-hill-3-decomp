/* menu/menu_sounds: 0x002c2f40 to 0x002c2f70. The grouping is likely. */


#include "game/menu/menu_sounds.h"
#include "game/sound/sd_sound_control.h"

/* SH3_RODATA 0x003c75f0 */
int menu_play_sound(int arg0)
{
    int iVar1;
    float fVar2;

    fVar2 = 0.0f;
    switch(arg0) {
    case 0:
    case 3:
    default:
        iVar1 = 0x2715;
        break;
    case 1:
        sound_menu_open_hook_empty(1);
        return 1;
    case 2:
        sound_menu_open_hook_empty(0);
        return 1;
    case 4:
        fVar2 = 0.5f;
        iVar1 = 10000;
        break;
    case 5:
        fVar2 = -0.5f;
        iVar1 = 10000;
        break;
    case 6:
        iVar1 = 10000;
        break;
    case 7:
        iVar1 = 10000;
        break;
    case 8:
        iVar1 = 0x2714;
        break;
    case 9:
        iVar1 = 0x2714;
        break;
    case 10:
        iVar1 = 0x2712;
        break;
    case 0xb:
        iVar1 = 0x2713;
    }
    {
        float scale = 1.0f;
        float radians = 3.1415927f * fVar2;
        return menu_play_se(iVar1, scale, radians);
    }
}

int menu_play_se(int arg0, float scale0, float scale1)
{
    int result0;

    result0 = sound_se_play(arg0, scale0, scale1);
    return ((unsigned)(result0 ^ 0x63) < 1);
}
