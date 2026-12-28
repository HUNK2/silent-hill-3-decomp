/* Waits for the serial transmit buffer's busy bit to clear, then sends one
   byte. Register roles are inferred from their fixed hardware addresses. */
int sio_put_byte(int value)
{
    while (*(volatile unsigned int *)0x1000f130 & 0x8000)
        ;
    *(volatile unsigned char *)0x1000f180 = value;
    return value;
}
