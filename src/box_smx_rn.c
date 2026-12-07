/* SPDX-License-Identifier: MPL-2.0 */
/**
 * @author  Simon Maurer
 *
 * Routing node box implementation for the runtime system library of Streamix
 */

#include <stdbool.h>
#include "box_smx_rn.h"
#include "bson/bson.h"
#include "smxutils.h"
#include "smxch.h"
#include "smxlog.h"
#include "smxnet.h"
#include "smxmsg.h"
#include "smxprofiler.h"

/*****************************************************************************/
void smx_connect_rn( smx_channel_t* ch, smx_net_t* rn )
{
    const char* elem;
    if( ch == NULL || rn == NULL )
    {
        elem = ( ch == NULL ) ? "channel" : "rn";
        SMX_LOG_MAIN( main, fatal,
                "unable to connect routing node: not initialised %s", elem );
        return;
    }
    ch->collector = rn->attr;
    ch->collector->ch_count++;
}

/*****************************************************************************/
void smx_net_destroy_rn( smx_net_t* rn )
{
    if( rn == NULL )
        return;
    smx_collector_destroy( rn->attr );
}

/*****************************************************************************/
void smx_net_init_rn( smx_net_t* rn )
{
    if( rn == NULL )
    {
        SMX_LOG_MAIN( main, fatal,
                "unable to init routing node: not initialised" );
        return;
    }
    rn->attr = smx_collector_create();
}

/*****************************************************************************/
static smx_msg_t* smx_net_collector_read( void* h, smx_collector_t* collector,
        smx_channel_t** in, int count_in, int* last_idx )
{
    int i, ch_count, ready_cnt;
    smx_msg_t* msg = NULL;
    smx_channel_t* ch = NULL;
    int rc = 0;

    pthread_mutex_lock( &collector->col_mutex );
    while( collector->state == SMX_CHANNEL_PENDING && rc == 0 )
    {
        smx_profiler_log_ch( h, in[0], NULL,
                SMX_PROFILER_ACTION_CH_READ_COLLECTOR_BLOCK,
                collector->count );
        SMX_LOG_NET( h, debug, "waiting for message on collector" );
        rc = pthread_cond_wait( &collector->col_cv, &collector->col_mutex );
    }
    pthread_mutex_unlock( &collector->col_mutex );

    if( collector->count > 0 )
    {
        ch_count = count_in;
        i = *last_idx;
        while( ch_count > 0)
        {
            i++;
            if( i >= count_in )
                i = 0;
            ch_count--;
            ready_cnt = smx_channel_ready_to_read( in[i] );
            if( ready_cnt > 0 )
            {
                ch = in[i];
                *last_idx = i;
                break;
            }
        }
        if( ch == NULL )
        {
            SMX_LOG_NET( h, error,
                    "something went wrong: no msg ready in collector (count: %d)",
                    collector->count );
            return NULL;
        }
        msg = smx_channel_await_and_read( h, ch );
    }
    else if( collector->state != SMX_CHANNEL_END )
    {
        SMX_LOG_NET( h, warn, "collector is ready but count is 0, aborting" );
        return NULL;
    }
    return msg;
}

/*****************************************************************************/
int smx_rn( void* h, void* state )
{
    smx_net_t* net = h;
    smx_rn_state_t* smx_state = state;

    smx_msg_t* msg;
    smx_msg_t* msg_copy;
    int count_in = net->sig->in.len;
    int count_out = net->sig->out.len;
    smx_channel_t** chs_in = net->sig->in.ports;
    smx_channel_t** chs_out = net->sig->out.ports;
    smx_collector_t* collector = net->attr;

    msg = smx_net_collector_read( h, collector, chs_in, count_in,
            &smx_state->last_idx );
    if( msg == NULL )
    {
        return SMX_NET_END;
    }

    for( int i = 0; i < smx_state->events.count; i++ )
    {

    }

    for( int i = 0; i < count_out; i++ )
    {
        if( i == count_out - 1 )
        {
            smx_channel_write( h, chs_out[i], msg );
        }
        else
        {
            msg_copy = smx_msg_copy( h, msg );
            smx_channel_write( h, chs_out[i], msg_copy );
        }
    }

    return SMX_NET_RETURN;
}

