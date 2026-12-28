/* A FIFO accepts individual 128-bit writes at one fixed port.
 * Every write is observable. Both addresses must be 16-byte aligned.
 * Device synchronization, when required, is a separate operation. */
typedef unsigned int sh3_fifo_word __attribute__((mode(TI),aligned(16)));

static __inline__ void sh3_fifo_write(volatile void *port, const void *src)
{
    *(volatile sh3_fifo_word *)port = *(const sh3_fifo_word *)src;
}
