/* Assemble the message, notify the registered handler and emit the buffer. */
extern void (*D_0036c590)(int, unsigned char *);
extern int D_0036c594;
extern unsigned char D_0036c598[];
extern unsigned char *strncpy(unsigned char *, const char *, unsigned int);
extern unsigned char *strncat(unsigned char *, const char *, unsigned int);
extern int svm_report_error_format(unsigned char *);

int cri_error_report_pair(const char *prefix, const char *detail)
{
    strncpy(D_0036c598, prefix, 0xff);
    strncat(D_0036c598, detail, 0xff);
    if (D_0036c590)
        D_0036c590(D_0036c594, D_0036c598);
    return svm_report_error_format(D_0036c598);
}


