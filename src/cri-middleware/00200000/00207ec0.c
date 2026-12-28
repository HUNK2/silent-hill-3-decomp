/* The wrapped helper appears to return a file size; handle type is provisional. */
extern long long htci_get_file_size64(void *);
int htci_get_file_size_low(void *handle)
{
    return (int)(htci_get_file_size64(handle) & 0xffffffffULL);
}
