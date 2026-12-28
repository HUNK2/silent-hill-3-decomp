/* Query whether bits 13 through 15 of the system setting remain clear. */
extern void GetOsdConfigParam(unsigned *);
extern void SetOsdConfigParam(const unsigned *);

int kernel_is_old_osd_config(void)
{
    unsigned original, probe;
    GetOsdConfigParam(&original);
    probe = (original & 0xffff1fffu) | 0x2000u;
    SetOsdConfigParam(&probe);
    GetOsdConfigParam(&probe);
    SetOsdConfigParam(&original);
    return ((probe >> 13) & 7u) == 0;
}
