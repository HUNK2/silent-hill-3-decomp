/* Convert ASCII letters in the path to uppercase in place. */
extern unsigned strlen(const char *);

/* SH3_CONTEXT 0x00201af8 */
void cvfs_str_to_upper(char *path)
{
    unsigned length = strlen(path);
    unsigned i;

    for (i = 0; i < length + 1; ++i) {
        unsigned c = (unsigned char)path[i];
        if (c - 'a' < 26)
            path[i] = (int)c - ('a' - 'A');
    }
}

/* Split "device:path" into its two parts. A one-letter device is a drive letter. */
extern void *memcpy(void *, const void *, unsigned);

void cvfs_split_path(char *device, char *path, const char *input)
{
    int start;
    int i;

    if (input == 0) {
        return;
    }
    for (start = 0; start < 297 && input[start] != ':' && input[start] != 0; start++) {
        device[start] = input[start];
    }
    if (input[start] == 0) {
        device[start] = 0;
        memcpy(path, device, strlen(device) + 1);
        device[0] = 0;
        return;
    }
    device[start] = 0;
    start++;
    if (start == 2) {
        device[0] = 0;
        start = 0;
    }
    for (i = start; i < 297 && input[i] != 0; i++) {
        path[i - start] = input[i];
    }
    path[i - start] = 0;
    cvfs_str_to_upper(device);
}
