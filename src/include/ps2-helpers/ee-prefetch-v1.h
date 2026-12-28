/* Cache hint for a forthcoming read of the addressed memory. */
static inline void sh3_prefetch_read(const void *address)
{
    asm {
        pref 0, 0(address)
    }
}
