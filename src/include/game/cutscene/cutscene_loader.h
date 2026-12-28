#ifndef SH3_GAME_CUTSCENE_CUTSCENE_LOADER_H
#define SH3_GAME_CUTSCENE_CUTSCENE_LOADER_H

/* Functions of game/cutscene/cutscene_loader.c. */
void cutscene_loader_init(void);
void cutscene_loader_release(void);
void cutscene_loader_open(int arg0);
void cutscene_loader_close(void);
void cutscene_loader_read_header(void);
int cutscene_loader_update(void);

#endif
