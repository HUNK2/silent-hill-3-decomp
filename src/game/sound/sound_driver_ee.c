/* sound/sound_driver_ee: 0x001e4e30 to 0x001e5eb0. The grouping is well supported. */

#include "ps2-helpers/ee-barrier-volatile-v1.h"
#include "game/sound/sound_driver_ee.h"
#include "game/file/fsserve.h"
#include "game/graphics/vblank_sync.h"
#include "game/memory/memory_segments.h"
#include "game/sound/adx_stream_setup.h"
#include "game/sound/stage_sound_control.h"

typedef struct Pair Pair;
typedef struct Slot Slot;

/* The two words of each ring entry are written after advancing the index. */
struct Pair {
    int value;
    int state;
};
/* Set the selected slot's state. A valid subindex is supplied by the caller. */
struct Slot {
    int state;
    int extra[2];
};
/* Work buffers for seven channels. Entry 0 is not used here. */
typedef struct {
    int size;
    int reserved;
} BufferSize;
typedef struct {
    BufferSize buffer[2];
} Entry;
typedef struct {
    int reserved;
    int slot_sizes;
    int slot_addresses;
} Buffer;
typedef struct {
    Buffer buffer[3];
} Slot_1e5050;
typedef struct { unsigned first, second; } Pair_1e5210;
typedef struct {
    int setting0, setting1, primary_count, secondary_count;
    unsigned int primary_mask, secondary_mask;
} Setup;
typedef struct { Slot slots[3]; } Group;
struct Slot1E5 {
    int flag;
    int key;
    int handle;
};
typedef struct {
    int f0;
    int f4;
} Slot_1e5a10;
/* Pack two device command words after checking the selected bank. */
typedef struct { unsigned id, data; } Bank;

extern void debug_printf(const char *, ...);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(void *, int, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifCheckStatRpc(void *);
extern void sceSifInitIopHeap(void);
extern int sceSifAllocIopHeap(int);
extern void sceSdRemoteInit(void);
extern void sceSdRemote(int, int, int, int);
extern void strcpy(void *, void *);
extern void sound_driver_receive_status_alt(void);
extern signed char sound_driver_seq_channel_group_table[];
extern Entry sound_driver_bank_size_table[8];
extern char sound_driver_bind_error_text[];
extern char sound_driver_td_hd_buffer_text[];
extern char sound_driver_movie_buffer_text[];
extern char sound_driver_disc_bin_path_text;
extern char sound_driver_host_bin_path_text;
extern unsigned char sound_driver_data_init_text[];
extern const char sound_driver_end_load_text[];
extern char sound_driver_now_loading_error_text[];
extern char sound_driver_load_buffer_text[];
extern const char sound_driver_ee_memory_full_text[];
extern const char sound_driver_ee_malloc_text[];
extern const char sound_driver_iop_memory_full_text[];
extern const char sound_driver_iop_malloc_text[];
extern char sound_driver_se_slot_full_text[];
extern const Setup *volatile sound_driver_received_status;
extern int sound_driver_secondary_se_mask_alt;
extern volatile unsigned int sound_driver_secondary_se_mask;
extern int sound_driver_primary_se_mask_alt;
extern volatile unsigned int sound_driver_primary_se_mask;
extern Pair sound_driver_se_slots_alt[48];
extern int sound_driver_se_slot_0_number[24][2];
extern int sound_driver_secondary_se_slots[24][2];
extern int sound_driver_secondary_se_numbers[24][2];
extern int sound_driver_seq_number;
extern int sound_driver_seq_number;
extern int sound_driver_seq_is_playing;
extern int sound_driver_seq_volume;
extern char sound_driver_bank_slot_sizes[];
extern char sound_driver_bank_slot_addresses[];
extern int sound_driver_secondary_se_count;
extern int sound_driver_secondary_se_count;
extern int sound_driver_primary_se_count;
extern int sound_driver_primary_se_count;
extern int sound_driver_bank_states;
extern int sound_driver_bank_states;
extern char sound_driver_bin_path;
extern int D_01eeb080;
extern int D_01eeb080;
extern char sound_driver_rpc_client_alt;
extern int sound_driver_rpc_server;
extern unsigned char sound_driver_rpc_reply_buffer[];
extern char sound_driver_rpc_reply_buffer_alt;
extern Pair sound_driver_command_parameters[64];
extern unsigned int sound_driver_iop_heap_size_alt;
extern int sound_driver_iop_heap_size;
extern unsigned int sound_driver_iop_heap_next;
extern int sound_driver_iop_heap_next_alt;
extern unsigned int sound_driver_iop_heap_start;
extern int sound_driver_iop_heap_start_alt;
extern int sound_driver_ee_heap_size;
extern int sound_driver_ee_heap_next;
extern int sound_driver_ee_heap_start;

void sound_driver_init(int arg)
{
    extern int sound_driver_last_command_index;
    extern Pair sound_driver_command_queue[64];
    extern Slot sound_driver_bank_slots[8][3];
    extern char sound_driver_rpc_client[];
    extern int debug_printf(char *, ...);
    unsigned int i, j;
    sceSifInitIopHeap();
    sound_driver_ee_heap_next = (int)memory_segment_get_address(8);
    sound_driver_ee_heap_start = sound_driver_ee_heap_next;
    sound_driver_ee_heap_size = memory_segment_get_size(8);
    sound_driver_last_command_index = -1;
    sound_driver_seq_number = -1;
    sound_driver_seq_is_playing = 0;
    D_01eeb080 = 0;
    sound_driver_bank_states = 0;
    sound_driver_primary_se_count = 0;
    sound_driver_secondary_se_count = 0;
    sound_driver_primary_se_mask_alt = 0;
    sound_driver_secondary_se_mask_alt = 0;
    for (i = 0; i < 64; i++) {
        sound_driver_command_queue[i].value = 0;
        sound_driver_command_queue[i].state = 0;
    }
    for (i = 0; i < 48; i++) {
        sound_driver_se_slots_alt[i].value = 0;
        sound_driver_se_slots_alt[i].state = 0;
    }
    sceSdRemoteInit();
    sceSifInitRpc(0);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 3; ++j)
            sound_driver_bank_slots[i][j].state = 0;
    }
    for (;;) {
        if (sceSifBindRpc(sound_driver_rpc_client, 87, 0) < 0) debug_printf(sound_driver_bind_error_text);
        if (sound_driver_rpc_server) break;
        vblank_wait(0, 0);
    }
    sound_driver_setup_iop(arg);
    sceSdRemote(1, 0x8010, 0x800, 0xfc0);
}

