extern volatile int D_0037a4d8; extern char D_0037a4e8[]; extern void htci_set_root_dir(int),htci_set_device_name(int);
char *htci_get_interface(void) { (void)D_0037a4d8; htci_set_root_dir(0); htci_set_device_name(0); return D_0037a4e8; }

