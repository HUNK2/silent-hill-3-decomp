/* Forwarded arguments are provisional. */
extern int sif_cmd_send_common(int,int,int,int,int,int,int);
int isceSifSendCmd(int a,int b,int c,int d,int e,int f) { return sif_cmd_send_common(a,1,b,c,d,e,f); }
