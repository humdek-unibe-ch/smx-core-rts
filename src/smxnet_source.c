
#include "smxch.h"
#include "smxlog.h"
#include "smxnet_source.h"

/*****************************************************************************/
smx_channel_t* smx_net_source_ch( smx_net_t* net, int idx )
{
    smx_channel_err_t err = 0;
    if( idx < 0 || idx >= net->sig->source.count )
    {
        err = SMX_CHANNEL_ERR_BAD_IDX;
        goto error;
    }

    return net->sig->source.items[idx].port;

error:
    SMX_LOG( net, warn, "failed to get source port channel at index %d: %d",
            idx, err );
    return NULL;
}

/*****************************************************************************/
int smx_net_source_add( smx_net_t* net, int len, struct timespec* timeout,
        int* idx )
{
    int id = net->rts->ch_cnt;
    int rc;
    sprintf( net->sig->source.items[net->sig->source.count].cat,
            "ch_source_%d", id );
    smx_channel_t* ch = smx_channel_create( &net->rts->ch_cnt, len, SMX_D_FIFO,
            SMX_CHANNEL_SEMANTIC_SAMPLE, id, "source",
            net->sig->source.items[net->sig->source.count].cat );

    if( ch == NULL )
    {
        goto error;
    }
    ch->sink->net = net;
    ch->source->net = net;

    if( timeout != NULL )
    {
        rc = smx_set_read_timeout( ch, timeout->tv_sec,
                timeout->tv_nsec );
        if( rc < 0 )
        {
            goto error;
        }
    }

    if( idx != NULL )
    {
        *idx = net->sig->source.count;
    }
    net->sig->source.items[net->sig->source.count].port = ch;
    net->sig->source.items[net->sig->source.count].callback = NULL;
    SMX_LOG( net, notice, "added source channel at index %d",
            net->sig->source.count );
    net->sig->source.count++;

    return 0;

error:
    SMX_LOG( net, error, "failed to add internal source channel at index %d",
            net->sig->source.count );
    return -1;
}

/*****************************************************************************/
int smx_net_source_disable( smx_net_t* net, int idx )
{
    smx_channel_err_t err = 0;
    if( idx < 0 || idx >= net->sig->source.count )
    {
        err = SMX_CHANNEL_ERR_BAD_IDX;
        goto error;
    }

    net->sig->source.items[idx].port->source->net = NULL;
    net->sig->source.items[idx].port->sink->net = NULL;
    SMX_LOG( net, notice, "disabled source channel at index %d", idx );

    return 0;

error:
    SMX_LOG( net, warn, "failed to disable source port at index %d: %d",
            idx, err );
    return -1;
}

/*****************************************************************************/
int smx_net_source_enable( smx_net_t* net, int idx )
{
    smx_channel_err_t err = 0;
    if( idx < 0 || idx >= net->sig->source.count )
    {
        err = SMX_CHANNEL_ERR_BAD_IDX;
        goto error;
    }

    net->sig->source.items[idx].port->source->net = net;
    net->sig->source.items[idx].port->sink->net = net;
    SMX_LOG( net, notice, "enabled source channel at index %d", idx );

    return 0;

error:
    SMX_LOG( net, warn, "failed to enable source port at index %d: %d",
            idx, err );
    return -1;
}

/*****************************************************************************/
smx_msg_t* smx_net_source_read( smx_net_t* net, int idx )
{
    smx_msg_t* msg = NULL;
    smx_channel_err_t err = 0;
    if( idx < 0 || idx >= net->sig->source.count )
    {
        err = SMX_CHANNEL_ERR_BAD_IDX;
        goto error;
    }

    msg = smx_channel_read_rts( net, net->sig->source.items[idx].port );
    err = smx_get_read_error( net->sig->source.items[idx].port );
    if( msg == NULL && err < 0 )
    {
        if( err == SMX_CHANNEL_ERR_TIMEOUT )
        {
            SMX_LOG( net, info, "read timeout at source port %d", idx );
            return NULL;
        }
        goto error;
    }

    return msg;

error:
    SMX_LOG( net, warn, "failed to read data from source port at index %d: %d",
            idx, err );
    return NULL;
}

/*****************************************************************************/
int smx_net_source_register_callback( smx_net_t* net, int idx,
        smx_source_callback_t callback )
{
    smx_channel_err_t err = 0;
    if( idx < 0 || idx >= net->sig->source.count )
    {
        err = SMX_CHANNEL_ERR_BAD_IDX;
        goto error;
    }
    net->sig->source.items[idx].callback = callback;
    SMX_LOG( net, notice, "registered source channel callback at index %d",
            idx );

    return 0;

error:
    SMX_LOG( net, warn,
            "failed to register callback to source port at index %d: %d",
            idx, err );
    return -1;
}

/*****************************************************************************/
int smx_net_source_write( smx_net_t* net, int idx, smx_msg_t* msg )
{
    int rc;
    smx_channel_err_t err = 0;
    if( idx < 0 || idx >= net->sig->source.count )
    {
        err = SMX_CHANNEL_ERR_BAD_IDX;
        goto error;
    }

    rc = smx_channel_write_rts( net, net->sig->source.items[idx].port, msg );
    err = smx_get_write_error( net->sig->source.items[idx].port );
    if( rc < 0 && err < 0 )
    {
        goto error;
    }

    return 0;

error:
    SMX_LOG( net, warn, "failed to write data to source port at index %d: %d",
            idx, err );
    return -1;
}
