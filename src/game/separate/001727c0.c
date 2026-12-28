/* Argument positions follow the path search wrapper at 001532c0.
   The caller supplies a positive output limit. */
typedef int (*Rule)(const char *);
extern int fs_path_rules_apply(void *, Rule, char *, const char *, int, int, char *);

int fs_path_rules_resolve(void *state, Rule rule, char *out, const char *name, int limit, int index)
{
    char buffer[limit];
    return fs_path_rules_apply(state, rule, out, name, limit, index, buffer);
}
