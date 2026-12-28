/* stage/stage_overlay_load: 0x001ec3e0 to 0x001ec420. The grouping is likely. */

#include "game/stage/stage_overlay_load.h"
#include "game/file/file_server_requests.h"

extern void FlushCache(int);
extern void memset(unsigned char *,int,int);
extern char EE_STAGE_BASE[];

 int stage_overlay_clear_bss(unsigned char *p) { unsigned char *dst=p; int n=*(int *)(p+20); dst+=0x40; dst+=*(int *)(p+12); dst+=*(int *)(p+16); memset(dst,0,n); return 1; }

int stage_overlay_load(const char *path)
{
    unsigned char *dest = (unsigned char *)EE_STAGE_BASE;
    int request;
    FlushCache(2);
    request = file_server_read_file(path, 0, dest);
    file_server_wait_request(request, 0);
    stage_overlay_clear_bss(dest);
    return 1;
}
