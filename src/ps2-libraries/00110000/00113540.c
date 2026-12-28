char *strstr(char *text, const char *pattern)
{
    if (!*text)
        return *pattern ? 0 : text;
    do {
        int index = 0;
        for (;;) {
            char character = pattern[index];
            if (!character)
                return text;
            if (character != text[index])
                break;
            ++index;
        }
        ++text;
    } while (*text);
    return 0;
}