void sound_driver_alloc_iop_buffers(void)
{
    extern Slot_1e5050 sound_driver_bank_slots[8];
    extern void debug_printf(void *, ...);
    char *address;
    unsigned int i;
    int j;
    int size;
    int total;

    total = 0;
    for (i = 1; i < 8; i++) {
        for (j = 0; j < 2; j++)
            total += sound_driver_bank_size_table[i].buffer[j].size;
    }
    address = (char *)sceSifAllocIopHeap(total);
    debug_printf(sound_driver_td_hd_buffer_text, total, address);
    for (i = 1; i < 8; i++) {
        for (j = 0; j < 2; j++) {
            sound_driver_bank_slots[i].buffer[j].slot_addresses = (int)address;
            size = sound_driver_bank_size_table[i].buffer[j].size;
            sound_driver_bank_slots[i].buffer[j].slot_sizes = size;
            address = (char *)((int)address + size);
        }
    }
    sound_driver_iop_heap_size = 0x1e000;
    sound_driver_iop_heap_next_alt = sceSifAllocIopHeap(sound_driver_iop_heap_size);
    sound_driver_iop_heap_start_alt = sound_driver_iop_heap_next_alt;
    debug_printf(sound_driver_movie_buffer_text, sound_driver_iop_heap_size, sound_driver_iop_heap_next_alt);
}

void sound_driver_update(void)
{
    adx_run_server();
    sound_driver_send_loaded_banks();
    sound_driver_add_command(0x19000000, 0);
    sound_driver_flush_commands();
}

void sound_driver_add_command(int first, int second)
{
    extern volatile unsigned int sound_driver_last_command_index;
    extern Pair sound_driver_command_queue[64];
    unsigned int index;
    ++sound_driver_last_command_index;
    sound_driver_last_command_index &= 63;
    index = sound_driver_last_command_index;
    sound_driver_command_queue[index].value = first;
    sound_driver_command_parameters[index].value = second;
}

