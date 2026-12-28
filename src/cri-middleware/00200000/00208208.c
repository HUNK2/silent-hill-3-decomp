/* Compare strings of the same length using the per-character comparison. */
extern int strlen(const signed char *);
extern int htci_compare_char(signed char, signed char);

int htci_compare_name(const signed char *first, const signed char *second)
{
    int length = strlen(first);
    int i;
    if (length != strlen(second))
        return -1;
    for (i = 0; i < length; ++i)
        if (htci_compare_char(first[i], second[i]))
            return -1;
    return 0;
}

