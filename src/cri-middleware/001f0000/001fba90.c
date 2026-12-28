/* Field types and callback signatures are inferred from register use. */
extern void PS2RNA_SetupVoice(int, int);

void adxt_setup_voices(int arg0, int arg1)
{
    PS2RNA_SetupVoice(arg0, arg1);
}
