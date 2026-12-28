extern unsigned FUN_00112e90(const char *);

int candidate(const char *p)
{
    unsigned length = FUN_00112e90(p);
    unsigned i = 0;

    if (length > 16) length = 16;
    if (length) {
        do {
            char c = p[i];
            ++i;
            if (c == ':') return 1;
        } while (i < length);
    }
    return 0;
}
