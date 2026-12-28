/* Zero a signed word conditionally. The original word and the test
 * are evaluated unconditionally. A disabled output is always zero. */
static inline int sh3_gate_enable(int value, int enabled)
{
    asm {
        movz value, zero, enabled
    }
    return value;
}

static inline int sh3_gate_disable(int value, int disabled)
{
    asm {
        movn value, zero, disabled
    }
    return value;
}
