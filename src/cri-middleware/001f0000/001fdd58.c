/* Error callback: only the message is used. */
extern void cri_error_report(const char *);

void adx_on_memory_fs_error(void *object, const char *message)
{
    cri_error_report(message);
}
