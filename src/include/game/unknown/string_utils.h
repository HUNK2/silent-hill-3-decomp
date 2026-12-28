#ifndef SH3_GAME_UNKNOWN_STRING_UTILS_H
#define SH3_GAME_UNKNOWN_STRING_UTILS_H

/* Functions of game/unknown/string_utils.c. */
int string_compare(const volatile unsigned char *a, const volatile unsigned char *b);
int string_copy_get_length(char *d, const char *s);
int string_copy_limited(char *dst, const char *src, int n);
int string_copy_until(char *dst, const char *src, int(*stop)(const char *), int max);
int string_find_char(const char *s, char c);
int string_common_prefix_until(const char *s3, const char *s2, int(*s1)(const char *));

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   string_compare_until,
   string_length,
   string_count_until,
   string_common_prefix. */

#endif
