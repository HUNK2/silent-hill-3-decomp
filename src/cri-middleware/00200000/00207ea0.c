extern long long htci_get_file_size64(void); int htci_get_file_size_high(void) { return (int)(htci_get_file_size64() >> 32); }
