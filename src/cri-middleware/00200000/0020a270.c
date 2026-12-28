/* Update a live descriptor and reset it when it enters state one. */
typedef struct { signed char state; unsigned char payload[0x37]; } Descriptor;
extern void mfci_stop_transfer(Descriptor *), mfci_clear_handle(Descriptor *);

void mfci_close(Descriptor *p)
{
    if (p != 0) {
        int reset;
        mfci_stop_transfer(p);
        reset = 1;
        if (p->state != reset)
            return;
        p->state = 0;
        mfci_clear_handle(p);
    }
}

