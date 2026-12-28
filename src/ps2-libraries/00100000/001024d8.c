/* SH3_RODATA 0x003bafd0 */
/* Provisional argument slots and callback signature. */
typedef long long S;
typedef unsigned long long U;
typedef union { S s; U u; int i; unsigned j; short h; unsigned short k; signed char c; float f; char *p; } Arg;
extern int DIntr(void);
extern void EIntr(void),kernel_print_float(int);
extern int float_to_double(float);
extern void (*D_0034950c)(int);
void kernel_format_print(char *fmt,Arg *args)
{
    char buf[32], *p,*pad,*end,*text;
    char next;
    int locked=DIntr(), mod, width;
    S n;
    U u,d;
    float f;
    while(*fmt) {
        pad=0;
        mod=0;
        if(*fmt=='%') {
again:
            fmt++;
            switch(*fmt) {
            case '0':
                width=fmt[1]-'0';
                next=fmt[2];
                if((unsigned char)width>=10)
                    goto again;
                if((unsigned)(next-'0')<10) {
                    width=width*10+(next-'0');
                    if(width>31) width=31;
                    fmt+=2;
                } else fmt++;
                end=&buf[31];
                pad=end-width;
                while(width>0) {
                    buf[31-width]='0';
                    width--;
                }
                goto again;
            case 'l':mod='l';
                goto again;
            case 'h':mod='h';goto again;
            case 'o':
                if(mod=='l') u=(++args)[-1].u;
                else if(mod=='h') u=(++args)[-1].k;
                else u=(++args)[-1].j;
                p=buf+31;*p=0;
                if(!u)*--p='0';
                else while(u){*--p='0'+(u&7);u>>=3;}
                if(pad&&pad<p)p=pad;
                while(*p) D_0034950c(*p++);
                break;
            case 'x':
                if(mod=='l') u=(++args)[-1].u;
                else if(mod=='h') u=(++args)[-1].k;
                else u=(++args)[-1].j;
                p=buf+31;*p=0;
                if(!u)*--p='0';
                else while(u){d=u&15;if(d<10)*--p='0'+d;else *--p='a'+d-10;u>>=4;}
                if(pad&&pad<p)p=pad;
                while(*p) D_0034950c(*p++);
                break;
            case 'd':
                if(mod=='l') n=(++args)[-1].s;
                else if(mod=='h') n=(++args)[-1].h;
                else n=(++args)[-1].i;
                p=buf+31;*p=0;
                if(!n)*--p='0';
                else {
                    if(n<0){ n=-n;D_0034950c('-'); }
                    while(n){*--p='0'+n%10;n/=10;}
                }
                if(pad&&pad<p)p=pad;
                while(*p) D_0034950c(*p++);
                break;
            case 'u':
                if(mod=='l') u=(++args)[-1].u;
                else if(mod=='h') u=(++args)[-1].k;
                else u=(++args)[-1].j;
                p=buf+31;*p=0;
                if(!u)*--p='0';
                else while(u){*--p='0'+u%10;u/=10;}
                if(pad&&pad<p)p=pad;
                while(*p) D_0034950c(*p++);
                break;
            case 'e':case 'f':
                f=(++args)[-1].f;
                if(f==0)D_0034950c('0');
                else kernel_print_float(float_to_double(f));
                break;
            case 's':
                text=(++args)[-1].p;
                if(!*text){
                    D_0034950c('(');D_0034950c('n');D_0034950c('u');
                    D_0034950c('l');D_0034950c('l');D_0034950c(')');
                } else for(p=text;*p;p++) D_0034950c(*p);
                break;
            case 'c':n=(++args)[-1].c;D_0034950c(n);break;
            }
        } else {D_0034950c(*fmt);}
        fmt++;
    }
    if(locked)EIntr();
}
