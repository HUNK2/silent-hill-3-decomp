#ifndef SH3_GAME_FILE_CDROM_DEVCTL_H
#define SH3_GAME_FILE_CDROM_DEVCTL_H

/* Functions of game/file/cdrom_devctl.c. */
int cdrom_devctl(int cmd, int *arg, void *out);
int cdrom_init(int a0);
int cdrom_set_media_mode(int a0);

#endif
