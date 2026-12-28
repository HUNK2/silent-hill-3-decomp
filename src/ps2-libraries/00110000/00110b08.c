/* Count leading zero bits in a 32-bit word. */
int libc_hi0bits(unsigned word)
{
    int count = 0;
    if (!(word & 0xffff0000)) { count = 16; word <<= 16; }
    if (!(word & 0xff000000)) { count += 8; word <<= 8; }
    if (!(word & 0xf0000000)) { count += 4; word <<= 4; }
    if (!(word & 0xc0000000)) { count += 2; word <<= 2; }
    if (!(word & 0x80000000)) {
        count++;
        if (!(word & 0x40000000))
            return 32;
    }
    return count;
}
