extern void scf_clock_next_day(unsigned char *);
void scf_clock_next_hour(unsigned char *p) { unsigned char v=++p[3]; if (v==24) { p[3]=0; scf_clock_next_day(p); return; } }
