#ifndef SH3_GAME_EFFECT_BILLBOARDS_AND_BEAM_BLADE_H
#define SH3_GAME_EFFECT_BILLBOARDS_AND_BEAM_BLADE_H

#include "vector.h"

/* Functions of game/effect/billboards_and_beam_blade.c. */
void effect_bullet_hit_hook_empty(const void *unused1, const void *unused2, int unused3);
void effect_calc_depth_fog_params(Vec4 *arg0, Vec4 *arg1);
unsigned char *effect_packet_add_flare_state(unsigned char *arg0, int arg1);
void effect_draw_room_203_special(void);
void effect_billboard_load_texture(void);
int effect_is_billboard_hidden_by_cutscene(void);
void background_draw_billboards(void);
void effect_packet_set_color_only_write(int a0, int a1);
void effect_draw_billboards(void);
void effect_set_beam_blade_hit_flash(void);
unsigned char effect_is_beam_blade_drawn(void);
void effect_draw_beam_blade(unsigned int index);
void effect_update_beam_blade(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_add_gunshot_light,
   effect_add_fading_gunshot_light,
   effect_draw_oriented_billboards,
   background_draw_billboard_set,
   effect_packet_add_texture_upload,
   effect_packet_add_billboard_state,
   effect_draw_beam_blade_trail. */

#endif
