/* Provisional single-precision reduction by pi/2. The two tables are
   indexed by multiple and by base-256 digit, respectively. */
typedef union { float f; int i; } Bits;
extern const int D_003bd160[],D_003bce48[];
extern float fabsf(float);
extern int __kernel_rem_pio2f(float *,float *,int,int,int,const int *);
int __ieee754_rem_pio2f(float x,float *y)
{
    const float p1=1.5707855224609375f,p1t=0x1.6a8884p-17f,
            p2=0x1.6a87fep-17f,p2t=6.07709993438732e-11f,
            p3=6.077094383272197e-11f,p3t=0x1.1a6262p-54f;
    float z,w,t,r,fn;
    float tx[3];
    int e0,i,j,nx,n,ix,hx;
    do { Bits u; u.f=x; hx=u.i; } while(0);
    ix=hx&0x7fffffff;
    if(ix<=0x3f490fd8) {
        y[0]=x;
        y[1]=0;
        return 0;
    }
    if(ix<0x4016cbe4) {
        if(hx>0) {
            z=x-p1;
            if((ix&~15)!=0x3fc90fd0) {
                y[0]=z-p1t;
                y[1]=(z-y[0])-p1t;
            } else {
                z-=p2;
                y[0]=z-p2t;
                y[1]=(z-y[0])-p2t;
            }
            return 1;
        } else {
            z=x+p1;
            if((ix&~15)!=0x3fc90fd0) {
                y[0]=z+p1t;
                y[1]=(z-y[0])+p1t;
            } else {
                z+=p2;
                y[0]=z+p2t;
                y[1]=(z-y[0])+p2t;
            }
            return -1;
        }
    }
    if(ix<=0x43490f80) {
        t=fabsf(x);
        n=(int)(t*0.6366198062896729f+0.5f);
        fn=(float)n;
        r=t-fn*p1;
        w=fn*p1t;
        if(n<32 && (ix&~255)!=D_003bd160[n-1])
            y[0]=r-w;
        else {
            j=ix>>23;
            y[0]=r-w;
            do { Bits u; u.f=y[0]; i=u.i; } while(0);
            i=j-(((unsigned)i>>23)&255);
            if(i>8) {
                t=r;
                w=fn*p2;
                r=t-w;
                w=fn*p2t-((t-r)-w);
                y[0]=r-w;
                do { Bits u; u.f=y[0]; i=u.i; } while(0);
                i=j-(((unsigned)i>>23)&255);
                if(i>25) {
                    t=r;
                    w=fn*p3;
                    r=t-w;
                    w=fn*p3t-((t-r)-w);
                    y[0]=r-w;
                }
            }
        }
        y[1]=(r-y[0])-w;
        if(hx<0) { y[0]=-y[0]; y[1]=-y[1]; return -n; }
        return n;
    }
    e0=(ix>>23)-134;
    do { Bits u; u.i=ix-(e0<<23); z=u.f; } while(0);
    for(i=0;i<2;i++) {
        tx[i]=(float)(int)z;
        z=(z-tx[i])*256.0f;
    }
    tx[2]=z;
    nx=3;
    while(tx[nx-1]==0) nx--;
    n=__kernel_rem_pio2f(tx,y,e0,nx,2,D_003bce48);
    if(hx<0) { y[0]=-y[0]; y[1]=-y[1]; return -n; }
    return n;
}
