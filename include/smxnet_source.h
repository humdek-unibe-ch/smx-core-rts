/* SPDX-License-Identifier: MPL-2.0 */
/**
 * @file     smxnet.h
 * @author   Simon Maurer
 *
 * Net source definitions for the runtime system library of Streamix
 */

#include "smxtypes.h"

#ifndef SMXNET_SOURCE_H
#define SMXNET_SOURCE_H

/**
 * Get a pointer to the source channel.
 *
 * @param net
 *  A pointer to the net instance.
 * @param idx
 *  The index of the source port.
 * @return
 *  A pointer to the source channel or NULL on failure.
 */
smx_channel_t* smx_net_source_ch( smx_net_t* net, int idx );

/**
 * Add a source queue to the net.
 *
 * @param net
 *  A pointer to the net instance.
 * @param len
 *  The length of the queue to initialise.
 * @param timeout
 *  An optional read timeout.
 * @param idx
 *  The index of the source new channel.
 * @return
 *  0 on success, -1 on failure.
 */
int smx_net_source_add( smx_net_t* net, int len, struct timespec* timeout,
        int* idx );

/**
 * Disconnect the source channel from the net.
 *
 * @param net
 *  A pointer to the net instance.
 * @param idx
 *  The index of the source port.
 * @return
 *  0 on success, -1 on failure.
 */
int smx_net_source_disable( smx_net_t* net, int idx );

/**
 * Connect the source channel to the net.
 *
 * @param net
 *  A pointer to the net instance.
 * @param idx
 *  The index of the source port.
 * @return
 *  0 on success, -1 on failure.
 */
int smx_net_source_enable( smx_net_t* net, int idx );

/**
 * Read from the source queue of the net.
 *
 * @param net
 *  A pointer to the net instance.
 * @param idx
 *  The index of the source port.
 * @return
 *  A pointer to a message structure ::smx_msg_s or NULL if something went
 *  wrong.
 */
smx_msg_t* smx_net_source_read( smx_net_t* net, int idx );

/**
 * Register a callback function to handle blocking calls to external libraries.
 *
 * @param net
 *  A pointer to the net instance.
 * @param idx
 *  The index of the source port.
 * @param callback
 *  The callback function to register. The callback function must return 0 on
 *  success or a negative error code on failure and it takes the net pointer as
 *  argument. Make sure to return -1 on a external source timeout in order to
 *  skip waiting for internal source channel trigger.
 * @return
 *  0 on success, -1 on failure.
 */
int smx_net_source_register_callback( smx_net_t* net, int idx,
        smx_source_callback_t callback );

/**
 * Write to the source queue of the net.
 *
 * @param net
 *  A pointer to the net instance.
 * @param idx
 *  The index of the source port.
 * @return
 *  0 on success, -1 on failure.
 */
int smx_net_source_write( smx_net_t* net, int idx, smx_msg_t* msg );

#endif
