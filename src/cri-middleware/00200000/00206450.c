int dvci_normalize_char(signed char c) { signed char out=c; if ((unsigned)(c-'a')<26) out=c-32; if(c=='\\') out='/'; return out; }
