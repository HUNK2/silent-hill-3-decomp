/* Provisional frame shape. Each DMA transfer moves one row via scratchpad. */
typedef struct { unsigned base; int fields[2], rows, width; } Frame;
extern int DIntr(void);
extern void EIntr(void);
void mpeg_copy_picture_raw8(int *c,Frame *frame)
{
    int stride,size,count,passes;
    unsigned src=frame->base&0xfffffff;
    unsigned base=c[0xd8/4]&0xfffffff;
    int i,j;
    if(c[0x174/4]==3 || !c[0xe0/4]) {
        size=frame->width*384;
        count=size>>4;
        stride=c[0xe0/4]?(c[0xe0/4]>>4)*384:size;
        passes=1;
    } else {
        size=(frame->width>>1)*384;
        count=size>>4;
        stride=(c[0xe0/4]>>4)*192;
        passes=2;
    }
    for(i=0;i<passes;i++) {
        unsigned dst=base;
        for(j=0;j<frame->rows;j++) {
            int enabled=DIntr();
            *(volatile unsigned *)0x1000d480=0;
            *(volatile unsigned *)0x1000d410=src;
            *(volatile unsigned *)0x1000d420=count;
            *(volatile unsigned *)0x1000d400=0x101;
            if(enabled) EIntr();
            while(*(volatile unsigned *)0x1000d400&256) {}
            enabled=DIntr();
            *(volatile unsigned *)0x1000d080=0;
            *(volatile unsigned *)0x1000d010=dst;
            *(volatile unsigned *)0x1000d020=count;
            *(volatile unsigned *)0x1000d000=0x100;
            if(enabled) EIntr();
            while(*(volatile unsigned *)0x1000d000&256) {}
            while(*(volatile unsigned *)0x1000d020) {}
            dst+=stride;
            src+=size;
        }
        base+=c[0xe4/4]*192;
    }
}
