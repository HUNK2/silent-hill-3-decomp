#ifndef SH3_GAME_EFFECT_ROOM_SCREEN_EFFECTS_H
#define SH3_GAME_EFFECT_ROOM_SCREEN_EFFECTS_H

/* Functions of game/effect/room_screen_effects.c. */
void room_effect_update_room_243(void);
void room_effect_init_rooms_243_263(int arg0, int arg1, int arg2, int arg3);
void room_effect_init_noise_layer_131(int arg0);
void room_effect_init_room_126(void);
void room_effect_init_room_137(void);
void room_effect_init_room_197_flagged(void);
void room_effect_init_room_205(void);
void room_effect_init_rooms_194_200(int a0, int a1, int a2, int a3);
void room_effect_init_added_layer(int arg0, int arg1);
void room_effect_init_enemy_20b_noise(void);
void room_effect_init_room_235(void);
void room_effect_init_room_234(void);
void room_effect_init_layer_255_259(int arg0, int arg1);
void loading_noise_set_pattern(int frame, float unused2);
void room_effect_sound_reset(void);
void room_effect_sound_play(int arg0, float scale0);
void room_effect_sound_set_volume(int arg0, float scale0);
void room_effect_sound_stop(int arg0);
void room_effect_sound_update_at(int arg0, float scale0, float scale1);
void room_effect_run_cutscene_72(float time);
void room_effect_run_cutscene_40(float a0);
void room_effect_set_layer_alpha(int id, int key, int alpha);
void room_effect_run_cutscene_73(float time);
void room_effect_setup_model_noise(void);
void room_effect_setup_cutscene_74_layer(void);
void room_effect_run_cutscene_74_late(float time);
void room_effect_run_cutscene_74_end(float arg0);
void room_effect_run_cutscene_74(float time);
void room_effect_run_cutscene_27(float time);
void room_effect_run_cutscene_30(float frame);
int room_effect_is_step_due(int x);
void room_effect_setup_noise_overlay(void);
void room_effect_scroll_layer(unsigned int a0, int a1, float f);
int room_effect_has_live_enemy(int a0);
unsigned char room_effect_get_room_205_phase(void);
void room_effect_update_room_205(void);
void room_effect_set_fog_color(int arg0, int arg1, int arg2);
void room_effect_update_room_131(void);
void room_effect_update_room_137(void);
void room_effect_update_distance_noise(int room);
void room_effect_set_room_ambient(int a0);
void room_effect_update_room(void);
void room_effect_update(int a0, int unused2, float f12);
void room_effect_init_preset_layered(void);
void room_effect_init_preset_single(void);
void room_effect_init_room_264(void);
void room_effect_init_room_108(void);
void room_effect_init_room_131(void);
void room_effect_apply_room_131_noise(int x);
void room_effect_init_room_197(void);
void room_effect_init_layer_rooms_72_76(int arg0, int arg1, int arg2, int arg3);
void room_effect_init_room_208(void);
void room_effect_init_room_203(void);
void room_effect_init_room_241(int arg0, int arg1, int arg2, int arg3);
void room_effect_init_overlay_241(int arg0, int arg1);
void room_effect_init_room_29(void);
void room_effect_init_rooms_255_259(void);
void room_effect_init_room_252(void);
void room_effect_init_rooms_243_265(int arg0);
void room_effect_set_filter_room_263(void);
void room_effect_init_rooms_254_258(int arg0, int arg1);
void room_effect_init_overlay_263(int arg0, int arg1, int arg2, int arg3);
void room_effect_init_overlay_126(int arg0, int arg1, float arg2, float arg3);
void room_effect_init_overlay_76(int slot, int detail, int light);
void room_effect_init_rooms_87_98(void);
int room_effect_get_event_noise(int id, int *out0, int *out1);
void room_effect_init_noise_plain(int arg0, int arg1);
void room_effect_init_noise_scattered(int arg0, int arg1, int arg2, int arg3, int arg4, float arg5, float arg6);
int room_effect_init_event_noise(int a0, int *a1, int *a2);
void room_effect_start_room(unsigned key);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   room_effect_sound_play_at,
   room_effect_set_screen_filter,
   room_effect_set_noise_mode,
   room_effect_set_noise_levels,
   room_effect_set_noise_pattern,
   room_effect_set_noise_ranges,
   room_effect_set_particles,
   room_effect_set_particle_forces,
   room_effect_set_particle_scatter,
   room_effect_clear_particles,
   loading_noise_pick_color. */

#endif
