extern void cri_lock_enter(void),memset(void *,int,int),cri_lock_leave(void);

void candidate(void *p)
{
    if(p){
        cri_lock_enter();
        memset(p,0,0x30);
        cri_lock_leave();
    }
}
