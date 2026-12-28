/* Read the two pieces of the message into the same buffer. */
extern const char D_003c3dc0[];
extern void svm_int_to_decimal(void *, char *, unsigned long long);
extern int strlen(const char *);
extern char *strncat(char *, const char *, unsigned int);

void svm_format_number_pair(void *first, void *second, char *buffer, unsigned long long capacity)
{
    int remaining = (int)capacity;
    char *suffix;
    int length;
    svm_int_to_decimal(first, buffer, capacity);
    length = strlen(buffer);
    strncat(buffer, D_003c3dc0, remaining - length - 1);
    suffix = buffer + strlen(buffer);
    length = strlen(buffer);
    svm_int_to_decimal(second, suffix, (unsigned int)(4 - length));
}

