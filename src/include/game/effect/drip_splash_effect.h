#ifndef SH3_GAME_EFFECT_DRIP_SPLASH_EFFECT_H
#define SH3_GAME_EFFECT_DRIP_SPLASH_EFFECT_H

/* Functions of game/effect/drip_splash_effect.c. */
void effect_drip_add_hospital_b_00(void);
void effect_drip_run_amusement_02(void);
void effect_drip_run_church_02(void);
void effect_drip_bounce_drop(unsigned char *object0, unsigned char *object1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_request_drip,
   effect_drip_step,
   effect_drip_is_ready_to_fall,
   effect_drip_has_landed,
   effect_drip_init,
   effect_drip_update_strand,
   effect_drip_draw_strand,
   effect_drip_init_drops,
   effect_drip_update_drops,
   effect_drip_draw_drops,
   effect_drip_init_splash,
   effect_drip_update_splash,
   effect_drip_draw_splash. */

#endif
