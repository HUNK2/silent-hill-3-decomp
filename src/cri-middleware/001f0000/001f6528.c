extern const char D_003bfe10[], D_003bfe18[];
extern int memcmp(const void *, const void *, unsigned);

/* Check the two four-byte signatures of a RIFF style header. */
int adxb_is_wav(const char *data)
{
    if (memcmp(data, D_003bfe10, 4) == 0 && memcmp(data + 8, D_003bfe18, 4) == 0)
        return 1;
    return 0;
}
