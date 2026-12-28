/* player/player_mirror: 0x00198ae0 to 0x00198e30. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/player/player_mirror.h"
#include "game/effect/effect_requests.h"
#include "game/effect/special_weapon_effects.h"

/* Mirror actor layout, flag meanings and object pointers provisional. */

typedef struct {
    int unk[2],update_step,fields[5];
    Vector position,rotation,other[5],body_center;
} Actor;

extern int player_mirror_update_cutscene_alt;
extern int player_mirror_update_alt;
extern long long model_set_visible_parts(Actor *, int, int, int, int);
extern void character_set_mirrored(void *, int);
extern void character_set_update_callback(void*,void*);
extern void character_set_cutscene_callback(void*,void*);
extern unsigned event_flags_704;
extern Actor *player_character;
extern int player_room_number;
extern int player_room_number;
extern unsigned short player_mirror_axis;
extern unsigned short player_mirror_axis;
extern float player_mirror_plane_position;
extern float player_mirror_plane_position;
extern int player_visible_flashlight_part;
extern int player_visible_weapon_hand_part;
extern int player_visible_other_hand_part;
extern int player_visible_body_part;
extern unsigned char player_special_weapon_mode;
extern int player_mirror_was_faced_closely;

void player_mirror_init(int arg0)
{
    character_set_mirrored((void *)arg0, 1);
    player_mirror_was_faced_closely = 0;
}

void player_mirror_update_cutscene(void) {}

void player_mirror_update(Actor *a)
{
    switch(a->update_step) {
    case 0:
        player_mirror_init((int)a);
        ++a->update_step;
        break;
    case 1:
        if (player_room_number==205 && !((event_flags_704>>11)&1) && ((event_flags_704>>12)&1)
            && a->position.v[2]<1000.0f+player_mirror_plane_position
            && (a->rotation.v[1]>=2.8274333f || a->rotation.v[1]<=-2.8274333f))
            player_mirror_was_faced_closely=1;
        if (!player_mirror_is_stopped()){
            model_set_visible_parts(a, player_visible_body_part, player_visible_other_hand_part, player_visible_weapon_hand_part, player_visible_flashlight_part);
            switch(player_mirror_axis){
            case 1:
                a->position.v[0]=player_mirror_plane_position+(player_mirror_plane_position-player_character->position.v[0]);
                a->position.v[1]=player_character->position.v[1];
                a->position.v[2]=player_character->position.v[2];
                a->rotation.v[1]=-player_character->rotation.v[1];
                break;
            case 3:
                a->position.v[0]=player_character->position.v[0];
                a->position.v[1]=player_character->position.v[1];
                a->position.v[2]=player_mirror_plane_position+(player_mirror_plane_position-player_character->position.v[2]);
                if(player_character->rotation.v[1]>=0)
                    a->rotation.v[1]=3.14159265f-player_character->rotation.v[1];
                else a->rotation.v[1]=-3.14159265f-player_character->rotation.v[1];
                break;
            }
            sh3_copy_quad(&a->body_center, &a->position);
            a->body_center.v[1]+=-760.0f;
        } else ++a->update_step;
        break;
    case 2:
        effect_stop_mirrored_weapon_spray();
        ++a->update_step;
        break;
    case 3:
        break;
    }
}

/* Signature and global addresses provisional. */ int player_mirror_is_stopped(void) { return *(int *)0x1d87fc0; }

int player_mirror_is_finished(int *p) { return p[2]==3 ? 1 : 0; }

void player_mirror_install_handlers(void*p){character_set_update_callback(p,&player_mirror_update_alt);character_set_cutscene_callback(p,&player_mirror_update_cutscene_alt);}

void player_mirror_setup_plane(void) {
    special_weapon_stop_turning_quads();
    switch (player_room_number) {
    case 3:
        player_mirror_axis = 1;
        player_mirror_plane_position = -61000.0f;
        break;
    case 0xCD:
        player_mirror_axis = 3;
        player_mirror_plane_position = 61400.0f;
        break;
    default:
        player_mirror_axis = 0;
        return;
    }
    if (player_special_weapon_mode != 0) {
        special_weapon_start_turning_quads(player_mirror_plane_position, player_mirror_axis);
    }
}
