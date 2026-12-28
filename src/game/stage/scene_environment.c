/* stage/scene_environment: 0x001b3c50 to 0x001b4e20. The grouping is likely. */

#include "game/stage/scene_environment.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/input/player_input.h"
#include "game/lighting/background_light.h"
#include "game/main/global_flags.h"
#include "game/map/background_model.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"

typedef struct Header Header;

/* The table and entry format are provisional. */
typedef struct { unsigned int first, second; } WordPair;
typedef struct { WordPair pairs[8]; } Entry;
#define LAST_INDEX (*(short *)0x01E54592)
#define TABLE (*(Entry **)0x01E5455C)
#define LAST_INDEX_1b43f0 (*(short *)0x01E54594)
#define TABLE_1b43f0 (*(Entry **)0x01E54560)
#define LAST_INDEX_1b4460 (*(short *)0x01E54596)
#define TABLE_1b4460 (*(Entry **)0x01E54568)
#define LAST_INDEX_1b44d0 (*(short *)0x01E54598)
#define TABLE_1b44d0 (*(Entry **)0x01E54564)
/* Table record type and global names are provisional. */
typedef struct { int words[12]; } Entry_1b4580;
#define LAST_INDEX_1b4580 (*(short *)0x01E5458A)
#define TABLE_1b4580 (*(Entry_1b4580 **)0x01E5454C)
#define LAST_INDEX_1b45d0 (*(short *)0x01E5458C)
#define TABLE_1b45d0 (*(Entry_1b4580 **)0x01E54550)
#define LAST_INDEX_1b4620 (*(short *)0x01E5458E)
#define TABLE_1b4620 (*(Entry_1b4580 **)0x01E54558)
#define LAST_INDEX_1b4670 (*(short *)0x01E54590)
#define TABLE_1b4670 (*(Entry_1b4580 **)0x01E54554)
typedef struct { char data[32]; } S;
/* Inferred scene header, display settings and view limits. The block offset is relative to the header. */
struct Header {
    int id;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    int f3c;
    int f40;
    int f44;
    int f48;
    int f4c;
    int f50;
    int offset;
};
typedef struct { float v[4]; } Vec;
typedef struct { __int128 words[10]; } Settings;
typedef struct { Vec rows[3]; } Colors;
typedef struct { Settings settings; Colors colors; float a,b,nearClip,farClip,zoom,lower,upper; } View;
typedef struct { int room_id,fields[11]; } Info;

extern int debug_printf(int, ...);
extern void *memset(void *, int, int);
extern void sceVu0MulMatrix(float *,float *,float *);
extern int sceVu0CopyVector(void *, void *);
extern int sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(float *);
extern void scene_set_light_tables(Header *p);
extern void shadow_load_settings(Vec *);
extern Header scene_default_ded_file;
extern const float scene_zoom_step_per_frame;
extern unsigned char scene_no_noise_data_text[];
extern char scene_bad_ded_warning_text[];
extern unsigned char *scene_character_point_lights;
extern unsigned char *scene_world_point_lights;
extern unsigned char *scene_shadow_point_lights;
extern unsigned char *scene_simple_point_lights;
extern unsigned char *scene_character_spot_lights;
extern unsigned char *scene_world_spot_lights;
extern unsigned char *scene_shadow_spot_lights;
extern unsigned char *scene_simple_spot_lights;
extern float scene_zoom_scale_y;
extern short scene_zoom_frames_left;
extern short scene_zoom_was_pressed;
extern float scene_zoom_return_amount;
extern Info scene_light_info;
extern short scene_character_directional_count;
extern short scene_world_directional_count;
extern short scene_character_point_count;
extern short scene_world_point_count;
extern short scene_simple_point_count;
extern short scene_shadow_point_count;
extern short scene_character_spot_count;
extern short scene_world_spot_count;
extern short scene_simple_spot_count;
extern short scene_shadow_spot_count;
extern char scene_colored_map_ambient;
extern char scene_colored_map_light_scale;
extern char scene_map_vertex_color_scale;
extern char scene_fog_color;
extern char scene_background_color;
extern float scene_fog_offset;
extern float scene_fog_scale;
extern Colors scene_shadow_settings;
extern float scene_screen_scale_x;
extern float scene_screen_scale_y;
extern float scene_screen_width;
extern float scene_screen_height;
extern float scene_view_width;
extern float scene_view_height;
extern volatile float scene_screen_center_x;
extern volatile float scene_screen_center_y;
extern int scene_eye_position_w;
extern int scene_view_direction_w;
extern char scene_camera_rotation;
extern char scene_screen_matrix;
extern char scene_world_screen_matrix;
extern S *scene_world_directional_lights;
extern Header *scene_ded_file;

 void *scene_get_file_buffer(void) {
    extern char scene_ded_file_buffer; return &scene_ded_file_buffer; }

