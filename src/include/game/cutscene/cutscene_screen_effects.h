#ifndef SH3_GAME_CUTSCENE_CUTSCENE_SCREEN_EFFECTS_H
#define SH3_GAME_CUTSCENE_CUTSCENE_SCREEN_EFFECTS_H

/* Functions of game/cutscene/cutscene_screen_effects.c. */
void cutscene_3_effects_early(float frame);
void cutscene_16_effects_early(float arg0);
void cutscene_19_effects_early(float arg0);
void cutscene_4_effects_early(float frame);
void cutscene_7_effects_early(float frame);
void cutscene_12_effects_early(float frame);
void cutscene_13_effects_early(float frame);
void cutscene_14_effects_early(float frame);
void cutscene_27_effects_early(float frame);
void cutscene_31_effects_early(float frame);
void cutscene_35_effects_early(float f12);
void cutscene_36_effects_early(float frame);
void cutscene_2_effects_late(float f12);
void cutscene_effect_set_blur(int arg0, int arg1, int arg2, int arg3);
void cutscene_effect_set_depth_blur(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);
unsigned short cutscene_effect_uses_alpha_mask(void);
int cutscene_effect_get_scene(void);
float cutscene_effect_get_frame(void);
void cutscene_effect_init(void);
int cutscene_effect_allows_default_noise(void);
void cutscene_effect_update(void);
void cutscene_effect_run_early(void);
void cutscene_68_effects_early(float unused1);
void cutscene_1_effects_late(float frame, int mode);
void cutscene_37_effects_early(float frame);
void cutscene_39_effects_early(float frame);
void cutscene_43_effects_early(float frame);
void cutscene_44_effects_early(float f12);
void cutscene_47_effects_early(float frame);
void cutscene_48_effects_early(float frame);
void cutscene_49_effects_early(float frame);
void cutscene_50_effects_early(float frame);
void cutscene_52_effects_early(float frame);
void cutscene_62_effects_early(float frame);
void cutscene_66_effects_early(float frame);
void cutscene_42_effects_early(float frame);
void cutscene_70_effects_early(float frame);
void cutscene_72_effects_early(float frame);
void cutscene_74_hide_characters(float frame);
void cutscene_effect_sync_tile_alpha(void);
void cutscene_74_effects_early(float frame);
void cutscene_64_effects_early(float a0);
void cutscene_78_effects_early(float f12);
void cutscene_65_effects_early(float frame);
void cutscene_79_effects_early(float arg0);
void cutscene_80_effects_early(float f12);
void cutscene_81_effects_early(float f);
void cutscene_82_effects_early(float frame);
void cutscene_38_effects_early(float arg0);
void cutscene_38_effects_late(float f12);
void cutscene_20_effects_late(int mode, float frame);
void cutscene_5_effects_early(float frame);
void cutscene_4_effects_late(float frame);
void cutscene_5_effects_late(float f12, int a0);
void cutscene_12_effects_late(int enabled, float frame);
void cutscene_35_effects_late(float arg0);
void cutscene_36_effects_late(float frame);
void cutscene_37_effects_late(float f);
unsigned short cutscene_effect_is_particle_mirrored(void);
void cutscene_40_effects_late(float frame);
void cutscene_41_effects_late(float frame);
void cutscene_62_shift_focus(int style, float f12, float f13, float f14);
void cutscene_62_effects_late(float f12);
void cutscene_70_effects_late(float arg0);
void cutscene_72_effects_late(float arg0);
void cutscene_74_effects_late(float arg0);
void room_d0_update_blur_alpha(void);
void room_f7_update_depth_blur(void);
void room_update_blur(int mode);
void cutscene_effect_run_late(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_2_effects_early,
   cutscene_effect_clear_alpha,
   cutscene_effect_blur_clear_alpha,
   cutscene_effect_blur_near,
   cutscene_effect_blur_far,
   cutscene_effect_build_depth_mask. */

#endif
