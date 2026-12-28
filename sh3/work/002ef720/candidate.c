extern struct {
    signed char active, state, editing, timer, key;
    signed char options[3], x, y, values[23], level, selection, mode, brightness;
    signed char work[19];
    unsigned flags;
} D_01f69f80;
extern void FUN_002f17c0(int,int,int,int), FUN_0015dc20(int,float,float);
extern int FUN_002f1d50(int);
extern unsigned char FUN_0019a250(void);
void FUN_002ef720(void)
{
    int option, selected;
    if(D_01f69f80.active==3){
        FUN_002f17c0(63,3,5,1);
        if(D_01f69f80.key==1 || D_01f69f80.key==5 || D_01f69f80.key==6){
            FUN_0015dc20(10004,1.0f,0.0f);
            D_01f69f80.mode=(D_01f69f80.mode+1)&1;
        }
        if(D_01f69f80.mode==FUN_0019a250()) D_01f69f80.flags&=~8u;
        else D_01f69f80.flags|=8;
    }
    option=26;
    if(D_01f69f80.mode==1) option=25;
    selected=FUN_002f1d50(3);
    FUN_002f17c0(option,3,4,selected);
    FUN_002f17c0(62,3,3,selected);
}
