extern void (*D_0036c590)(int, unsigned char *);
extern int D_0036c594;
extern unsigned char D_0036c598[];
extern unsigned char *strncpy(unsigned char *, const char *, int);
extern int svm_report_error_format(unsigned char *);

int cri_error_report(const char *message)
{
    register void (*notify)(int, unsigned char *);

    strncpy(D_0036c598, message, 0xff);
    notify = D_0036c590;
    if (notify)
        notify(D_0036c594, D_0036c598);
    return svm_report_error_format(D_0036c598);
}



