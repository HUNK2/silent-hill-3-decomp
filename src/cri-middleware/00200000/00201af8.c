/* Convert ASCII letters in the path to uppercase in place. */
extern unsigned strlen(const char *);

void cvfs_str_to_upper(char *path)
{
    unsigned length = strlen(path);
    unsigned i;

    for (i = 0; i < length + 1; ++i) {
        unsigned c = (unsigned char)path[i];
        if (c - 'a' < 26)
            path[i] = (int)c - ('a' - 'A');
    }
}
