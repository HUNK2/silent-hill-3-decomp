typedef struct { int unknown; void *child; } S; extern int adxstm_get_read_busy(void *);
int adxf_get_transfer_status(S *p) { void *child; if(!p) return 0; child=p->child; if(!child) return 0; return adxstm_get_read_busy(child); }
