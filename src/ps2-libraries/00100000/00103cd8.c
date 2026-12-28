typedef struct { char pad[16]; int flags, reserved, id; } Entry;
typedef struct { Entry *entry; int id; } Ref;

int sceSifCheckStatRpc(Ref *ref)
{
    Entry *entry = ref->entry;
    if (!entry || ref->id != entry->id || !(entry->flags & 1))
        return 0;
    return 1;
}
