/* Case-insensitive string comparison. The table holds the usual ctype bits,
   with bit 0 marking uppercase letters. */
extern const unsigned char D_003bb500[];

int strcasecmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' &&
           ({ int c = (*s1); ((D_003bb500 + 1)[(unsigned)c] & 1) ? c - 'A' + 'a' : c; }) ==
           ({ int c = (*s2); ((D_003bb500 + 1)[(unsigned)c] & 1) ? c - 'A' + 'a' : c; })) {
        s1++;
        s2++;
    }
    return ({ int c = (*(const unsigned char *)s1); ((D_003bb500 + 1)[(unsigned)c] & 1) ? c - 'A' + 'a' : c; }) -
           ({ int c = (*(const unsigned char *)s2); ((D_003bb500 + 1)[(unsigned)c] & 1) ? c - 'A' + 'a' : c; });
}
