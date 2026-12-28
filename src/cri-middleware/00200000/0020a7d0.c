/* Initialization of paired stream channels. Field names inferred.
   The caller supplies enough memory for all configured slots. Allocation
   failures and misalignment halt after printing the appropriate message. */
typedef struct { unsigned char *data; int bytes; } Block;
typedef struct Channel Channel;
typedef struct {
    void (*reserved[6])(void);
    void (*acquire)(Channel *,int,int,Block *);
    void (*release)(Channel *,int,Block *);
    void (*submit)(Channel *,int,Block *);
    int (*available)(Channel *,int);
} Methods;
struct Channel { Methods *methods; };
typedef struct {
    char state;
    Channel *a,*b;
    void *pair;
    Block storage;
} Slot;
extern Slot D_0037e940[32];
extern unsigned char D_0037ec40[][256];
extern int D_0037e900,D_0037e904,D_0037e908;
extern unsigned char *D_0037e90c,*D_0037e910;
extern char D_0037e914;
extern char D_003c3798[],D_003c37e0[],D_003c3810[],D_003c3840[],D_003c3878[],D_003c38a8[],D_003c38e0[];
extern void *sceSifAllocIopHeap(unsigned),*memset(void *,int,unsigned);
extern int debug_printf(char *,...);
extern Channel *sjrmt_uni_create(int,void *,int),*sj_uni_create(int,void *,int);
extern void *sjx_create(Channel *,Channel *,int);
void ps2rna_init_psj(void)
{
    int i;
    unsigned char *buffer;
    if(!D_0037e908) {
        D_0037e900=16;
        D_0037e904=0x41000;
    }
    if(!D_0037e90c) {
        D_0037e90c=sceSifAllocIopHeap(D_0037e904+64);
        if(!D_0037e90c) {
            debug_printf(D_003c3798,D_0037e904+64);
            for(;;) {}
        }
        debug_printf(D_003c37e0,D_0037e904+64,D_0037e90c);
        D_0037e910=(unsigned char *)(((unsigned)D_0037e90c+64)&~63u);
        D_0037e914=1;
    }
    memset(D_0037e940,0,sizeof(D_0037e940));
    buffer=D_0037e910;
    for(i=0;i<D_0037e900;i++) {
        Slot *p=&D_0037e940[i];
        p->state=0;
        if((unsigned)buffer&63) {
            debug_printf(D_003c3810);
            for(;;) {}
        }
        p->a=sjrmt_uni_create(1,buffer,256);
        buffer+=256;
        if(!p->a) {
            debug_printf(D_003c3840);
            for(;;) {}
        }
        if((unsigned)buffer&63) {
            debug_printf(D_003c3878);
            for(;;) {}
        }
        p->b=sj_uni_create(1,D_0037ec40[i],256);
        if(!p->b) {
            debug_printf(D_003c38a8);
            for(;;) {}
        }
        p->storage.bytes=0x4000;
        p->storage.data=buffer;
        buffer+=0x4000;
        p->b->methods->submit(p->b,0,&p->storage);
        p->pair=sjx_create(p->b,p->a,1);
        if(!p->pair) {
            debug_printf(D_003c38e0);
            for(;;) {}
        }
    }
}
