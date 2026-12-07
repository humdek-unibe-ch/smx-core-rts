/* SPDX-License-Identifier: MPL-2.0 */
/**
 * @author   Simon Maurer
 *
 * Net configuration definitions for the runtime system library of Streamix
 */

#include "smxnet_config.h"

/*****************************************************************************/
bool smx_net_get_boolean_prop( bson_t* conf, const char* name, const char* impl,
        unsigned int id, const char* prop )
{
    bson_iter_t iter;
    bson_iter_t child;
    char search_str[1000];
    const char* nets = "_nets";
    sprintf( search_str, "%s.%s.%s.%d.%s", nets, impl, name, id, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_BOOL( &child ) )
    {
        return bson_iter_bool( &child );
    }
    sprintf( search_str, "%s.%s.%s._default.%s", nets, impl, name, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_BOOL( &child ) )
    {
        return bson_iter_bool( &child );
    }
    sprintf( search_str, "%s.%s._default.%s", nets, impl, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_BOOL( &child ) )
    {
        return bson_iter_bool( &child );
    }
    sprintf( search_str, "%s._default.%s", nets, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_BOOL( &child ) )
    {
        return bson_iter_bool( &child );
    }

    return false;
}

/*****************************************************************************/
int smx_net_get_int_prop( bson_t* conf, const char* name, const char* impl,
        unsigned int id, const char* prop )
{
    bson_iter_t iter;
    bson_iter_t child;
    char search_str[1000];
    const char* nets = "_nets";
    sprintf( search_str, "%s.%s.%s.%d.%s", nets, impl, name, id, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_INT32( &child ) )
    {
        return bson_iter_int32( &child );
    }
    sprintf( search_str, "%s.%s.%s._default.%s", nets, impl, name, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_INT32( &child ) )
    {
        return bson_iter_int32( &child );
    }
    sprintf( search_str, "%s.%s._default.%s", nets, impl, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_INT32( &child ) )
    {
        return bson_iter_int32( &child );
    }
    sprintf( search_str, "%s._default.%s", nets, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_INT32( &child ) )
    {
        return bson_iter_int32( &child );
    }

    return false;
}

/*****************************************************************************/
const char* smx_net_get_string_prop( bson_t* conf, const char* name, const char* impl,
        unsigned int id, const char* prop )
{
    bson_iter_t iter;
    bson_iter_t child;
    char search_str[1000];
    const char* nets = "_nets";
    sprintf( search_str, "%s.%s.%s.%d.%s", nets, impl, name, id, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_UTF8( &child ) )
    {
        return bson_iter_utf8( &child, NULL );
    }
    sprintf( search_str, "%s.%s.%s._default.%s", nets, impl, name, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_UTF8( &child ) )
    {
        return bson_iter_utf8( &child, NULL );
    }
    sprintf( search_str, "%s.%s._default.%s", nets, impl, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_UTF8( &child ) )
    {
        return bson_iter_utf8( &child, NULL );
    }
    sprintf( search_str, "%s._default.%s", nets, prop );
    if( bson_iter_init( &iter, conf )
            && bson_iter_find_descendant( &iter, search_str, &child )
            && BSON_ITER_HOLDS_UTF8( &child ) )
    {
        return bson_iter_utf8( &child, NULL );
    }

    return false;
}