void scene_update_zoom(void)
{
    extern float scene_zoom;
    if (!player_is_view_button_held()) {
        scene_zoom_frames_left = 0;
        if (scene_zoom_was_pressed) {
            scene_zoom_was_pressed = 0;
            scene_zoom_return_amount = scene_zoom - 1.0f;
        } else {
            if (scene_zoom > 1.00001001358f) {
                float step = scene_zoom_return_amount / 15.0f;
                scene_zoom -= step;
                scene_zoom_scale_y -= step;
            } else {
                scene_zoom_return_amount = 0.0f;
            }
            scene_zoom_frames_left = 0;
            scene_zoom_was_pressed = 0;
        }
    } else if (global_flag_is_set(5)) {
        scene_zoom_was_pressed = 0;
        scene_zoom_scale_y = 1.0f;
        scene_zoom = 1.0f;
        scene_zoom_frames_left = 0;
    } else {
        if (player_input_take_button_press(9) && scene_zoom < 2.00099992752f &&
            scene_zoom_frames_left <= 0 && scene_zoom_was_pressed == 0) {
            scene_zoom_frames_left = 20;
            ++scene_zoom_was_pressed;
        }
        if (scene_zoom_frames_left > 0) {
            --scene_zoom_frames_left;
            { float scale = scene_zoom + scene_zoom_step_per_frame;
              float secondary = scene_zoom_scale_y + scene_zoom_step_per_frame;
              scene_zoom = scale;
              scene_zoom_scale_y = secondary; }
        }
    }
}

/* Signature and global addresses provisional. */ float scene_get_zoom(void) { return *(float *)0x1e54570; }

unsigned scene_get_noise_data(void)
{
    unsigned uVar1;

    if (((int)scene_ded_file) == 0) {
        debug_printf((int)scene_no_noise_data_text);
        uVar1 = 0;
    }
    else {
        uVar1 = (unsigned)*(unsigned char *)(((int)scene_ded_file) + 0x648);
    }
    return uVar1;
}

 int scene_get_eye_position(void *p) {
    extern char scene_eye_position; return sceVu0CopyVector(p, &scene_eye_position); }

void scene_set_eye_position(char *arg0)
{
    extern unsigned char scene_eye_position[];
    sceVu0CopyVector(scene_eye_position, (void *)arg0);
    scene_eye_position_w = 0;
}

 int scene_get_view_direction(void *p) {
    extern char scene_view_direction; return sceVu0CopyVector(p, &scene_view_direction); }

void scene_set_view_direction(char *arg0)
{
    extern unsigned char scene_view_direction[];
    sceVu0CopyVector(scene_view_direction, (void *)arg0);
    scene_view_direction_w = 0;
}

 int scene_get_camera_rotation(void *p) { return sceVu0CopyVector(p, &scene_camera_rotation); }

 int scene_set_camera_rotation(char *x) {
     return sceVu0CopyVector(&scene_camera_rotation, (void *)x); }

 int scene_set_ambient_color(char *x) {
    extern char scene_environment_settings;
     return sceVu0CopyVector(&scene_environment_settings, (void *)x); }

 int scene_get_ambient_color(void *p) {
    extern char scene_environment_settings; return sceVu0CopyVector(p, &scene_environment_settings); }

 int scene_set_colored_map_ambient(char *x) {
     return sceVu0CopyVector(&scene_colored_map_ambient, (void *)x); }

 int scene_get_colored_map_ambient(void *p) { return sceVu0CopyVector(p, &scene_colored_map_ambient); }

 int scene_get_colored_map_light_scale(void *p) { return sceVu0CopyVector(p, &scene_colored_map_light_scale); }

 int scene_set_map_vertex_color_scale(char *x) {
     return sceVu0CopyVector(&scene_map_vertex_color_scale, (void *)x); }

 int scene_get_map_vertex_color_scale(void *p) { return sceVu0CopyVector(p, &scene_map_vertex_color_scale); }

