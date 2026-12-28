typedef struct {
    int reserved;
    int width;
    int height;
    int columns;
    int rows;
} Dimensions;

int mpeg_set_picture_size(Dimensions *dimensions, int width, int height)
{
    dimensions->width = width;
    dimensions->height = height;
    dimensions->columns = width >> 4;
    dimensions->rows = height >> 4;
    return 1;
}



