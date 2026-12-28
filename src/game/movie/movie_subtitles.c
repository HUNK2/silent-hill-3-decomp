/* movie/movie_subtitles: 0x00302c90 to 0x00302d20. The grouping is likely. */

#include "game/movie/movie_subtitles.h"
#include "game/main/global_flags.h"
#include "game/menu/message_text.h"

extern short message_clip_margin;
extern int movie_scroll_text_message_file;
extern short movie_scroll_text_finished_line_count;
extern short movie_scroll_text_next_line;
extern short movie_scroll_text_shown_line_count;
extern int movie_scroll_text_offset;
extern int movie_scroll_text_next_line_distance;

void movie_scroll_text_init(int arg0)
{
    int lVar1;

    movie_scroll_text_shown_line_count = 0;
    movie_scroll_text_finished_line_count = 0;
    movie_scroll_text_next_line = 0;
    movie_scroll_text_offset = 0;
    movie_scroll_text_next_line_distance = 0;
    movie_scroll_text_message_file = arg0;
    message_reset_style();
    lVar1 = global_flag_is_set(0x10);
    if (lVar1 != 0) {
        message_clip_margin = 0x25;
    }
    else {
        message_clip_margin = 0x40;
    }
    message_set_buffers(0x280, 0, 100);
}
