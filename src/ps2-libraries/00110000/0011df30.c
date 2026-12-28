typedef struct { char unknown[0x40]; void *buffer; } Context;
extern void mpeg_start_dma_to_ipu(void *, const void *, int);
void mpeg_add_bitstream_data(Context *context, const void *source, int size) { mpeg_start_dma_to_ipu(context->buffer, source, ((size + 19) / 16) * 16); }