void sound_driver_flush_commands(void)
{
    extern unsigned char sound_driver_rpc_client[];
    extern volatile int sound_driver_last_command_index;
    extern Pair_1e5210 sound_driver_command_queue[];
    if (sceSifCheckStatRpc(sound_driver_rpc_client) == 0 && sound_driver_last_command_index >= 0) {
        int index;
        do {
            index = sceSifCallRpc(sound_driver_rpc_client, 0x01000000, 1, sound_driver_command_queue,
                         ((unsigned)(sound_driver_last_command_index + 1) * 8 + 15) & ~15u,
                         sound_driver_rpc_reply_buffer, 32, sound_driver_receive_status_alt, sound_driver_rpc_reply_buffer);
        } while (index < 0);
        index = sound_driver_last_command_index * sizeof(Pair_1e5210);
        while (sound_driver_last_command_index >= 0) {
            Pair_1e5210 *entry = (Pair_1e5210 *)((char *)sound_driver_command_queue + index);
            entry->first = 0;
            entry->second = 0;
            index -= sizeof(Pair_1e5210);
            --sound_driver_last_command_index;
        }
    }
}

/* Each table holds 24 slots of two words, active then value. The original
   addresses the two words through separate bases. */
static inline void update_primary(unsigned int slot)
{
    extern int sound_driver_se_slots[24][2];
    if (((1 << slot) & sound_driver_primary_se_mask) == 0) {
        if (sound_driver_se_slots[slot][0] > 0) {
            sound_driver_se_slots[slot][0] = 0;
            sound_driver_se_slot_0_number[slot][0] = 0;
        }
    } else {
        sound_driver_se_slots[slot][0] = 1;
    }
}
static inline void update_secondary(unsigned int slot)
{
    if (((1 << slot) & sound_driver_secondary_se_mask) == 0) {
        if (sound_driver_secondary_se_slots[slot][0] > 0) {
            sound_driver_secondary_se_slots[slot][0] = 0;
            sound_driver_secondary_se_numbers[slot][0] = 0;
        }
    } else {
        sound_driver_secondary_se_slots[slot][0] = 1;
    }
}
void sound_driver_receive_status(const Setup *setup)
{
    int i;
    const Setup *current;

    sound_driver_received_status = setup;
    current = sound_driver_received_status;
    D_01eeb080 = current->setting0;
    sound_driver_bank_states = current->setting1;
    sound_driver_primary_se_count = current->primary_count;
    sound_driver_secondary_se_count = current->secondary_count;
    sound_driver_primary_se_mask = current->primary_mask;
    sound_driver_secondary_se_mask = current->secondary_mask;

    for (i = 0; i < 24u; i++)
        update_primary(i);
    for (i = 0; i < 24u; i++)
        update_secondary(i);

    sh3_barrier_enable_volatile();
}

void sound_driver_setup_iop(int a0) {
    if (sound_is_disc_mode() != 0) {
        strcpy(&sound_driver_bin_path, &sound_driver_disc_bin_path_text);
        sound_driver_add_command(0x11000000, 0);
    } else {
        fsserve_resolve_path(&sound_driver_host_bin_path_text, &sound_driver_bin_path, 0x3F);
        sound_driver_add_command(0x11000001, 0);
    }
    if (a0 != 0) {
        sound_driver_add_command(0x12000001, 0);
    }
    sceSifCallRpc(&sound_driver_rpc_client_alt, 0x02000000, 0, &sound_driver_bin_path, 0x40, &sound_driver_rpc_reply_buffer_alt, 0x20, 0, (void *)0LL);
    sound_driver_add_command(0x14050000, 0);
    sound_driver_wait_bank(0);
}

void sound_driver_send_loaded_banks(void)
{
    extern unsigned char sound_driver_bank_slots[];
    unsigned uVar1;
    unsigned uVar2;
    int iVar3;
    int iVar4;
    unsigned uVar5;
    int *piVar6;

    uVar5 = 0x100;
    iVar4 = 0x24;
    uVar1 = 1;
    do {
        uVar2 = 0;
        iVar3 = 0;
        do {
            piVar6 = (int *)(iVar3 + ((int)sound_driver_bank_slots + iVar4));
            if (*piVar6 == 2) {
                sound_driver_add_command(uVar5 | 0x14000000 | uVar2 | 0x40000,piVar6[2]);
                *piVar6 = 3;
            }
            uVar2 = uVar2 + 1;
            iVar3 = iVar3 + 0xc;
        } while (uVar2 < 3);
        uVar1 = uVar1 + 1;
        iVar4 = iVar4 + 0x24;
        uVar5 = uVar5 + 0x100;
    } while (uVar1 < 8);
}

