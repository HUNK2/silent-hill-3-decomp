/* The caller supplies a size and a callback for a temporary work area.
   The temporary size is positive. Callback result semantics are provisional. */
typedef int (*Callback)(unsigned, unsigned char *, void *);

int memory_call_with_stack_buffer(unsigned size, Callback callback, void *context)
{
    unsigned char buffer[size];
    return callback(size, buffer, context);
}

