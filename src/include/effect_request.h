#ifndef SH3_EFFECT_REQUEST_H
#define SH3_EFFECT_REQUEST_H

#include "vector.h"

/* The message that asks the effect system (FUN_001c20c0) for a new effect. */
typedef struct EffectRequest {
    int unk00;
    int effect_class;
    int object_id;
    int id_output;
    Vector position;
    Vector direction;
    float intensity;
    float scale;
    int variant;
    int index;
} EffectRequest;

#endif
