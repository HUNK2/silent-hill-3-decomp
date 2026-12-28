extern int dma_find_channel_index(char *, int);
extern int dma_server_is_running(int);
extern void dma_wait_channel_idle(char *);

int dma_sync_channel(char *a0, int a1) {
    int r;

    r = dma_find_channel_index(a0, a1);
    if (r != -1 && dma_server_is_running(r) == 0) {
        if (a1 == 1) {
            return (unsigned char)a0[1] & 1;
        }
        dma_wait_channel_idle(a0);
        return 0;
    }
    return 0;
}
