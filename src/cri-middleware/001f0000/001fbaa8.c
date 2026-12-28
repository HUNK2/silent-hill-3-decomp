typedef struct V V; typedef struct Obj Obj; struct V { void *pad[9]; unsigned (*call)(Obj *,int); }; struct Obj { V *v; }; typedef struct { int pad[2]; Obj *obj; } E; typedef struct { int pad[3]; E **table; } S;
unsigned adxt_get_rna_data_samples(S *p,int i) { E **q=p->table; Obj *o; q+=i; o=q[2]->obj; return o->v->call(o,1)>>1; }

