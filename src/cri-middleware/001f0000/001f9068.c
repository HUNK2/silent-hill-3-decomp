typedef struct Resource Resource;
typedef struct {
    unsigned char unused[0xc];
    void (*release)(Resource *);
} ResourceOps;
struct Resource { const ResourceOps *ops; };

typedef struct {
    signed char unknown[2], active, pad;
    int reserved;
    Resource *resource;
    int unused[6];
    char *first;
    unsigned int second;
} State;

extern int D_0036ce20;
extern int cri_invalidate_dcache(char *, long long);

void adxf_release_read_stream(State *state)
{
    Resource *resource = state->resource;
    if (resource && state->active == 0) {
        if (D_0036ce20 == 1) {
            cri_invalidate_dcache(state->first, state->second);
            resource = state->resource;
        }
        resource->ops->release(resource);
        state->resource = 0;
    }
}

