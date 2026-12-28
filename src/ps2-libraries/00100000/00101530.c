unsigned kernel_is_interrupt_disabled(void)
{
    return (sh3_status_read() ^ 1u) & 1u;
}
