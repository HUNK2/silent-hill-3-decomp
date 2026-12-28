/* Inferred GS display environment. Pixel and line offsets are masked
   to twelve bits as observed. Mode names and adjustment order tentative. */
typedef unsigned long long U64;
typedef struct { short interlace,mode,field; } Video;
extern Video *sceGsGetGParam(void);
extern int gs_is_new_rom(void);
extern void gs_get_dxdy_offset(int,int *,int *,int *,int *);
extern char D_003bbaa8[];
extern void kernel_tty_printf(char *,...);
void sceGsSetDefDispEnv(U64 *env,short fmt,short w,short h,short x,short y)
{
    Video *v=sceGsGetGParam();
    int offset[4];
    if(v->mode!=2&&v->mode!=3&&gs_is_new_rom())
        gs_get_dxdy_offset(v->mode,&offset[0],&offset[1],&offset[2],&offset[3]);
    else offset[0]=offset[1]=offset[2]=offset[3]=0;
    env[0]=0x66;
    if(v->interlace) {
        if(v->field) env[1]=3;
        else env[1]=1;
    } else env[1]=2;
    env[2]=((U64)(fmt&15)<<15)|((U64)(((w+63)>>6)&63)<<9);
    if(v->mode==2) {
        if(v->interlace==1) {
            int m=(2560+w-1)/w;
            U64 left=(U64)offset[0]+636;
            env[3]=((U64)(m-1)<<23)|((U64)((v->field?2*h-1:h-1))<<44)|((x*m+left)&4095)|((U64)((y+offset[1]+50)&4095)<<12)|((U64)(m*w-1)<<32);
        } else {
            env[3]=((U64)(((2560+w-1)/w)-1)<<23)|((U64)(h-1)<<44)|((x*((2560+w-1)/w)+636LL+offset[0])&4095)|(((U64)(y+offset[1]+25)&4095)<<12)|((U64)(((2560+w-1)/w)*w-1)<<32);
        }
    } else if(v->mode==3) {
        if(v->interlace==1) {
            int m=(2560+w-1)/w;
            U64 left=(U64)offset[0]+656;
            env[3]=((U64)(m-1)<<23)|((U64)((v->field?2*h-1:h-1))<<44)|((x*m+left)&4095)|((U64)((y+offset[1]+72)&4095)<<12)|((U64)(m*w-1)<<32);
        } else {
            env[3]=((U64)(((2560+w-1)/w)-1)<<23)|((U64)(h-1)<<44)|((x*((2560+w-1)/w)+656LL+offset[0])&4095)|(((U64)(y+offset[1]+36)&4095)<<12)|((U64)(((2560+w-1)/w)*w-1)<<32);
        }
    } else if(v->mode==80) {
        U64 left=2*x+232ULL;
        env[3]=(1ULL<<23)|((U64)(h-1)<<44)|(((720-w)/2*2+(U64)offset[0]+left)&4095)|((U64)((y+offset[1]+35)&4095)<<12)|((U64)(2*w-1)<<32);
    } else kernel_tty_printf(D_003bbaa8);
    env[4]=0;
}
