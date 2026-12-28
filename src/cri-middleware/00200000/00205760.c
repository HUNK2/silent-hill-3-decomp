/* Field types and callback signatures are inferred from register use. */
extern int D_0037964c;
extern void srd_set_trace_code(int);
extern int scecd_search_file_on_layer(int, int, int);

int dvci_search_file(int arg0, int arg1)
{
    int value2;
    int result3;

    srd_set_trace_code(0x10cc);
    value2 = D_0037964c;
    result3 = scecd_search_file_on_layer(arg0, arg1, value2);
    srd_set_trace_code(0x10cd);
    return result3;
}
