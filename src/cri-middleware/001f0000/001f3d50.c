/* Accept either four-byte header signature. */
extern const char D_003bfd80[4], D_003bfd88[4];
extern int memcmp(const void *, const void *, unsigned);

int adxb_is_au(const void *header)
{
    if (!memcmp(header, D_003bfd80, 4) || !memcmp(header, D_003bfd88, 4))
        return 1;
    return 0;
}
