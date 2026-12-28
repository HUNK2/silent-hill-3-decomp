/* Inferred frame selection. The caller must supply picture structure 1..3.
   Pointer words and metadata offsets are provisional. */
typedef struct {
    int header[6];
    long long pts,dts;
    int ready,type,structure,flags[12];
} Picture;
typedef struct { Picture *prev,*next,*current,*scratch; } Set;
typedef struct {
    int data[110];
    Set frame,top,bottom;
    int state[(0x828-0x1e8)/4];
    long long pts,dts;
} Context;
int mpeg_select_picture_buffers(Context *c,int second)
{
    Picture *p = 0;
    int ok = 0;
    int structure = c->data[93];
    int limit = 4;
    if (structure == 3)
        limit = 2;
    if(c->data[0x150/4]==3) {
        c->frame.current=c->frame.scratch;
        c->top.current=c->top.scratch;
        c->bottom.current=c->bottom.scratch;
        if(c->data[40]+c->data[41]>=limit) {
            c->data[58]=0;
            c->data[106]=0;
            c->data[105]=0;
        }
        if((c->data[58]||c->data[106])&&!c->data[105]) {
            c->frame.prev->ready=0;
            c->top.prev->ready=0;
            c->bottom.prev->ready=0;
        }
        c->data[58]=0;
        c->data[106]=0;
        if(c->data[93]==3) {
            if((c->frame.prev->ready==1||c->data[105])&&c->frame.next->ready==1) ok=1;
        } else {
            if(((c->top.prev->ready==1&&c->bottom.prev->ready==1)||c->data[105])
                &&c->top.next->ready==1&&c->bottom.next->ready==1) ok=1;
        }
    } else {
        if(!second) {
            Picture *t=c->frame.prev;
            c->frame.prev=c->frame.next;
            c->frame.next=t;
            t=c->top.prev;
            c->top.prev=c->top.next;
            c->top.next=t;
            t=c->bottom.prev;
            c->bottom.prev=c->bottom.next;
            c->bottom.next=t;
        }
        c->frame.current=c->frame.next;
        c->top.current=c->top.next;
        c->bottom.current=c->bottom.next;
        if(c->data[93]==3) {
            if(c->data[84]!=2||c->frame.prev->ready==1) ok=1;
        } else {
            Picture *other=c->data[93]==1?c->bottom.next:c->top.next;
            if(c->data[84]!=2)
                ok=1;
            else if((second&&other->ready==1)||
                    (c->top.prev->ready==1&&c->bottom.prev->ready==1))
                ok=1;
        }
    }
    switch(c->data[93]) {
        case 1: p=c->top.current; break;
        case 2: p=c->bottom.current; break;
        case 3: p=c->frame.current; break;
    }
    p->ready=0;
    p->type=c->data[84];
    p->structure=c->data[93];
    p->pts=c->pts;
    p->dts=c->dts;
    p->flags[0]=c->data[79];
    p->flags[1]=c->data[98];
    p->flags[2]=c->data[94];
    p->flags[3]=c->data[97];
    p->flags[4]=c->data[99];
    p->flags[5]=c->data[100];
    p->flags[6]=c->data[101];
    p->flags[7]=c->data[102];
    p->flags[8]=c->data[103];
    p->flags[9]=c->data[104];
    p->flags[10]=c->data[82];
    p->flags[11]=c->data[83];
    return ok;
}
