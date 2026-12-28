extern unsigned event_flags_160;
extern int mall_b_00_door_knock_step;
extern float mall_b_00_door_knock_elapsed_seconds, mall_b_00_door_knock_random_delay_seconds;
extern float math_random_float(void), frame_get_seconds(void);
extern int player_request_event_action(int), sound_se_play(int, float, float), event_show_message(int);

static inline void sendSound(int id, float volume, float pan)
{
    sound_se_play(id, volume, pan);
}

static inline void playSound(int id)
{
    sendSound(id, 1.0f, 0.0f);
}

int mall_b_00_knock_on_door(void)
{
    if (!((event_flags_160 >> 17) & 1)) {
        mall_b_00_door_knock_step = 0;
        mall_b_00_door_knock_elapsed_seconds = 0.0f;
        mall_b_00_door_knock_random_delay_seconds = math_random_float();
        event_flags_160 |= 1u << 17;
        player_request_event_action(2);
        playSound(0x2ee0);
    }
    switch (mall_b_00_door_knock_step) {
    case 0:
        mall_b_00_door_knock_elapsed_seconds += frame_get_seconds();
        if (mall_b_00_door_knock_elapsed_seconds < 0.8f + mall_b_00_door_knock_random_delay_seconds)
            return 0;
        sound_se_play(0x2ee1, 1.0f, 0.0f);
        mall_b_00_door_knock_elapsed_seconds = 0.0f;
        ++mall_b_00_door_knock_step;
    case 1:
        mall_b_00_door_knock_elapsed_seconds += frame_get_seconds();
        if (mall_b_00_door_knock_elapsed_seconds < 0.8f)
            return 0;
        ++mall_b_00_door_knock_step;
        break;
    }
    if (!event_show_message(0x22))
        return 0;
    event_flags_160 &= ~(1u << 17);
    player_request_event_action(0);
    return 1;
}

