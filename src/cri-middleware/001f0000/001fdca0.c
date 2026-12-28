typedef struct { int first, fourth, second, third; } Arguments;
 extern int htci_load_dir_info_name_size(int, int, int, int); int adx_load_host_dir_info(const Arguments *a) { int r; if(a) r=htci_load_dir_info_name_size(a->first,a->second,a->third,a->fourth); else r=htci_load_dir_info_name_size(0,0,0,0); return r; }
