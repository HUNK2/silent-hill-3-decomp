#ifndef SH3_GAME_TEXTURE_TEXTURE_UPLOAD_H
#define SH3_GAME_TEXTURE_TEXTURE_UPLOAD_H

/* Functions of game/texture/texture_upload.c. */
void texture_pool_init(void);
void *texture_clone(unsigned char *object0, char *arg1);
void texture_set_pixels(int *p, int x);
void texture_set_palette(int *p, int x);
void texture_restore_pixels(unsigned char *object0);
void texture_restore_palette(int *p);
int texture_upload(void *context, int option, int *result, int *slot);
int transfer_channel_queue_packet(void *arg, volatile int index, unsigned value);
int texture_queue_empty_upload(unsigned index, unsigned step);
void texture_reserve_slots(void);
void texture_release_slots(void);
int texture_choose_slot(int arg0);
void texture_slot_cache_init(void);
int texture_slot_cache_choose(int requestedKey, int count);
void texture_slot_cache_reset(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_create,
   texture_pool_take,
   texture_free,
   texture_build_packets,
   texture_get_register_entry,
   texture_get_texture_function. */

#endif
