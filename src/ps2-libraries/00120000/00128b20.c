/* Binary64 reduction by pi/2 inferred from base-2^24 digit operations.
   Valid digit counts and precision selectors are those of the caller. */
extern const int D_003bd270[];
extern const double D_003bd280[];
extern double scalbn(double,int);
extern double floor(double);
int __kernel_rem_pio2(double *x,double *y,int e0,int nx,int prec,const int *digits)
{
    int jz,jx,jv,jp,jk,carry,n,iq[20],i,j,k,m,q0,ih;
    double z,fw,f[20],fq[20],q[20];
    jk=D_003bd270[prec];
    jp=jk;
    jx=nx-1;
    jv=(e0-3)/24;
    if(jv<0) jv=0;
    q0=e0-24*(jv+1);
    j=jv-jx;
    m=jx+jk;
    for(i=0;i<=m;i++,j++) f[i]=j<0?0.0:(double)digits[j];
    for(i=0;i<=jk;i++) {
        for(j=0,fw=0.0;j<=jx;j++) fw+=x[j]*f[jx+i-j];
        q[i]=fw;
    }
    jz=jk;
recompute:
    for(i=0,j=jz,z=q[jz];j>0;i++,j--) {
        fw=(double)(int)(z*0x1p-24);
        iq[i]=(int)(z-16777216.0*fw);
        z=q[j-1]+fw;
    }
    z=scalbn(z,q0);
    z-=8.0*floor(z*0.125);
    n=(int)z;
    z-=(double)n;
    ih=0;
    if(q0>0) {
        i=iq[jz-1]>>(24-q0);
        n+=i;
        iq[jz-1]-=i<<(24-q0);
        ih=iq[jz-1]>>(23-q0);
    } else if(q0==0) ih=iq[jz-1]>>23;
    else if(z>=0.5) ih=2;
    if(ih>0) {
        n++;
        carry=0;
        for(i=0;i<jz;i++) {
            j=iq[i];
            if(carry==0) {
                if(j!=0) {
                    carry=1;
                    iq[i]=0x1000000-j;
                }
            } else iq[i]=0xffffff-j;
        }
        if(q0>0) {
            switch(q0) {
                case 1: iq[jz-1]&=0x7fffff; break;
                case 2: iq[jz-1]&=0x3fffff; break;
            }
        }
        if(ih==2) {
            z=1.0-z;
            if(carry) z-=scalbn(1.0,q0);
        }
    }
    if(z==0.0) {
        j=0;
        for(i=jz-1;i>=jk;i--) j|=iq[i];
        if(j==0) {
            for(k=1;iq[jk-k]==0;k++) {}
            for(i=jz+1;i<=jz+k;i++) {
                f[jx+i]=(double)digits[jv+i];
                for(j=0,fw=0.0;j<=jx;j++) fw+=x[j]*f[jx+i-j];
                q[i]=fw;
            }
            jz+=k;
            goto recompute;
        }
    }
    if(z==0.0) {
        jz--;
        q0-=24;
        while(iq[jz]==0) {
            jz--;
            q0-=24;
        }
    } else {
        z=scalbn(z,-q0);
        if(z>=16777216.0) {
            fw=(double)(int)(z*0x1p-24);
            iq[jz]=(int)(z-16777216.0*fw);
            jz++;
            q0+=24;
            iq[jz]=(int)fw;
        } else iq[jz]=(int)z;
    }
    fw=scalbn(1.0,q0);
    for(i=jz;i>=0;i--) {
        q[i]=fw*(double)iq[i];
        fw*=0x1p-24;
    }
    for(i=jz;i>=0;i--) {
        for(fw=0.0,k=0;k<=jp&&k<=jz-i;k++) fw+=D_003bd280[k]*q[i+k];
        fq[jz-i]=fw;
    }
    switch(prec) {
        case 0:
            fw=0;
            for(i=jz;i>=0;i--) fw+=fq[i];
            y[0]=ih==0?fw:-fw;
            break;
        case 1:
        case 2:
            fw=0;
            for(i=jz;i>=0;i--) fw+=fq[i];
            y[0]=ih==0?fw:-fw;
            fw=fq[0]-fw;
            for(i=1;i<=jz;i++) fw+=fq[i];
            y[1]=ih==0?fw:-fw;
            break;
        case 3:
            for(i=jz;i>0;i--) {
                fw=fq[i-1]+fq[i];
                fq[i]+=fq[i-1]-fw;
                fq[i-1]=fw;
            }
            for(i=jz;i>1;i--) {
                fw=fq[i-1]+fq[i];
                fq[i]+=fq[i-1]-fw;
                fq[i-1]=fw;
            }
            for(fw=0.0,i=jz;i>=2;i--) fw+=fq[i];
            if(ih==0) {
                y[0]=fq[0]; y[1]=fq[1]; y[2]=fw;
            } else {
                y[0]=-fq[0]; y[1]=-fq[1]; y[2]=-fw;
            }
    }
    return n&7;
}