void scene_set_fog(float arg0,float arg1,float arg2,float arg3)
{
    extern float scene_fog_near;
    extern float scene_fog_far;
    extern float scene_fog_amount_min;
    extern float scene_fog_amount_max;
    scene_fog_near = arg0;
    scene_fog_far = arg1;
    scene_fog_amount_min = arg2;
    scene_fog_amount_max = arg3;
    scene_fog_offset = (arg1 * arg2 - arg0 * arg3) / (arg1 - arg0);
    scene_fog_scale = (arg1 * arg0 * (arg3 - arg2)) / (arg1 - arg0);
}

/* Signature and global addresses provisional. */ float scene_get_fog_near(void) { return *(float *)0x1e54604; }

/* Signature and global addresses provisional. */ float scene_get_fog_far(void) { return *(float *)0x1e54600; }

/* Signature and global addresses provisional. */ float scene_get_fog_amount_min(void) { return *(float *)0x1e54608; }

/* Signature and global addresses provisional. */ float scene_get_fog_amount_max(void) { return *(float *)0x1e5460c; }

/* Signature and global addresses provisional. */ float scene_get_fog_offset(void) { return *(float *)0x1e54630; }

/* Signature and global addresses provisional. */ float scene_get_fog_scale(void) { return *(float *)0x1e54634; }

 int scene_set_fog_color(char *x) {
     return sceVu0CopyVector(&scene_fog_color, (void *)x); }

 int scene_get_fog_color(void *p) { return sceVu0CopyVector(p, &scene_fog_color); }

void scene_update_fog_terms(void)
{
    extern volatile float scene_fog_far;
    extern volatile float scene_fog_near;
    extern volatile float scene_fog_amount_min;
    extern volatile float scene_fog_amount_max;
    float d, a, width, b, c;
    float product;
    b = scene_fog_near;
    a = scene_fog_far;
    c = scene_fog_amount_min;
    width = a - b;
    d = scene_fog_amount_max;
    product = a * b;
    b = a * c - b * d;
    d -= c;
    d = product * d;
    a = b / width;
    scene_fog_offset = a;
    scene_fog_scale = d / width;
}

 int scene_set_background_color(char *x) {
     return sceVu0CopyVector(&scene_background_color, (void *)x); }

 int scene_get_background_color(void *p) { return sceVu0CopyVector(p, &scene_background_color); }

/* Signature and global addresses provisional. */ void scene_set_screen_distance(float x) { *(float *)0x1e546a0 = x; }

/* Signature and global addresses provisional. */ float scene_get_screen_distance(void) { return *(float *)0x1e546a0; }

/* Signature and global addresses provisional. */ float scene_get_far_distance(void) { return *(float *)0x1e54688; }

/* Signature and global addresses provisional. */ void scene_set_near_distance(float x) { *(float *)0x1e5468c = x; }

/* Signature and global addresses provisional. */ float scene_get_near_distance(void) { return *(float *)0x1e5468c; }

/* Signature and global addresses provisional. */ float scene_get_view_width(void) { return *(float *)0x1e546ac; }

/* Signature and global addresses provisional. */ float scene_get_view_height(void) { return *(float *)0x1e546b0; }

/* Signature and global addresses provisional. */ void scene_set_screen_scale_x(float x) { *(float *)0x1e54680 = x; }

float scene_get_screen_scale_x(void) {
    extern float scene_zoom; if (global_flag_is_set(2)) return scene_screen_scale_x; return scene_screen_scale_x*scene_zoom; }

/* Signature and global addresses provisional. */ void scene_set_screen_scale_y(float x) { *(float *)0x1e54684 = x; }

float scene_get_screen_scale_y(void) { if (global_flag_is_set(2)) return scene_screen_scale_y; return scene_screen_scale_y*scene_zoom_scale_y; }

/* Signature and global addresses provisional. */ float scene_get_depth_max(void) { return *(float *)0x1e54694; }

/* Signature and global addresses provisional. */ float scene_get_depth_min(void) { return *(float *)0x1e54690; }

/* Signature and global addresses provisional. */ void scene_set_screen_center_x(float x) { *(float *)0x1e546b4 = x; }

/* Signature and global addresses provisional. */ float scene_get_screen_center_x(void) { return *(float *)0x1e546b4; }

/* Signature and global addresses provisional. */ void scene_set_screen_center_y(float x) { *(float *)0x1e546b8 = x; }

/* Signature and global addresses provisional. */ float scene_get_screen_center_y(void) { return *(float *)0x1e546b8; }

/* Signature and global addresses provisional. */ void scene_set_screen_width(float x) { *(float *)0x1e54698 = x; }

