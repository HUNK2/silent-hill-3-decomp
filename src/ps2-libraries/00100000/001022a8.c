/* Field types and callback signatures are inferred from register use. */
extern void sio_put_byte(int);

void kernel_serial_put_char(int arg0)
{
    if (arg0 == 10) {
        sio_put_byte(13);
        sio_put_byte(10);
        return;
    }
    sio_put_byte(arg0);
}
