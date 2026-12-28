/* Characters are normalized before comparison. */
extern int dvci_normalize_char(signed char);

int dvci_compare_char(signed char left, signed char right)
{
    int normalizedLeft = dvci_normalize_char(left);
    int normalizedRight = dvci_normalize_char(right);
    return normalizedLeft == normalizedRight ? 0 : -1;
}
