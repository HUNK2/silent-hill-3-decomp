extern void scf_clock_previous_day(void *);
void scf_clock_previous_hour(unsigned char *p) { unsigned v=p[3]; if (!v) { p[3]=23; scf_clock_previous_day(p); } else p[3]=v-1; }

