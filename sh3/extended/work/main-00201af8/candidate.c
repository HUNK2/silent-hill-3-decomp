/* Convert ASCII letters in the path to uppercase in place. */
extern unsigned FUN_00112e90(const char *);

void FUN_00201af8(char *path)
{
    unsigned length = FUN_00112e90(path);
    unsigned i;

    for (i = 0; i < length + 1; ++i) {
        unsigned c = (unsigned char)path[i];
        if (c - 'a' < 26)
            path[i] = (int)c - ('a' - 'A');
    }
}
