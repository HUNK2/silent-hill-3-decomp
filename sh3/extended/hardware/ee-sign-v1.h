/* Sign of a signed word: -1, 0 or 1. The branch-likely form replaces the
 * value in place. */
static inline int sh3_integer_sign(int value)
{
    asm {
        .set noreorder
        sll value, value, 0
        beq value, zero, done
        nop
        bltzl value, done
        addi value, zero, -1
        addi value, zero, 1
    done:
        .set reorder
    }
    return value;
}
