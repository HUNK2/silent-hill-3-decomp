extern void dvCiStopTr(void *),dvci_clear_handle(void *);

void candidate(unsigned char *p)
{
    if(p){
        if(p[2]>=2) dvCiStopTr(p);
        p[0]=0;
        dvci_clear_handle(p);
    }
}
