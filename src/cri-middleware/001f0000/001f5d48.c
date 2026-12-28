/* Provisional WAV layout. Caller supplies a complete buffer with valid
   chunk lengths, alignment and nonzero block size. */
typedef signed char Byte;
typedef struct {
    short format, channels;
    int rate, bytesPerSec;
    short block, bits;
} Format;
extern const char *D_0036c578, *D_0036c57c;
extern int memcmp(const void *, const void *, int);
int adxb_read_wav_info(char *data,int length,short *offset,Byte *flag,Byte *bits,
                Byte *stride,Byte *channels,int *rate,int *samples,int *factor,short *type)
{
    int i,size;
    Format *fmt;
    for(i=0;i<length;i++){
        if(!memcmp(data+i,D_0036c578,4)) break;
    }
    if(i==length) return -1;
    if(i&3) return -1;
    fmt=(Format *)(data+i+8);
    if(fmt->format>1) return -1;
    for(i=0;i<length;i++){
        if(!memcmp(data+i,D_0036c57c,4)) break;
    }
    if(i==length) return -1;
    *offset=i+8;
    size=*(int *)(data+i+4);
    *flag=-1;
    *rate=fmt->rate;
    *channels=fmt->channels;
    *bits=fmt->bits;
    *stride=fmt->block;
    *samples=size / *stride;
    *factor=1;
    if(*bits==16) *type=0;
    else if(*bits==8) *type=1;
    else if(*bits==4){
        *stride=*channels*2;
        *factor=4;
        *samples=size/2 / *channels;
        *bits=16;
        *type=2;
    }
    if(!*bits) return -1;
    if(!*stride) return -1;
    if(*channels!=1 && *channels!=2) return -1;
    if(!*rate) return -1;
    return 0;
}
