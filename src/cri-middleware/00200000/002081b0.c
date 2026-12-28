/* Characters are normalized before comparison. */
extern int htci_normalize_char(signed char);

int htci_compare_char(signed char left, signed char right)
{
    int normalizedLeft = htci_normalize_char(left);
    int normalizedRight = htci_normalize_char(right);
    return normalizedLeft == normalizedRight ? 0 : -1;
}
