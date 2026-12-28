/* Reentrant signed integer conversion inferred from character class masks
   and range handling. Assumes valid base and single-byte classification range,
   and the EE compiler's conversion of unsigned bits to signed long long. */
typedef unsigned long long Wide;
extern char D_003bb500[];
long long _strtol_r(int *err,const char *text,char **end,int base)
{
    const char *s=text;
    Wide value,cutoff;
    int c,neg=0,any,cutlim;
    do {
        c=*s++;
    } while((D_003bb500+1)[c]&8);
    if(c=='-'){
        neg=1;
        c=*s++;
    } else if(c=='+') c=*s++;
    if((base==0||base==16) && c=='0' && (*s=='x'||*s=='X')){
        c=s[1];
        s+=2;
        base=16;
    }
    if(!base) base=c=='0'?8:10;
    cutoff=neg?(1ULL<<63):(~0ULL>>1);
    cutlim=cutoff%base;
    cutoff/=base;
    for(value=0,any=0;;c=*s++){
        if((D_003bb500+1)[c]&4) c-='0';
        else if((D_003bb500+1)[c]&3) c-=((D_003bb500+1)[c]&1)?'A'-10:'a'-10;
        else break;
        if(c>=base) break;
        if(any<0 || value>cutoff || (value==cutoff && c>cutlim)) any=-1;
        else {
            any=1;
            value*=base;
            value+=c;
        }
    }
    if(any<0){
        value=neg?(1ULL<<63):(~0ULL>>1);
        *err=34;
    } else if(neg) value=-value;
    if(end) *end=(char *)(any?s-1:text);
    return value;
}
