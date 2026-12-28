#ifndef SH3_GAME_TEXTURE_TEXTURE_RELOAD_QUEUE_H
#define SH3_GAME_TEXTURE_TEXTURE_RELOAD_QUEUE_H

/* Functions of game/texture/texture_reload_queue.c. */
void texture_reload_set_table(int x, int y);
void texture_reload_queue_init(void);
void texture_reload_queue_set(const int *indices, unsigned count);
void texture_reload_upload(void);
void texture_reload_release(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_reload_get_entry. */

#endif
