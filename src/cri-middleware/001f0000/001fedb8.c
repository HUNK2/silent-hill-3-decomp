typedef struct { signed char unused, kind; int *stream; } Handle;
extern const char D_003c1088[];
extern void cri_error_report(const char *);
extern int FUN_001fcc40(int *stream);

int ADXT_GetHdrLen(Handle *handle)
{
    if (!handle) {
        cri_error_report(D_003c1088);
        return -1;
    }
    if (handle->kind >= 2)
        return FUN_001fcc40(handle->stream);
    return 0;
}

/* Lives in another part of the library, so its caller sees only the prototype. */
int FUN_001fcc40(int *stream)
{
    return stream[0x98 / 4];
}
