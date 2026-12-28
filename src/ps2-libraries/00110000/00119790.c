/* Field types and callback signatures are inferred from register use. */
extern int mpeg_ipu_decode_vlc(int, int);

int mpeg_decode_dmvector(int arg0)
{
    return mpeg_ipu_decode_vlc(arg0, 3);
}
