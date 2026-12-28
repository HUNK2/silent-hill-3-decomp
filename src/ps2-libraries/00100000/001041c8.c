extern int sceSifGetNextRequest(void *); extern void sceSifExecRequest(int),SleepThread(void);
void sceSifRpcLoop(void *p) { for(;;) { int r; while((r=sceSifGetNextRequest(p))!=0) sceSifExecRequest(r); SleepThread(); } }

