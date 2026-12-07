/* SPDX-License-Identifier: MPL-2.0 */
/**
 * @file     smxruntime.h.h
 * @author   Simon Maurer
 *
 * Helper functions to handle runtime data.
 */

#ifndef SMXRUNTIME_H
#define SMXRUNTIME_H

#include <stddef.h>

/**
 *
 */
struct smx_runtime_data_s {
    _Atomic(void*) publish;

    size_t size;
    void* buffer1;
    void* buffer2;

    void (*update)(void* data, const void* ctx);
    void (*copy)(void* dest, const void* src);
    void (*destroy)(void* data);
};
/**< ::smx_runtime_data_s */
typedef struct smx_runtime_data_s smx_runtime_data_t;

void smx_runtime_data_init( smx_runtime_data_t* runtime, size_t size,
        void (*update)(void* data, const void* ctx),
        void (*copy)(void* dest, const void* src),
        void (*destroy)(void* data) );

void smx_runtime_data_cleanup( smx_runtime_data_t* runtime );

void smx_runtime_data_read_into( smx_runtime_data_t* runtime, void* copy );

void* smx_runtime_data_read( smx_runtime_data_t* runtime );

void smx_runtime_data_write(struct smx_runtime_data_s *runtime, const void* ctx);

#endif /* SMXRUNTIME_H */
