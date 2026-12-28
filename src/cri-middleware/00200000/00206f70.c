typedef struct { signed char a,b,c,rest[45]; } Entry;
extern Entry D_0037a550[];

int candidate(void)
{
    int i;
    Entry *e=D_0037a550;
    for(i=0;i<13;++i,++e){
        if(e->a==1 && e->c==2) return 1;
    }
    return 0;
}
