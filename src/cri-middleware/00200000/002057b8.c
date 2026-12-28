typedef struct { signed char a,b,c,rest[69]; } Entry;
extern Entry D_003796c0[];

int candidate(void)
{
    int i;
    Entry *e=D_003796c0;
    for(i=0;i<40;++i,++e){
        if(e->a==1 && e->c==2) return 1;
    }
    return 0;
}
