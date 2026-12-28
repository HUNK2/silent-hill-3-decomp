/* file/fs_device_path: 0x001524d0 to 0x00152af0. The grouping is likely. */

#include "game/file/fs_device_path.h"
#include "game/unknown/string_utils.h"

typedef int (*Resolve)(char *, const char *, int, const char *);
typedef struct { Resolve resolve; const char *path; } Entry;

extern int string_compare_until(const char *, const char *, int (*)(const char *));
extern int string_length(const char *);
extern int string_count_until(const char *, int (*)(const char *));
extern int string_common_prefix(const char *, const char *);
static int fs_path_is_line_end(const signed char *s);
extern int fs_path_rules_add(Entry *, int (*)(char *, const char *, int, const char *), const char *);
extern const char *fs_path_device_name_table[];

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int fs_path_is_not_digit(const char *s)
{
    return *s < '0' || '9' < *s;
}

int fs_path_find_device_colon(const char *s) {
    const char **p;
    int len;
    int off;

    for (p = fs_path_device_name_table; *p != 0; p++) {
        len = string_length(*p);
        if (len == string_common_prefix(s, *p)) {
            off = string_count_until(s + len, fs_path_is_not_digit);
            if (off > 0 && s[len + off] == ':') {
                return len + off;
            }
        }
    }
    return 0;
}

int fs_path_get_device_type(const char *s) {
    int i;
    const char *p;
    int len;
    int off;

    for (i = 0; i < 4; i++) {
        p = fs_path_device_name_table[i];
        len = string_length(p);
        if (len == string_common_prefix(s, p)) {
            off = string_count_until(s + len, fs_path_is_not_digit);
            if (off > 0 && s[len + off] == ':') {
                return i;
            }
        }
    }
    return -1;
}

int fs_path_convert_for_device(char *out, const char *in, int capacity, int unused4)
{
    int type, start;
    const char *path;
    int disc, i, version, end;
    char *dst;
    signed char c;
    type = fs_path_get_device_type(in);
    if (type < 0)
        return -1;
    start = fs_path_find_device_colon(in);
    ++start;
    switch (type) {
    case 0:
        disc = 1;
        break;
    case 3:
        path = in + start;
        if (path[0] == 0x5c && path[1] == 0x5c)
            start += 2;
    case 1:
    case 2:
        disc = 0;
        break;
    }
    for (i = 0, dst = out; i < capacity && (c = *in) != 0; ++in, ++i) {
        int prefix = i < start;
        if (!prefix) {
            if (disc) {
                if (c == '/')
                    c = 0x5c;
                else if (c >= 'a' && c < 'z' + 1)
                    c -= 'a' - 'A';
            } else {
                if (c == 0x5c)
                    c = '/';
            }
        }
        *dst++ = c;
    }
    end = i;
    version = 0;
    if (disc && (out[i - 2] != ';' || out[i - 1] != '1'))
        version = 1;
    if (version)
        i += 2;
    if (version) {
        if (end >= capacity - 2) {
            i = 0;
        } else {
            out[end++] = ';';
            out[end] = '1';
        }
    }
    if (i >= capacity)
        i = 0;
    out[i] = 0;
    return i;
}

static int fs_path_is_line_end(const signed char *s)
{
    switch (*s) {
    case 13:
    case 10:
    case 12:
    case 11:
        return 1;
    default:
        return 0;
    }
}

/* Field types and callback signatures are inferred from register use. */

int fs_path_is_end_char(const char *s)
{
    unsigned char value0;

    value0 = *(const unsigned char *)s;
    return (value0 < 0x20);
}

int fs_path_is_field_start(const char *a0) {
    if (*a0 == 0) return 1;
    if (fs_path_is_line_end((const signed char *)a0) != 0) return 1;
    return !fs_path_is_end_char(a0);
}

int fs_path_apply_alias(char *out, const char *name, int capacity, const char *pathArg)
{
    int pathOrLength = (int)pathArg;
    int prefix;
    const char *tail;

    prefix = string_count_until((const char *)pathOrLength, fs_path_is_end_char);
    tail = (const char *)pathOrLength + prefix;
    if (fs_path_is_line_end((const signed char *)tail))
        return 0;
    tail += string_count_until(tail, fs_path_is_field_start);
    if (!string_compare_until((const char *)pathOrLength, tail, fs_path_is_end_char))
        return 0;
    if (prefix == 0 && name[0] != '/')
        return 0;
    if (prefix != string_common_prefix_until(name, (const char *)pathOrLength, fs_path_is_end_char))
        return 0;
    pathOrLength = string_copy_until(out, tail, fs_path_is_end_char, capacity);
    if (pathOrLength >= capacity)
        return 0;
    pathOrLength += string_copy_limited(out + pathOrLength, name + prefix, capacity - pathOrLength);
    if (pathOrLength >= capacity)
        pathOrLength = 0;
    return pathOrLength;
}

int fs_path_add_alias(Entry *entries, const char *path)
{
    const char *tail = path + string_count_until(path, fs_path_is_end_char);
    if (fs_path_is_line_end((const signed char *)tail))
        return 0;
    tail += string_count_until(tail, fs_path_is_field_start);
    if (string_compare_until(path, tail, fs_path_is_end_char) == 0)
        return 0;
    else
        return fs_path_rules_add(entries, fs_path_apply_alias, path);
}

 int fs_path_has_device(int x) { return fs_path_find_device_colon((const char *)x); }
