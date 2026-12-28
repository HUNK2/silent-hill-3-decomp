#ifndef SH3_GAME_MODEL_MODEL_INSTANCE_H
#define SH3_GAME_MODEL_MODEL_INSTANCE_H

/* Functions of game/model/model_instance.c. */
void model_instance_init(unsigned int sourceAddress, unsigned int destinationAddress);
int model_instance_get_matrices(int *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   model_instance_get_size,
   model_instance_get_cluster_weights. */

#endif
