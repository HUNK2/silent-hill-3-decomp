/* Provisional context and arena layouts, word indices from observed stores. */
typedef int Word;
typedef long long Time;
typedef struct {
    int flags, count, mode;
    Time times[6];
    Word *work;
} Context;
extern void *memset(void *,int,unsigned);
extern void mpeg_report_error(void *,char *);
extern char D_003bbfc0[];
extern void mpeg_arena_init(void *,void *,unsigned);
extern void *mpeg_arena_alloc(void *,void *,int,int);
extern void mpeg_init_scratchpad_layout(void *);
extern void sceMpegReset(Context *);
extern int mpeg_clear_reference_frames(Context *);
extern void mpeg_arena_save_mark(void *);
extern void mpeg_default_stop_dma_callback(void *);
extern void mpeg_default_restart_dma_callback(void *);

int sceMpegCreate(Context *ctx, char *buffer, unsigned bytes)
{
    Word *w;
    Word *arena;
    unsigned remaining;
    void *block;
    memset(buffer,0,bytes);
    w=(Word *)(((unsigned)buffer+3)>>2<<2);
    remaining = bytes - ((char *)w-buffer);
    if(remaining<0x10c0) {
        mpeg_report_error(w,D_003bbfc0);
        return 0;
    }
    ctx->work=w;
    arena=w+0x108/4;
    mpeg_arena_init(arena,w+0x10c0/4,remaining-0x10c0);
    ctx->flags=0;
    ctx->count=0;
    ctx->mode=0;
    ctx->times[0]=-1;
    ctx->times[1]=-1;
    ctx->times[2]=0;
    ctx->times[3]=-1;
    ctx->times[4]=-1;
    ctx->times[5]=0;
    w[45]=0; w[46]=0; w[47]=0; w[48]=0;
    w[49]=0; w[50]=0; w[51]=0; w[52]=0;
    w[53]=0; w[54]=0; w[55]=0; w[56]=0;
    w[57]=0; w[58]=0; w[62]=0;
    w[3]=0; w[5]=0; w[11]=0; w[13]=0; w[15]=0;
    *(Time *)(w+60)=-1;
    w[7]=(Word)mpeg_default_stop_dma_callback;
    w[9]=(Word)mpeg_default_restart_dma_callback;
    block=mpeg_arena_alloc(w,arena,0x600,8);
    w[18]=0; w[63]=0; w[64]=0; w[65]=0;
    w[28]=0;
    *(Time *)(w+30)=0;
    w[32]=-1;
    *(Time *)(w+34)=0;
    w[36]=0; w[43]=0;
    w[37]=-1; w[38]=-1; w[39]=-1;
    w[0x858/4]=(Word)ctx;
    w[17]=(Word)block;
    w[44]=1;
    mpeg_init_scratchpad_layout(w);
    sceMpegReset(ctx);
    mpeg_clear_reference_frames(ctx);
    w[110]=(Word)(w+0x1e8/4);
    w[111]=(Word)(w+0x250/4);
    w[113]=(Word)(w+0x2b8/4);
    w[114]=(Word)(w+0x320/4);
    w[115]=(Word)(w+0x388/4);
    w[117]=(Word)(w+0x3f0/4);
    w[118]=(Word)(w+0x458/4);
    w[119]=(Word)(w+0x4c0/4);
    w[121]=(Word)(w+0x528/4);
    mpeg_arena_save_mark(arena);
    w[0x850/4]=-1;
    w[0x84c/4]=0;
    w[0x81c/4]=0x70003600;
    w[0x854/4]=0;
    /* Caller ignores result and the success path has no explicit return. */
}
