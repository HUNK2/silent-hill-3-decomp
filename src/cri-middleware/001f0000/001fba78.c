extern void svm_call_type_callback(int);

void adxm_wait_server6_border(void)
{
    svm_call_type_callback(6);
}
