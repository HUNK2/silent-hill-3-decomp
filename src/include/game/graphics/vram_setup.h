#ifndef SH3_GAME_GRAPHICS_VRAM_SETUP_H
#define SH3_GAME_GRAPHICS_VRAM_SETUP_H

#include "basic.h"

/* Functions of game/graphics/vram_setup.c. */
u64 highlight_texture_get_tex0(void);
void vram_build_highlight_texture(char *buffer);
void vram_upload_highlight_texture(void);
void vram_clear_frame_buffers(void);

#endif
