#ifndef SH3_GAME_MAIN_MAIN_H
#define SH3_GAME_MAIN_MAIN_H

/* Functions of game/main/main.c. */
void main_stop_vif0_dma(void);
int main_reset_dma(void);
void main_reset_gs(void);
void main_reset_vif1(void);
void main_start_timers(void);
void main_init_hardware(void);
void main_reset_vif_transfers(void);
void main_load_iop_modules(const char *argument);
void main_init_file_system(const char *argument);
int main_mount_stage_archives(char *name);
void main_init_system(void);
int main_check_soft_reset(void);
int main(int argc, char **argv);
int main_start_servers(void);
int main_start_core_servers(void);
int main_start_mc_server(void);

#endif
