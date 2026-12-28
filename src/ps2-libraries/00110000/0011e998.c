extern void sprintf(void *); extern void mpeg_report_error(void *,void *);
void mpeg_report_error_format(void *p) { char buffer[256]; sprintf(buffer); mpeg_report_error(p,buffer); }


