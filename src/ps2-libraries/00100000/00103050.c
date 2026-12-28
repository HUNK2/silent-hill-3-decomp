extern int sif_cmd_send_common(int,int,int,int,int,int,int);
int sceSifSendCmd(int a,int b,int c,int d,int e,int f) { return sif_cmd_send_common(a,0,b,c,d,e,f); }
