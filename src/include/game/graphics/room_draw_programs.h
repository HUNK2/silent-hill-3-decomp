#ifndef SH3_GAME_GRAPHICS_ROOM_DRAW_PROGRAMS_H
#define SH3_GAME_GRAPHICS_ROOM_DRAW_PROGRAMS_H

/* Functions of game/graphics/room_draw_programs.c. */
int *room_draw_add_default_programs(int unused0, int unused1, int unused2, int *out);
int *room_draw_room_203_add_program(int unused1, int unused2, int unused3, int *out);
int *room_draw_room_155_add_programs(int unused0, int unused1, int unused2, int *out);
int room_draw_room_208_set_strip_layer(int part, int x, int y);
int room_draw_room_155_set_strip_layer(int mode);
int *room_draw_room_194_add_program(int unused1, int unused2, int unused3, int *out);
void *room_draw_room_194_set_layer(void);
int *room_draw_room_200_add_program(int unused1, int unused2, unsigned char *p, int *out);
int *room_draw_room_210_add_program(int unused1, int unused2, unsigned char *p, int *out);
void *room_draw_room_126_set_layer(void *context);
void *room_draw_room_252_set_layer(void *context);
int *room_draw_room_255_add_program(int channel, int mode, int unused, int *out);
void *room_draw_room_255_set_layer(void);
void *room_draw_room_258_set_layer(void);
void *room_draw_room_254_set_layer(void);
void *room_draw_room_73_set_layer(void);
void *room_draw_room_29_get_packet(void);
int *room_draw_room_29_add_program(int unused1, int unused2, unsigned char *p, int *out);
void *room_draw_room_203_set_layer(void);
int room_draw_has_transparent_layer(int arg0, int arg1, int arg2);
void room_draw_init_layers(int count);
void room_draw_reset_state(void);
void *room_draw_get_part_packet(void *unused1);
int room_draw_set_strip_layer(int unused1, int unused2, int unused3);
void room_draw_update_layer_textures(void);
void room_draw_setup_room(unsigned packed, void *unused2);
void room_draw_run_background_hook(void);
void room_draw_select_layer(int arg0);
void room_draw_restore_layer(void);
void room_draw_set_layer_noise(char x);
void room_draw_set_layer_source(char x);
unsigned char room_draw_is_layer_on(void);
void room_draw_enable_layers(void);
void room_draw_disable_layers(void);
int room_draw_get_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   room_draw_fetch_layer_texture,
   room_draw_room_205_add_program,
   room_draw_room_205_set_layer,
   room_draw_room_208_set_layer,
   room_draw_room_208_add_programs,
   room_draw_room_200_set_layer,
   room_draw_room_210_set_layer,
   room_draw_room_137_set_layer,
   room_draw_room_137_add_program,
   room_draw_room_126_add_program,
   room_draw_room_131_set_layer,
   room_draw_room_131_add_program,
   room_draw_room_234_add_program,
   room_draw_room_234_set_layer,
   room_draw_room_243_add_program,
   room_draw_room_243_set_layer,
   room_draw_room_263_add_program,
   room_draw_room_263_set_layer,
   room_draw_room_252_add_program,
   room_draw_room_241_set_layer,
   room_draw_room_241_add_program,
   room_draw_room_76_set_layer,
   room_draw_room_76_add_program,
   room_draw_room_197_add_program,
   room_draw_room_197_set_layer,
   room_draw_init_layer,
   room_draw_add_part_programs,
   room_draw_get_layer_texture,
   room_draw_get_layer_blend,
   room_draw_set_layer_blend,
   room_draw_set_layer_blend_alpha,
   room_draw_get_layer_rgba,
   room_draw_set_layer_rgba,
   room_draw_get_layer_offset_scale,
   room_draw_set_layer_offset_scale. */

#endif
