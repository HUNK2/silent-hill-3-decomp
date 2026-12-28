/* Inferred SDK request and response packet layout. 64-bit saved registers and unaligned memcpy expansion suggest EE GCC. */
typedef struct { int command,length; char fields[252],payload[252]; } Packet;
extern char *strncpy(char *,const char *,unsigned);
extern Packet D_003ccd80;
extern char D_003ccf80[];
extern int loadfile_init(void),loadfile_is_version_mismatch(void);
extern void *memcpy(void *,const void *,unsigned);
extern int sceSifCallRpc(void *,int,int,void *,int,void *,int,int,int);
int loadfile_load_module_common(const char *name,int size,const void *data,int *result,int command)
{
    if(loadfile_init()<0) return -65536;
    if(loadfile_is_version_mismatch()) return -65540;
    strncpy(D_003ccd80.fields,name,252);
    D_003ccd80.fields[251]=0;
    if(data){
        if(size>252){
            __builtin_memcpy(D_003ccd80.payload,data,252);
            D_003ccd80.command=252;
        } else {
            memcpy(D_003ccd80.payload,data,size);
            D_003ccd80.command=size;
        }
    } else {
        D_003ccd80.payload[0]=0;
        D_003ccd80.command=0;
    }
    if(sceSifCallRpc(D_003ccf80,command,0,&D_003ccd80,512,&D_003ccd80,8,0,0)<0) return -65537;
    {
        int response=D_003ccd80.command;
        *result=D_003ccd80.length;
        return response;
    }
}
