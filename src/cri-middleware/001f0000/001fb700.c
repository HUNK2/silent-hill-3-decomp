typedef struct {
    int first, second, third, fourth;
} Parameters;

typedef struct {
    Parameters parameters;
    int command;
} Request;

extern void adxm_setup_threads(Request *);

void adxps2_setup_threads(const Parameters *parameters)
{
    Request request;
    Request *argument;
    if (parameters) {
        request.parameters.fourth = parameters->fourth;
        request.parameters.first = parameters->first;
        request.parameters.second = parameters->second;
        request.parameters.third = parameters->third;
        request.command = 25;
        argument = &request;
    } else {
        argument = 0;
    }
    adxm_setup_threads(argument);
}
