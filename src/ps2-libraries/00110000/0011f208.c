/* Field types and callback signatures are inferred from register use. */
extern int mpeg_get_bits(unsigned char *, int);

void mpeg_parse_sequence_display_ext(unsigned char * object0)
{
    int result2;
    int result8;
    int result10;
    int result14;

    mpeg_get_bits(object0, 3);
    result2 = mpeg_get_bits(object0, 1);
    if (result2 != 0) {
        mpeg_get_bits(object0, 8);
        mpeg_get_bits(object0, 8);
        result8 = mpeg_get_bits(object0, 8);
        *(int *)(object0 + 0x144) = result8;
    }
    result10 = mpeg_get_bits(object0, 14);
    *(int *)(object0 + 0x148) = result10;
    mpeg_get_bits(object0, 1);
    result14 = mpeg_get_bits(object0, 14);
    *(int *)(object0 + 0x14c) = result14;
}
