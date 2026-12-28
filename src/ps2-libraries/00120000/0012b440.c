/* Likely atan for single precision. Reduced intervals inferred from IEEE
   binary32 words. The target handles large finite values using the final
   correction entry, with no special path for IEEE NaN payloads. */
typedef union { float f; int i; } Bits;
extern const float D_003bd538[4],D_003bd548[4],D_003bd558[11];
extern float fabsf(float);
float atanf(float x)
{
    float z,w,s1,s2;
    int ix,hx,id;
    do { Bits word; word.f=x; hx=word.i; } while(0);
    ix=hx&0x7fffffff;
    if(ix>=0x50800000){
        if(hx>0) return D_003bd538[3]+D_003bd548[3];
        else return -D_003bd538[3]-D_003bd548[3];
    }
    if(ix<0x3ee00000){
        if(ix<0x31000000){
            if(1.0e30f+x>1.0f) return x;
        }
        id=-1;
    } else {
        x=fabsf(x);
        if(ix<0x3f980000){
            if(ix<0x3f300000){
                id=0;
                x=(2.0f*x-1.0f)/(2.0f+x);
            } else {
                id=1;
                x=(x-1.0f)/(x+1.0f);
            }
        } else {
            if(ix<0x401c0000){
                id=2;
                x=(x-1.5f)/(1.0f+1.5f*x);
            } else {
                id=3;
                x=-1.0f/x;
            }
        }
    }
    z=x*x;
    w=z*z;
    s1=z*(D_003bd558[0]+w*(D_003bd558[2]+w*(D_003bd558[4]+w*(D_003bd558[6]+w*(D_003bd558[8]+w*D_003bd558[10])))));
    s2=w*(D_003bd558[1]+w*(D_003bd558[3]+w*(D_003bd558[5]+w*(D_003bd558[7]+w*D_003bd558[9]))));
    if(id<0) return x-x*(s1+s2);
    z=D_003bd538[id]-((x*(s1+s2)-D_003bd548[id])-x);
    return hx<0?-z:z;
}
