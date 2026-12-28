/* input/pad_state: 0x0013d2e0 to 0x0013de40. The grouping is well supported. */

#include "game/input/pad_state.h"

typedef struct History History;
typedef struct Pad Pad;
typedef struct Entry Entry;
typedef struct Counts Counts;
typedef struct Intervals Intervals;

/* Inferred pad history, dead-zone processing and synthetic input. */
typedef struct {
    unsigned mode,buttons;
    float axes[32];
} Extra;
struct History {
    unsigned int current;
    unsigned int previous;
    unsigned int buttons;
    unsigned int pressed;
    unsigned int held;
    unsigned int released;
    int bank;
    float values[2][32];
    int duration[32];
    float sum[32];
};
struct Pad {
    char reserved00[0x340];
    Extra extra;
    History history;
    float dead[32];
    char reserved664[0x100];
    int transformed;
    int unknown;
    History active;
    char reserved2[384];
    int enabled;
    unsigned int updates;
    char reserved3[8];
    int timestamp;
};
#define AXES case 16: case 17: case 18: case 19
#define VALUE h->values[h->bank][i]
typedef struct {
    unsigned current, previous, active, pressed, held, released;
    volatile unsigned bank;
    float samples[2][32];
    unsigned duration[32];
    float total[32];
} State;
struct Entry {
    unsigned int index;
    unsigned int token;
    int disabled;
    int value;
};
typedef struct {
    char reserved0[0x3c8];
    char samples[0x39c];
    const Entry *rules;
    unsigned limit;
    State state;
} Context;
typedef struct {
    int unknown[6];
    int bank;
    float rows[][32];
} State_13d970;
typedef struct { int unknown; int selected; } Selection;
/* Offset 8 begins the mask table. Mode selects all bits or any bit. */
typedef struct {
    unsigned reserved[2];
    unsigned masks[1];
} MaskTable;
/* Evaluate the indexed rule of a configured object. Field names are provisional. */
struct Counts {
    unsigned int data[71];
    unsigned int f11c[1];
    char reserved120[0x7c];
};
struct Intervals {
    unsigned int data[32];
    unsigned int limit[32];
    unsigned int f100[1];
    char reserved104[0x7c];
};
struct S { char a[0x3d0]; int values[]; };
/* Reads one analogue input and rescales it above its resting baseline.
   Returns -1 when the pad is unavailable. Field names are provisional. */
typedef struct {
    int bank;
    float value[4][32];
} Samples;
typedef struct {
    char fields[0x3e0];
    Samples samples;
    float baseline[32];
    char reserved[0x4a4];
    int available;
} State_13dc40;
typedef struct { char pad[0x3c8]; char a[0x21c]; char b[0x524]; int enabled,value; } S_13dcd0;
typedef struct {
    char data[0x76c];
    Counts counts;
    char reserved[0x988 - 0x76c - sizeof(Counts)];
    Intervals periods;
    int configured;
    unsigned position;
    int active, selector;
} Work;

extern void pad_state_update_buttons(Pad *pad);
extern void pad_state_update_actions(Context *context);
extern unsigned int pad_state_match_rule(const MaskTable *table, const Entry *entry);
extern float pad_state_average_inputs(const State_13d970 *state, const Selection *selection);
extern int pad_state_test_mask(const MaskTable *table, int index, int any, int mask);
extern int pad_state_is_repeat_due(Counts *a0, Intervals *a1, unsigned int a2, int a3);
extern int controller_is_ready(void *);
extern int controller_update(void *);
extern unsigned controller_get_buttons(Pad *);
extern float controller_get_value(Pad *,unsigned);

