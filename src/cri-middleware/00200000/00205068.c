/* Slot size is confirmed by the transfer table's 68-byte stride. */
typedef struct { unsigned char bytes[68]; } Transfer;
extern Transfer D_00378e90[8];

Transfer *dtx_get_object(unsigned int index)
{
    unsigned int group = index << 4;
    if (index >= 8)
        return 0;
    return (Transfer *)((unsigned char *)D_00378e90 + ((group + index) << 2));
}

