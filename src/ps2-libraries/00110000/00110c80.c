/* Likely multiple-precision multiplication in the decimal conversion library.
   Assumes little-endian low/high half accesses (compiler alias convention),
   positive normalized word counts, adequate allocation and no overflow in lengths. */
typedef unsigned Word;
typedef unsigned short Half;
typedef struct Bigint {
    struct Bigint *next;
    int k, maxwds, sign, wds;
    Word x[1];
} Bigint;
extern Bigint *_Balloc(void *,int);
Bigint *libc_multiply(void *ctx,Bigint *a,Bigint *b)
{
    Bigint *c;
    int k,wa,wb,wc;
    Word *x,*xa,*xae,*xb,*xbe,*xc,*xc0;
    Word y,z,carry;
    if(a->wds<b->wds){
        c=a;
        a=b;
        b=c;
    }
    k=a->k;
    wa=a->wds;
    wb=b->wds;
    wc=wa+wb;
    if(wc>a->maxwds) k++;
    c=_Balloc(ctx,k);
    for(x=c->x,xa=x+wc;x<xa;) *x++=0;
    xa=a->x;
    xae=xa+wa;
    xb=b->x;
    xbe=xb+wb;
    xc0=c->x;
    while(xb<xbe){
        if((y=*xb&65535)!=0){
            x=xa;
            xc=xc0;
            carry=0;
            do {
                z=(*x&65535)*y+(*xc&65535)+carry;
                carry=z>>16;
                ((Half *)xc)[0]=z;
                z=(*x++>>16)*y+(*xc>>16)+carry;
                carry=z>>16;
                ((Half *)xc)[1]=z;
                xc++;
            } while(x<xae);
            *xc=carry;
        }
        if((y=*xb>>16)!=0){
            x=xa;
            xc=xc0;
            carry=0;
            z=*xc;
            do {
                ((Half *)xc)[0]=z;
                z=(*x&65535)*y+(*xc>>16)+carry;
                carry=z>>16;
                ((Half *)xc)[1]=z;
                xc++;
                z=(*x++>>16)*y+(*xc&65535)+carry;
                carry=z>>16;
            } while(x<xae);
            *xc=z;
        }
        xb++;
        xc0++;
    }
    xc=c->x;
    xc+=wc;
    for(;wc>0 && !*--xc;--wc) {}
    c->wds=wc;
    return c;
}
