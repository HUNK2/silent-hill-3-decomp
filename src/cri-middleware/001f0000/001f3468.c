typedef struct {
    unsigned char first[4];
    unsigned char gap[4];
    unsigned char second[4];
} Header;

extern unsigned char D_003bfd70[];
extern unsigned char D_003bfd78[];
extern int memcmp(const void *, const void *, unsigned int);

int adxb_is_aiff(const Header *header)
{
    if (memcmp(header->first, D_003bfd70, 4) == 0 && memcmp(header->second, D_003bfd78, 4) == 0)
        return 1;
    return 0;
}
