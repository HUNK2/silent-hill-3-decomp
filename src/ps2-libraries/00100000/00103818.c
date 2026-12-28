typedef struct Link { int id; char reserved[0x34]; struct Link *next; } Link;
typedef struct Group { int prefix[2]; Link *first; int reserved[2]; struct Group *next; } Group;

Link *candidate(int id,Group **state)
{
    Group *g;
    for(g=state[10];g;g=g->next){
        Link *item;
        for(item=g->first;item;item=item->next){
            if(item->id==id) return item;
        }
    }
    return 0;
}
