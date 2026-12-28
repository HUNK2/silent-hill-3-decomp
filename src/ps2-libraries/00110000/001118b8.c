/* Inferred Bentley-McIlroy qsort. The aligned swap path operates
   on 8-byte words and the comparator receives element addresses. */
typedef unsigned Size;
typedef int (*Compare)(const void *,const void *);
typedef long long Word;
static inline void exchange(char *x,char *y,int bytes,int kind)
{
    if(kind<=1) {
        Word count=bytes/sizeof(Word);
        Word *p=(Word *)x,*q=(Word *)y;
        do { Word tmp=*p; *p++=*q; *q++=tmp; } while(--count>0);
    } else {
        Word count=bytes/sizeof(char);
        char *p=x,*q=y;
        do { char tmp=*p; *p++=*q; *q++=tmp; } while(--count>0);
    }
}
static inline char *middle(char *x,char *y,char *z,Compare cmp)
{
    return cmp(x,y)<0 ?
        (cmp(y,z)<0 ? y : cmp(x,z)<0 ? z:x) :
        (cmp(y,z)>0 ? y : cmp(x,z)<0 ? x:z);
}
/* Recursive call bound to this entry by the supplemental linker.
   For integration, use the same name for both declarations. */
extern void qsort(void *,Size,Size,Compare);
void quicksort(void *array,Size n,Size width,Compare cmp)
{
    char *a=array,*pa,*pb,*pc,*pd,*lo,*mid,*hi;
    int d,r,kind,changed;
again:
    kind=((Size)a%sizeof(Word) || width%sizeof(Word))?2:width==sizeof(Word)?0:1;
    changed=0;
    if(n<7) {
        for(mid=a+width;mid<a+n*width;mid+=width)
            for(lo=mid;lo>a && cmp(lo-width,lo)>0;lo-=width)
                if(!kind) {
                    Word tmp=*(Word *)lo;
                    *(Word *)lo=*(Word *)(lo-width);
                    *(Word *)(lo-width)=tmp;
                } else exchange(lo,lo-width,width,kind);
        return;
    }
    mid=a+(n/2)*width;
    if(n>7) {
        lo=a;
        hi=a+(n-1)*width;
        if(n>40) {
            d=(n/8)*width;
            lo=middle(lo,lo+d,lo+2*d,cmp);
            mid=middle(mid-d,mid,mid+d,cmp);
            hi=middle(hi-2*d,hi-d,hi,cmp);
        }
        mid=middle(lo,mid,hi,cmp);
    }
    if(!kind) {
        Word tmp=*(Word *)a;
        *(Word *)a=*(Word *)mid;
        *(Word *)mid=tmp;
    } else exchange(a,mid,width,kind);
    pa=pb=a+width;
    pc=pd=a+(n-1)*width;
    for(;;) {
        while(pb<=pc && (r=cmp(pb,a))<=0) {
            if(!r) {
                changed=1;
                if(!kind) {
                    Word tmp=*(Word *)pa;
                    *(Word *)pa=*(Word *)pb;
                    *(Word *)pb=tmp;
                } else exchange(pa,pb,width,kind);
                pa+=width;
            }
            pb+=width;
        }
        while(pb<=pc && (r=cmp(pc,a))>=0) {
            if(!r) {
                changed=1;
                if(!kind) {
                    Word tmp=*(Word *)pc;
                    *(Word *)pc=*(Word *)pd;
                    *(Word *)pd=tmp;
                } else exchange(pc,pd,width,kind);
                pd-=width;
            }
            pc-=width;
        }
        if(pb>pc) break;
        if(!kind) {
            Word tmp=*(Word *)pb;
            *(Word *)pb=*(Word *)pc;
            *(Word *)pc=tmp;
        } else exchange(pb,pc,width,kind);
        changed=1;
        pb+=width;
        pc-=width;
    }
    if(!changed) {
        for(mid=a+width;mid<a+n*width;mid+=width)
            for(lo=mid;lo>a && cmp(lo-width,lo)>0;lo-=width)
                if(!kind) {
                    Word tmp=*(Word *)lo;
                    *(Word *)lo=*(Word *)(lo-width);
                    *(Word *)(lo-width)=tmp;
                } else exchange(lo,lo-width,width,kind);
        return;
    }
    hi=a+n*width;
    r=pa-a<pb-pa ? pa-a : pb-pa;
    if(r>0) exchange(a,pb-r,r,kind);
    r=pd-pc<hi-pd-width ? pd-pc : hi-pd-width;
    if(r>0) exchange(pb,hi-r,r,kind);
    if((r=pb-pa)>width) qsort(a,r/width,width,cmp);
    if((r=pd-pc)>width) {
        a=hi-r;
        n=r/width;
        goto again;
    }
}
