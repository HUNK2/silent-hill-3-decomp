/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_set_play_switch(int, int);
extern void ps2rna_set_transfer_switch(int, int);
extern void ps2rna_destroy(int);

void adxrna_destroy(int arg0)
{
    ps2rna_set_play_switch(arg0, 0);
    ps2rna_set_transfer_switch(arg0, 0);
    ps2rna_destroy(arg0);
}
