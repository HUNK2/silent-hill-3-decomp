/* movie/movie_lock: 0x00311380 to 0x003113e0. The grouping is likely. */

#include "game/movie/movie_lock.h"
#include "game/main/semaphore_thread_wrappers.h"

extern int movie_lock_semaphore;

int movie_lock_create(void) { return semaphore_create(); }

int movie_lock(void)
{
    if (movie_lock_semaphore == -1) {
        movie_lock_semaphore = movie_lock_create();
    }
    semaphore_lock(movie_lock_semaphore);
    return movie_lock_semaphore;
}

int movie_unlock(void)
{
    int value0;
    int value3;

    value0 = movie_lock_semaphore;
    semaphore_unlock(value0);
    value3 = movie_lock_semaphore;
    return value3;
}
