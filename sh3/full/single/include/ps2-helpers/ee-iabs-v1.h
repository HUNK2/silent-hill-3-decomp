/* Signed integer magnitude on the EE. Use with values whose
 * negation fits in a signed word. The negation uses SUB. */
static inline int sh3_iabs(int value)
{
    asm {
        slt t7, value, zero
        sub t6, zero, value
        movn value, t6, t7
    }
    return value;
}
