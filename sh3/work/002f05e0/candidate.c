extern struct {
    signed char active, state, editing, timer, key;
    signed char options[3], x, y, values[23], level, selection, mode, brightness;
    signed char workBefore[5], value, workAfter[13];
    unsigned flags;
} D_01f69f80;
extern void FUN_002f17c0(int,int,int,int), FUN_0015dc20(int,float,float);
extern int FUN_002f1d50(int);

void FUN_002f05e0(void)
{
    int tab, selected;
    if(D_01f69f80.active<12) tab=11;
    else tab=21;
    if(D_01f69f80.active==tab && D_01f69f80.editing==0){
        FUN_002f17c0(89,tab,5,1);
        if(D_01f69f80.key==1){
            FUN_0015dc20(10002,1.0f,0.0f);
            D_01f69f80.timer=3;
        }
    }
    selected=FUN_002f1d50(tab);
    FUN_002f17c0(88,tab,2,selected);
}
