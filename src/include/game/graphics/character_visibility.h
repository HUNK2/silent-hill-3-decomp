#ifndef SH3_GAME_GRAPHICS_CHARACTER_VISIBILITY_H
#define SH3_GAME_GRAPHICS_CHARACTER_VISIBILITY_H

/* Functions of game/graphics/character_visibility.c. */
float character_get_visible_radius(int id);
void character_visibility_update_screen_size(void);
void character_visibility_init(void);
void character_visibility_update_view(void);
void character_visibility_select_current(void);
float character_visibility_get_radius(void);
int character_is_on_screen(void *unused1, void *unused2, void *unused3, int unused4);
int character_draw_compare_depth(const void *arg0, const void *arg1);
void character_visibility_hide_kind(int id, int skip);
void character_visibility_hide_type(int key, int skip);
void character_visibility_clear_hidden(void);
int character_visibility_is_hidden(int first, int second);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_find_first_by_type,
   character_build_draw_list. */

#endif
