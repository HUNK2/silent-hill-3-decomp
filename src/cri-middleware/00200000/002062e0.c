/* FUN_002062c8 forwards the live first argument to the file-size helper.
 * The shared input representation across selectors is provisional. */
typedef struct Descriptor Descriptor;
extern int dvci_get_num_transfer_high(Descriptor *), dvci_get_num_transfer_low(Descriptor *);
extern int dvci_get_file_size_high(void), dvci_get_file_size_low(void);

int dvci_control(Descriptor *descriptor, int selector)
{
    int result = 0;
    if (descriptor == 0)
        return 0;
    switch (selector) {
    case 200:
        result = dvci_get_num_transfer_high(descriptor);
        break;
    case 201:
        result = dvci_get_num_transfer_low(descriptor);
        break;
    case 202:
    case 204:
        result = dvci_get_file_size_high();
        break;
    case 203:
    case 205:
        result = dvci_get_file_size_low();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}
