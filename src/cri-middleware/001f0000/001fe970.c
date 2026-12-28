/* Player time conversion. State names, offset units and the meaning
   of the two clock selectors remain provisional. */
typedef struct {
    char busy,state;
    void *decoder;
    char unknown08[0x6a],paused;
    char unknown73[0x15];
    int offset;
    int unknown8c[4];
    unsigned base;
    int tick;
} Player;
extern char D_003c0fd0[];
extern int D_003781c8,D_003781d4,D_003781fc,D_0036f0e0;
extern float D_00378200;
extern void cri_error_report(char *);
extern void adxt_get_played_samples(Player *,int *,int *),adxt_count_time_resync(void);
extern int adxsjd_get_total_samples(void *),adxsjd_get_sampling_rate(void *),adxsjd_get_output_bits_per_sample(void *);

/* The recursive call targets this routine's own address. The external
   symbol records the call site for the standalone linked comparison. */
extern void ADXT_GetTime(Player *,int *,int *);
void get_player_time(Player *p,int *time,int *scale)
{
    int samples,rate;
    if(!p || !time || !scale) {
        cri_error_report(D_003c0fd0);
        return;
    }
    if(!D_003781c8) {
        adxt_get_played_samples(p,time,scale);
        return;
    }
    D_00378200=0;
    if(p->state==3 || p->state==4) {
        if(!p->paused) *time=(D_0036f0e0-p->tick)*100+p->base;
        else *time=p->base;
        adxt_get_played_samples(p,&samples,&rate);
        D_00378200=((float)samples/rate-(float)*time/D_003781fc)*1000.0f;
        if(D_00378200>60.0f || D_00378200< -60.0f) {
            if(D_003781d4==1) {
                int saved=D_003781c8;
                D_003781c8=0;
                ADXT_GetTime(p,&samples,&rate);
                D_003781c8=saved;
                adxt_count_time_resync();
            }
            p->base=(unsigned)((float)samples/rate*D_003781fc);
            p->tick=D_0036f0e0;
        }
    } else if(p->state==5) {
        samples=adxsjd_get_total_samples(p->decoder);
        rate=adxsjd_get_sampling_rate(p->decoder);
        samples*=16/adxsjd_get_output_bits_per_sample(p->decoder);
        *time=(int)((float)samples/rate*D_003781fc);
        *time+=p->base+1;
    } else *time=0;
    *time+=p->offset;
    *scale=D_003781fc;
}
