#ifndef SH3_GAME_LIGHTING_MAP_SHADOW_H
#define SH3_GAME_LIGHTING_MAP_SHADOW_H

/* Functions of game/lighting/map_shadow.c. */
void map_shadow_init(void);
void map_shadow_reset(void);
int map_shadow_build(void);
void map_shadow_update(void);
void map_shadow_calc_packet_sizes(int dummy, char *a1);
int map_shadow_claim_part_table(short arg0);
int map_shadow_move_part(short id, short key, short value);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   map_shadow_add,
   map_shadow_init_object,
   map_shadow_build_part_packets,
   map_shadow_build_call_chain,
   map_shadow_update_object. */

#endif
