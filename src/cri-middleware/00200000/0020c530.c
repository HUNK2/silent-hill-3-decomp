/* Field names and the notification signature are provisional. */
typedef void (*Callback)(void *, int);
typedef struct {
    int reserved[3];
    int first;
    int second;
    int gap[9];
    Callback notify;
    void *data;
} State;

int candidate(State *p, int code)
{
    if (code == 1) return p->first;
    if (!code) return p->second;
    if (p->notify) p->notify(p->data, -3);
    return 0;
}
