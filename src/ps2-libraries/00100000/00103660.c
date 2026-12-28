/* Field types and callback signatures are inferred from register use. */
extern unsigned char * sif_rpc_next_ring_packet(int);
extern void isceSifSendCmd(int, unsigned char *, int, int, int, int);

void sif_rpc_on_get_other_data(unsigned char * object0, int arg1)
{
    unsigned char * result0;
    int value2;
    int value3;
    int value4;
    int value5;
    int value6;

    result0 = sif_rpc_next_ring_packet(arg1);
    value2 = *(int *)(object0 + 20);
    value3 = *(int *)(object0 + 28);
    *(int *)(result0 + 20) = value2;
    *(int *)(result0 + 28) = value3;
    *(int *)(result0 + 0x20) = 0x8000000c;
    value4 = *(int *)(object0 + 0x28);
    value5 = *(int *)(object0 + 0x20);
    value6 = *(int *)(object0 + 0x24);
    isceSifSendCmd(0x80000008, result0, 0x40, value5, value6, value4);
}
