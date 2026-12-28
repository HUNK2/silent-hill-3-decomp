typedef struct {
    int reserved[2];
    int descriptor;
} Request;

extern int semaphore_isignal_bounded(int);

int dma_sync_interrupt_handler(int event, const Request *request)
{
    semaphore_isignal_bounded(request->descriptor);
    sh3_ee_sync_enable();
    return 1;
}
