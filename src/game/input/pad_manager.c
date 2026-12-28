/* input/pad_manager: 0x0013cd40 to 0x0013d2b0. The grouping is well supported. */

#include "game/input/pad_manager.h"
#include "game/input/controller.h"
#include "game/input/pad_state.h"
#include "game/input/pad_vibration.h"

/* Two animation contexts with distinct strides and shared descriptors. */
typedef struct {
    unsigned char prefix[0xb08];
    int active;
    unsigned char tail[0x34];
} Object;
typedef struct { unsigned char data[0x814]; } State;
typedef struct { unsigned word[5]; } Descriptor;
/* Channel records have a fixed 0xb40-byte stride. Parameter meanings are provisional. */
typedef struct { unsigned char data[0xb40]; } Channel;

extern int pad_vibration_start(char *, void *, float);
extern void pad_vibration_init(State *);
extern void pad_vibration_update(State *);
extern float pad_vibration_get_level(State *, int);
extern int pad_state_enable_source(Object *, int);
extern int pad_state_set_action_repeat(Channel *, int, int, int);
extern int pad_state_set_button_repeat(Channel *, int, int, int);
extern int pad_state_set_action_rules(unsigned char *, int, int);
extern int pad_state_enable_actions(Object *);
extern int pad_state_set_mode(unsigned char *, int);
extern int pad_state_get_mode(unsigned char *, void *);
extern float pad_state_get_value(unsigned char *, int);
extern int pad_state_is_button_repeated(unsigned char *, int);
extern int pad_state_is_action_repeated(unsigned char *, int, int);
extern int pad_state_update(Object *);
extern int controller_set_open_parameters(Object *, int, unsigned, int, int, void *);
extern int controller_open(Object *);
extern int controller_set_motor_level(Object *, int, unsigned);
extern void pad_record_store_frame(Object *, const Descriptor *);
extern void pad_record_replay_frame(Object *, const Descriptor *);
extern Descriptor pad_record_capture_rings[2];
extern Descriptor pad_record_replay_rings[2];

void pad_init(void)
{
    extern Object pad_state_table[2];
    extern State pad_vibration_table[2];
    unsigned index;
    unsigned offset;
    controller_init_library();
    for (index = 0, offset = 0; index < 2; ++index, offset += sizeof(Object)) {
        Object *object = (Object *)((unsigned)pad_state_table + offset);
        int enabled = 1;
        controller_set_open_parameters(object, 2, index, 0, 0, 0);
        controller_open(object);
        object->active = enabled;
        if (index == 0)
            pad_state_enable_source(object, enabled);
        pad_state_enable_actions(object);
        pad_set_repeat_timing(index, enabled, enabled);
    }
    {
        unsigned stateOffset, stateIndex;
        for (stateIndex = 0, stateOffset = 0; stateIndex < 2; ++stateIndex, stateOffset += sizeof(State))
            pad_vibration_init((State *)((unsigned)pad_vibration_table + stateOffset));
    }
}

void pad_set_action_rules(int arg0, char *arg1, int arg2)
{
    extern unsigned char pad_state_table[];
    pad_state_set_action_rules((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)), (int)arg1, arg2);
}

int pad_is_ready(int arg0)
{
    extern unsigned char pad_state_table[];
    return pad_state_is_ready((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)));
}

int pad_update_all(void)
{
    extern Object pad_state_table[2];
    extern State pad_vibration_table[2];
    unsigned i;
    Object *object;
    float first, second;

    for (i = 0; i < 2; i++) {
        pad_vibration_update(&pad_vibration_table[i]);
        first = pad_vibration_get_level(&pad_vibration_table[i], 0);
        second = pad_vibration_get_level(&pad_vibration_table[i], 1);
        controller_set_motor_level(&pad_state_table[i], 0, (unsigned)first);
        controller_set_motor_level(&pad_state_table[i], 1, (unsigned)second);
    }
    for (i = 0; i < 2; i++) {
        object = &pad_state_table[i];
        pad_record_replay_frame(object, &pad_record_replay_rings[i]);
        pad_state_update(object);
        pad_record_store_frame(object, &pad_record_capture_rings[i]);
    }
    return 1;
}

int pad_is_action_on(int arg0, int arg1, int arg2)
{
    extern unsigned char pad_state_table[];
    return pad_state_is_action_on((pad_state_table + ((unsigned)arg0 * 0xb40)), arg1, 0, arg2);
}

int pad_is_button_on(int arg0, int arg1, int arg2)
{
    extern unsigned char pad_state_table[];
    return pad_state_is_button_on((pad_state_table + ((unsigned)arg0 * 0xb40)), arg1, 0, arg2);
}

int pad_is_action_on_in_mode(int arg0, int arg1, int arg2, int arg3)
{
    extern unsigned char pad_state_table[];
    return pad_state_is_action_on_in_mode((pad_state_table + ((unsigned)arg0 * 0xb40)), arg1, arg2, 0, arg3);
}

int pad_set_repeat_timing(int channel, int first, int second)
{
    extern Channel pad_state_table[];
    unsigned i;
    for (i = 0; i < 32; ++i) {
        Channel *record = &pad_state_table[channel];
        pad_state_set_action_repeat(record, i, first, second);
        pad_state_set_button_repeat(record, i, first, second);
    }
    return 1;
}

int pad_is_button_repeated(int arg0, int arg1)
{
    extern unsigned char pad_state_table[];
    return pad_state_is_button_repeated((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)), arg1);
}

int pad_is_action_repeated(int arg0, int arg1, int arg2)
{
    extern unsigned char pad_state_table[];
    return pad_state_is_action_repeated((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)), arg1, arg2);
}

float pad_get_stick_axis(int arg0, int arg1)
{
    extern unsigned char pad_state_table[];
    return pad_state_get_value((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)), arg1);
}

void pad_set_mode(int arg0, int arg1)
{
    extern unsigned char pad_state_table[];
    pad_state_set_mode((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)), arg1);
}

void pad_get_mode(int arg0, char *arg1)
{
    extern unsigned char pad_state_table[];
    pad_state_get_mode((pad_state_table + ((unsigned)(((unsigned)(((unsigned)arg0 << 4) - arg0) << 2) - (((unsigned)arg0 << 4) - arg0)) << 6)), (void *)arg1);
}

 void pad_vibration_play(int i, float k, char *a) {
    extern char pad_vibration_table[]; pad_vibration_start(pad_vibration_table+i*2068, (void *)a, k); }

 void pad_vibration_stop(int i) {
    extern char pad_vibration_table[]; pad_vibration_stop_all(pad_vibration_table+i*2068); }

 void pad_set_vibration_scale(int i, int index, float value) {
    extern char pad_vibration_table[]; pad_vibration_set_motor_scale((float *)(pad_vibration_table+i*2068), index, value); }
