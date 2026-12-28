/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0037a350[];
extern unsigned char D_003c2bd0[];
extern unsigned char D_003c2bd8[];
extern int strcpy(int, int);
extern int strcat(int, int);
extern int strlen(int);
extern int strcmp(int, int);
extern int dvci_convert_path(int);

void dvci_make_full_path(int arg0,int arg1)
{
    int iVar1;
    int lVar2;

    strcpy(arg1,(int)D_0037a350);
    if ((*(signed char *)arg0 != '/') && (*(signed char *)arg0 != '\\')) {
        strcat(arg1,(int)D_003c2bd0);
    }
    strcat(arg1,arg0);
    iVar1 = strlen(arg1);
    lVar2 = strcmp((int)arg1 + iVar1 + -2,(int)D_003c2bd8);
    if (lVar2 != 0) {
        strcat(arg1,(int)D_003c2bd8);
    }
    dvci_convert_path(arg1);
}
