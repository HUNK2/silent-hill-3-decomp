extern unsigned strlen(const char *);

int candidate(const char *p)
{
    unsigned length = strlen(p);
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
