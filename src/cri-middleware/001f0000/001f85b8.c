extern const char D_003bfeb0[], D_003bfee8[];
extern int cri_error_report(const char *);

int adxf_ChkPrmPt(unsigned index, const void *buffer)
{
    if (index >= 256) {
        cri_error_report(D_003bfeb0);
        return -3;
    }
    if (!buffer) {
        cri_error_report(D_003bfee8);
        return -3;
    }
    return 0;
}
