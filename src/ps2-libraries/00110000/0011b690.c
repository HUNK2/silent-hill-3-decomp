/* Field types and callback signatures are inferred from register use. */
extern int mpeg_get_bits(int, int);

void mpeg_parse_copyright_ext(int arg0)
{
    mpeg_get_bits(arg0, 1);
    mpeg_get_bits(arg0, 8);
    mpeg_get_bits(arg0, 1);
    mpeg_get_bits(arg0, 7);
    mpeg_get_bits(arg0, 1);
    mpeg_get_bits(arg0, 20);
    mpeg_get_bits(arg0, 1);
    mpeg_get_bits(arg0, 22);
    mpeg_get_bits(arg0, 1);
    mpeg_get_bits(arg0, 22);
}
