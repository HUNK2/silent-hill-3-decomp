/* The caller supplies a size and a callback for a temporary work area.
   Size is positive and alignment is a nonzero power of two. The caller
   keeps size plus alignment below the stack limit. Result semantics are provisional. */
typedef int (*Callback)(unsigned, unsigned char *, void *);

int memory_call_with_aligned_buffer(unsigned size, Callback callback, void *context, unsigned alignment)
{
    unsigned mask = alignment - 1;
    unsigned char buffer[size + mask];
    return callback(size, buffer + (-(unsigned)buffer & mask), context);
}

