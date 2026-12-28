/* Entry state and callback selectors are inferred from the registration path. */
typedef struct Input Input;
typedef struct {
    void (*reserved[9])(void);
    int (*measure)(Input *, int);
} InputOps;
struct Input {
    InputOps *ops;
};

typedef struct {
    int state;
    unsigned char reserved[28];
} Slot;
typedef struct {
    signed char active, mode;
    unsigned char reserved0[6];
    Input *input;
    unsigned char reserved1[8];
    int budget, total;
    unsigned char reserved2[0x34];
    Slot slots[16];
} Entry;

extern const char D_003c31f8[], D_003c3228[];
extern void lsc_report_error(const char *, ...);
extern void lsc_lock(void *);
extern void lsc_unlock(void *);
extern Entry *lsc_alloc_object(void);

Entry *LSC_Create(Input *input)
{
    char guard[16];
    Entry *entry;
    int total, i;

    if (!input) {
        lsc_report_error(D_003c31f8);
        return 0;
    }
    lsc_lock(guard);
    entry = lsc_alloc_object();
    if (!entry) {
        lsc_report_error(D_003c3228);
    } else {
        entry->mode = 0;
        entry->input = input;
        total = input->ops->measure(input, 0);
        total += input->ops->measure(input, 1);
        entry->total = total;
        entry->budget = total * 8 / 10;
        for (i = 15; i >= 0; i--)
            entry->slots[i].state = 0;
        entry->active = 1;
    }
    lsc_unlock(guard);
    return entry;
}
