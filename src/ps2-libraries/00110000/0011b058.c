typedef struct Decoder Decoder;
typedef struct { void (*handler[11])(Decoder *); } Extensions;
extern const Extensions D_003bbe70;
extern void mpeg_next_start_code(Decoder *);
extern unsigned mpeg_peek_bits(Decoder *, int);
extern void mpeg_skip_bits(Decoder *, int);
extern unsigned mpeg_get_bits(Decoder *, int);

/* Dispatch extension headers and skip user-data start codes. */
void mpeg_parse_extensions_user_data(Decoder *decoder)
{
    Extensions extensions;
    unsigned code;
    unsigned user_code = 0x1b2;
    unsigned extension_code = 0x1b5;
    unsigned highest;
    __builtin_memcpy(&extensions, &D_003bbe70, sizeof(extensions));
    mpeg_next_start_code(decoder);
    highest = 10;
    while ((code = mpeg_peek_bits(decoder, 32)) == extension_code || code == user_code) {
        if (code == extension_code) {
            unsigned extension;

            mpeg_skip_bits(decoder, 32);
            extension = mpeg_get_bits(decoder, 4);
            extension = highest < extension ? 0 : extension;
            extensions.handler[extension](decoder);
            mpeg_next_start_code(decoder);
        } else {
            mpeg_skip_bits(decoder, 32);
            mpeg_next_start_code(decoder);
        }
    }
}







