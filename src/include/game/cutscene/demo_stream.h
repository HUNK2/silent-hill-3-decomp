#ifndef SH3_GAME_CUTSCENE_DEMO_STREAM_H
#define SH3_GAME_CUTSCENE_DEMO_STREAM_H

/* Functions of game/cutscene/demo_stream.c. */
int cutscene_ring_buffer_set_file(int arg0);
int cutscene_ring_buffer_seek_file(int arg0);
void cutscene_ring_buffer_set_position(char *position);
int cutscene_ring_buffer_read(char *dst, int len);
int cutscene_ring_buffer_restart(int offset);
void cutscene_ring_buffer_fill(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_ring_buffer_init. */

#endif
