/* character/character_model_access: 0x001d0d40 to 0x001d0f00. The grouping is likely. */

#include "game/character/character_model_access.h"

typedef struct { int x[44]; } S1d0d40;

extern char *character_model_current_header;
extern short character_model_current_group_starts[];
extern short character_model_current_group_textures[];
extern int character_model_current_upload_channels[];
extern int character_model_current_transfer_ids[];
extern int character_model_current_textures[];

void character_model_set_current(S1d0d40 *a0, void *unused2) {
    extern S1d0d40 character_model_current;
    character_model_current = *a0;
}

 int character_model_get_texture(int i) { return character_model_current_textures[i]; }

/* Signature and global addresses provisional. */  unsigned char character_model_has_transparent_parts(void) { return *(unsigned char *)0x1ee2e00; }

char *character_model_get_channel_address(int i) {
    extern char character_model_current[]; return character_model_current + i*4 + 0x68; }

 int character_model_get_upload_channel(int i) { return character_model_current_upload_channels[i]; }

char *character_model_get_transfer_address(int i) {
    extern char character_model_current[]; return character_model_current + i*4 + 0x80; }

 int character_model_get_transfer_id(int i) { return character_model_current_transfer_ids[i]; }

/* Signature and global addresses provisional. */  int character_model_count_opaque_groups(void) { return *(int *)0x1ee2e08; }

 int character_model_get_group_start(int i) { return character_model_current_group_starts[i]; }

 int character_model_get_group_texture(int i) { return character_model_current_group_textures[i]; }

/* Signature and global addresses provisional. */  int character_model_count_transparent_groups(void) { return *(int *)0x1ee2e28; }

/* Global type and signature provisional. */ int character_model_count_opaque_parts(void) { return (*(int **)0x1ee2de8)[8]; }

/* Global type and signature provisional. */ int character_model_count_transparent_parts(void) { return (*(int **)0x1ee2de8)[10]; }

/* Global type and signature provisional. */ int character_model_get_cluster_count(void) { return (*(int **)0x1ee2de8)[19]; }

char *character_model_get_transparent_parts(void) { char *p = character_model_current_header; return p + *(int *)(p+44); }

char *character_model_get_opaque_parts(void) { char *p = character_model_current_header; return p + *(int *)(p+36); }

/* Global type and signature provisional. */ int character_model_uses_normal_morph(void) { return (*(int **)0x1ee2de0)[7]; }
