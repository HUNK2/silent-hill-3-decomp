/* Command argument and reply fields and return convention are provisional. */
extern int D_01f205c0[3];
typedef struct { int words[2]; } Reply;
extern Reply D_01f206c0;
extern int dtx_call_server(int, int *, int, int *, int);
int sjrmt_get_chunk(int a0, int a1, int a2, Reply *out) {
    int first, second;
    D_01f205c0[0] = a0;
    D_01f205c0[1] = a1;
    D_01f205c0[2] = a2;
    dtx_call_server(0x26, D_01f205c0, 3, D_01f206c0.words, 2);
    first = D_01f206c0.words[0];
    second = D_01f206c0.words[1];
    out->words[0] = first;
    out->words[1] = second;
    return second;
}
