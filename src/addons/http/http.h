/**
 * @file addons/http/http.h
 * @brief HTTP addon internals.
 */

#ifndef FLECS_HTTP_IMPL_H
#define FLECS_HTTP_IMPL_H

#ifdef ECS_TARGET_MSVC
#pragma comment(lib, "Ws2_32.lib")
#endif

#if defined(ECS_TARGET_WINDOWS)
#include <ws2tcpip.h>
typedef SOCKET ecs_http_socket_t;
#else
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netdb.h>
#include <strings.h>
#include <signal.h>
#include <fcntl.h>
#include <poll.h>
#ifdef __FreeBSD__
#include <netinet/in.h>
#endif
typedef int ecs_http_socket_t;

#if !defined(MSG_NOSIGNAL)
#define MSG_NOSIGNAL (0)
#endif

#endif

#define ECS_HTTP_SEND_TIMEOUT (1.0)

/* Minimum interval between dequeueing requests (ms) */
#define ECS_HTTP_MIN_DEQUEUE_INTERVAL (50)

/* Minimum interval between printing statistics (ms) */
#define ECS_HTTP_MIN_STATS_INTERVAL (10 * 1000)

/* Receive buffer size */
#define ECS_HTTP_SEND_RECV_BUFFER_SIZE (64 * 1024)

/* Max length of request (path + query + headers + body) */
#define ECS_HTTP_REQUEST_LEN_MAX (10 * 1024 * 1024)

/* Default max number of concurrent connections */
#define ECS_HTTP_CONNECTION_MAX (64)

/* Total number of outstanding send requests */
#define ECS_HTTP_SEND_QUEUE_MAX (256)

/* Send request queue */
typedef struct ecs_http_send_request_t {
    ecs_http_socket_t sock;
    char *headers;
    int32_t header_length;
    char *content;
    int32_t content_length;
    int32_t sent;
    uint64_t time;
} ecs_http_send_request_t;

typedef struct ecs_http_send_queue_t {
    ecs_http_send_request_t requests[ECS_HTTP_SEND_QUEUE_MAX];
    int32_t head;
    int32_t tail;
    ecs_os_thread_t thread;
    int32_t wait_ms;
} ecs_http_send_queue_t;

typedef struct ecs_http_request_key_t {
    const char *array;
    ecs_size_t count;
} ecs_http_request_key_t;

typedef struct ecs_http_request_entry_t {
    char *content;
    int32_t content_length;
    int code;
    double time;
} ecs_http_request_entry_t;

/* HTTP server struct */
struct ecs_http_server_t {
    bool should_run;

    ecs_http_socket_t sock;
    ecs_os_mutex_t lock;
    ecs_os_thread_t thread;

    ecs_http_reply_action_t callback;
    void *ctx;

    double recv_timeout;
    double cache_timeout;
    double cache_purge_timeout;
    double purge_time;
    int32_t max_connections;

    ecs_sparse_t connections; /* sparse<http_connection_t> */

    uint16_t port;
    const char *ipaddr;

    double dequeue_timeout; /* used to not lock request queue too often */
    double stats_timeout; /* used for periodic reporting of statistics */

    double request_time; /* time spent on requests in last stats interval */
    int32_t requests_processed; /* requests processed in last stats interval */
    int32_t dequeue_count; /* number of dequeues in last stats interval */ 
    ecs_http_send_queue_t send_queue;

    ecs_hashmap_t request_cache;
    int32_t dispatch_depth;
};

typedef struct {
    ecs_http_method_t method;
    int32_t body_offset;
    int32_t line_offset;
    int32_t scan;
    int32_t content_length;
    bool invalid;
    ecs_strbuf_t buf;
} ecs_http_fragment_t;

typedef struct {
    ecs_http_request_t pub;
    char *res;
    int32_t req_len;
    ecs_http_reply_action_t poll;
    ecs_http_cancel_action_t cancel;
    void *ctx;
} ecs_http_request_impl_t;

typedef struct {
    ecs_http_connection_t pub;
    ecs_http_socket_t sock;
    ecs_http_request_impl_t request;
    ecs_http_fragment_t frag;
    double deadline;
} ecs_http_connection_impl_t;

#endif
