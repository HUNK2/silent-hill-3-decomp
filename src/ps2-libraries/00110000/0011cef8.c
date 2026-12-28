/* Each table row gives a stream key and the bits of it that are fixed. */
typedef struct { unsigned long long value, mask; } KeyTemplate;
extern const KeyTemplate D_0034cf88[];

/* Match a packed stream key and extract its selector field. */
int mpeg_find_stream_type(int *kind, int *selector, unsigned long long key)
{
    const KeyTemplate *entry = D_0034cf88;
    int found = 0;
    unsigned index;
    unsigned long long matched, field;

    for (index = 0; index < 10 && !found; index++, entry++) {
        switch (entry->mask) {
        case 0xffffffffffULL:
            matched = key & 0xffffff0000ULL;
            if (matched == entry->value) {
                *kind = index;
                *selector = key & 0xffff;
                found = 1;
            }
            break;
        case 0xffff000000ULL:
            switch (entry->value) {
            case 0xbd20000000ULL:
                matched = key & 0xffe0000000ULL;
                field = 31;
                break;
            case 0xbd80000000ULL:
            case 0xbd88000000ULL:
            case 0xbd90000000ULL:
            case 0xbda0000000ULL:
                matched = key & 0xfff8000000ULL;
                field = 7;
                break;
            default:
                matched = key & 0xffff000000ULL;
                field = 0;
                break;
            }
            if (matched == entry->value) {
                *kind = index;
                *selector = (key >> 24) & field;
                found = 1;
            }
            break;
        case 0xff00000000ULL:
            if (entry->value == 0xe000000000ULL) {
                matched = key & 0xf000000000ULL;
                field = 15;
            } else if (entry->value == 0xc000000000ULL) {
                matched = key & 0xe000000000ULL;
                field = 31;
            } else {
                matched = key & 0xff00000000ULL;
                field = 0;
            }
            if (matched == entry->value) {
                *kind = index;
                *selector = (key >> 32) & field;
                found = 1;
            }
            break;
        }
    }
    return found;
}
