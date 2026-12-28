/* effect/light_pattern_8_tracks: 0x00329bd0 to 0x00329c20. The grouping is likely. */

#include "game/effect/light_pattern_8_tracks.h"
#include "game/effect/light_pattern_12_tracks.h"

/* Each track steps through a byte stream terminated by 0xff. */
typedef struct {
    const unsigned char **streams;
    int count;
} StreamBank;
typedef struct {
    float position;
    float speed;
    const unsigned char *stream;
    const StreamBank *volatile bank;
} Track;
typedef struct {
    unsigned char reserved0[0x10];
    unsigned char initialized;
    unsigned char reserved1[0x4b];
    const void *configuration;
    int active;
    Track tracks[8];
} State;

extern int rand(void);
extern const StreamBank *light_pattern_8_track_banks[8];
extern const unsigned char light_pattern_8_texture_ids[];

int light_pattern_8_get_length(const unsigned char *p) { int n=0; while (*p++ != 0xff) n++; return n; }

void light_pattern_8_show_sprite(unsigned x) { FUN_003004e0((unsigned char)(1u << (x&7)),x>>3); }

#pragma divbyzerocheck on
void light_pattern_8_update(State *state)
{
    if (!state->initialized) {
        Track *track;
        int i;
        int active = 1;
        const void *configuration = light_pattern_8_texture_ids;
        state->configuration = configuration;
        state->active = active;
        track = state->tracks;
        i = 0;
        for (; i < 8; ++i, ++track) {
            int choice, length;
            track->bank = light_pattern_8_track_banks[i];
            choice = rand() % track->bank->count;
            track->stream = track->bank->streams[choice];
            track->speed = 0.6f;
            length = light_pattern_8_get_length(track->stream);
            track->position = (float)(rand() % length);
        }
    } else {
        int i;
        Track *track = state->tracks;
        for (i = 0; i < 8; ++i, ++track) {
            int code = track->stream[(int)track->position];
            if (code == 0xff) {
                int choice = rand() % track->bank->count;
                track->stream = track->bank->streams[choice];
                track->position = 0.0f;
                code = track->stream[0];
            }
            light_pattern_8_show_sprite((unsigned char)code);
            track->position += track->speed;
        }
    }
}
#pragma divbyzerocheck reset
