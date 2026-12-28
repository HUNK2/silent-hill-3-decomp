#ifndef SH3_GAME_MAP_MAP_RESOURCE_CALLBACKS_H
#define SH3_GAME_MAP_MAP_RESOURCE_CALLBACKS_H

/* Functions of game/map/map_resource_callbacks.c. */
int map_resource_apply_map(int a, int b, int value);
int map_resource_load_map(int kind, int value, int option);
int map_resource_unload_map(int kind, int value);
unsigned map_resource_load_kg2(int arg0, int arg1, int arg2, int arg3);
int map_resource_unload_kg2(int x);
int map_resource_load_lv(int arg0, int arg1, int arg2);
int map_resource_unload_lv(int x);
int map_resource_load_cld(int arg0, int arg1, int arg2);
int map_resource_unload_cld(int arg0);
int map_resource_load_uni(int arg0, int arg1, int arg2);
int map_resource_unload_uni(int arg0);
int map_resource_build_cam_list(void);
int map_resource_apply_cam_list(void);
int map_resource_load_cam(int arg0, int arg1, int arg2);
void map_resource_unload_cam(int arg0, int arg1);
int FUN_0027b150(int a, int b, int handle, int d);
int map_resource_unload_global_tex(int a, int b, int handle, int d);
int FUN_0027b180(int a, int b, int handle, int d);
int map_resource_unload_trans_tex(int a, int b, int handle, int d);
int map_resource_load_ded(int arg0, int arg1, int arg2, int arg3);
int map_resource_unload_ded(void);
int map_resource_update_common(int arg0);
int map_resource_update_map(int arg0);
int map_resource_update_kg2(int arg0);
int map_resource_update_lv(int arg0);
int map_resource_update_cld(int arg0);
int map_resource_update_cam(int arg0);
int map_resource_update_all(int level);
int map_load_step(int arg0, int arg1);
void map_resource_release_all(void);

#endif
