/* main/thread_control_import: 0x00172860 to 0x00172ef0. The grouping is well supported. */

#include "ps2-helpers/ee-link-pc-v1.h"
#include "game/main/thread_control_import.h"

/* The callers use several callback signatures. */
typedef int Callback();
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Callback return and parameter types need independent confirmation. */
typedef int (*Callback_172950)();
/* Callback signature inferred from the four forwarded argument registers. */
typedef int (*Callback_1729e0)(void *, void *, int, int);
typedef int (*Callback_172a70)(int);
/* Callback wrapper for slot 5. Both arguments are forwarded unchanged,
 * and their types are not known. */
typedef void (*Callback_172ad0)(void *, void *);
typedef void (*Callback_172b40)(void);
typedef int (*Callback_172c90)(int, int, int);
typedef int (*Callback_172ef0)(int, void (*)(int, int, int), int);
typedef void (*Callback_172d10)(int);

extern void debug_printf(const char *, ...);
static int thread_import_find(int i);
extern Callback *thread_import_get(int id);
extern int thread_import_set_alarm(int time, void (*handler)(int, int, int), int argument);
extern const char *thread_import_name_table[];
extern const char thread_import_invalid_id_text[];
extern const char thread_import_not_set_text[];

int thread_import_importer(void) { return 0; }

static int thread_import_find(int i) {
    extern int thread_import_table[];
    if (i >= 0 && i < 17) {
        if (thread_import_table[i] != 0) {
            return thread_import_table[i];
        }
    }
    return 0;
}

Callback *thread_import_get(int id)
{
    extern Callback *thread_import_table[];
    if (id < 0 || id >= 17) {
        debug_printf(thread_import_invalid_id_text, id);
    } else if (thread_import_table[id] == 0) {
        debug_printf(thread_import_not_set_text, thread_import_name_table[id]);
    } else {
        return thread_import_table[id];
    }
    for (;;) {
    }
}

void thread_import_call_importer(unsigned mode, void *entry, void *target)
{
    Callback_172950 pcVar1;

    pcVar1 = (Callback_172950 )(int)thread_import_get(0);
    (*pcVar1)(mode,entry,target);
}

int thread_import_set(int i, char *value) {
    extern int thread_import_table[]; int old; if (i<0 || i>=17) return 0; old=thread_import_table[i]; thread_import_table[i]=(int)value; return old; }

/* External view of this wrapper's own entry point, above. */
int thread_import_create_thread(void *entry, void *stack, int size, int priority)
{
    unsigned mode, caller;
    Callback_1729e0 callback;

    mode = caller = 0;
    caller = sh3_link_pc(); /* The captured address has no later use. */
    callback = (Callback_1729e0)thread_import_get(1);
    thread_import_call_importer(mode, thread_import_create_thread, callback);
    return callback(entry, stack, size, priority);
}

int thread_import_delete_thread(int first)
{
    unsigned mode, caller;
    Callback_172a70 callback;

    /* The incoming link word is read but has no observed use. */
    mode = caller = 0;
    caller = sh3_link_pc();
    callback = (int (*)(int))thread_import_get(2);
    thread_import_call_importer(mode, thread_import_delete_thread, callback);
    return callback(first);
}

int thread_import_start_thread(int thread, void *argument)
{
    unsigned mode, caller;
    int (*callback)(int, void *);
    mode = caller = 0;
    caller = sh3_link_pc();
    callback = (int (*)(int, void *))thread_import_get(5);
    thread_import_call_importer(mode, thread_import_start_thread, callback);
    return callback(thread, argument);
}

/* Dispatches callback slot 7. The registration helper receives this
   wrapper's original entry address. */
int thread_import_get_thread_id(void)
{
    unsigned mode, caller;
    int (*callback)(void);

    mode = caller = 0;
    /* The original reads its incoming link here. No later use is visible. */
    caller = sh3_link_pc();
    callback = (int (*)(void))thread_import_get(7);
    thread_import_call_importer(mode, thread_import_get_thread_id, callback);
    return callback();
}

/* Dispatch slot 8. The registration helper receives this wrapper's own entry
   address. The original reads its incoming link register before the lookup,
   and the captured value has no observed use. */
