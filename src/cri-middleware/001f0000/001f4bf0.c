/* Audio header interpretation inferred from caller and byte positions.
   Field names and alternate codec behavior are provisional. */
typedef struct {
    short flags,active;
    int tag;
    void *decoder;
    signed char format,bits,channels,block;
    int samples,rate,length;
    short cutoff;
    int loop;
    short start,mode;
    int positions[4],other,params[3],work[2],saved[6],rest[9],cursor,more[2];
    short alternate;
    int reserved[5],handler;
} State;
extern char D_003bfda8[],D_003bfdc8[];
extern int adx_read_basic_info(void *,int,short *,signed char *,signed char *,signed char *,signed char *,int *,int *,int *);
extern void cri_error_report_pair(char *,char *);
extern int adx_read_version(void *,int,unsigned char *,unsigned char *);
extern int adxb_select_key(State *,int,int,int,short *,short *,short *);
extern void adxdec_set_key(void *,int,int,int);
extern int adx_read_cutoff(void *,int,short *),adx_read_history(void *,int,short *,short *);
extern void adxdec_set_coefficients(void *,int,int),adxdec_set_history(void *,short *,short *);
extern int adx_read_loop_info(void *,int,int *,short *,short *,int *,int *,int *,int *);
int ADXB_DecodeHeaderAdx(State *s,void *data,int size)
{
    short h1[2],h2[2];
    short header;
    unsigned char major,minor;
    short a,b,c;
    s->active=1;
    if(adx_read_basic_info(data,size,&header,&s->format,&s->bits,&s->block,&s->channels,
                    &s->rate,&s->length,&s->samples)<0) return 0;
    if(s->format>=5) {
        if(!s->handler) {
            cri_error_report_pair(D_003bfda8,D_003bfdc8);
            return 0;
        }
        s->bits=8;
        s->block=s->channels*192;
        s->samples=96;
        s->alternate=10;
    } else {
        if(adx_read_version(data,size,&major,&minor)<0) return 0;
        if(adxb_select_key(s,major,minor,s->length,&a,&b,&c)<0) return 0;
        adxdec_set_key(s->decoder,a,b,c);
        if(adx_read_cutoff(data,size,&s->cutoff)<0) return 0;
        if(adx_read_history(data,size,h1,h2)<0) return 0;
        adxdec_set_coefficients(s->decoder,s->rate,s->cutoff);
        adxdec_set_history(s->decoder,h1,h2);
        adx_read_loop_info(data,size,&s->loop,&s->start,&s->mode,&s->positions[0],&s->positions[1],&s->positions[2],&s->positions[3]);
        s->alternate=0;
    }
    s->saved[0]=s->channels;
    s->saved[1]=s->block;
    s->saved[2]=s->samples;
    s->saved[3]=s->params[0];
    s->saved[4]=s->params[1];
    s->saved[5]=s->params[2];
    s->cursor=0;
    return header;
}
