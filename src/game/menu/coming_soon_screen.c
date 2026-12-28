/* menu/coming_soon_screen: 0x002f5180 to 0x002f53c0. The grouping is well supported. */

#include "game/menu/coming_soon_screen.h"
#include "game/effect/screen_fade.h"
#include "game/file/file_server_requests.h"
#include "game/graphics/picture_2d.h"
#include "game/input/pad_manager.h"
#include "game/main/game_timer.h"
#include "game/main/mode_stack.h"
#include "game/sound/sd_sound_control.h"

extern void *picture_get_upload(int);
extern void *picture_get_sprite(int);
extern int memory_clear(int, int);

int coming_soon_screen_run(void)
{
    int done = 0;
    mode_stack_push();
    switch (mode_stack_get()) {
    case 0:
        sound_noise_fade_out(3);
        sound_se_stop_all();
        picture_load_to_buffer(113, 0);
        screen_fade_start(3, file_server_is_request_done(0, 1) ? 0.8f : 1.2f);
        mode_stack_set(1);
        break;
    case 1:
        if (file_server_is_request_done(0, 1) && screen_fade_get_state(2)) {
            screen_fade_start(5, 0.8f);
            game_timer_control(2);
            mode_stack_set(2);
        }
        break;
    case 2:
        coming_soon_screen_draw();
        if (pad_is_action_on_in_mode(0, 0, 1, 1) || pad_is_action_on_in_mode(0, 0, 1, 2) || pad_is_action_on_in_mode(0, 0, 1, 4)) {
            screen_fade_start(2, 0.0f);
            mode_stack_set(3);
        }
        if (game_timer_has_passed(12.0f)) {
            screen_fade_start(4, 2.5f);
            mode_stack_set(3);
        }
        break;
    case 3:
        coming_soon_screen_draw();
        if (pad_is_action_on_in_mode(0, 0, 1, 1) || pad_is_action_on_in_mode(0, 0, 1, 2) || pad_is_action_on_in_mode(0, 0, 1, 4)) screen_fade_start(2, 0.0f);
        if (screen_fade_get_state(2)) done = 1;
        break;
    }
    mode_stack_pop();
    return done;
}

void coming_soon_screen_draw(void)
{
    int uVar1;
    int uVar2;
    int *puVar3;

    uVar2 = (int)picture_get_upload(0);
    uVar1 = (int)picture_get_buffer(0);
    puVar3 = (int *)uVar2;
    *puVar3 = uVar1;
    puVar3[1] = 0xffffffff;
    puVar3[2] = 0xffffffff;
    *(unsigned short *)(puVar3 + 3) = 0;
    picture_queue_upload((void *)uVar2);
    uVar2 = (int)picture_get_sprite(0);
    memory_clear(uVar2,0x44);
    uVar1 = (int)picture_get_buffer(0);
    puVar3 = (int *)uVar2;
    *puVar3 = uVar1;
    puVar3[1] = 0xffffffff;
    puVar3[2] = 0xffffffff;
    *(unsigned short *)((int)puVar3 + 0x42) = *(unsigned short *)((int)puVar3 + 0x42) | 1;
    *(unsigned short *)(puVar3 + 0x10) = 1;
    picture_queue_draw((void *)uVar2);
}
