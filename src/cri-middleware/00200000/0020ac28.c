/* The second callback parameter points to a delay count. */
void ps2rna_dtx_receive(void *unused, const int *delay)
{
    int count;
    if (delay == 0) {
        for (;;) {
        }
    }
    count = *delay;
    if (count > 0) {
        do {
        } while (--count != 0);
    }
}

