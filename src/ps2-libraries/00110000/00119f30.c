/* Provisional MPEG macroblock flags, DCT and prediction state. */
extern char D_003bbe50[];
extern int mpeg_ipu_decode_vlc(int *,int);
extern void mpeg_report_error(int *,char *);
extern int mpeg_get_bits(int *,int);
extern void mpeg_decode_motion_vectors(int *,int *,int *,int *,int,int,int,int,int,int,int);
extern void mpeg_decode_motion_vector(int *,int *,int *,int,int,int,int,int);
extern void mpeg_skip_bits(int *,int);
extern void mpeg_start_dma_from_ipu(int,int);
extern void mpeg_ipu_wait_idle(int *);
extern void mpeg_ipu_send_command(int *,unsigned);
int mpeg_decode_macroblock(int *c,int *flags,int *motion,int *dct,int *pred,int *field,int *delta)
{
    int count,format,dual,scale;
    volatile unsigned *control=(volatile unsigned *)0x10002010;
    *control=(*control&0xf8ffffff)|(c[84]<<24);
    *flags=mpeg_ipu_decode_vlc(c,1);
    if(!*flags) {
        mpeg_report_error(c,D_003bbe50);
        c[71]=1;
        return 0;
    }
    if(*flags&12) {
        if(c[93]==3&&c[95]) *motion=2;
        else *motion=mpeg_get_bits(c,2);
    } else if((*flags&1)&&c[96]) {
        *motion=c[93]==3?2:1;
    }
    if(c[93]==3) {
        count=*motion==1?2:1;
        format=*motion==2;
    } else {
        count=*motion==2?2:1;
        format=0;
    }
    dual=*motion==3;
    scale=!format && c[93]==3;
    *dct=c[93]==3 && !c[95] && (*flags&3)?mpeg_get_bits(c,1):0;
    if(*flags&16) c[109]=mpeg_get_bits(c,5);
    if((*flags&8)||((*flags&1)&&c[96])) {
        if(c[530]) mpeg_decode_motion_vectors(c,pred,delta,field,0,count,format,c[89]-1,c[90]-1,dual,scale);
        else mpeg_decode_motion_vector(c,pred,delta,c[86]-1,c[86]-1,0,0,c[85]);
    }
    if(c[71]) return 0;
    if(*flags&4) {
        if(c[530]) mpeg_decode_motion_vectors(c,pred,delta,field,1,count,format,c[91]-1,c[92]-1,0,scale);
        else mpeg_decode_motion_vector(c,pred+2,delta,c[88]-1,c[88]-1,0,0,c[87]);
    }
    if(c[71]) return 0;
    if((*flags&1)&&c[96]) mpeg_skip_bits(c,1);
    if(*flags&3) {
        mpeg_start_dma_from_ipu(c[0x594/4+80*c[516]],768);
        mpeg_ipu_wait_idle(c);
        mpeg_ipu_send_command(c,0x20000000|((*flags&1)<<27)|(c[108]<<26)|(*dct<<25)|(c[109]<<16));
    } else c[0x6cc/4+80*c[516]]=1;
    c[108]=0;
    if(c[71]) return 0;
    if(!(*flags&1)) c[108]=1;
    if((*flags&1)&&!c[96]) {
        pred[0]=pred[1]=pred[4]=pred[5]=0;
        pred[2]=pred[3]=pred[6]=pred[7]=0;
    }
    if(c[84]==2&&!(*flags&9)) {
        pred[0]=pred[1]=pred[4]=pred[5]=0;
        if(c[93]==3) *motion=2;
        else {
            *motion=1;
            *field=c[93]==2?1:0;
        }
    }
    return 1;
}
