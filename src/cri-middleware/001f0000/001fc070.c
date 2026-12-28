/* Field types and callback signatures are inferred from register use. */
extern void adxb_destroy(int);
extern void cri_lock_enter(void);
extern void memset(unsigned char *, int, int);
extern void cri_lock_leave(void);

void adxsjd_destroy(unsigned char * object0)
{
    int value0;

    if (object0 != 0) {
        value0 = *(int *)(object0 + 4);
        if (value0 != 0) {
            adxb_destroy(value0);
        }
        cri_lock_enter();
        memset(object0, 0, 0x9c);
        cri_lock_leave();
        return;
    }
}
