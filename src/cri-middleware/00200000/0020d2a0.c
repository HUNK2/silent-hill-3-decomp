typedef struct Node { struct Node *next; } Node; typedef struct { char pad[20]; Node *head; } S;
int sj_uni_get_num_free_nodes(S *p) { int n=0; Node *q=p->head; while(q) { q=q->next; n++; } return n; }
