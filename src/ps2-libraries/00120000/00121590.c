/* Field types and callback signatures are inferred from register use. */
extern void sceVu0CopyVector(int, int);

void sceVu0LightColorMatrix(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    sceVu0CopyVector(arg0, arg1);
    sceVu0CopyVector((arg0 + 16), arg2);
    sceVu0CopyVector((arg0 + 0x20), arg3);
    sceVu0CopyVector((arg0 + 0x30), arg4);
}
