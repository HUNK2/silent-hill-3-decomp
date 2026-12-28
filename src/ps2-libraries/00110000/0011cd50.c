/* Field types and callback signatures are inferred from register use. */
extern int mpeg_bits_peek(int, int);
extern void mpeg_bits_skip(int, int);

int mpeg_bits_read(int arg0, int arg1)
{
    int result0;

    result0 = mpeg_bits_peek(arg0, arg1);
    mpeg_bits_skip(arg0, arg1);
    return result0;
}
