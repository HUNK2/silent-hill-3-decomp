/* Inferred AU file header parser. Input must contain all fixed fields
   and a nonzero channel count. Encoding names are provisional. */
typedef unsigned char Byte;
static inline unsigned word(Byte *p)
{
    return p[0]|(p[1]<<8)|(p[2]<<16)|(p[3]<<24);
}
static inline unsigned swap(unsigned x)
{
    return (x>>24)|((x>>8)&0xff00)|((x<<8)&0xff0000)|(x<<24);
}
static inline int signedSwap(int x)
{
    return (((unsigned)x>>24)|(x<<24))|(((x<<8)&0xff0000)|((x>>8)&0xff00));
}
Byte *adxb_find_au_data(Byte *data,int len,int *rate,int *channels,int *bits,int *samples,int *type)
{
    Byte *p=data;
    unsigned magic,encoding;
    int size,offset;
    magic=word(p);p+=4;
    if(magic!=0x0064732e && magic!=0x646e732e) return 0;
    offset=word(p);p+=4;
    offset=swap(offset);
    if(len<offset) return 0;
    size=word(p);p+=4;
    size=swap(size);
    encoding=word(p);p+=4;
    encoding=swap(encoding);
    switch(encoding){
    case 1: *type=2;*bits=8;break;
    case 2: *type=1;*bits=8;break;
    case 3: *type=0;*bits=16;break;
    default: return 0;
    }
    *rate=signedSwap(word(p));p+=4;
    *channels=signedSwap(word(p));
    if(*type==2) *samples=size / *channels;
    else if(*type==1) *samples=size / *channels;
    else if(*type==0) *samples=size/2 / *channels;
    else *samples=0x7fff0000;
    return data+offset;
}