/* Signature and global addresses provisional. */ float scene_get_screen_width(void) { return *(float *)0x1e54698; }

/* Signature and global addresses provisional. */ void scene_set_screen_height(float x) { *(float *)0x1e5469c = x; }

/* Signature and global addresses provisional. */ float scene_get_screen_height(void) { return *(float *)0x1e5469c; }

 int scene_copy_eye_position(void *p) {
    extern char scene_eye_position; return sceVu0CopyVector(p, &scene_eye_position); }

 int scene_set_view_matrix(int x) {
    extern char scene_view_matrix;
     return sceVu0CopyMatrix(&scene_view_matrix, (void *)x); }

 int scene_get_view_matrix(void *p) {
    extern char scene_view_matrix; return sceVu0CopyMatrix(p, &scene_view_matrix); }

 int scene_set_screen_matrix(int x) {
     return sceVu0CopyMatrix(&scene_screen_matrix, (void *)x); }

 int scene_get_screen_matrix(void *p) { return sceVu0CopyMatrix(p, &scene_screen_matrix); }

 int scene_set_world_screen_matrix(int x) {
     return sceVu0CopyMatrix(&scene_world_screen_matrix, (void *)x); }

 int scene_get_world_screen_matrix(void *p) { return sceVu0CopyMatrix(p, &scene_world_screen_matrix); }

 int scene_get_clip_screen_matrix(void *p) {
    extern char scene_clip_screen_matrix; return sceVu0CopyMatrix(p, &scene_clip_screen_matrix); }

 int scene_get_view_clip_matrix(void *p) {
    extern char scene_view_clip_matrix; return sceVu0CopyMatrix(p, &scene_view_clip_matrix); }

 int scene_get_world_clip_matrix(void *p) {
    extern char scene_world_clip_matrix; return sceVu0CopyMatrix(p, &scene_world_clip_matrix); }

/* Signature and global addresses provisional. */ short scene_get_char_spot_count(void) { return *(short *)0x1e54592; }

/* Signature and global addresses provisional. */ short scene_get_world_spot_count(void) { return *(short *)0x1e54594; }

/* Signature and global addresses provisional. */ short scene_get_simple_spot_count(void) { return *(short *)0x1e54596; }

/* Signature and global addresses provisional. */ short scene_get_shadow_spot_count(void) { return *(short *)0x1e54598; }

int scene_get_char_spot_light(Entry *out, int index)
{
    Entry *table;
    int result;
    if (index > LAST_INDEX || (table = TABLE) == 0)
        result = 0;
    else {
        *out = table[index];
        result = 1;
    }
    return result;
}

int scene_get_world_spot_light(Entry *out, int index)
{
    Entry *table;
    int result;
    if (index > LAST_INDEX_1b43f0 || (table = TABLE_1b43f0) == 0)
        result = 0;
    else {
        *out = table[index];
        result = 1;
    }
    return result;
}

int scene_get_simple_spot_light(Entry *out, int index)
{
    Entry *table;
    int result;
    if (index > LAST_INDEX_1b4460 || (table = TABLE_1b4460) == 0)
        result = 0;
    else {
        *out = table[index];
        result = 1;
    }
    return result;
}

int scene_get_shadow_spot_light(Entry *out, int index)
{
    Entry *table;
    int result;
    if (index > LAST_INDEX_1b44d0 || (table = TABLE_1b44d0) == 0)
        result = 0;
    else {
        *out = table[index];
        result = 1;
    }
    return result;
}

/* Signature and global addresses provisional. */ short scene_get_char_point_count(void) { return *(short *)0x1e5458a; }

/* Signature and global addresses provisional. */ short scene_get_world_point_count(void) { return *(short *)0x1e5458c; }

/* Signature and global addresses provisional. */ short scene_get_simple_point_count(void) { return *(short *)0x1e5458e; }

/* Signature and global addresses provisional. */ short scene_get_shadow_point_count(void) { return *(short *)0x1e54590; }

Entry_1b4580 *scene_get_char_point_light(int index)
{
    Entry_1b4580 *entry;
    if (index <= LAST_INDEX_1b4580) {
        entry = TABLE_1b4580;
        if (entry != 0)
            goto found;
    }
    entry = 0;
    goto done;
found:
    entry += index;
done:
    return entry;
}

