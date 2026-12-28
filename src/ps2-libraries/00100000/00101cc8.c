/* Field types and callback signatures are inferred from register use. */

void tty_queue_advance_write(unsigned char * object0)
{
    int value0;
    int value1;
    int value2;

    value0 = *(int *)(object0 + 4);
    value1 = *(int *)(object0 + 12);
    value2 = *(int *)(object0);
    *(int *)(object0 + 4) = (value0 + 1);
    *(int *)(object0 + 12) = (value1 + 1);
    if ((value1 + 1) == (object0 + (value2 + 16))) {
        *(unsigned char * *)(object0 + 12) = (object0 + 16);
    }
}