/******************************************************************************/
static int smx_rn_init_route( void* h, smx_rn_route_t* route,
        bson_t* route_conf )
{
    bson_iter_t i_root, i_ports;

    route->topic = NULL;
    route->ports.count = 0;

    if( bson_iter_init_find( &i_root, route_conf, "topic" )
            && BSON_ITER_HOLDS_UTF8( &i_root ) )
    {
        route->topic = bson_iter_utf8( &i_root, NULL );
    }
    else
    {
        return -1;
    }

    if( bson_iter_init_find( &i_root, route_conf, "ports" )
            && BSON_ITER_HOLDS_ARRAY( &i_root ) 
            && bson_iter_recurse( &i_root, &i_ports ) )
    {
        while( bson_iter_next( &i_ports ) )
        {
            if( BSON_ITER_HOLDS_UTF8( &i_ports ) )
            {
                const char* port = bson_iter_utf8( &i_ports, NULL );
                route->ports.items[route->ports.count] = smx_get_channel_by_name(
                        SMX_SIG_PORTS_NC( h, out ),
                        SMX_SIG_PORT_COUNT_NC( h, out ),
                        port );
                if( route->ports.items[route->ports.count] == NULL )
                {
                    SMX_LOG( h, error, "output port '%s' does not exist", port );
                    return -1;
                }
                else
                {
                    route->ports.count++;
                }
            }
        }
    }

    return 0;
}

/******************************************************************************/
static int smx_rn_init_event( void* h, smx_rn_event_t* event,
        bson_t* event_conf )
{
    bson_iter_t i_root, i_routes;

    event->topic = NULL;
    event->has_wildcard = false;
    event->len = 0;
    event->routes.count = 0;

    if( bson_iter_init_find( &i_root, event_conf, "topic" )
            && BSON_ITER_HOLDS_UTF8( &i_root ) )
    {
        event->topic = bson_iter_utf8( &i_root, &event->len );
    }
    else
    {
        return -1;
    }

    event->has_wildcard = false;
    if( event->topic[event->len - 1] == '*' )
    {
        event->len--;
        event->has_wildcard = true;
    }

    if( bson_iter_init_find( &i_root, event_conf, "routes" )
            && BSON_ITER_HOLDS_ARRAY( &i_root )
            && bson_iter_recurse( &i_root, &i_routes ) )
    {
        while( bson_iter_next( &i_routes ) )
        {
            if( BSON_ITER_HOLDS_DOCUMENT( &i_routes ) )
            {
                uint32_t doc_len;
                const uint8_t* doc;
                bson_t doc_route;
                bson_iter_document( &i_routes, &doc_len, &doc );
                bson_init_static( &doc_route, doc, doc_len );

                int rc = smx_rn_init_route(
                        h,
                        &event->routes.items[event->routes.count],
                        &doc_route
                );
                if( rc == 0 )
                {
                    event->routes.count++;
                }

                bson_destroy( &doc_route );
            }
        }
    }

    return 0;
}

/*****************************************************************************/
int smx_rn_init( void* h, void** state )
{
    ( void )( h );
    *state = smx_malloc( sizeof( smx_rn_state_t ) );
    if( *state == NULL )
        return -1;

    smx_rn_state_t* smx_state = *state;
    bson_t* conf = SMX_NET_GET_CONF( h );
    bson_iter_t i_root, i_events;

    smx_state->last_idx = 0;
    smx_state->events.count = 0;

    if( bson_iter_init_find( &i_root, conf, "events" )
            && BSON_ITER_HOLDS_ARRAY( &i_root )
            && bson_iter_recurse( &i_root, &i_events ) )
    {
        while( bson_iter_next( &i_events ) )
        {
            if( BSON_ITER_HOLDS_DOCUMENT( &i_events ) )
            {
                uint32_t doc_len;
                const uint8_t* doc;
                bson_t doc_event;
                bson_iter_document( &i_events, &doc_len, &doc );
                bson_init_static( &doc_event, doc, doc_len );
                int rc = smx_rn_init_event(
                        h,
                        &smx_state->events.items[smx_state->events.count],
                        &doc_event
                );
                if( rc == 0 )
                {
                    smx_state->events.count++;
                }
                bson_destroy( &doc_event );
            }
        }
    }

    if( smx_state->events.count > 0 )
    {
        // make sure that all incoming messages are events
        smx_net_t* net = h;
        smx_channel_t** chs_in = net->sig->in.ports;
        int count_in = net->sig->in.len;
        for( int i = 0; i < count_in; i++ )
        {
            smx_channel_set_filter( h, chs_in[i], 1, "event" );
        }
    }

    return 0;
}

/*****************************************************************************/
void smx_rn_cleanup( void* h, void* state )
{
    ( void )( h );
    if( state != NULL )
        free( state );
}

/*****************************************************************************/
void* start_routine_smx_rn( void* h )
{
    return smx_net_start_routine( h, smx_rn, smx_rn_init, smx_rn_cleanup );
}
