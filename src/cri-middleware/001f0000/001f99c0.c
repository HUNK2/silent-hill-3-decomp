extern char D_003c03f0[];
extern void cri_error_report(const char *,...);

int candidate(int *p,int *out)
{
    if(!p){
        cri_error_report(D_003c03f0);
        *out=0;
        return -3;
    }
    *out=p[6];
    return p[7];
}