int thread_import_refer_thread_status(int arg0, int arg1, int *arg2)
{
    unsigned mode, caller;
    Callback_172950 callback;

    mode = caller = 0;
    caller = sh3_link_pc();
    callback = thread_import_get(8);
    thread_import_call_importer(mode, thread_import_refer_thread_status, callback);
    return callback(arg0, arg1, arg2);
}

/* Forwards both arguments to the callback registered in slot 9.
   Argument types are provisional. The registration helper receives this
   wrapper's original entry address. */
int thread_import_change_thread_priority(int thread, int priority)
{
    unsigned mode, caller;
    int (*callback)(int, int);

    mode = caller = 0;
    /* The captured caller address has no observed use in this build. */
    caller = sh3_link_pc();
    callback = (int (*)(int, int))thread_import_get(9);
    thread_import_call_importer(mode, thread_import_change_thread_priority, callback);
    return callback(thread, priority);
}

/* Forwards three arguments to the callback in slot 10. Argument and
   return types are provisional. */
int thread_import_create_sema(int first, int second, int third)
{
    unsigned mode, caller;
    Callback_172c90 callback;

    /* The incoming link word is read but has no observed use. */
    mode = caller = 0;
    caller = sh3_link_pc();
    callback = (int (*)(int, int, int))thread_import_get(10);
    thread_import_call_importer(mode, thread_import_create_sema, callback);
    return callback(first, second, third);
}

/* Forwards its argument to the callback registered in slot 11.
   Argument types are provisional. */
void thread_import_delete_sema(int semaphore)
{
    unsigned mode = 0;
    Callback_172d10 callback;
    /* The incoming link is read before the lookup and is otherwise unused. */
    if (sh3_link_pc() == 0) mode = 0;
    callback = (void (*)(int))thread_import_get(11);
    thread_import_call_importer(mode, thread_import_delete_sema, callback);
    callback(semaphore);
}

/* Forwards its argument to the callback registered in slot 12.
   Argument types are provisional. */
int thread_import_signal_sema(int semaphore)
{
    unsigned mode = 0;
    Callback_172a70 callback;
    /* The incoming link is read before the lookup and is otherwise unused. */
    if (sh3_link_pc() == 0) mode = 0;
    callback = (int (*)(int))thread_import_get(12);
    thread_import_call_importer(mode, thread_import_signal_sema, callback);
    return callback(semaphore);
}

/* Forwards its argument to the callback registered in slot 13.
   Argument types are provisional. The registration helper receives this
   wrapper's original entry address. */
int thread_import_wait_sema(int semaphore)
{
    int mode, spare;
    Callback_172a70 callback;
    mode = spare = 0;
    /* The original reads its incoming link before looking up the callback.
       The value has no observed use in the wrapper. */
    (void)sh3_link_pc();
    callback = (int (*)(int))thread_import_get(13);
    thread_import_call_importer(mode, thread_import_wait_sema, callback);
    return callback(semaphore);
}

/* Slot 14 wrapper. It registers its own entry address with the callback
   found for the slot, then forwards its argument. */
int thread_import_poll_sema(int semaphore)
{
    unsigned mode, caller;
    Callback_172a70 callback;

    mode = caller = 0;
    /* The original captures its return address here. No use was observed. */
    caller = sh3_link_pc();
    callback = (int (*)(int))thread_import_get(14);
    thread_import_call_importer(mode, thread_import_poll_sema, callback);
    return callback(semaphore);
}

int thread_import_isignal_sema(int argument)
{
    unsigned mode;
    int result;
    Callback_172a70 callback;

    mode = result = 0;
    sh3_link_pc(); /* The incoming link is read but has no observed use. */
    callback = (Callback_172a70)thread_import_find(15);
    thread_import_call_importer(mode, thread_import_isignal_sema, callback);
    result = callback(argument);
    return result;
}

int thread_import_set_alarm(int time, void (*handler)(int, int, int), int argument)
{
    unsigned mode, caller;
    Callback_172ef0 callback;

    /* The incoming link word is read but has no observed use. */
    mode = caller = 0;
    caller = sh3_link_pc();
    callback = (Callback_172ef0)thread_import_get(16);
    thread_import_call_importer(mode, thread_import_set_alarm, callback);
    return callback(time, handler, argument);
}
