/* file/cdrom_devctl: 0x001f2620 to 0x001f28f0. The grouping is well supported. */

#include "game/file/cdrom_devctl.h"

extern int debug_printf(char *,...);
extern int sceDevctl(void *,int,void *,int,void *,int);
extern int sceCdInit(int);
extern int sceCdMmode(int);
extern void *memcpy(void *,void *,int);
extern char cdrom_unsupported_command_text[];
extern char cdrom_device_name_text[];
extern char cdrom_devctl_error_text[];
extern int cdrom_uses_devctl;
extern int cdrom_was_initialised;

int cdrom_devctl(int cmd,int *arg,void *out)
{
    unsigned char buf[1152];
    unsigned char *ptr=buf+(-(unsigned)buf&63);
    void *src=0;
    int len=0;
    void *dst=0;
    int result;
    int size=0;
    result=0;
    switch(cmd){
    default:
        debug_printf(cdrom_unsupported_command_text,cmd);
        cmd=-1;
        break;
    case 0x438a: case 0x4324:
        *(int *)ptr=*arg;
        src=ptr;
        len=4;
        ptr+=4;
        break;
    case 0x4328: case 0x4386: case 0x4380: case 0x4384: case 0x4385:
        break;
    case 0x4325: case 0x4321:
        *(int *)ptr=*arg;
        len=4;
        src=ptr;
        ptr+=4;
        size=4;
        dst=out;
        break;
    case 0x4382:
        *(int *)ptr=*arg;
        src=ptr;
        len=1;
        ptr++;
        break;
    case 0x431f: case 0x4320: case 0x4323: case 0x4389: case 0x4322:
        size=4; dst=out; break;
    case 0x4387: size=1024; dst=out; break;
    case 0x430c: size=8; dst=out; break;
    case 0x4327: size=12; dst=out; break;
    }
    if((unsigned)dst&1){
        ptr+=-(unsigned)ptr&63;
        dst=ptr;
    }
    if(cmd>=0){
        result=sceDevctl(cdrom_device_name_text,cmd,src,len,dst,size);
        if(dst && out!=dst) memcpy(out,dst,size);
        if(result<0) debug_printf(cdrom_devctl_error_text,cmd,result);
    }
    return result;
}

int cdrom_init(int a0) {
    int r;
    if (cdrom_uses_devctl != 0) {
        return cdrom_devctl(0x438a, &a0, (void *)0) >= 0;
    }
    r = sceCdInit(a0);
    if (a0 == 0 && r == 1) {
        cdrom_was_initialised = 1;
    }
    return r;
}

int cdrom_set_media_mode(int a0) {
    int sp1c;
    if (cdrom_uses_devctl != 0) {
        sp1c = cdrom_devctl(0x4324, &a0, (void *)&sp1c) >= 0;
    } else {
        sp1c = sceCdMmode(a0);
    }
    return sp1c;
}
