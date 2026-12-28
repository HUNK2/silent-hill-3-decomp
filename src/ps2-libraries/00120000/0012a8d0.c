/* Inferred reduced-range tangent kernel. Mode +1 requests tangent;
   -1 requests its negative reciprocal. Coefficients are in image order. */
typedef union { float f; int i; } Bits;
extern float fabsf(float);
extern const float D_003bd440[];
float __kernel_tanf(float x,float y,int mode)
{
    float z,r,v,w,s;
    int hx,ix;
    do { Bits u; u.f=x; hx=u.i; } while(0);
    ix=hx&0x7fffffff;
    if(ix<0x31800000 && (int)x==0) {
        if((ix|(mode+1))==0) return 1.0f/fabsf(x);
        return mode==1?x:-1.0f/x;
    }
    if(ix>=0x3f2ca140) {
        if(hx<0) { x=-x; y=-y; }
        z=0x1.921fb4p-1f-x;
        w=0x1.4442cep-25f-y;
        x=z+w;
        y=0;
    }
    z=x*x;
    w=z*z;
    r=D_003bd440[1]+w*(D_003bd440[3]+w*(D_003bd440[5]+w*(D_003bd440[7]+w*(D_003bd440[9]+w*D_003bd440[11]))));
    v=z*(D_003bd440[2]+w*(D_003bd440[4]+w*(D_003bd440[6]+w*(D_003bd440[8]+w*(D_003bd440[10]+w*D_003bd440[12])))));
    s=z*x;
    r=y+z*(s*(r+v)+y);
    r+=D_003bd440[0]*s;
    w=x+r;
    if(ix>=0x3f2ca140) {
        v=(float)mode;
        return (float)(1-((hx>>30)&2))*(v-2.0f*(x-(w*w/(w+v)-r)));
    }
    if(mode==1) return w;
    else {
        float a,b;
        int i;
        z=w;
        do { Bits u; u.f=z; i=u.i; } while(0);
        do { Bits u; u.i=i&~4095; z=u.f; } while(0);
        v=r-(z-x);
        b=a=-1.0f/w;
        do { Bits u; u.f=b; i=u.i; } while(0);
        do { Bits u; u.i=i&~4095; b=u.f; } while(0);
        s=1.0f+b*z;
        return b+a*(s+b*v);
    }
}
