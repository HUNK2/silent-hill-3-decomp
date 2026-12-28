/* The last two helpers forward the live descriptor register through their wrappers.
 * Their recovered C interfaces are provisional. */
typedef struct Descriptor Descriptor;
extern int htci_get_num_transfer_high(Descriptor *), htci_get_num_transfer_low(Descriptor *);
extern int htci_get_file_size_high(void), htci_get_file_size_low(void);

int htci_control(Descriptor *descriptor, int selector)
{
    int result = 0;
    if (descriptor == 0)
        return 0;
    switch (selector) {
    case 200:
        result = htci_get_num_transfer_high(descriptor);
        break;
    case 201:
        result = htci_get_num_transfer_low(descriptor);
        break;
    case 202:
    case 204:
        result = htci_get_file_size_high();
        break;
    case 203:
    case 205:
        result = htci_get_file_size_low();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}
