extern void dvci_set_read_mode(int,int,int,int),dvci_set_root_dir(int);

void candidate(int *p)
{
    if(p){
        dvci_set_read_mode(p[2],p[3],p[4],p[1]);
        dvci_set_root_dir(p[0]);
    } else {
        dvci_set_read_mode(0,0,0,0);
        dvci_set_root_dir(0);
    }
}
