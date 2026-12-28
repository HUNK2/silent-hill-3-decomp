/* Field types and callback signatures are inferred from register use. */
extern int mpeg_get_bits(unsigned char *, int);
extern void mpeg_parse_extensions_user_data(unsigned char *);

void mpeg_parse_gop_header(unsigned char * object0)
{
    int value0;
    int result13;
    int result15;

    *(int *)(object0 + 0xe8) = 0;
    value0 = *(int *)(object0 + 0x850);
    *(int *)(object0 + 0x854) = 1;
    *(int *)(object0 + 0x84c) = (value0 + 1);
    mpeg_get_bits(object0, 1);
    mpeg_get_bits(object0, 5);
    mpeg_get_bits(object0, 6);
    mpeg_get_bits(object0, 1);
    mpeg_get_bits(object0, 6);
    mpeg_get_bits(object0, 6);
    result13 = mpeg_get_bits(object0, 1);
    *(int *)(object0 + 0x1a4) = result13;
    result15 = mpeg_get_bits(object0, 1);
    *(int *)(object0 + 0x1a8) = result15;
    mpeg_parse_extensions_user_data(object0);
}
