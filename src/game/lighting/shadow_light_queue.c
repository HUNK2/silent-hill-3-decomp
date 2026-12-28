/* lighting/shadow_light_queue: 0x001c5f10 to 0x001c63b0. The grouping is likely. */

#include "vector.h"
#include "game/lighting/shadow_light_queue.h"
#include "game/character/current_character.h"
#include "game/lighting/character_lights.h"
#include "game/lighting/flashlight.h"

typedef struct Node {
    struct Node *next;
    int state, count;
    char reserved[52];
} Node;
typedef struct {
    int unknown;
    int first_entry;
    Node *volatile first_free;
    int reserved;
    Node entries[20];
} Pool;
typedef struct Node_1c6060 {
    struct Node_1c6060 *next;
    int f4;
    int f8;
    int padC;
    float v1[4];
    float v2[4];
    float v3[4];
} Node_1c6060;
typedef struct {
    int f0;
    char pad4[0x1C];
    float v3[4];
    float v1[4];
    float v2[4];
} Src;

typedef struct Node_1c6120 {
    struct Node_1c6120 *next;
    int val;
    int id;
    int padC;
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
} Node_1c6120;

extern void sceVu0CopyVector(void *, void *);
extern int shadow_rules_is_merged_mode(void);
extern int shadow_add_caster(void *, void *, int, Vec4 *, Vec4 *, Vec4 *, int);
extern unsigned char *character_lights_get_shadow_caster(int);
extern void *current_character_get(void);
extern int current_character_get_kind(void);
extern short shadow_light_queue_caster_types[];
extern float shadow_light_queue_flagged_height_offset;
extern int D_01ed10d8;
extern int shadow_light_queue_override_light_alt;
extern void *shadow_light_queue_override_light;
extern Pool shadow_light_queue;
extern Node_1c6060 *shadow_light_queue_first_entry;
extern Node_1c6060 *shadow_light_queue_first_free;

void shadow_light_queue_clear_override(void) { shadow_light_queue_override_light_alt=0; D_01ed10d8=0; }

void shadow_light_queue_set_override(void *light) { shadow_light_queue_override_light = light; }

static inline Node *attach_free_node(Node *node, Node *next)
{
    node->state = 0;
    node->count = 0;
    node->next = next;
    return next;
}
void shadow_light_queue_reset(void)
{
    Node *node;
    int i;

    shadow_light_queue.first_entry = 0;
    shadow_light_queue.first_free = &shadow_light_queue.entries[0];
    node = shadow_light_queue.first_free;
    for (i = 1; i < 20; ++i) {
        node = attach_free_node(node, &shadow_light_queue.entries[i]);
    }
    shadow_light_queue.entries[19].next = 0;
}

void shadow_light_queue_push(char *sourceAddress, int param, int unused3) {
    Src *src = (Src *)sourceAddress;
    Node_1c6060 *cur;
    Node_1c6060 *n;

    n = shadow_light_queue_first_free;
    if (n == 0) {
        return;
    }
    shadow_light_queue_first_free = n->next;
    cur = shadow_light_queue_first_entry;
    if (cur != 0) {
        while (cur->next != 0) {
            cur = cur->next;
        }
        cur->next = n;
    } else {
        shadow_light_queue_first_entry = n;
    }
    n->next = 0;
    sceVu0CopyVector(n->v1, src->v1);
    sceVu0CopyVector(n->v2, src->v2);
    sceVu0CopyVector(n->v3, src->v3);
    n->f4 = src->f0;
    n->f8 = param;
}

