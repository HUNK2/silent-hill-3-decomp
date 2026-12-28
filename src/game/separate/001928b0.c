typedef struct {
    unsigned char reserved[0xc0];
    int handle;
} State;

extern int semaphore_isignal(int handle);

void mc_on_retry_alarm(void *unused0, void *unused1, State *state)
{
    semaphore_isignal(state->handle);
    sh3_ee_sync_enable();
}
