typedef struct { int key,value; } Pair;
extern Pair D_00349480[];

int candidate(int id)
{
    int result=-1;
    unsigned i;
    for(i=0;i<10;i++){
        if(D_00349480[i].key==id) result=D_00349480[i].value;
    }
    return result;
}
