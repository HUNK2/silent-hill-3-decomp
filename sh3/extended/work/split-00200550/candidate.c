/* Audio setup. Field meanings, callback signatures and sector size
   variable are inferred from the decoder and reader call sites. */
typedef struct {
    char busy,state,mode,limit;
    void *decoder,*reader,*output;
    int unknown10[10],interval,unknown3c;
    short volume;
    int unknown44,step,unknown4c,skip;
    int unknown54[8];
    void *filter;
    int unknown78[5],sectors,end;
} Player;
extern char D_003c1720[];
extern int FUN_001fc0d0(void *),FUN_001fcb20(void *),FUN_001fcb08(void *);
extern int FUN_001fcbb0(void *),FUN_001fcb50(void *),FUN_001fcc28(void *);
extern int FUN_001fcc10(void *),FUN_001fcbe0(void *),FUN_001fcb80(void *);
extern int FUN_001fcb38(void *),FUN_001fcaf0(void *),FUN_001fcc60(void *);
extern void FUN_001f82a0(int,int,char *,int),FUN_001f8128(char *,char *);
extern void FUN_001fe620(Player *),FUN_001fc128(void *,int),FUN_001fd440(void *,int);
extern void FUN_00200120(Player *),FUN_001ffed8(Player *),FUN_00200280(Player *);
extern void FUN_001fd430(void *,void (*)(Player *),Player *);
extern void FUN_001fcab0(void *,void (*)(Player *),Player *);
extern void FUN_001fcac0(void *,int),FUN_001fcae0(void *,int),FUN_001fcad0(void *,int);
extern void FUN_001fbd90(void *,int),FUN_001fbd48(void *,int),FUN_001fbd30(void *,int);
extern void FUN_001fbe30(void *,int),FUN_001fbd60(void *,int),FUN_001f3030(void *,int);
extern void FUN_001fbe40(void *,int),FUN_001fbc50(void *,int);
extern void FUN_001ff658(Player *,int *,int *),FUN_001ff650(Player *,int,int);
extern void FUN_002001a0(Player *);

void FUN_00200550(Player *p)
{
    void *d=p->decoder;
    int rate,channels,loop,unit,total,format,offset;
    int sector=2048;
    char msg[32];
    int left=0,right=0;
    if(FUN_001fc0d0(d)!=2) return;
    channels=FUN_001fcb20(d);
    if(p->limit<channels) {
        FUN_001f82a0(channels,p->limit,msg,16);
        FUN_001f8128(D_003c1720,msg);
        FUN_001fe620(p);
        return;
    }
    rate=FUN_001fcb08(d);
    loop=FUN_001fcbb0(d);
    if(loop>0) p->step=rate/p->interval*3;
    else p->step=rate/p->interval*3/2;
    unit=FUN_001fcb50(d)*2;
    p->step=(p->step+unit)/unit*unit;
    FUN_001fc128(d,p->step);
    if(loop>0) {
        if(p->mode==2) p->skip=0;
        else {
            offset=FUN_001fcc28(d);
            p->skip=sector-offset%sector;
            p->skip%=sector;
            p->sectors=(offset+sector-1)/sector;
            FUN_001fd440(p->reader,p->sectors);
            FUN_001fd430(p->reader,FUN_00200120,p);
        }
        FUN_001fcc10(d);
        p->end=FUN_001fcbe0(d);
        FUN_001fcac0(d,p->end);
        FUN_001fcae0(d,0);
        FUN_001fcad0(d,0);
        FUN_001fcab0(d,FUN_001ffed8,p);
    } else {
        if(p->reader) FUN_001fd440(p->reader,0x7fffffff);
        FUN_001fcac0(d,FUN_001fcb80(d));
        FUN_001fcae0(d,0);
        FUN_001fcad0(d,0);
        FUN_001fcab0(d,FUN_00200280,p);
    }
    rate=FUN_001fcb08(d);
    channels=FUN_001fcb20(d);
    total=FUN_001fcb80(d);
    format=FUN_001fcb38(d);
    FUN_001fbd90(p->output,format);
    FUN_001fbd48(p->output,rate);
    FUN_001fbd30(p->output,channels);
    FUN_001fbe30(p->output,total);
    FUN_001fbd60(p->output,p->volume);
    FUN_001ff658(p,&left,&right);
    if(left||right) FUN_001ff650(p,left,right);
    FUN_002001a0(p);
    if(p->filter) FUN_001f3030(p->filter,rate);
    if(FUN_001fcaf0(d)==2) FUN_001fbe40(p->output,FUN_001fcc60(d));
    FUN_001fbc50(p->output,1);
    p->state=2;
}
