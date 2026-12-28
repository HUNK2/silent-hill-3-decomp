extern unsigned int strlen(const char *);
void dvci_convert_path(char *path)
{
    unsigned int length = strlen(path);
    unsigned int i;
for (i=0;i<length;i++){ char *p=&path[i]; if(*p=='/') *p=0x5c; if(*p>='a'&&*p<='z') *p=*p-0x20; }
}
