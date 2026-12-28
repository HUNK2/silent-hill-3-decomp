typedef __int128 Vector;
typedef struct { Vector coordinate, other; } Vertex;
extern float FUN_001db410(float, float, float, float, float);

void FUN_001c75e0(const float *position, int input, int count,
                  float start, float first_scale, float unused14, float unused15,
                  float second, float second_scale, float last, float last_scale)
{
    float scale = 1.0f;
    float x = position[0];
    float z;
    Vertex *vertices = (Vertex *)input;
    int i;

    if (!(x < start)) {
        scale = FUN_001db410(start, 2500.0f + start, scale, first_scale, x);
    } else {
        z = position[2];
        if (!(z < second))
            scale = FUN_001db410(second, 1000.0f + second, scale, second_scale, z);
        else if (x <= last)
            scale = FUN_001db410(last, last - 1000.0f, scale, last_scale, z);
    }

    for (i = 0; i < count; ++i)
        sh3_vu_scale3(&vertices[i].coordinate, &vertices[i].coordinate, scale);
}
