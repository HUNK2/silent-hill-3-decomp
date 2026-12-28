typedef int (*Method)(void *, int);

typedef struct {
    Method *vtbl;
} Obj;

typedef struct {
    char pad[0x14];
    Obj *obj;
} Holder;

extern char D_003C1268;
extern void cri_error_report(void *);

int ADXT_GetNumSctIbuf(Holder *h) {
    int r;
    Obj *obj;

    if (h == 0) {
        cri_error_report(&D_003C1268);
        return -1;
    }
    obj = h->obj;
    if (obj != 0) {
        r = obj->vtbl[9](obj, 1);
        return r / 2048;
    }
    return 0;
}


