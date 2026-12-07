/* SPDX-License-Identifier: MPL-2.0 */
/**
 * @author  Simon Maurer
 *
 * Helper functions to handle runtime data.
 */

#include "smxruntime.h"
#include "smxutils.h"
#include "urcu.h"
#include <string.h>

void smx_runtime_data_init( smx_runtime_data_t* runtime, size_t size,
        void (*update)(void* data, const void* ctx),
        void (*copy)(void* dest, const void* src),
        void (*destroy)(void* data) )
{
    runtime->size = size;
    runtime->buffer1 = smx_malloc( size );
    memset( runtime->buffer1, 0, size );
    runtime->buffer2 = malloc( size );
    memset( runtime->buffer2, 0, size );

    runtime->update = update;
    runtime->copy = copy;
    runtime->destroy = destroy;

    rcu_assign_pointer(runtime->publish, runtime->buffer1);
}

void smx_runtime_data_cleanup( smx_runtime_data_t* runtime )
{
    synchronize_rcu();

    free( runtime->buffer1 );
    free( runtime->buffer2 );
}

void smx_runtime_data_read_into( smx_runtime_data_t* runtime, void* copy )
{
    void* data;

    rcu_read_lock();

    data = rcu_dereference( runtime->publish );
    runtime->copy( copy, data );

    rcu_read_unlock();
}

void* smx_runtime_data_read( smx_runtime_data_t* runtime )
{
    void* copy = malloc( runtime->size );

    smx_runtime_data_read_into( runtime, copy );

    return copy;
}

void smx_runtime_data_write(struct smx_runtime_data_s *runtime, const void* ctx)
{
    void *current;
    void *new;

    current = rcu_dereference( runtime->publish );

    if( current == runtime->buffer1 )
    {
        new = runtime->buffer2;
    }
    else
    {
        new = runtime->buffer1;
    }

    runtime->destroy( new );
    runtime->update( new, ctx );

    rcu_assign_pointer( runtime->publish, new );

    /*
     * Do not reuse the old buffer until every reader that
     * could have been using it has left its RCU section.
     */
    synchronize_rcu();
}
