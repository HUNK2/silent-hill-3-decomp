/* Inferred command channel structures; callbacks and register value types provisional. */
typedef void (*Handler)(void *,void *);
typedef struct { Handler handler; void *arg; } Slot;
typedef struct {
    unsigned buffer,aux;
    unsigned peer;
    Slot *slots;
    int count;
    Slot *user;
    int users;
    int *regs;
} Channel;
typedef struct { unsigned hdr[3], option; void *address; } Message;
extern int D_00349510;
extern char D_003c9900[],D_003c9980[];
extern Message D_003c99c0;
extern int D_003c99d4;
extern Channel D_003c99d8;
extern Slot D_003c9a00[32];
extern int D_003c9b00[32];
extern int DIntr(void);
extern void EIntr(void);
extern void sif_cmd_on_change_address(void *,void *);
extern void sif_cmd_on_set_sreg(void *,void *);
extern void FlushCache(int);
extern void sceSifSetDChain(void);
extern int sif_cmd_interrupt_handler(void);
extern int AddDmacHandler(int,int (*)(void),int);
extern int EnableDmac(int);
extern unsigned sceSifGetReg(unsigned);
extern int sceSifSetReg(unsigned,unsigned);
extern int sceSifSendCmd(unsigned,Message *,int,void *,void *,int);
void sceSifInitCmd(void)
{
    int i;
    DIntr();
    if(D_00349510) {
        EIntr();
        return;
    }
    D_00349510=1;
    D_003c99d8.buffer=(unsigned)D_003c9900|0x20000000;
    D_003c99d8.aux=(unsigned)D_003c9980|0x20000000;
    D_003c99d8.peer=0;
    D_003c99d8.slots=D_003c9a00;
    D_003c99d8.count=32;
    D_003c99d8.user=0;
    D_003c99d8.users=0;
    D_003c99d8.regs=D_003c9b00;
    for(i=0;i<32;i++) {
        D_003c9a00[i].handler=0;
        D_003c9a00[i].arg=0;
    }
    for(i=0;i<32;i++) D_003c9b00[i]=0;
    D_003c9a00[0].handler=sif_cmd_on_change_address;
    D_003c9a00[1].handler=sif_cmd_on_set_sreg;
    D_003c9a00[0].arg=&D_003c99d8;
    D_003c9a00[1].arg=&D_003c99d8;
    EIntr();
    FlushCache(0);
    if(*(volatile unsigned *)0x1000e010&32)
        *(volatile unsigned *)0x1000e010=i;
    if(!(*(volatile unsigned *)0x1000c000&256))
        sceSifSetDChain();
    D_003c99d4=AddDmacHandler(5,sif_cmd_interrupt_handler,0);
    EnableDmac(5);
    D_003c99d8.peer=sceSifGetReg(0x80000000);
    if(D_003c99d8.peer) {
        D_003c99c0.address=D_003c9900;
        sceSifSendCmd(0x80000000,&D_003c99c0,20,0,0,0);
        return;
    }
    while(!(sceSifGetReg(4)&0x20000)) {}
    D_003c99d8.peer=sceSifGetReg(2);
    sceSifSetReg(0x80000000,D_003c99d8.peer);
    sceSifSetReg(0x80000001,(unsigned)&D_003c99d8);
    D_003c99c0.address=D_003c9900;
    D_003c99c0.option=0;
    sceSifSendCmd(0x80000002,&D_003c99c0,20,0,0,0);
}



