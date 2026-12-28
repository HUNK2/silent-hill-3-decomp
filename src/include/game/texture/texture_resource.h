#ifndef SH3_GAME_TEXTURE_TEXTURE_RESOURCE_H
#define SH3_GAME_TEXTURE_TEXTURE_RESOURCE_H

/* Functions of game/texture/texture_resource.c. */
void texture_resource_init_pool(void);
void texture_resource_reset(void);
void texture_resource_release(int arg0);
void texture_resource_close(int arg0);
__int128 texture_resource_get_entry(unsigned char *object0, int arg1);
void texture_resource_upload(unsigned char *object0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_resource_alloc,
   texture_resource_free_node,
   texture_resource_open,
   texture_resource_queue_waits,
   texture_resource_release_channels. */

#endif
