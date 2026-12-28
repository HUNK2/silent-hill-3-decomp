/* Inferred transfer and callback payloads. Only the event tag is observed. */
typedef struct { int tag; int payload[7]; } Event;
typedef struct { unsigned count, address; } Transfer;
typedef struct { unsigned address; int fields[2]; int width,height; } Frame;
extern int mpeg_dispatch_callback(int,Event *);
extern void mpeg_ipu_send_command(int *,int);
extern int mpeg_on_csc_input_dma_end(int,Transfer *);
extern int AddDmacHandler2(int,int (*)(int,Transfer *),int,Transfer *);
extern int EnableDmac(int);
extern int DIntr(void);
extern void EIntr(void);
extern void mpeg_convert_blocks_to_rgb(int *,int,int);
extern void mpeg_convert_large_picture_to_rgb(int *,int,int);
extern int DisableDmac(int);
extern int RemoveDmacHandler(int,int);
void mpeg_convert_picture_to_rgb32(int *c,Frame *f)
{
    Event e;
    Transfer t;
    int n=f->width*f->height;
    int small;
    int id,enabled;
    e.tag=2;
    mpeg_dispatch_callback(c[0x858/4],&e);
    if(*(volatile int *)0x10002010&0x4000)
        *(volatile int *)0x10002010=0x40000000;
    small=n<1024;
    while(*(volatile int *)0x10002010<0) {}
    mpeg_ipu_send_command(c,0);
    while(*(volatile int *)0x10002010<0) {}
    t.count=n*24;
    t.address=f->address&0xfffffff;
    if(t.count>65535) {
        id=AddDmacHandler2(4,mpeg_on_csc_input_dma_end,0,&t);
        *(volatile unsigned *)0x1000e010=16;
        EnableDmac(4);
        enabled=DIntr();
        *(volatile unsigned *)0x1000b410=t.address;
        *(volatile unsigned *)0x1000b420=65535;
        *(volatile unsigned *)0x1000b400=0x101;
        if(enabled) EIntr();
        t.address=(t.address+0xffff0)&0xfffffff;
        t.count-=65535;
        if(small) mpeg_convert_blocks_to_rgb(c,c[0xd8/4],n);
        else mpeg_convert_large_picture_to_rgb(c,c[0xd8/4],n);
        DisableDmac(4);
        RemoveDmacHandler(4,id);
    } else {
        enabled=DIntr();
        *(volatile unsigned *)0x1000b410=f->address&0xfffffff;
        *(volatile unsigned *)0x1000b420=t.count;
        *(volatile unsigned *)0x1000b400=0x101;
        if(enabled) EIntr();
        t.count=0;
        if(small) mpeg_convert_blocks_to_rgb(c,c[0xd8/4],n);
        else mpeg_convert_large_picture_to_rgb(c,c[0xd8/4],n);
    }
    e.tag=3;
    mpeg_dispatch_callback(c[0x858/4],&e);
}
