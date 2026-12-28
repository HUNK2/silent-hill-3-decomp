/* Callback payload field meanings are provisional. */
typedef struct { int a, b; } Payload;
extern Payload D_01f20908;
extern void svm_lock(void), svm_unlock(void);
void svm_set_error_callback(int a, int b)
{
    svm_lock();
    D_01f20908.a = a;
    D_01f20908.b = b;
    svm_unlock();
}