int shadow_light_queue_take(Vec4 *v0, Vec4 *v1, Vec4 *v2, int id) {
    Node_1c6120 *n;

    n = (Node_1c6120 *)((unsigned int)shadow_light_queue_first_entry);
    if (n == 0) {
        return 0;
    }
    for (; n != 0; n = n->next) {
        if (n->id == id) {
            int ret = n->val;
            sceVu0CopyVector(v0, &n->v0);
            sceVu0CopyVector(v1, &n->v1);
            sceVu0CopyVector(v2, &n->v2);
            if (((Node_1c6120 *)shadow_light_queue_first_free) != 0) {
                shadow_light_queue_first_entry = (Node_1c6060 *)((unsigned)n->next);
                n->next = ((Node_1c6120 *)shadow_light_queue_first_free);
                shadow_light_queue_first_free = (Node_1c6060 *)(n);
            } else {
                shadow_light_queue_first_free = (Node_1c6060 *)(n);
                n->next = 0;
            }
            n->val = 0;
            n->id = 0;
            return ret;
        }
    }
    return 0;
}

int shadow_light_queue_add_current_character(void) {
    char sp50[16];
    int s0;
    int s1;
    int s2;
    unsigned char *s3;

    s0 = 0;
    current_character_get_position(sp50);
    if (shadow_rules_is_merged_mode() == 1) {
        if (shadow_light_queue_override_light != 0) {
            shadow_light_queue_push((void *)shadow_light_queue_override_light, (int)current_character_get(), 0);
            s0++;
        } else {
            s2 = character_lights_get_local_count();
            for (s1 = 0; s1 < s2; s1++) {
                s3 = character_lights_get_shadow_caster(s1);
                if (s3 != 0 && *s3 >= 0xd && *s3 < 0x10) {
                    shadow_light_queue_push((void *)s3, (int)current_character_get(), 0);
                    break;
                }
            }
        }
        return s0;
    } else {
        if (shadow_light_queue_override_light != 0) {
            shadow_light_queue_push((void *)shadow_light_queue_override_light, (int)current_character_get(), 0);
            s0++;
            s3 = character_lights_get_shadow_caster(0);
            if (s3 != 0) {
                shadow_light_queue_push((void *)s3, (int)current_character_get(), 1);
                s0++;
            }
        } else {
            for (s1 = 0; s1 < 2; s1++) {
                s3 = character_lights_get_shadow_caster(s1);
                if (s3 != 0) {
                    shadow_light_queue_push((void *)s3, (int)current_character_get(), s1);
                    s0++;
                }
            }
        }
    }
    return s0;
}

void shadow_light_queue_add_caster(void *a0, void *a1) {
    Vec4 v40;
    Vec4 v50;
    Vec4 v60;
    int s0 = current_character_get_kind();
    int r = shadow_light_queue_take(&v40, &v50, &v60, (int)a1);
    int a1_flag = r & 0xf00;
    int a0_idx = r & 0xff;
    if (a1_flag == 0x100 || a1_flag == 0x200) {
        r = shadow_light_queue_take(&v40, &v50, &v60, (int)a1);
        a1_flag = r & 0xf00;
        a0_idx = r & 0xff;
    }
    if (s0 == 0x100 || s0 == 0x180 || (s0 >= 0x800 && s0 < 0x982)) {
        short t = shadow_light_queue_caster_types[a0_idx];
        switch (t) {
        case 4:
        case 0:
            if (a1_flag == 0x400) {
                v40.y += shadow_light_queue_flagged_height_offset;
                shadow_add_caster(a1, a0, 5, &v40, &v50, &v60, 0);
            } else {
                shadow_add_caster(a1, a0, 4, &v40, &v50, &v60, 0);
            }
            break;
        case 6:
            if (flashlight_is_on() != 0) {
                shadow_add_caster(a1, a0, 2, &v40, &v50, &v60, 0);
            }
            break;
        }
    } else if (a0_idx != 0) {
        if (a1_flag == 0x400) {
            shadow_add_caster(a1, a0, 5, &v40, &v50, &v60, 0);
        } else {
            shadow_add_caster(a1, a0, shadow_light_queue_caster_types[a0_idx], &v40, &v50, &v60, 0);
        }
    }
}
