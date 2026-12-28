#ifndef SH3_GAME_GRAPHICS_DRAW_PACKET_LIST_H
#define SH3_GAME_GRAPHICS_DRAW_PACKET_LIST_H

/* Functions of game/graphics/draw_packet_list.c. */
void *draw_packet_get_shared_buffer(void);
void draw_packet_reset(void);
void draw_packet_open_with_tag(const void *src, unsigned field, unsigned char type);
void gs_packet_close(void);
void draw_packet_begin_raw(void *address);
void draw_packet_add_tag_copy(const void *src);
void draw_packet_add_tag(long long a, long long b);
void draw_packet_close_tag(void);
void draw_packet_add_texture_upload(void *data, short base, short stride, short format, short x, short y, short width, short height);
void draw_packet_end_state(void);
unsigned draw_packet_finish(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   draw_packet_init,
   gs_packet_open,
   gs_packet_next_tag,
   draw_packet_end_raw,
   draw_packet_set_state,
   draw_packet_begin_state. */

#endif
