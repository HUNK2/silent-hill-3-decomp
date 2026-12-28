#ifndef SH3_GAME_EFFECT_LIGHT_SPRITE_RESOURCE_H
#define SH3_GAME_EFFECT_LIGHT_SPRITE_RESOURCE_H

/* Functions of game/effect/light_sprite_resource.c. */
void light_sprite_set_override_resource(int x);
void light_sprite_set_base_resource(int x);
void light_sprite_reset(void);
void light_sprite_load_empty_chunk(void);
int light_sprite_load_resource(int unused1);
void light_sprite_clear_list(void);
int light_sprite_get_count(void);
int light_sprite_get_entry(int i);
void light_sprite_add_entry(int x);

#endif
