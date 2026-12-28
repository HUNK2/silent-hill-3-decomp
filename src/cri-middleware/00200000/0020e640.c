/* Field types and callback signatures are inferred from register use. */
extern unsigned char D_01f208c0[];
extern void svm_lock(void);
extern void svm_unlock(void);

void svm_set_type_callback(int arg0, int arg1, int arg2)
{
    svm_lock();
    *(int *)((((unsigned)arg0 * 8) + D_01f208c0)) = arg1;
    *(int *)((D_01f208c0 + ((unsigned)arg0 * 8)) + 4) = arg2;
    svm_unlock();
}
