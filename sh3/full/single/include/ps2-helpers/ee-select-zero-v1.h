/* Select a signed word on the EE without branching. Both value
 * expressions are evaluated. When test is nonzero keep the fallback. */
static inline int sh3_select_zero(int test, int if_zero, int fallback)
{
    asm {
        movz fallback, if_zero, test
    }
    return fallback;
}
