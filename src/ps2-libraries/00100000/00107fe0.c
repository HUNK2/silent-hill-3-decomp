/* Inferred SDK request and response packet layout. 64-bit saved registers and unaligned memcpy expansion suggest EE GCC. */
typedef struct { int command,length; char fields[252],payload[252]; } Packet;
extern Packet D_003ccd80;
extern char D_003ccf80[];
extern int loadfile_init(void),loadfile_is_version_mismatch(void);
extern void *memcpy(void *,const void *,unsigned);
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,int);
int loadfile_load_buffer_with_result(int command,int size,const void *data,int *result)
{
    if(loadfile_init()<0) return -65536;
    if(loadfile_is_version_mismatch()) return -65540;
    D_003ccd80.command=command;
    if(data){
        if(size>252){
            __builtin_memcpy(D_003ccd80.payload,data,252);
            D_003ccd80.length=252;
        } else {
            memcpy(D_003ccd80.payload,data,size);
            D_003ccd80.length=size;
        }
    } else D_003ccd80.length=0;
    if(sceSifCallRpc(D_003ccf80,6,0,&D_003ccd80,512,&D_003ccd80,8,0,0)<0) return -65537;
    {
        int response=D_003ccd80.command;
        *result=D_003ccd80.length;
        return response;
    }
}
