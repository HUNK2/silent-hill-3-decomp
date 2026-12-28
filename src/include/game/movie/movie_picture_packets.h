#ifndef SH3_GAME_MOVIE_MOVIE_PICTURE_PACKETS_H
#define SH3_GAME_MOVIE_MOVIE_PICTURE_PACKETS_H

/* Functions of game/movie/movie_picture_packets.c. */
void movie_picture_init_chain_table(unsigned char *object0);
void movie_picture_patch_chain(unsigned(*table)[2], int row, int column, unsigned first, unsigned second);
void movie_picture_build_two_line_edges(void *out, void *input, int width, int height);
void movie_picture_build_one_line_edges(void *out, void *input, int width, int height);
void movie_picture_build_packet(char *arg0, int arg1, char *arg2, int arg3, int arg4);
int movie_packet_add_image_ref(char *a, char *b, unsigned c, unsigned d, unsigned e, unsigned f);
void movie_picture_set_write_mask(char *arg0, int arg1, int arg2);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_picture_make_gif_tag. */

#endif