Entry_1b4580 *scene_get_world_point_light(int index)
{
    Entry_1b4580 *entry;
    if (index <= LAST_INDEX_1b45d0) {
        entry = TABLE_1b45d0;
        if (entry != 0)
            goto found;
    }
    entry = 0;
    goto done;
found:
    entry += index;
done:
    return entry;
}

Entry_1b4580 *scene_get_simple_point_light(int index)
{
    Entry_1b4580 *entry;
    if (index <= LAST_INDEX_1b4620) {
        entry = TABLE_1b4620;
        if (entry != 0)
            goto found;
    }
    entry = 0;
    goto done;
found:
    entry += index;
done:
    return entry;
}

Entry_1b4580 *scene_get_shadow_point_light(int index)
{
    Entry_1b4580 *entry;
    if (index <= LAST_INDEX_1b4670) {
        entry = TABLE_1b4670;
        if (entry != 0)
            goto found;
    }
    entry = 0;
    goto done;
found:
    entry += index;
done:
    return entry;
}

/* Signature and global addresses provisional. */ short scene_get_char_directional_count(void) { return *(short *)0x1e54584; }

/* Signature and global addresses provisional. */ short scene_get_world_directional_count(void) { return *(short *)0x1e54586; }

S *scene_get_char_directional_light(int i) {
    extern S *scene_light_tables; if (i>scene_character_directional_count || !scene_light_tables) return 0; return &scene_light_tables[i]; }

S *scene_get_world_directional_light(int i) {
     if (i>scene_world_directional_count || !scene_world_directional_lights) return 0; return &scene_world_directional_lights[i]; }

void scene_set_light_tables(Header *p) {
    extern unsigned char *scene_light_tables;
    unsigned char *base = (unsigned char *)p;
    if (p->f04) { scene_light_tables = base + p->f08; scene_character_directional_count = p->f04; } else { scene_light_tables = 0; }
    if (p->f0c) { scene_world_directional_lights = (S *)(base + p->f10); scene_world_directional_count = p->f0c; } else { scene_world_directional_lights = (S *)(0); }
    if (p->f24) { scene_character_point_lights = base + p->f28; scene_character_point_count = p->f24; } else { scene_character_point_lights = 0; }
    if (p->f2c) { scene_world_point_lights = base + p->f30; scene_world_point_count = p->f2c; } else { scene_world_point_lights = 0; }
    if (p->f34) { scene_shadow_point_lights = base + p->f38; scene_shadow_point_count = p->f34; } else { scene_shadow_point_lights = 0; }
    if (p->f14) { scene_simple_point_lights = base + p->f18; scene_simple_point_count = p->f14; } else { scene_simple_point_lights = 0; }
    if (p->f3c) { scene_character_spot_lights = base + p->f40; scene_character_spot_count = p->f3c; } else { scene_character_spot_lights = 0; }
    if (p->f44) { scene_world_spot_lights = base + p->f48; scene_world_spot_count = p->f44; } else { scene_world_spot_lights = 0; }
    if (p->f4c) { scene_shadow_spot_lights = base + p->f50; scene_shadow_spot_count = p->f4c; } else { scene_shadow_spot_lights = 0; }
    if (p->f1c) { scene_simple_spot_lights = base + p->f20; scene_simple_spot_count = p->f1c; } else { scene_simple_spot_lights = 0; }
}

void scene_clear_file_id(void) {
    extern int scene_ded_file_buffer; scene_ded_file_buffer = -3; }

void scene_init_view(void)
{
    extern float scene_zoom[4];
    int iVar1;

    iVar1 = global_flag_is_set(0x10);
    if (iVar1 == 0) {
        scene_set_screen_scale_x(0.88f);
        scene_set_screen_scale_y(1.0f);
    }
    else {
        scene_set_screen_scale_x(0.88f);
        scene_set_screen_scale_y(1.15f);
    }
    scene_set_screen_center_x(2048.0f);
    scene_set_screen_center_y(2048.0f);
    iVar1 = global_flag_is_set(0x14);
    if (iVar1 != 0) {
        scene_set_screen_distance(448.0f);
    }
    memset(scene_zoom,0,sizeof scene_zoom);
    scene_zoom[1] = 1.0f;
    scene_zoom[0] = 1.0f;
}

