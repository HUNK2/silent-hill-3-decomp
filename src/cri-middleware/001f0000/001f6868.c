/* Scan aligned two-byte records for the marker at 0x80. */
int adx_find_sync_word(const void *buffer, int bytes, short *offset)
{
    const char *data = buffer;
    int best = 0x7fffffff;
    register short marker = 0x80;
    int i;

    --bytes;
    for (i = 0; i < bytes; i += 2) {
        if (*(const short *)(data + i) == marker) {
            if (i < best)
                best = i;
            break;
        }
    }    if (best != 0x7fffffff) {
        *offset = best;
        return 0;
    }
    *offset = 0;
    return -1;
}



