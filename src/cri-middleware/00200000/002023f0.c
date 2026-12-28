/* Slot layout is inferred from the table stride. */
typedef void (*Callback)(void);
typedef struct { Callback start; } Ops;
typedef struct { Ops *ops; int reserved[3]; } Slot;
extern Slot D_01f1e020[];

void candidate(void)
{
    Slot *p = D_01f1e020;
    int i = 31;

    do {
        Ops *ops = (p++)->ops;
        if (ops && ops->start) ops->start();
    } while (--i >= 0);
}
