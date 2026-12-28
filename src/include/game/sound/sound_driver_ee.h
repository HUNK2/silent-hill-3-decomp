#ifndef SH3_GAME_SOUND_SOUND_DRIVER_EE_H
#define SH3_GAME_SOUND_SOUND_DRIVER_EE_H

/* Functions of game/sound/sound_driver_ee.c. */
void sound_driver_init(int arg);
void sound_driver_alloc_iop_buffers(void);
void sound_driver_update(void);
void sound_driver_add_command(int first, int second);
void sound_driver_flush_commands(void);
void sound_driver_setup_iop(int a0);
void sound_driver_send_loaded_banks(void);
void sound_driver_wait_bank(unsigned arg0);
void sound_driver_end_load(unsigned group, int slot);
int sound_driver_get_bank_state(unsigned x);
int sound_driver_begin_load(unsigned group, int type, int key);
unsigned int sound_driver_malloc_iop(unsigned int a0);
int sound_driver_play_se(int a0, int a1, int a2, int a3);
void sound_driver_change_se(unsigned id, unsigned left, unsigned right, unsigned value, unsigned bank);
void sound_driver_stop_se(unsigned arg0, int arg1);
void sound_driver_stop_all_se(void);
void sound_driver_stop_loop_se(void);
void sound_driver_play_seq(int device, int slot);
void sound_driver_stop_seq(void);
void sound_driver_set_seq_volume(int arg0, int arg1);
void sound_driver_stop_noise(void);
void sound_driver_set_reverb(int arg0, int arg1);
void sound_driver_set_mono(int x);
void sound_driver_set_master_volume(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   sound_driver_receive_status,
   sound_driver_malloc_ee,
   sound_driver_set_noise. */

#endif
