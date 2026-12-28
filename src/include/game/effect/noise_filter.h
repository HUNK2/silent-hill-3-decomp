#ifndef SH3_GAME_EFFECT_NOISE_FILTER_H
#define SH3_GAME_EFFECT_NOISE_FILTER_H

/* Functions of game/effect/noise_filter.c. */
void noise_gaussian_init(unsigned a, unsigned b);
float noise_random_gaussian(void);
unsigned int noise_random_next(void);
void noise_dma_to_scratchpad(int arg0, int arg1, int arg2);
void noise_filter_apply_rising_blur(unsigned char *src, unsigned char *dst, int width, int height, unsigned mask, unsigned base);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   noise_filter_update_static_layer,
   noise_filter_update_buffered_layer. */

#endif
