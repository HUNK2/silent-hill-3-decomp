

signed char *candidate(signed char *s,signed char c)
{
    signed char *last=0;
    while(*s){
        if(*s==c) last=s;
        ++s;
    }
    return *s==c?s:last;
}
