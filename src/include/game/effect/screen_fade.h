#ifndef SH3_GAME_EFFECT_SCREEN_FADE_H
#define SH3_GAME_EFFECT_SCREEN_FADE_H

/* Functions of game/effect/screen_fade.c. */
void screen_fade_init(void);
void screen_fade_start(int id, float time);
void screen_fade_clear_state(void);
int screen_fade_get_state(int i);
float screen_fade_get_amount(void);
void screen_fade_request_dim(void);
void screen_fade_update(void);

#endif
