/* Provisional per-channel peak meter and ring-buffer interfaces. */
typedef struct { void *data; int bytes,other[2]; } Chunk;
typedef struct Port Port;
typedef struct {
    void (*other[6])(void);
    void (*get)(Port *,int,int,Chunk *);
    void (*skip)(void);
    void (*put)(Port *,int,Chunk *);
    int (*available)(Port *,int);
} Ops;
struct Port { Ops *ops; };
typedef struct {
    int state;
    Port *input[2],*output[2];
    int position[2],channels,rate;
    float interval;
    int field28,total;
} Meter;
typedef struct { int peak,position,rate,length; } Record;
void cri_peak_meter_process(Meter *m)
{
    int ch,frames,i,n,peak,done,j,value,count,available;
    Chunk in,out;
    short *sample;
    Record *record;
    n=m->rate*m->interval;
    for(ch=0;ch<m->channels;ch++){
        frames=m->input[ch]->ops->available(m->input[ch],1)/2/n;
        count=m->output[ch]->ops->available(m->output[ch],0)/16;
        if(frames<count) count=frames;
        for(i=0;i<count;i++){
            done=0;
            peak=0;
            while(done<n){
                m->input[ch]->ops->get(m->input[ch],1,(n-done)*2,&in);
                sample=in.data;
                available=in.bytes/2;
                for(j=0;j<available;j++){
                    value=*sample++;
                    if(value<0) value=-value;
                    if(value>peak) peak=value;
                }
                done+=available;
                m->input[ch]->ops->put(m->input[ch],0,&in);
            }
            m->output[ch]->ops->get(m->output[ch],0,16,&out);
            if(!out.bytes) for(;;){}
            record=out.data;
            record->peak=peak;
            record->position=m->position[ch];
            record->rate=m->rate;
            record->length=n;
            m->output[ch]->ops->put(m->output[ch],1,&out);
            m->position[ch]+=n;
            m->total++;
        }
    }
}
