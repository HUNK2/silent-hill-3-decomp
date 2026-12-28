/* SH3_CONTEXT 0x001c75e0 */

typedef __int128 Vector;
typedef struct { Vector coordinate; Vector other; } Vertex;

extern float math_remap_clamped(float, float, float, float, float);

/* The vertex array is passed as an integer address. The type is inferred. */
extern void light_scale_by_height(int, int, float, float, float, float, float, float);

/* FUN_001c75e0 is the verified routine that directly precedes this one. It is
   included because MWCC orders float constant loads by what the unit compiled
   before. Its integer and float arguments use separate registers, so how the two
   kinds are interleaved is unknown. This interleaving was chosen only for the
   load order in FUN_001c7700 and does not change the code of FUN_001c75e0. */
void light_scale_by_position(float start, float first_scale, float unused14, float unused15,
                  const float *position, float second, float second_scale,
                  float last, int input, float last_scale, int count)
{
    float scale = 1.0f;
    float x = position[0];
    float z;
    Vertex *vertices = (Vertex *)input;
    int i;

    if (!(x < start)) {
        scale = math_remap_clamped(start, 2500.0f + start, scale, first_scale, x);
    } else {
        z = position[2];
        if (!(z < second))
            scale = math_remap_clamped(second, 1000.0f + second, scale, second_scale, z);
        else if (x <= last)
            scale = math_remap_clamped(last, last - 1000.0f, scale, last_scale, z);
    }

    for (i = 0; i < count; ++i)
        sh3_vu_scale3(&vertices[i].coordinate, &vertices[i].coordinate, scale);
}

typedef struct State {
    char unknown[32];
    float position[4];
} State;

extern State *character_get_player(void);
extern int light_get_directional_character(Vertex *, int);
extern int room_draw_get_room(void);
extern int global_flag_is_set(int);

/* The parameter orders of the two inline wrappers below were chosen only for the
   order of the float constant loads. */
static inline void bend(Vertex *vertices, int count, float last, float first, float low,
                        float high, float middle, State *state)
{
    light_scale_by_height((int)vertices, count, first, low, last, high, middle, state->position[1]);
}

static inline void scale_far(float start, const float *position, float last_scale,
                             int count, float second_scale, int input)
{
    light_scale_by_position(start, .2f, -24550.0f, .5f, position, 24250.0f, second_scale,
                 15350.0f, input, last_scale, count);
}

int light_get_directional_char_by_room(Vertex *vertices, int source)
{
    State *state = character_get_player();
    int count = light_get_directional_character(vertices, source);
    int i;

    /* The per-case locals and the braces around plain calls also exist only for
       the float constant load order. */
    switch (room_draw_get_room()) {
    case 0x35:
        {
            light_scale_by_height((int)vertices, count, -600.0f, .15f, 500.0f, .0001f, .4f, state->position[1]);
        }
        break;
    case 0x38:
    case 0x37:
        {
            float high;
            float low;
            float last;
            float first;
            float middle;

            high = .15f;
            low = .15f;
            last = 1375.0f;
            first = -1125.0f;
            middle = .5f;
            light_scale_by_height((int)vertices, count, first, low, last, high, middle, state->position[1]);
        }
        break;
    case 0x30:
        {
            float low;
            float last;

            last = 1000.0f;
            low = .15f;
            light_scale_by_height((int)vertices, count, -1125.0f, low, last, .2f, .5f, state->position[1]);
        }
        break;
    case 0x31:
        {
            light_scale_by_height((int)vertices, count, -1125.0f, .9f, 500.0f, .1f, 1.0f, state->position[1]);
        }
        break;
    case 0x3a:
        {
            float last;
            float middle;
            float high;
            float first;
            float low;

            first = -600.0f;
            high = .1f;
            last = 500.0f;
            middle = 1.0f;
            low = .3f;
            light_scale_by_height((int)vertices, count, first, low, last, high, middle, state->position[1]);
        }
        break;
    case 0x2f:
        {
            scale_far(-16250.0f, state->position, .35f, count, .35f, (int)vertices);
        }
        /* Fall through to the common depth check. */
    case 0x3b:
        if (state->position[2] < 20000.0f || !global_flag_is_set(5)) {
            for (i = 0; i < count; ++i) {
                __int128 *position = &vertices[i].coordinate;
                sh3_vu_scale3(position, position, .0001f);
            }
        }
        break;
    case 0xef:
        bend(vertices, count, 100.0f, -1000.0f, 1.0f, .2f, .01f, state);
        break;
    }
    return count;
}
