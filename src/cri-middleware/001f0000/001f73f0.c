/* Inferred stereo block decoder. Table meaning and history layout provisional. */
extern float D_003c05d0[], D_003c09d0[];
typedef unsigned char Byte;
typedef union { unsigned short word; Byte b[2]; } Header;
static inline short read_header(Byte *p) {
    Header *h=(Header *)p;
    return (h->b[1]|((h->word<<8)&~255));
}
int adx_decode_stereo_mixed(Byte *data,int count,short *left,short *lh,short *right,short *rh,short ca,short cb)
{
    float r, l, pl, pr;
    float a,b;
    int i;
    Byte *next;
    l=lh[0]<<16; pl=lh[1]<<16; r=rh[0]<<16; pr=rh[1]<<16;
    next=data;
    a=(ca<<4)*(1.f/65536); b=(cb<<4)*(1.f/65536);
    for(i=0;i<count/2;i++){
        Byte *p=next;
        short x;
        float ls,rs,n,m;
        int j;
        next+=18;
        x=read_header(p);
        if(x&0x8000) return i*2;
        ls=(x&8191)+1;
        x=read_header(next);
        if(x&0x8000) return i*2;
        rs=(x&8191)+1;
        p+=2;next+=2;
        for(j=0;j<32;j+=2){
            int u=*p++,v=*next++;
            float l0=D_003c05d0[u],r0=D_003c05d0[v];
            n=a*l+b*pl+l0*ls;
            m=a*r+b*pr+r0*rs;
            pl=l;pr=r;l=n;r=m;
            *left++=*right++=(int)((l+r)*0.7f)>>16;
            l0=D_003c09d0[u];r0=D_003c09d0[v];
            n=a*l+b*pl+l0*ls;
            m=a*r+b*pr+r0*rs;
            pl=l;pr=r;l=n;r=m;
            *left++=*right++=(int)((l+r)*0.7f)>>16;
        }
    }
    lh[0]=(int)l>>16;lh[1]=(int)pl>>16;
    rh[0]=(int)r>>16;rh[1]=(int)pr>>16;
    return count;
}
