typedef struct {
    unsigned index;
    unsigned value;
} Entry;

typedef int (*AddressFilter)(unsigned, unsigned, unsigned);
extern Entry D_00349c28[];
extern unsigned D_00349c20;
extern void kernel_table_search_set_syscall(unsigned, unsigned);
extern unsigned kernel_find_address(unsigned, unsigned, AddressFilter);
extern int kernel_table_search_copy_words(unsigned, unsigned, unsigned);
extern int kernel_find_word_in_range(unsigned, unsigned, unsigned);

void kernel_find_syscall_table(void)
{
    Entry *entries = D_00349c28;
    unsigned first, second, first_base, second_base;

    kernel_table_search_set_syscall(entries[0].index, entries[0].value);
    kernel_table_search_set_syscall(entries[1].index, entries[1].value);
    first = kernel_find_address(0x80000000u, 0x80080000u, kernel_find_word_in_range);
    second = kernel_find_address(0x80000000u, 0x80080000u, kernel_table_search_copy_words);
    first_base = first - 524;
    second_base = second - 360;

    while (first_base != second_base) {
        if (first_base < second_base) {
            first = kernel_find_address(first + 4, 0x80080000u, kernel_find_word_in_range);
            first_base = first - 524;
        } else {
            second = kernel_find_address(second + 4, 0x80080000u, kernel_table_search_copy_words);
            second_base = second - 360;
        }
    }
    D_00349c20 = first_base;
}
