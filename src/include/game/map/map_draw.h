#ifndef SH3_GAME_MAP_MAP_DRAW_H
#define SH3_GAME_MAP_MAP_DRAW_H

#include "vector.h"

/* Functions of game/map/map_draw.c. */
void background_transparent_begin_list(int arg0);
void background_transparent_load_vu_program(int unused1);
void background_transparent_send_constants(void);
void background_transparent_init_templates(void *table);
void background_transparent_emit_triangles(void);
unsigned background_transparent_reserve_packet(int arg0);
void background_transparent_push_quad(const Quad *p);
__int128 background_packed_max(__int128 a, __int128 b);
void background_transparent_emit_highlight(void);
void background_transparent_emit_layered(void);
void background_transparent_emit_both(void);
void background_transparent_read_vertices(void);
int background_transparent_begin_group(void);
int background_transparent_next_group(void);
void background_transparent_draw_group(void *state);
int background_transparent_find_visible(int a0, char *a1, int a2);
unsigned int background_transparent_is_visible(unsigned int flags, unsigned int key, int useTable, const signed char *table);
void background_transparent_send_matrices(const void *context);
int background_transparent_upload_textures(void);
int background_transparent_sync_textures(void);
int background_transparent_draw(void);
int background_transparent_release_textures(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_transparent_draw_map. */

#endif
