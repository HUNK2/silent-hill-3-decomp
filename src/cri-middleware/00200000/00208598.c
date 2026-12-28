/* Inferred file registration pass. Each input name follows the table
   of 8-byte records. Logging thresholds and file sizes are provisional. */
typedef struct { int descriptor, size; } Record;
typedef struct { int work[2], slots, width; } Layout;
extern Layout D_0037a8f0;
extern int D_0037a900, D_0037a904;
extern char D_003c30a8[], D_003c30d0[], D_003c30f0[], D_003c3108[];
extern void *memset(void *,int,unsigned);
extern void htci_make_full_path(char *,char *);
extern void svm_lock(void), svm_unlock(void), srd_set_trace_code(int);
extern int sceOpen(char *,int,...), sceClose(int);
extern int debug_printf(char *,...);
extern long long htci_get_size_by_fd(int);
extern void htci_wait_by_fd(int);

int htci_cache_file_list(Record *table,int count)
{
    char path[256];
    int i,success=0,failed=0;
    memset(path,0,sizeof(path));
    if(count>13) count=13;
    for(i=0;i<count;i++) {
        char *name=(char *)table + (D_0037a8f0.slots*8 + (D_0037a8f0.width+1)*i);
        int fd;
        htci_make_full_path(name,path);
        if(!*name) continue;
        svm_lock();
        srd_set_trace_code(4000);
        fd=sceOpen(path,1);
        srd_set_trace_code(4001);
        svm_unlock();
        if(fd<0) {
            if(!D_0037a904) debug_printf(D_003c30a8,path);
            failed++;
        } else {
            table[i].descriptor=fd;
            table[i].size=(int)htci_get_size_by_fd(fd);
            success++;
            if(!D_0037a904) debug_printf(D_003c30d0,name);
            svm_lock();
            srd_set_trace_code(4100);
            sceClose(fd);
            srd_set_trace_code(4101);
            svm_unlock();
            svm_lock();
            srd_set_trace_code(4050);
            fd=sceOpen(path,D_0037a900);
            srd_set_trace_code(4051);
            svm_unlock();
            htci_wait_by_fd(fd);
        }
    }
    if(!D_0037a904) debug_printf(D_003c30f0,success);
    if(failed>0 && D_0037a904!=2) debug_printf(D_003c3108,10);
    return success;
}
