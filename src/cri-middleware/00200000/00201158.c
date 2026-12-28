typedef struct {
    char busy,state,mode,limit;
    void *decoder,*reader,*output;
    int unknown10[10],interval,unknown3c;
    short volume;
    int unknown44,step,unknown4c,skip;
    int unknown54[8];
    void *filter;
    int unknown78[5],sectors,end;
} Player_0;
extern char D_003c1720[];
extern int adxsjd_get_status(void *);
extern int adxsjd_get_num_channels(void *);
extern int adxsjd_get_sampling_rate(void *);
extern int adxsjd_get_loop_flag(void *);
extern int adxsjd_get_block_samples(void *);
extern int adxsjd_get_loop_end_byte(void *);
extern int adxsjd_get_loop_end_sample(void *);
extern int adxsjd_get_loop_start_sample(void *);
extern int adxsjd_get_total_samples(void *);
extern int adxsjd_get_output_bits_per_sample(void *);
extern int adxsjd_get_format_type(void *);
extern int adxsjd_get_header_buffer(void *);
extern void cri_numbers_to_text(int,int,char *,int);
extern void cri_error_report_pair(char *,char *);
extern void ADXT_Stop(Player_0 *);
extern void adxsjd_set_max_decode_samples(void *,int);
extern void adxstm_set_end_sector(void *,int);
extern void adxt_seek_loop_start(Player_0 *);
extern void adxt_trap_loop_start(Player_0 *);
extern void adxt_trap_next_header(Player_0 *);
extern void adxstm_set_end_callback(void *,void (*)(Player_0 *),Player_0 *);
extern void adxsjd_set_trap_callback(void *,void (*)(Player_0 *),Player_0 *);
extern void adxsjd_set_trap_num_samples(void *,int);
extern void adxsjd_set_trap_bytes(void *,int);
extern void adxsjd_set_trap_count(void *,int);
extern void adxrna_set_bits_per_sample(void *,int);
extern void adxrna_set_sampling_rate(void *,int);
extern void adxrna_set_num_channels(void *,int);
extern void adxrna_set_total_samples(void *,int);
extern void adxrna_set_volume(void *,int);
extern void cri_peak_meter_set_sample_rate(void *,int);
extern void adxrna_set_stream_header(void *,int);
extern void adxrna_set_transfer_switch(void *,int);
extern void FUN_001ff658(Player_0 *,int *,int *);
extern void FUN_001ff650(Player_0 *,int,int);
extern void adxt_apply_output_pan(Player_0 *);

/* SH3_CONTEXT 0x00200550 */
void adxt_stat_decinfo(Player_0 *p)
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

typedef struct { void *data; unsigned size; } Range_1;
typedef struct Channel_1 Channel_1;
typedef struct {
    char reserved[0x18];
    void (*acquire)(Channel_1 *, int, int, Range_1 *);
    void (*release)(Channel_1 *, int, Range_1 *);
    void (*submit)(Channel_1 *, int, Range_1 *);
} ChannelOps_1;
struct Channel_1 {
    const ChannelOps_1 *ops;
};

typedef struct {
    char reserved0, state;
    void *source;
    int reserved1, device;
    char reserved2[8];
    Channel_1 *channels[2];
    char reserved3[0x28];
    int limit;
    char reserved4[0x24];
    signed char ready, requested, paused;
    char reserved5[0x29];
    int cursor, frame;
} Context_1;

extern volatile int D_0036f0e0[];
extern int adxrna_get_num_data(int);
extern int adxrna_get_num_room(int);
extern void adxrna_set_play_switch(int, int);
extern int ADXT_GetNumChan(Context_1 *);
extern void *memset(void *, int, unsigned);

/* SH3_CONTEXT 0x002008b8 */
void adxt_stat_prep(Context_1 *context)
{
    int device = context->device;
    void *source = context->source;
    int position = adxrna_get_num_data(device);
    int buffered = adxrna_get_num_room(device);

    if ((position >= context->limit * 2 ||
         adxsjd_get_block_samples(source) >= buffered ||
         adxsjd_get_status(context->source) == 3)) {
        if (!context->ready) {
            if (!context->paused) {
                adxrna_set_play_switch(device, 1);
                context->cursor = 0;
                context->frame = D_0036f0e0[0];
            }
            context->state = 3;
        }
        context->requested = 1;
    }

    if (adxsjd_get_status(context->source) == 3) {
        int count = ADXT_GetNumChan(context);
        int size = context->limit * count * 2;
        if (count > 0) {
            Channel_1 **channel = context->channels;
            unsigned remaining = count;
            do {
                Range_1 range;
                Channel_1 *ch = *channel++;
                ch->ops->acquire(ch, 0, size, &range);
                memset(range.data, 0, range.size);
                ch->ops->submit(ch, 1, &range);
            } while (--remaining != 0);
        }
    }
}

