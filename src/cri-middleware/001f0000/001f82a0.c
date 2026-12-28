/* Read a prefix, append the separator, then read the remaining suffix. */
extern const char D_003bfe70[];
extern void cri_number_to_text(void *, char *, int);
extern int strlen(const char *);
extern char *strncat(char *, const char *, unsigned int);

void cri_numbers_to_text(void *first, void *second, char *buffer, int capacity)
{
    char *suffix;
    int length;
    cri_number_to_text(first, buffer, capacity);
    length = strlen(buffer);
    strncat(buffer, D_003bfe70, capacity - length - 1);
    suffix = buffer + strlen(buffer);
    length = strlen(buffer);
    cri_number_to_text(second, suffix, 4 - length);
}