void sound_driver_wait_bank(unsigned arg0)
{
    extern int debug_printf(int, ...);
    int lVar1;

    if (arg0 < 8) {
        do {
            sound_driver_add_command(0x19000000,0);
            sound_driver_flush_commands();
            vblank_wait(0,0);
            lVar1 = sound_driver_get_bank_state(arg0);
        } while (lVar1 != 7);
        debug_printf((int)sound_driver_data_init_text);
    }
}

void sound_driver_end_load(unsigned group, int slot)
{
    extern Group sound_driver_bank_slots[8];
    extern int debug_printf(const char *, ...);
    if (group < 8) {
        sound_driver_bank_slots[group].slots[slot].state = 2;
        debug_printf(sound_driver_end_load_text, group, slot);
    }
}

 int sound_driver_get_bank_state(unsigned x) { if (x>=8) return -1; return (sound_driver_bank_states >> (x*4)) & 15; }

int sound_driver_begin_load(unsigned group, int type, int key)
{
    extern char sound_driver_bank_slots[];
    extern void debug_printf(char *, int, int);
    unsigned i;
    unsigned offset;
    unsigned command;
    int col;
    unsigned row;
    struct Slot1E5 *slot;
    int state;
    int handle;

    if (group >= 8)
        return 0;

    slot = (struct Slot1E5 *)(type * 12 + (sound_driver_bank_slots + group * 36));
    col = type * 12;
    row = group * 36;
    state = slot->flag;
    if (state == 1) {
        debug_printf(sound_driver_now_loading_error_text, group, type);
        return 0;
    }

    switch (group) {
    case 3:
        i = 3;
        offset = 3 * 36;
        command = 3 << 8;
        do {
            if (*(int *)((sound_driver_bank_slots + col) + offset) == 3)
                sound_driver_add_command(command | 0x140f0000 | type, 0);
            ++i;
            offset += 36;
            command += 0x100;
        } while (i < 8);
        break;
    default:
        if (state == 3)
            sound_driver_add_command((group << 8) | 0x140f0000 | type, 0);
        break;
    case 4:
    case 5:
        break;
    case 6:
        goto after_load;
    case 7:
        break;
    }
after_load:
    if (type == 2) {
        handle = sceSifAllocIopHeap(key);
        *(int *)((sound_driver_bank_slot_addresses + row) + col) = handle;
        *(int *)((sound_driver_bank_slot_sizes + row) + col) = key;
    } else {
        handle = *(int *)((sound_driver_bank_slot_addresses + row) + col);
    }
    slot->flag = 1;
    debug_printf(sound_driver_load_buffer_text, key, handle);
    return handle;
}

void *sound_driver_malloc_ee(unsigned int a0, unsigned int a1) {
    unsigned int mask = a1 - 1;
    unsigned int p = (((unsigned int)sound_driver_ee_heap_next) + mask) & ~mask;
    unsigned int used;
    sound_driver_ee_heap_next = (int)(p + a0);
    used = ((unsigned int)sound_driver_ee_heap_next) - ((unsigned int)sound_driver_ee_heap_start);
    if (used > ((unsigned int)sound_driver_ee_heap_size)) {
        debug_printf(sound_driver_ee_memory_full_text);
        return 0;
    }
    debug_printf(sound_driver_ee_malloc_text, p, a0 >> 10, used >> 10, (((unsigned int)sound_driver_ee_heap_size) - used) >> 10);
    return (void *)p;
}

unsigned int sound_driver_malloc_iop(unsigned int a0) {
    unsigned int p = (sound_driver_iop_heap_next + 0xff) & ~0xffU;
    unsigned int used;
    sound_driver_iop_heap_next = p + a0;
    used = sound_driver_iop_heap_next - sound_driver_iop_heap_start;
    if (used > sound_driver_iop_heap_size_alt) {
        debug_printf(sound_driver_iop_memory_full_text);
        return 0;
    }
    debug_printf(sound_driver_iop_malloc_text, p, a0 >> 10, used >> 10, (sound_driver_iop_heap_size_alt - used) >> 10);
    return p;
}

