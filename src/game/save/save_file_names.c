/* save/save_file_names: 0x00326e30 to 0x003272b0. The grouping is well supported. */

#include "game/save/save_file_names.h"
#include "game/unknown/string_utils.h"

static int save_file_get_region(void);
extern int save_file_is_icon_name(int a0, int a1);
extern char save_file_name_default[];
extern char save_file_name_japan[];
extern char save_file_name_usa[];
extern char save_file_name_europe[];
extern char save_file_name_korea[];
extern char save_file_sh2_name_japan[];
extern char save_file_sh2_name_usa[];
extern char save_file_sh2_name_europe[];
extern char save_file_sh2_name_korea[];
extern char save_file_sh2_alt_name_japan[];
extern char save_file_sh2_alt_name_europe[];
extern char save_file_sh2_alt_name_korea[];
extern char save_file_icon_sys_name;
extern char save_file_icon_ico_name;
extern char save_file_icon_search_pattern;

/* Address and signature provisional. */ static int save_file_get_region(void) { return *(int *)0x3aad10; }

int save_file_get_name(char *out)
{
    const char *text;
    int region = save_file_get_region();
    int result = -1;
    switch (region) {
    default: text = save_file_name_default; break;
    case 1: text = save_file_name_japan; break;
    case 2: text = save_file_name_usa; break;
    case 3: text = save_file_name_europe; break;
    case 4: text = save_file_name_korea; break;
    }
    if (text) result = string_copy_get_length(out, text);
    return result;
}

int save_file_get_sh2_name(char *out)
{
    const char *text;
    int region = save_file_get_region();
    int result = -1;
    switch (region) {
    default: text = save_file_sh2_name_japan; break;
    case 1: text = save_file_sh2_name_japan; break;
    case 2: text = save_file_sh2_name_usa; break;
    case 3: text = save_file_sh2_name_europe; break;
    case 4: text = save_file_sh2_name_korea; break;
    }
    if (text) result = string_copy_get_length(out, text);
    return result;
}

int save_file_get_sh2_alt_name(char *out)
{
    const char *text = 0;
    int region = save_file_get_region();
    int result = -1;

    switch (region) {
    default: text = save_file_sh2_alt_name_japan; break;
    case 1: text = save_file_sh2_alt_name_japan; break;
    case 2: break;
    case 3: text = save_file_sh2_alt_name_europe; break;
    case 4: text = save_file_sh2_alt_name_korea; break;
    }
    if (text) result = string_copy_get_length(out, text);
    return result;
}

int save_file_get_slot_name(void *p,int i) { int r=-1; if (i>=0) r=save_file_get_name((char *)p); return r; }

 int save_file_get_system_name(char *x) { return save_file_get_name((char *)x); }

 int save_file_get_search_name(int x) { return save_file_get_name((char *)x); }

int save_file_get_search_path(unsigned char *p, int unused2) { int n=0; p[n++] = 0x2f; n+=save_file_get_search_name((int)(p+n)); return n; }

int save_file_get_sh2_search_path(char *s)
{
    int length = save_file_get_sh2_name(s + 1);
    if (length >= 0) {
        s[0] = '/';
        ++length;
        s[length] = '*';
        ++length;
        s[length] = 0;
        ++length;
    }
    return length;
}

int save_file_get_sh2_alt_search_path(char *s)
{
    int length = save_file_get_sh2_alt_name(s + 1);
    if (length >= 0) {
        s[0] = '/';
        ++length;
        s[length] = '*';
        ++length;
        s[length] = 0;
        ++length;
    }
    return length;
}

int save_file_is_save_name(char *arg0, int arg1, int *arg2) {
    char sp40[0x20];
    int ret = 0;
    save_file_get_name(sp40);
    if (string_compare((const unsigned char *)arg0, (const unsigned char *)sp40) == 0) {
        ret = 1;
    }
    if (ret != 0 && arg2 != 0) {
        *arg2 = -1;
    }
    return ret;
}

int save_file_is_icon_name(int a0, int a1) {
    int ret = 0;
    char *s = 0;

    switch (a1) {
    case 0:
        s = &save_file_icon_sys_name;
        break;
    case 1:
        s = &save_file_icon_ico_name;
        break;
    }
    if (s != 0) {
        ret = string_copy_get_length((void *)a0, s);
    }
    return ret;
}

 int save_file_get_icon_pattern(void *p) {
     return string_copy_get_length(p, &save_file_icon_search_pattern); }

int save_file_find_icon_index(const unsigned char *name)
{
    unsigned char label[32];
    int index;
    int offset;
    for (index = offset = 1; index > -1; --index, --offset) {
        save_file_is_icon_name((int)label, index);
        if (string_compare(label, name) == 0)
            break;
    }
    return index;
}

int save_file_get_title_region(void) { return save_file_get_region(); }
