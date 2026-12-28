/* Field types and callback signatures are inferred from register use. */
extern int PS2RNA_DiscardData(void);

int adxrna_discard_data(void)
{
    return PS2RNA_DiscardData();
}
