extern unsigned D_0036b8e0;
extern short D_01f1d5c0[1024];

int cri_key_init(void)
{
    register unsigned first = 1;
    if (++D_0036b8e0 != first)
        return 0;
    {
        short *entry = D_01f1d5c0;
        int count = 0;
        int number = 0x4000;
        do {
            int divisor = 2;
            while (divisor < number && number % divisor != 0)
                ++divisor;
            if (number == divisor) {
                ++count;
                *entry++ = number;
                if (count >= 1024)
                    break;
            }
            ++number;
        } while (number < 0x7fff);
    }
    return 0;
}



