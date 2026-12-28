/* Write back and invalidate matching lines from both cache ways in an inclusive address range. */
void kernel_writeback_dcache_lines(unsigned start, unsigned end)
{
    int index = 0;

    do {
        int line = index; /* Way zero of this set. Way one is line + 1. */
        unsigned address;

        address = (sh3_cache_tag(index) & 0xfffff000u) + index;
        if (!(address < start) && !(end < address))
            sh3_cache_writeback_invalidate(index);

        address = (sh3_cache_tag(index + 1) & 0xfffff000u) + index;
        if (!(address < start) && !(end < address))
            sh3_cache_writeback_invalidate(line + 1);

        sh3_ee_sync_loads();
        index += 64;
    } while (index < 0x1000);
}
