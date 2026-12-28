extern int scf_is_rom_type_t(void); extern void GetOsdConfigParam(void *); extern unsigned char D_0034d102;
unsigned f(void) { unsigned config[4]; if(scf_is_rom_type_t()) return D_0034d102; GetOsdConfigParam(config); return (config[0]>>1)&3; }
