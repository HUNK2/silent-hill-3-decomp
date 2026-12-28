#ifndef SH3_GAME_CUTSCENE_DEMO_FILE_H
#define SH3_GAME_CUTSCENE_DEMO_FILE_H

/* Functions of game/cutscene/demo_file.c. */
void cutscene_file_clear_unread_word(void);
int cutscene_file_find_number(const char *path);
int cutscene_file_load_partition(int arg0);
void cutscene_file_clear_slots(void);
int cutscene_file_open(unsigned int a0, int unused2);
void cutscene_file_close(int arg0);
unsigned int demo_file_read(void *destination, unsigned int bytes, int index);
int cutscene_file_seek(int id, int offset, int mode);
int demo_file_is_read_done(int arg0);

#endif
