typedef struct {
    int pad0;
    int pad4;
    int pad8;
    int fC;
    char pad10[0x848];
    int f858;
} Obj;

extern void mpeg_dispatch_callback(int, int *);
extern void mpeg_print_error(int);

void mpeg_report_error(Obj *o, int a1) {
    struct {
        int a;
        int b;
    } buf;

    if (o->f858 != 0 && o != 0 && o->fC != 0) {
        buf.b = a1;
        buf.a = 0;
        mpeg_dispatch_callback(o->f858, (int *)&buf);
    } else {
        mpeg_print_error(a1);
    }
}
