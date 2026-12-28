/* MPEG motion prediction dispatch. Context fields indexed in words;
   final vector and field selection arrays have inferred shape. */
extern void mpeg_mc_add_prediction(int *,int,int,int,int,int,int,int,int,int,int,int);
extern void mpeg_dual_prime_vectors(int *,int [2][2],int *,int,int);
extern void mpeg_report_error_format(int *,char *,...);
extern char D_003bbcc8[],D_003bbce8[],D_003bbd08[];
void mpeg_motion_compensation(int *c,int x,int y,int flags,int mode,int v[4][2],int *sel,int *dm)
{
    int dual[2][2];
    int fieldStep=1;
    int average;
    c[0x6bc/4+80*c[0x810/4]]=0;
    average=0;
    if((flags&8) || c[0x150/4]==2) {
        if(c[0x174/4]==3) {
            if(mode==2 || !(flags&8)) {
                mpeg_mc_add_prediction(c,c[0x1b8/4],0,0,0,16,x,y,v[0][0],v[0][1],0,0);
            } else if(mode==1) {
                mpeg_mc_add_prediction(c,c[0x1b8/4],sel[0],0,0,8,x,y,v[0][0],v[0][1]>>1,fieldStep,0);
                mpeg_mc_add_prediction(c,c[0x1b8/4],sel[2],1,0,8,x,y,v[2][0],v[2][1]>>1,fieldStep,0);
            } else if(mode==3) {
                mpeg_dual_prime_vectors(c,dual,dm,v[0][0],v[0][1]>>1);
                mpeg_mc_add_prediction(c,c[0x1b8/4],0,0,0,8,x,y,v[0][0],v[0][1]>>1,fieldStep,0);
                mpeg_mc_add_prediction(c,c[0x1b8/4],1,0,0,8,x,y,dual[0][0],dual[0][1],fieldStep,1);
                mpeg_mc_add_prediction(c,c[0x1b8/4],1,1,0,8,x,y,v[0][0],v[0][1]>>1,fieldStep,0);
                mpeg_mc_add_prediction(c,c[0x1b8/4],0,1,0,8,x,y,dual[1][0],dual[1][1],fieldStep,1);
            } else mpeg_report_error_format(c,D_003bbcc8,mode);
        } else {
            int frame[2][2];
            int field;
            int ref;
            int first_top = c[0x1c8/4];
            int first_bottom = c[0x1d8/4];
            int second_top = c[0x1cc/4];
            int field_picture = 2;
            int second_bottom = c[0x1dc/4];

            field = c[0x174/4] == field_picture;
            ref = 0;
            frame[0][0] = first_top;
            frame[0][1] = first_bottom;
            frame[1][0] = second_top;
            frame[1][1] = second_bottom;
            if (c[0x150/4] == field_picture && c[0x120/4])
                ref = field != sel[0];
            if(mode==1 || !(flags&8)) {
                mpeg_mc_add_prediction(c,frame[ref][sel[0]],0,0,0,16,x,y,v[0][0],v[0][1],0,0);
            } else if(mode==2) {
                mpeg_mc_add_prediction(c,frame[ref][sel[0]],0,0,0,8,x,y,v[0][0],v[0][1],0,0);
                ref=c[0x150/4]==2 && c[0x120/4] && field!=sel[2];
                mpeg_mc_add_prediction(c,frame[ref][sel[2]],0,0,8,8,x,y,v[2][0],v[2][1],0,0);
            } else if(mode==3) {
                if(c[0x120/4]) ref=1;
                else ref=0;
                mpeg_dual_prime_vectors(c,dual,dm,v[0][0],v[0][1]);
                mpeg_mc_add_prediction(c,frame[0][field],0,0,0,16,x,y,v[0][0],v[0][1],0,0);
                mpeg_mc_add_prediction(c,frame[ref][!field],0,0,0,16,x,y,dual[0][0],dual[0][1],0,1);
            } else mpeg_report_error_format(c,D_003bbce8,mode);
        }
        average=1;
    }
    if(flags&4) {
        if(c[0x174/4]==3) {
            fieldStep=1;
            if(mode==2) {
                mpeg_mc_add_prediction(c,c[0x1bc/4],0,0,0,16,x,y,v[1][0],v[1][1],0,average);
            } else {
                mpeg_mc_add_prediction(c,c[0x1bc/4],sel[1],0,0,8,x,y,v[1][0],v[1][1]>>1,fieldStep,average);
                mpeg_mc_add_prediction(c,c[0x1bc/4],sel[3],1,0,8,x,y,v[3][0],v[3][1]>>1,fieldStep,average);
            }
        } else if(mode==1) {
            mpeg_mc_add_prediction(c,sel[1]?c[0x1dc/4]:c[0x1cc/4],0,0,0,16,x,y,v[1][0],v[1][1],0,average);
        } else if(mode==2) {
            mpeg_mc_add_prediction(c,sel[1]?c[0x1dc/4]:c[0x1cc/4],0,0,0,8,x,y,v[1][0],v[1][1],0,average);
            mpeg_mc_add_prediction(c,sel[3]?c[0x1dc/4]:c[0x1cc/4],0,0,8,8,x,y,v[3][0],v[3][1],0,average);
        } else mpeg_report_error_format(c,D_003bbd08,mode);
    }
}







