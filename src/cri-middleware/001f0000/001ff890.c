int adx_is_end_marker(unsigned short *p,int length,int *out) { unsigned short v; if(length<2) return 0; v=*p; v=(v<<8)|(v>>8); if(v!=0x8001) return 0; *out=length; return 1; }
