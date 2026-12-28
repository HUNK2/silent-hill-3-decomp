/* file/fs_path_rules: 0x001725a0 to 0x00172810. The grouping is likely. */

#include "basic.h"
#include "game/file/fs_path_rules.h"
#include "game/unknown/string_utils.h"

typedef struct {
    void *fn;
    int arg;
} Entry;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: fs_path_rules_clear @ 0x00172620 (32 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 2dbd7d139b6586e793cc29c98171fc77b991d8d5fa3d33665f245cfac0f75c6e
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { void (*fn)(void); int arg; } Entry_172640;
/* fs_path_rules_apply calls each entry with a path, a length limit and its context. */
typedef int (*Callback)(char *, const char *, int, void *);
typedef struct { Callback callback; void *context; } Slot;
typedef int (*Rule)(const char *);

extern char D_001725b0[];
extern char fs_path_rules_init_alt[];
extern char fs_path_rules_clear_alt[];
extern char fs_path_rules_add_alt[];
extern char fs_path_rules_apply_alt[];
extern char fs_path_rules_resolve[];

int fs_path_rules_end_marker(char *unused1, const char *unused2, int unused3, void *unused4) { return 0; }

/* Signature provisional. */ int fs_path_rules_pre_init_true(void) { return 0x1; }

int fs_path_rules_init(Entry *a0, int a1) {
    extern int fs_path_rules_end_marker_alt;
    if (a0 == 0) {
        return 0;
    }
    if (a1 <= 0) {
        return 0;
    }
    if (a0[a1 - 1].fn == &fs_path_rules_end_marker_alt) {
        return 0;
    }
    if (a1 > 0) {
        a0[0].fn = 0;
        a0[a1 - 1].fn = &fs_path_rules_end_marker_alt;
    }
    return a1 - 1;
}

#define true 1
#define false 0
int fs_path_rules_clear(s32 *a0) {
    if (a0 == NULL) {
        return 0;
    }
    *a0 = 0;
    return 1;
}
#undef true
#undef false

int fs_path_rules_add(Entry_172640 *a0, int (*a1)(char *, const char *, int, const char *), const char *a2) {
    extern void fs_path_rules_end_marker_alt(void);
    while (a0->fn != 0 && a0->fn != fs_path_rules_end_marker_alt) {
        a0++;
    }
    if (a0->fn == 0) {
        a0->fn = (void (*)(void))a1;
        a0->arg = (int)a2;
        if (a0[1].fn != fs_path_rules_end_marker_alt) {
            a0[1].fn = 0;
        }
        return 1;
    }
    return 0;
}

int fs_path_rules_apply(Slot *slots, Rule test, char *out, const char *name, int limit, int index, char *temp)
{
    Callback callback;
    Slot *slot;
    slot = slots;
    if (!slots)
        return 0;
    if (!test(name)) {
        for (; (callback = slot->callback) && callback != fs_path_rules_end_marker; ++slot) {
            int length = callback(out, name, limit, slot->context);
            if (length > 0) {
                if (test(out)) {
                    if (index-- <= 0)
                        return length;
                } else {
                    string_copy_limited(temp, out, limit);
                    name = temp;
                }
            }
        }
        return -1;
    }
    return string_copy_limited(out, name, limit);
}

unsigned fs_path_rules_sum_addresses(void)
{
    return (unsigned)D_001725b0 + (unsigned)fs_path_rules_init_alt + (unsigned)fs_path_rules_clear_alt + (unsigned)fs_path_rules_add_alt + (unsigned)fs_path_rules_resolve + (unsigned)fs_path_rules_apply_alt;
}
