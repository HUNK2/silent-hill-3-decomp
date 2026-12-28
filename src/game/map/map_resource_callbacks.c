/* map/map_resource_callbacks: 0x0027ad20 to 0x0027b430. The grouping is well supported. */

#include "game/map/map_resource_callbacks.h"
#include "game/collision/collision_map.h"
#include "game/effect/light_sprite_resource.h"
#include "game/map/background_model.h"
#include "game/map/map_file_loader.h"
#include "game/memory/block_copy.h"
#include "game/memory/work_buffers.h"
#include "game/stage/scene_environment.h"

extern int debug_printf(const char *, ...);
extern void background_texture_load_global(void *);
extern void background_texture_load_transparent(void *);
extern void camera_fill_data_defaults(void *);
extern void camera_set_data(void *);
static void map_resource_kind_hook_empty(void);
extern int map_resource_update_table(void *, int, void *);
extern unsigned char map_resource_map_table[];
extern unsigned char map_resource_kg2_table[];
extern unsigned char map_resource_lv_table[];
extern unsigned char map_resource_cld_table[];
extern unsigned char map_resource_cam_table[];
extern unsigned char map_resource_common_table[];
extern const char map_resource_kg2_empty_message_text[];
extern unsigned char map_resource_camera_list[];
extern unsigned char map_resource_camera_slots[];

/* Signature provisional. */ static void map_resource_kind_hook_empty(void) {  }

int map_resource_apply_map(int a, int b, int value)
{
    int clear = 0;
    if (!a && !b) clear = 1;
    background_load_map((void *)value, !clear, a);
    return 1;
}

int map_resource_load_map(int kind, int value, int option)
{
    switch (kind) {
    case 0: map_resource_kind_hook_empty(); break;
    case 1: map_resource_kind_hook_empty(); break;
    case 2: map_resource_kind_hook_empty(); break;
    case 3: map_resource_kind_hook_empty(); break;
    }
    return map_resource_apply_map(kind, value, option);
}

int map_resource_unload_map(int kind, int value)
{
    switch (kind) {
    case 0: map_resource_kind_hook_empty(); break;
    case 1: map_resource_kind_hook_empty(); break;
    case 2: map_resource_kind_hook_empty(); break;
    case 3: map_resource_kind_hook_empty(); break;
    }
    return map_resource_apply_map(kind, value, 0);
}

unsigned map_resource_load_kg2(int arg0,int arg1,int arg2,int arg3)
{
    if ((unsigned)(0 < arg3) != 0) {
        map_kg2_set_loaded(arg0);
        map_kg2_set_data(arg0, arg2);
    }
    else {
        debug_printf(map_resource_kg2_empty_message_text);
    }
    return (unsigned)(0 < arg3);
}

 int map_resource_unload_kg2(int x) { map_kg2_clear_loaded(x); return 0x1; }

int map_resource_load_lv(int arg0, int arg1, int arg2)
{
    map_lv_set_loaded(arg0);
    map_lv_set_data(arg0, arg2);
    return 1;
}

 int map_resource_unload_lv(int x) { map_lv_clear_loaded(x); return 0x1; }

int map_resource_load_cld(int arg0, int arg1, int arg2)
{
    collision_map_set_data(arg2, arg0);
    return 1;
}

int map_resource_unload_cld(int arg0)
{
    collision_map_set_data(0, arg0);
    return 1;
}

int map_resource_load_uni(int arg0,int arg1,int arg2)
{
    if (arg0 == 0) {
        light_sprite_set_base_resource(arg2);
    }
    else {
        light_sprite_set_override_resource(arg2);
    }
    return 1;
}

int map_resource_unload_uni(int arg0)
{
    if (arg0 == 0) {
        light_sprite_set_base_resource(0);
    }
    else {
        light_sprite_set_override_resource(0);
    }
    return 1;
}

int map_resource_build_cam_list(void)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    iVar1 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar4 = 0;
    do {
        if (*(int *)(map_resource_camera_slots + iVar3) != 0) {
            iVar1 = iVar1 + 1;
            *(int *)(map_resource_camera_list + iVar4) = *(int *)(map_resource_camera_slots + iVar3);
            iVar4 = iVar4 + 4;
        }
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 4;
    } while (iVar2 < 6);
    *(int *)(map_resource_camera_list + iVar1 * 4) = 0;
    return 1;
}

int map_resource_apply_cam_list(void)
{
    map_resource_build_cam_list();
    camera_set_data(map_resource_camera_list);
    return 1;
}

int map_resource_load_cam(int arg0,int arg1,int arg2)
{
    *(int *)(map_resource_camera_slots + arg0 * 4) = (int)arg2;
    if (arg2 != 0) {
        camera_fill_data_defaults((void *)arg2);
    }
    map_resource_build_cam_list();
    return 1;
}

void map_resource_unload_cam(int arg0, int arg1)
{
    map_resource_load_cam(arg0, arg1, 0);
}

int FUN_0027b150(int a, int b, int handle, int d)
{
    background_texture_load_global((void *)handle);
    return 1;
}
int map_resource_unload_global_tex(int a, int b, int handle, int d)
{
    return FUN_0027b150(a, b, 0, d);
}

int FUN_0027b180(int a, int b, int handle, int d)
{
    background_texture_load_transparent((void *)handle);
    return 1;
}
int map_resource_unload_trans_tex(int a, int b, int handle, int d)
{
    return FUN_0027b180(a, b, 0, d);
}

int map_resource_load_ded(int arg0,int arg1,int arg2,int arg3)
{
    int uVar1;

    uVar1 = (int)scene_get_file_buffer();
    memory_copy_block((void *)uVar1, (void *)arg2, arg3);
    scene_load_settings(uVar1, 0, 0);
    return 1;
}

int map_resource_unload_ded(void) { return 0x1; }

int map_resource_update_common(int arg0)
{
    return map_resource_update_table(map_resource_common_table, 0x64, (void *)arg0);
}

int map_resource_update_map(int arg0)
{
    return map_resource_update_table(map_resource_map_table, 0x64, (void *)arg0);
}

int map_resource_update_kg2(int arg0)
{
    return map_resource_update_table(map_resource_kg2_table, 0x64, (void *)arg0);
}

int map_resource_update_lv(int arg0)
{
    return map_resource_update_table(map_resource_lv_table, 0x64, (void *)arg0);
}

int map_resource_update_cld(int arg0)
{
    return map_resource_update_table(map_resource_cld_table, 0x64, (void *)arg0);
}

int map_resource_update_cam(int arg0)
{
    return map_resource_update_table(map_resource_cam_table, 0x64, (void *)arg0);
}

int map_resource_update_all(int level)
{
    int ok;
    if (level < 0) level = 0;
    if (level > 2) level = 2;
    ok = 1;
    if (!map_resource_update_common(level < 1) && level >= 1) ok = 0;
    if (!map_resource_update_map(level < 2) && level >= 2) ok = 0;
    if (!map_resource_update_kg2(level < 2) && level >= 2) ok = 0;
    if (!map_resource_update_lv(level < 2) && level >= 2) ok = 0;
    if (!map_resource_update_cld(level < 2) && level >= 2) ok = 0;
    if (!map_resource_update_cam(level < 2) && level >= 2) ok = 0;
    return ok;
}

int map_load_step(int arg0, int arg1)
{
    map_file_update(0, arg1);
    return map_resource_update_all(arg0);
}

void map_resource_release_all(void)
{
    map_resource_clear_addresses();
    map_resource_update_all(0);
}