void scene_load_settings(int unused1, int unused2, int unused3)
{
    extern char scene_ded_file_buffer[];
    extern float scene_zoom;
    extern float scene_far_distance;
    extern float scene_near_distance;
    extern float scene_depth_min;
    extern float scene_depth_max;
    extern float scene_screen_distance;
    extern Settings scene_environment_settings;
    extern char scene_light_tables[];
    extern void debug_printf(char *,...);
    int id,i;
    Header *header;
    View *v;
    if(!global_flag_is_set(16)){
        scene_set_screen_scale_x(0.88f);
        scene_set_screen_scale_y(1.0f);
    } else {
        scene_set_screen_scale_x(0.88f);
        scene_set_screen_scale_y(1.15f);
    }
    scene_set_screen_distance(448.0f);
    scene_set_screen_center_x(2048.0f);
    scene_set_screen_center_y(2048.0f);
    scene_zoom_was_pressed=0;
    scene_zoom_scale_y=1.0f;
    scene_zoom=1.0f;
    id=map_get_room_cell();
    id|=(unsigned)map_get_area()<<16;
    memset(scene_light_tables,0,44);
    if(*(int *)scene_ded_file_buffer==-3) header=&scene_default_ded_file;
    else {
        header=(Header *)scene_ded_file_buffer;
        if(id!=header->id) debug_printf(scene_bad_ded_warning_text);
    }
    scene_ded_file=header;
    v=(View *)((char *)header+header->offset);
    memset(&scene_light_info,0,48);
    scene_light_info.room_id=header->id;
    scene_environment_settings=v->settings;
    scene_shadow_settings=v->colors;
    scene_far_distance=v->a;
    scene_near_distance=v->b;
    scene_depth_min=v->nearClip;
    scene_depth_max=v->farClip;
    scene_screen_distance=v->zoom;
    scene_view_width=v->lower;
    scene_view_height=v->upper;
    shadow_load_settings(scene_shadow_settings.rows);
    scene_screen_width=512.0f;
    if(!global_flag_is_set(16)) scene_screen_height=448.0f;
    else scene_screen_height=512.0f;
    if(scene_depth_max<1.0f) scene_depth_max=131072.0f;
    if(scene_depth_min<1.0f) scene_depth_min=1.0f;
    if(scene_view_height<1.0f) scene_view_height=scene_view_width;
    if(scene_depth_min<1.0f) scene_depth_min=2.0f;
    if(scene_depth_max<1.0f) scene_depth_max=131072.0f;
    scene_update_fog_terms();
    scene_set_light_tables(header);
    screen_tile_set_strength(0);
    if(header==&scene_default_ded_file){
        if(!background_get_room_key() && (id>>16)==12) environment_set_town();
        else environment_set_default();
    }
}

void scene_update_projection(void)
{
    extern volatile float scene_far_distance;
    extern volatile float scene_near_distance;
    extern volatile float scene_screen_distance;
    extern volatile float scene_depth_max;
    extern volatile float scene_depth_min;
    extern float scene_zoom;
    extern float scene_world_clip_matrix[];
    extern float scene_view_matrix[];
    extern float scene_view_clip_matrix[];
    extern float scene_clip_screen_matrix[];
    float projection[16], screen[16];
    float x, y, far, near, distance, zmin, zmax, sx, sy, cx, cy;
    float width, height;
    far = scene_far_distance;
    near = scene_near_distance;
    distance = scene_screen_distance;
    zmin = scene_depth_max;
    zmax = scene_depth_min;
    cx = scene_screen_center_x;
    cy = scene_screen_center_y;
    width = scene_view_width;
    height = scene_view_height;
    x = near * width / distance;
    y = near * height / distance;
    sx = scene_screen_scale_x * scene_zoom;
    sy = scene_screen_scale_y * scene_zoom_scale_y;
    x /= sx;
    y /= sy;
    sceVu0UnitMatrix(projection);
    projection[0] = 2.0f * near / (x + x);
    projection[5] = 2.0f * near / (y + y);
    projection[10] = (far + near) / (far - near);
    projection[14] = -2.0f * (far * near) / (far - near);
    projection[11] = 1.0f;
    projection[15] = 0.0f;
    sceVu0MulMatrix(scene_world_clip_matrix, projection, scene_view_matrix);
    sceVu0CopyMatrix(scene_view_clip_matrix, projection);
    sceVu0UnitMatrix(screen);
    screen[0] = x * (distance * sx) / near;
    screen[5] = y * (distance * sy) / near;
    screen[10] = (-zmin + zmax) / 2.0f;
    screen[12] = cx;
    screen[13] = cy;
    screen[14] = (zmin + zmax) / 2.0f;
    screen[15] = 1.0f;
    sceVu0CopyMatrix(scene_clip_screen_matrix, screen);
}