int sound_driver_play_se(int a0, int a1, int a2, int a3) {
    extern Slot_1e5a10 sound_driver_se_slots[0x30];
    extern void debug_printf(const char *, int);
    unsigned int i;

    unsigned int first, second;
    unsigned int low;

    if (sound_driver_primary_se_count >= 0x18 || sound_driver_secondary_se_count >= 0x18) {
        debug_printf(sound_driver_se_slot_full_text, a0);
        return -1;
    }
    for (i = 0; i < 0x30; i++) {
        if (sound_driver_se_slots[i].f0 == 0) {
            sound_driver_se_slots[i].f0 = -1;
            sound_driver_se_slots[i].f4 = a0;
            break;
        }
    }

    if (i + 1 > 0x30u)
        return -1;
    low = (unsigned int)a3 & 0xffff;
    second = ((((unsigned int)a2 << 16) & 0x7f0000u) | low) | ((i + 1) << 24);
    first = ((unsigned int)a0 | 0x31000000u) | (((unsigned int)a1 << 16) & 0x7f0000u);
    sound_driver_add_command(first, second);
    return i + 1;
}

void sound_driver_change_se(unsigned id, unsigned left, unsigned right, unsigned value, unsigned bank)
{
    extern Bank sound_driver_se_slots_shifted_base[];
    if (bank == 0 || sound_driver_se_slots_shifted_base[bank].id == id) {
        unsigned input = 0x35000000 | id | ((left << 16) & 0x007f0000);
        unsigned data = (bank << 24) | ((right << 16) & 0x007f0000) | (value & 0xffff);
        sound_driver_add_command(input, data);
    }
}

void sound_driver_stop_se(unsigned arg0,int arg1)
{
    extern unsigned char sound_driver_se_slots_shifted_base[];
    if ((arg1 == 0) || (arg0 == (int)*(int *)((int)arg1 * 8 + (int)sound_driver_se_slots_shifted_base))) {
        sound_driver_add_command(arg0 | 0x32000000,arg1);
    }
}

void sound_driver_stop_all_se(void)
{
    sound_driver_add_command(0x3a000000, 0);
}

void sound_driver_stop_loop_se(void)
{
    sound_driver_add_command(0x3b000000, 0);
}

void sound_driver_play_seq(int device, int slot)
{
    unsigned slot_bits;

    if (device < 50000 || device > 50199)
        return;
    slot_bits = ((unsigned)slot << 16) & 0x007f0000u;
    if (device - 50000 <= 99) {
        sound_driver_add_command(((unsigned)device | 0x41000000u) | slot_bits, 0);
    } else {
        unsigned i;
        sound_driver_add_command((unsigned)device | 0x417f0000u, 0);
        for (i = 0; i < 16; ++i)
            sound_driver_add_command((i | 0x44000000u) | slot_bits, 0);
    }
    sound_driver_seq_number = device;
    sound_driver_seq_volume = slot;
    sound_driver_seq_is_playing = 1;
}

void sound_driver_stop_seq(void)
{
    if (sound_driver_seq_is_playing == 1) {
        sound_driver_add_command(sound_driver_seq_number | 0x42000000,0);
        sound_driver_seq_is_playing = 0;
        sound_driver_seq_number = 0xffffffff;
    }
}

void sound_driver_set_seq_volume(int arg0, int arg1) {
    int cur = sound_driver_seq_number;
    if (cur >= 0) {
        int rel = (cur - 0x8000) - 0x4350;
        unsigned int i;
        int flag = (arg1 << 16) & 0x7F0000;
        if (rel < 0x64U) {
            if (arg0 == 0) {
                sound_driver_add_command(cur | 0x43000000 | flag, 0);
            }
        } else {
            for (i = 0; i < 16; i++) {
                if (arg0 == sound_driver_seq_channel_group_table[(rel - 0x64) * 16 + i]) {
                    sound_driver_add_command((int)i | 0x44000000 | flag, 0);
                }
            }
        }
    }
}

void sound_driver_set_noise(unsigned command, unsigned channel, unsigned slot, short value)
{
    unsigned second = (slot << 16) & 0x7f0000u;
    unsigned low = (int)value & 0xffff;
    unsigned first = (command | 0x45000000u) | ((channel << 16) & 0x7f0000u);
    sound_driver_add_command(first, second | low);
}

void sound_driver_stop_noise(void)
{
    sound_driver_add_command(0x46000000, 0);
}

void sound_driver_set_reverb(int arg0, int arg1)
{
    sound_driver_add_command(((arg0 | 0x15000000) | ((unsigned)arg1 << 8)), 0);
}

void sound_driver_set_mono(int x) { if (x) sound_driver_add_command(0x16020000,0); else sound_driver_add_command(0x16010000,0); }

void sound_driver_set_master_volume(int arg0)
{
    sound_driver_add_command((arg0 | 0x1b000000), 0);
}
