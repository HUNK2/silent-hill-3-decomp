/* Field types and callback signatures are inferred from register use. */
extern int mpeg_get_bits(unsigned char *, int);
extern void mpeg_skip_bits(unsigned char *, int);
extern void mpeg_skip_extra_information(unsigned char *);

int mpeg_read_slice_header(unsigned char * object0)
{
    int result0;
    int result2;

    result0 = mpeg_get_bits(object0, 5);
    *(int *)(object0 + 0x1b4) = result0;
    result2 = mpeg_get_bits(object0, 1);
    if (result2 != 0) {
        mpeg_get_bits(object0, 1);
        mpeg_skip_bits(object0, 7);
        mpeg_skip_extra_information(object0);
    }
    return 0;
}
