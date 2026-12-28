#ifndef SH3_GAME_TEXTURE_CHARACTER_TEXTURE_REQUESTS_H
#define SH3_GAME_TEXTURE_CHARACTER_TEXTURE_REQUESTS_H

/* Functions of game/texture/character_texture_requests.c. */
void character_texture_request_set(unsigned short id, unsigned char state, char *ix);
void character_texture_request_reset(short code, unsigned char flags);
void character_texture_apply_requests(void);

#endif
