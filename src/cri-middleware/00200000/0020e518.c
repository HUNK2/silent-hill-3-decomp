/* Clear the two words in a selected slot between the device update hooks. */
typedef struct {
    int first, second;
} Slot;

extern Slot D_01f207e0[];
extern const char D_003c3df8[];
extern void svm_report_error(const char *);
extern void svm_lock(void);
extern void svm_unlock(void);

void SVM_DelCbSvr(unsigned int group, unsigned int slot)
{
    unsigned int index;
    if (slot >= 4)
        svm_report_error(D_003c3df8);
    svm_lock();
    index = group * 4 + slot;
    D_01f207e0[index].first = D_01f207e0[index].second = 0;
    svm_unlock();
}





