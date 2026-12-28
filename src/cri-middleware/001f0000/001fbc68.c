/* Field types and callback signatures are inferred from register use. */
extern void ps2rna_set_play_switch(int, int);

void adxrna_set_play_switch(int arg0, int arg1)
{
    ps2rna_set_play_switch(arg0, arg1);
}
