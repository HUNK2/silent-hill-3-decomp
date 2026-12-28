extern int dvci_load_dir_info_name_size(int,int,int,int);

int candidate(int *p)
{
    int result=0;
    if(p) result=dvci_load_dir_info_name_size(p[0],p[2],p[3],p[1]);
    else dvci_load_dir_info_name_size(0,0,0,0);
    return result;
}
