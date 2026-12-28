extern unsigned sjrmt_get_num_data(int,int);
typedef struct {int pad; int value;} E; typedef struct { int pad[3]; E **table; } S;
unsigned adxt_get_iop_room_samples(S *p,int index) { E **q=p->table; q+=index; return sjrmt_get_num_data(q[2]->value,0)>>1; }
