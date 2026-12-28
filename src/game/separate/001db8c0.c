typedef struct {
    int reserved;
    int descriptor;
} Request;

extern int semaphore_release_all_waiters(int);

int interrupt_sync_handler(int event, const Request *request)
{
    semaphore_release_all_waiters(request->descriptor);
    sh3_ee_sync_enable();
    return 1;
}
