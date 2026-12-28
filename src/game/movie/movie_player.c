/* movie/movie_player: 0x002b3820 to 0x002b3c40. The grouping is well supported. */

#include "game/movie/movie_player.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/menu/message_file.h"
#include "game/menu/message_text.h"
#include "game/movie/movie_control.h"
#include "game/save/game_data.h"

typedef struct {
    float x, y;
} Point;
typedef struct {
    unsigned short x, y;
} ShortPoint;

extern void movie_set_work_memory(void *, int, int, int, int, int);
extern unsigned char movie_player_file_info[];
extern int movie_player_file_path;
extern int movie_player_subtitle_first_message;
extern int movie_player_path_table[];
extern int movie_player_current_file;
extern int movie_player_playback_is_disabled;
extern int movie_player_play_result;
extern signed char movie_player_movie_number;
extern unsigned short movie_player_subtitle_end_frame[];

 void movie_player_load(int a0, int a1) { movie_player_setup(a0, a1); }

void movie_player_init(void)
{
    movie_control_init();
    movie_player_play_result = 0;
    movie_player_playback_is_disabled = 0;
}

int movie_player_play(void)
{

    int lVar2;
    int uVar3;
    int uVar4;

    uVar4 = 0;
    uVar3 = 0;
    if (movie_player_playback_is_disabled == 0) {
        movie_play_begin();
        movie_set_wide_bars(0);
        do {
            if (++uVar4 % 2 != 0) {
                pad_update_all();
            }
            movie_check_skip();
            movie_request(2,0,0);
            lVar2 = movie_update_state();
        } while (lVar2 != 0);
        lVar2 = movie_get_skipped();
        uVar3 = 0;
        if (lVar2 == 1) {
            uVar3 = 0xffffffff;
        }
        movie_player_play_result = uVar3;
        movie_clear_screen();
        message_reset_style();
    }
    frame_time_update(2);
    return uVar3;
}

int movie_player_is_idle(void)
{
    int lVar1;

    lVar1 = movie_get_request();
    return lVar1 == 0;
}

void movie_player_setup(int a0, int a1) {
    int p1 = a1 + 0x37b80;
    int p2 = p1 + 0x10a880;
    int p3 = p2 + 0x82080;
    int p4 = p3 + 0xb2080;
    int p5 = p4 + 0x212080;
    movie_set_work_memory((void *)a1, p1, p2, p3, p4, p5);
    movie_set_scroll_text(0);
    movie_player_current_file = a0;
    movie_request(1, a0, 0);
}

 void movie_player_set_subtitles(int x, void *samples, int size) { movie_set_subtitles(x, (int)samples, size); }

/* Signature and global addresses provisional. */  signed char movie_player_get_movie_number(void) { return *(signed char *)0x1f63a50; }

static inline void assignScaled(float scale, const Point *point, ShortPoint *destination)
{
    destination->x = (int)(scale * point->x);
    destination->y = (int)(scale * point->y);
}
void movie_player_select(int selector, const Point *point, int mode)
{
    extern ShortPoint movie_player_subtitle_frames[];
    int i;
    int offset;
    unsigned int table = (unsigned int)movie_player_path_table;

    if (table != 0) {
        movie_player_file_path = ((const int *)table)[(signed char)selector];
        movie_player_movie_number = selector;
    }

    i = 0;
    if (point == 0)
        goto done;
    if ((signed char)selector != 7 && option_get_subtitles() != 1)
        goto done;
    offset = 0;
    goto condition;
again:
    {
        ShortPoint *dest;
        char *base;
        float x, scale;
        if (global_flag_is_set(0x10)) {
            x = point->x;
            scale = 25.0f;
            x = scale * x;
            base = (char *)movie_player_subtitle_frames;
            dest = (ShortPoint *)(base + offset);
            dest->x = (int)x;
            dest->y = (int)(scale * point->y);
        } else {
            assignScaled(scale = 30.0f, point, (ShortPoint *)((char *)movie_player_subtitle_frames + offset));
        }
        offset += sizeof(ShortPoint);
        i++;
        point++;
    }
condition:
    if (!(point->x <= 0.0f))
        goto again;
done:
    {
        unsigned short marker = 0xffff;
        int position = i * sizeof(ShortPoint);
        *(unsigned short *)((char *)movie_player_subtitle_frames + position) = marker;
        *(unsigned short *)((char *)movie_player_subtitle_end_frame + position) = marker;
    }
    movie_player_subtitle_first_message = mode;
}

void movie_player_prepare(void *buffer)
{
    extern unsigned char movie_player_subtitle_frames[];
    int lVar1;
    int uVar2;

    lVar1 = movie_player_is_idle();
    if (lVar1 != 0) {
        movie_player_load((int)movie_player_file_info,(int)buffer);
        uVar2 = (int)message_get_common_file();
        movie_player_set_subtitles(uVar2,movie_player_subtitle_frames,movie_player_subtitle_first_message);
    }
}

/* Signature and global addresses provisional. */  void movie_player_set_from_title(char x) { *(char *)0x1f63a38 = x; }

/* Signature and global addresses provisional. */  signed char movie_player_get_from_title(void) { return *(signed char *)0x1f63a38; }