void pad_state_update_buttons(Pad *pad)
{
    History *h=&pad->history;
    Extra *extra=&pad->extra;
    unsigned i;
    h->bank++;
    h->bank&=1;
    h->previous=h->current;
    h->current=0;
    if(extra->mode&1) h->current=controller_get_buttons(pad);
    if(extra->mode&2){
        h->current|=extra->buttons;
        extra->buttons=0;
    }
    h->buttons=h->current;
    h->pressed=h->current & ~h->previous;
    h->held=h->current & h->previous;
    h->released=~h->current & h->previous;
    for(i=0;i<28;i++){
        switch(i){
        AXES: VALUE=0.5f; break;
        default: VALUE=0;
        }
        if((extra->mode&1) && controller_is_ready(pad)){
            VALUE=controller_get_value(pad,i);
            switch(i){
            AXES:
                if(0.0f!=pad->dead[i]){
                    float *p=&VALUE;
                    float dead=0.5f*pad->dead[i];
                    float value;
                    float delta=*p-0.5f;
                    float sign=1.0f;
                    if(delta<0){
                        sign=-1.0f;
                        delta*=-1.0f;
                    }
                    value=delta-dead;
                    if(value>0) value/=0.5f-dead;
                    else value=0;
                    value*=0.5f;
                    value*=sign;
                    value+=0.5f;
                    *p=value;
                }
                break;
            default:
                if(0.0f!=pad->dead[i]){
                    float *p=&VALUE;
                    float dead=pad->dead[i];
                    float value=*p-dead;
                    if(value>0) value/=1.0f-dead;
                    else value=0;
                    *p=value;
                }
            }
        }
        if(extra->mode&2){
            float *p=&VALUE,*e=&extra->axes[i];
            float value=*p+*e,reset=0;
            switch(i){
            AXES:
                value-=1.0f;
                if(value< -0.5f) value=-0.5f;
                if(0.5f<value) value=0.5f;
                value+=0.5f;
                reset=0.5f;
                break;
            default:
                if(value<0) value=0;
                if(1.0f<value) value=1.0f;
            }
            *p=value;
            *e=reset;
        }
        if(h->held&(1u<<i)){
            h->duration[i]++;
            h->sum[i]+=VALUE;
        }else{
            h->duration[i]=0;
            h->sum[i]=0;
        }
    }
}

void pad_state_update_actions(Context *context)
{
    State *state = &context->state;
    unsigned i = 0, offset = 0;
    unsigned sampleOffset, j;
    ++context->state.bank;
    context->state.bank &= 1;
    context->state.previous = context->state.current;
    context->state.current = 0;
    for (; i < context->limit; offset += sizeof(Entry), ++i) {
        const Entry *rule = (const Entry *)((const char *)context->rules + offset);
        unsigned mask = pad_state_match_rule((const MaskTable *)context->samples, rule);
        float sample;
        state->current |= mask;
        sample = pad_state_average_inputs((State_13d970 *)context->samples, (Selection *)rule);
        state->samples[state->bank][rule->index] = sample;
    }
    state->active = state->current;
    state->pressed = state->current & ~state->previous;
    state->held = state->current & state->previous;
    state->released = ~state->current & state->previous;
    for (j = 0, sampleOffset = 0; j < context->limit; sampleOffset += sizeof(float), ++j) {
        if (state->held & (1u << j)) {
            State *sample = (State *)((char *)state + sampleOffset);
            const char *row;
            ++sample->duration[0];
            row = (const char *)state + state->bank * sizeof(state->samples[0]);
            row += sampleOffset;
            sample->total[0] += *(const float *)(row + 0x1c);
        } else {
            State *sample = (State *)((char *)state + sampleOffset);
            sample->duration[0] = 0;
            sample->total[0] = 0.0f;
        }
    }
}

unsigned int pad_state_match_rule(const MaskTable *table, const Entry *entry) {
    unsigned int mask = 0;
    if (entry->disabled == 0 && pad_state_test_mask(table, 0, entry->value, entry->token)) {
        mask |= 1u << entry->index;
    }
    return mask;
}

float pad_state_average_inputs(const State_13d970 *state, const Selection *selection)
{
    float sample;
    float sum, count;
    unsigned i;
    sum = 0.0f;
    i = 0;
    count = sum;

    for (; i < 28; ++i) {
        if ((selection->selected >> i) & 1) {
            count += 1.0f;
            sum += (sample = state->rows[state->bank][i]);
        }
    }
    if (0.0f != count)
        sum *= 1.0f / count;
    return sum;
}

int pad_state_test_mask(const MaskTable *table, int index, int any, int mask)
{
    int result = 0;
    if (mask) {
        if (any == 0) {
            if ((mask ^ (table->masks[index] & mask)) == 0)
                result = 1;
        } else {
            if (table->masks[index] & mask)
                result = 1;
        }
    }
    return result;
}

