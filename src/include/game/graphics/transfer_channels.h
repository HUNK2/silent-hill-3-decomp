#ifndef SH3_GAME_GRAPHICS_TRANSFER_CHANNELS_H
#define SH3_GAME_GRAPHICS_TRANSFER_CHANNELS_H

/* Functions of game/graphics/transfer_channels.c. */
int transfer_channel_lock_command(int arg0);
int transfer_channel_unlock_command(int arg0);
int transfer_channel_send_if_new(int index, int mode, int argument);
int transfer_channel_init(void);
int transfer_channel_queue_lock(unsigned arg);
int transfer_channel_queue_unlock(unsigned arg);
int transfer_channel_upload(int index, void *mode, void *argument);

#endif