typedef struct Source_2 Source_2;
typedef struct {
    char reserved[0x24];
    int (*position)(Source_2 *, int);
} SourceOps_2;
struct Source_2 {
    SourceOps_2 *ops;
};

typedef struct {
    char reserved0, state;
    char reserved1[2];
    void *decoder;
    char reserved2[0x10];
    Source_2 *sources[8];
    char reserved3[0x70];
    int offset;
} Context_2;

extern int D_00378210;
extern int D_00378214;

/* SH3_CONTEXT 0x00200a30 */
void adxt_stat_playing(Context_2 *context)
{
    int count, i;

    if (adxsjd_get_status(context->decoder) == 3) {
        count = adxsjd_get_num_channels(context->decoder);
        D_00378210 = count;
        for (i = 0; i < count; i++) {
            Source_2 *source = context->sources[i];

            D_00378214 = source->ops->position(source, 1);
            if (D_00378214 >= 64)
                break;
        }
        if (i == count) {
            context->offset = 0;
            context->state = 4;
        }
    }
}

typedef struct { void *data; unsigned bytes; } Block_3;
typedef struct Channel_3 Channel_3;
typedef struct {
    void (*reserved[6])(void);
    void (*acquire)(Channel_3 *,int,unsigned,Block_3 *);
    void (*release)(Channel_3 *,int,Block_3 *);
    void (*submit)(Channel_3 *,int,Block_3 *);
    unsigned (*available)(Channel_3 *,int);
} Methods_3;
struct Channel_3 { Methods_3 *methods; };
typedef struct {
    unsigned char enabled,state;
    int source,info,device,other[2];
    Channel_3 *channels[2];
    int fields[10];
    unsigned limit;
    int counters[23];
    unsigned cursor;
} Stream_3;
extern int D_00378218;
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void sj_split_chunk(Block_3 *,unsigned,Block_3 *,Block_3 *);
extern void ps2rna_set_stop_flag(int,int);

/* SH3_CONTEXT 0x00200af0 */
void adxt_stat_decend(Stream_3 *s)
{
    Block_3 blocks[2], rest[2];
    int i, count, maximum;
    unsigned samples;
    D_00378218 = adxrna_get_num_data(s->device);
    count = adxsjd_get_num_channels(s->source);
    cri_lock_enter();
    samples = s->limit;
    for (i=0; i<count; ++i) {
        Channel_3 *ch = s->channels[i];
        ch->methods->acquire(ch,0,samples*2,&blocks[i]);
        if (blocks[i].bytes/2 < samples)
            samples = blocks[i].bytes/2;
    }
    for (i=0; i<count; ++i) {
        sj_split_chunk(&blocks[i],samples*2,&blocks[i],&rest[i]);
        memset(blocks[i].data,0,blocks[i].bytes);
        s->channels[i]->methods->submit(s->channels[i],1,&blocks[i]);
        s->channels[i]->methods->release(s->channels[i],0,&rest[i]);
    }
    s->cursor += samples;
    cri_lock_leave();
    maximum = 0;
    for (i=0; i<count; ++i) {
        Channel_3 *ch = s->channels[i];
        int available = ch->methods->available(ch,1)/2;
        if (available >= maximum) maximum = available;
    }
    if ((int)(maximum + adxrna_get_num_data(s->device) - s->cursor) <= 0) {
        adxrna_set_transfer_switch(s->device,0);
        adxrna_set_play_switch(s->device,0);
        ps2rna_set_stop_flag(s->device,1);
        s->state=5;
    }
}

typedef struct { unsigned char flags; signed char mode; } State_4;
extern const char D_003c1778[];
extern void cri_error_report(const char *);
extern void adxt_stat_playend();
extern void adxt_notify_input_end(State_4 *);
extern void adxt_check_read_error(State_4 *);

void ADXT_ExecHndl(State_4 *state)
{
    if (!state) {
        cri_error_report(D_003c1778);
        return;
    }
    if (state->mode == 3)
        adxt_stat_playing(state);
    else if (state->mode == 1)
        adxt_stat_decinfo(state);
    else if (state->mode == 2)
        adxt_stat_prep(state);
    else if (state->mode == 4)
        adxt_stat_decend(state);
    else if (state->mode == 5)
        adxt_stat_playend();
    adxt_notify_input_end(state);
    adxt_check_read_error(state);
}
