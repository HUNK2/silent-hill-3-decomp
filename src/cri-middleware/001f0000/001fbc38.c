/* Context layout is opaque to the wrappers. */
typedef struct Context Context;
extern void ps2rna_set_transfer_switch(Context *, int);
extern void ps2rna_set_play_switch(Context *, char);

void FUN_0020b690(Context *context)
{
    ps2rna_set_transfer_switch(context, 0);
    ps2rna_set_play_switch(context, 0);
}

void adxrna_stop(Context *context)
{
    FUN_0020b690(context);
}
