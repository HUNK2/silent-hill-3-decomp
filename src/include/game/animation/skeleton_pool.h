#ifndef SH3_GAME_ANIMATION_SKELETON_POOL_H
#define SH3_GAME_ANIMATION_SKELETON_POOL_H

#include "vector.h"

/* Functions of game/animation/skeleton_pool.c. */
void skeleton_pool_init(void);
void skeleton_pool_reserve(char *x);
void skeleton_pool_unreserve(unsigned int x);
void skeleton_get_basis_matrix(Matrix *matrix);
int skeleton_pool_get_free_count(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   skeleton_pool_free,
   skeleton_pool_alloc,
   skeleton_set_rest_pose. */

#endif
