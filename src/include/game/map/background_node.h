#ifndef SH3_GAME_MAP_BACKGROUND_NODE_H
#define SH3_GAME_MAP_BACKGROUND_NODE_H

/* Functions of game/map/background_node.c. */
void background_node_init_pool(void);
char *background_node_get_matrix_tag(char *p);
char *background_node_get_light_tag(char *p);
void *background_node_find_by_type(int arg0, int arg1);
void background_node_apply_matrix(unsigned char *object0);
void background_node_clear_updated(int *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_node_alloc,
   background_node_create,
   background_node_write_call,
   background_node_find_packet,
   background_node_find,
   background_node_update_all,
   background_node_free,
   background_node_free_list. */

#endif