#pragma divbyzerocheck on
int pad_state_is_repeat_due(Counts *a0, Intervals *a1, unsigned int a2, int a3) {
    unsigned int v = a0->f11c[a3];
    int ret = 0;
    if (v >= a1->limit[a3]) {
        ret = !(a2 % a1->f100[a3]);
    } else if (v == 1) {
        ret = 1;
    }
    return ret;
}
#pragma divbyzerocheck reset

int pad_state_enable_source(int *p,int mask) { int r=0; if(p[706]) { r=1; p[208]|=mask; } return r; }

int pad_state_set_action_repeat(int *p, int i, int a, int b) { p[i+642]=a; p[i+674]=b; return 1; }

int pad_state_set_button_repeat(int *p, int i, int a, int b) { p[i+409]=a; p[i+441]=b; return 1; }

int pad_state_set_action_rules(int *p, int a, int b) { int result = 0; if (p[706]) { p[473]=a; result=1; p[474]=b; } return result; }

int pad_state_enable_actions(int *p) { int result = 0; if (p[706]) { result = 1; p[708] = result; } return result; }

int pad_state_set_mode(int *p, int x) { if (p[706]) p[709]=x; return 0; }

int pad_state_get_mode(int *p,int *x) { if (p[706]) *x=p[709]; return 0; }

 int pad_state_is_action_on(unsigned char *p,int a,int b,int c) {
     int result=0; if (*(int *)(p+0xb08)) result=pad_state_test_mask((MaskTable *)(p+0x76c),a,b,c); return result; }

 int pad_state_get_buttons(struct S *p,int i) { int r=0; if (*(int *)((char *)p+0xb08)) r=p->values[i]; return r; }

 int pad_state_is_button_on(unsigned char *p,int a,int b,int c) {
     int result=0; if (*(int *)(p+0xb08)) result=pad_state_test_mask((MaskTable *)(p+0x3c8),a,b,c); return result; }

static inline float normalised(const Samples *samples, const float *baseline, int index)
{
    float result = samples->value[samples->bank][index];

    if (result >= 0.0f) {
        result -= baseline[index];
        result /= 1.0f - baseline[index];
        if (result < 0.0f)
            result = 0.0f;
    } else {
        result = -1.0f;
    }
    return result;
}
float pad_state_get_value(const State_13dc40 *state, int index)
{
    float result = -1.0f;

    if (state->available != 0)
        result = normalised(&state->samples, state->baseline, index);
    return result;
}

int pad_state_is_button_repeated(S_13dcd0 *p,int x) {
    extern int pad_state_is_repeat_due(void *,void *,int,int); int r=0; if (p->enabled) r=pad_state_is_repeat_due(p->a,p->b,p->value,x); return r; }

int pad_state_inject_buttons(int *p,int mask) { int r=0; if(p[706]) { r=1; p[209]|=mask; } return r; }

int pad_state_inject_value(unsigned char *p,unsigned i,float x) { int r=0; if (*(int *)(p+0xb08)) { unsigned off=i*4; off+=(unsigned)p; r=1; *(float *)(off+0x348)=x; } return r; }

int pad_state_is_action_on_in_mode(unsigned char * object0, int arg1, int arg2, int arg3, int arg4)
{
    int result=0;
    int value0;
    int value1;
    int value2;

    value0 = *(int *)(object0 + 0xb08);
    if (value0 != 0) {
        value1 = *(int *)(object0 + 0xb10);
        if (value1 != 0) {
            value2 = *(int *)(object0 + 0xb14);
            if (value2 == arg1) {
                result = pad_state_test_mask((MaskTable *)((object0 + 0x76c)), arg2, arg3, arg4);
            }
        }
    }
    return result;
}

int pad_state_is_action_repeated(Work *p, int selector, int index)
{
    int result = 0;
    if (p->configured != 0 && p->active != 0 && p->selector == selector)
        result = pad_state_is_repeat_due(&p->counts, &p->periods, p->position, index);
    return result;
}

 int pad_state_is_ready(unsigned char *p) {
     int result=0; if (*(int *)(p+0xb08)) result=controller_is_ready(p); return result; }

int pad_state_update(Pad *state)
{
    int result = 0;
    if (state->enabled) {
        const History *pending;
        state->timestamp = controller_update(state);
        pad_state_update_buttons(state);
        pending = &state->history;
        if (state->transformed)
            pad_state_update_actions((Context *)state);
        else
            state->active = *pending;
        ++state->updates;
        result = 1;
    }
    return result;
}
