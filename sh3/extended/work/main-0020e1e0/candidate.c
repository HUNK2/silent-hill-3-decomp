/* Callback context type and shared buffer capacity are provisional. */
typedef struct {
    void (*callback)(void *, const char *);
    void *context;
} Hook;

extern Hook D_01f20908;
extern char D_00387a70[];
extern char *FUN_00113330(char *, const char *, unsigned int);

void FUN_0020e1e0(const char *message)
{
    FUN_00113330(D_00387a70, message, 0xff);
    if (D_01f20908.callback != 0)
        D_01f20908.callback(D_01f20908.context, D_00387a70);
}
