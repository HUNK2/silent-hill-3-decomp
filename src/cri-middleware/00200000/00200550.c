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
extern int adxsjd_get_status(void *),adxsjd_get_num_channels(void *),adxsjd_get_sampling_rate(void *);
extern int adxsjd_get_loop_flag(void *),adxsjd_get_block_samples(void *),adxsjd_get_loop_end_byte(void *);
extern int adxsjd_get_loop_end_sample(void *),adxsjd_get_loop_start_sample(void *),adxsjd_get_total_samples(void *);
extern int adxsjd_get_output_bits_per_sample(void *),adxsjd_get_format_type(void *),adxsjd_get_header_buffer(void *);
extern void cri_numbers_to_text(int,int,char *,int),cri_error_report_pair(char *,char *);
extern void ADXT_Stop(Player *),adxsjd_set_max_decode_samples(void *,int),adxstm_set_end_sector(void *,int);
extern void adxt_seek_loop_start(Player *),adxt_trap_loop_start(Player *),adxt_trap_next_header(Player *);
extern void adxstm_set_end_callback(void *,void (*)(Player *),Player *);
extern void adxsjd_set_trap_callback(void *,void (*)(Player *),Player *);
extern void adxsjd_set_trap_num_samples(void *,int),adxsjd_set_trap_bytes(void *,int),adxsjd_set_trap_count(void *,int);
extern void adxrna_set_bits_per_sample(void *,int),adxrna_set_sampling_rate(void *,int),adxrna_set_num_channels(void *,int);
extern void adxrna_set_total_samples(void *,int),adxrna_set_volume(void *,int),cri_peak_meter_set_sample_rate(void *,int);
extern void adxrna_set_stream_header(void *,int),adxrna_set_transfer_switch(void *,int);
extern void FUN_001ff658(Player *,int *,int *),FUN_001ff650(Player *,int,int);
extern void adxt_apply_output_pan(Player *);

void adxt_stat_decinfo(Player *p)
{
    void *d=p->decoder;
    int rate,channels,loop,unit,total,format,offset;
    int sector=2048;
    char msg[32];
    int left=0,right=0;
    if(adxsjd_get_status(d)!=2) return;
    channels=adxsjd_get_num_channels(d);
    if(p->limit<channels) {
        cri_numbers_to_text(channels,p->limit,msg,16);
        cri_error_report_pair(D_003c1720,msg);
        ADXT_Stop(p);
        return;
    }
    rate=adxsjd_get_sampling_rate(d);
    loop=adxsjd_get_loop_flag(d);
    if(loop>0) p->step=rate/p->interval*3;
    else p->step=rate/p->interval*3/2;
    unit=adxsjd_get_block_samples(d)*2;
    p->step=(p->step+unit)/unit*unit;
    adxsjd_set_max_decode_samples(d,p->step);
    if(loop>0) {
        if(p->mode==2) p->skip=0;
        else {
            offset=adxsjd_get_loop_end_byte(d);
            p->skip=sector-offset%sector;
            p->skip%=sector;
            p->sectors=(offset+sector-1)/sector;
            adxstm_set_end_sector(p->reader,p->sectors);
            adxstm_set_end_callback(p->reader,adxt_seek_loop_start,p);
        }
        adxsjd_get_loop_end_sample(d);
        p->end=adxsjd_get_loop_start_sample(d);
        adxsjd_set_trap_num_samples(d,p->end);
        adxsjd_set_trap_bytes(d,0);
        adxsjd_set_trap_count(d,0);
        adxsjd_set_trap_callback(d,adxt_trap_loop_start,p);
    } else {
        if(p->reader) adxstm_set_end_sector(p->reader,0x7fffffff);
        adxsjd_set_trap_num_samples(d,adxsjd_get_total_samples(d));
        adxsjd_set_trap_bytes(d,0);
        adxsjd_set_trap_count(d,0);
        adxsjd_set_trap_callback(d,adxt_trap_next_header,p);
    }
    rate=adxsjd_get_sampling_rate(d);
    channels=adxsjd_get_num_channels(d);
    total=adxsjd_get_total_samples(d);
    format=adxsjd_get_output_bits_per_sample(d);
    adxrna_set_bits_per_sample(p->output,format);
    adxrna_set_sampling_rate(p->output,rate);
    adxrna_set_num_channels(p->output,channels);
    adxrna_set_total_samples(p->output,total);
    adxrna_set_volume(p->output,p->volume);
    FUN_001ff658(p,&left,&right);
    if(left||right) FUN_001ff650(p,left,right);
    adxt_apply_output_pan(p);
    if(p->filter) cri_peak_meter_set_sample_rate(p->filter,rate);
    if(adxsjd_get_format_type(d)==2) adxrna_set_stream_header(p->output,adxsjd_get_header_buffer(d));
    adxrna_set_transfer_switch(p->output,1);
    p->state=2;
}
