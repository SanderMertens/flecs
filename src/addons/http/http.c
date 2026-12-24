/**
 * @file addons/http/http.c
 * @brief HTTP addon.
 *
 * This is a heavily modified version of the EmbeddableWebServer (see copyright
 * below). This version has been stripped from everything not strictly necessary
 * for receiving/replying to simple HTTP requests, and has been modified to use
 * the Flecs OS API.
 *
 * EmbeddableWebServer Copyright (c) 2016, 2019, 2020 Forrest Heller, and 
 * CONTRIBUTORS (see below) - All rights reserved.
 *
 * CONTRIBUTORS:
 * Martin Pulec - bug fixes, warning fixes, IPv6 support
 * Daniel Barry - bug fix (ifa_addr != NULL)
 * 
 * Released under the BSD 2-clause license:
 * Redistribution and use in source and binary forms, with or without 
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice, 
 * this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice, 
 * this list of conditions and the following disclaimer in the documentation 
 * and/or other materials provided with the distribution. THIS SOFTWARE IS 
 * PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS 
 * OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES 
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN 
 * NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY 
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES 
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; 
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND 
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF 
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. 
 */

#include "../../private_api.h"
#include <errno.h>

#ifdef FLECS_HTTP

#include "http.h"

/* Global statistics */
int64_t ecs_http_request_received_count = 0;
int64_t ecs_http_request_invalid_count = 0;
int64_t ecs_http_request_handled_ok_count = 0;
int64_t ecs_http_request_handled_error_count = 0;
int64_t ecs_http_request_not_handled_count = 0;
int64_t ecs_http_request_preflight_count = 0;
int64_t ecs_http_send_ok_count = 0;
int64_t ecs_http_send_error_count = 0;
int64_t ecs_http_busy_count = 0;

static ecs_size_t http_send(
    ecs_http_socket_t sock, 
    const void *buf, 
    ecs_size_t size, 
    int flags)
{
    ecs_assert(size >= 0, ECS_INTERNAL_ERROR, NULL);
#ifdef ECS_TARGET_POSIX
    ssize_t send_bytes = send(sock, buf, flecs_itosize(size), 
        flags | MSG_NOSIGNAL);
    return flecs_itoi32(send_bytes);
#else
    int send_bytes = send(sock, buf, size, flags);
    return flecs_itoi32(send_bytes);
#endif
}

static ecs_size_t http_recv(
    ecs_http_socket_t sock,
    void *buf,
    ecs_size_t size,
    int flags)
{
    ecs_size_t ret;
#ifdef ECS_TARGET_POSIX
    ssize_t recv_bytes = recv(sock, buf, flecs_itosize(size), flags);
    ret = flecs_itoi32(recv_bytes);
#else
    int recv_bytes = recv(sock, buf, size, flags);
    ret = flecs_itoi32(recv_bytes);
#endif
    if (ret == -1) {
        ecs_dbg("recv failed: %s (sock = %d)", ecs_os_strerror(errno), (int)sock);
    } else if (ret == 0) {
        ecs_dbg("recv: received 0 bytes (sock = %d)", (int)sock);
    }

    return ret;
}

static bool http_would_block(void) {
#if defined(ECS_TARGET_WINDOWS)
    int err = WSAGetLastError();
    return err == WSAEWOULDBLOCK || err == WSAEINTR;
#else
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
#endif
}

static int http_poll(
    ecs_http_pollfd_t *fds,
    int32_t count,
    int32_t timeout_ms)
{
#if defined(ECS_TARGET_WINDOWS)
    return WSAPoll(fds, (ULONG)count, timeout_ms);
#else
    return poll(fds, (nfds_t)count, timeout_ms);
#endif
}

static void http_sock_keep_alive(
    ecs_http_socket_t sock)
{
    int v = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_KEEPALIVE, (const char*)&v, sizeof v)) {
        ecs_warn("http: failed to set socket KEEPALIVE: %s",
            ecs_os_strerror(errno));
    }
}

static void http_sock_cloexec(ecs_http_socket_t sock) {
    (void)sock;
#ifdef ECS_TARGET_POSIX
    int flags = fcntl(sock, F_GETFD, 0);
    if (flags == -1 || fcntl(sock, F_SETFD, flags | FD_CLOEXEC) == -1) {
        ecs_warn("http: failed to set socket CLOEXEC: %s",
            ecs_os_strerror(errno));
    }
#endif
}

static void http_sock_nonblock(ecs_http_socket_t sock, bool enable) {
#ifdef ECS_TARGET_WINDOWS
    u_long mode = enable;
    if (ioctlsocket(sock, (long)FIONBIO, &mode)) {
        ecs_warn("http: failed to set socket NONBLOCK");
    }
#else
    int flags;
    flags = fcntl(sock,F_GETFL,0);
    if (flags == -1) {
        ecs_warn("http: failed to set socket NONBLOCK: %s",
            ecs_os_strerror(errno));
        return;
    }

    if (enable) {
        flags = fcntl(sock, F_SETFL, flags | O_NONBLOCK);
    } else {
        flags = fcntl(sock, F_SETFL, flags & ~O_NONBLOCK);
    }

    if (flags == -1) {
        ecs_warn("http: failed to set socket NONBLOCK: %s",
            ecs_os_strerror(errno));
        return;
    }
#endif
}

static int http_getnameinfo(
    const struct sockaddr* addr,
    ecs_size_t addr_len,
    char *host,
    ecs_size_t host_len,
    char *port,
    ecs_size_t port_len,
    int flags)
{
    ecs_assert(addr_len > 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(host_len > 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(port_len > 0, ECS_INTERNAL_ERROR, NULL);
#if defined(ECS_TARGET_WINDOWS)
    return getnameinfo(addr, addr_len, host, 
        flecs_ito(uint32_t, host_len), port, flecs_ito(uint32_t, port_len), 
        flags);
#else
    return getnameinfo(addr, flecs_ito(uint32_t, addr_len), host, 
        flecs_ito(uint32_t, host_len), port, flecs_ito(uint32_t, port_len), 
        flags);
#endif
}

static int http_bind(
    ecs_http_socket_t sock,
    const struct sockaddr* addr,
    ecs_size_t addr_len)
{
    ecs_assert(addr_len > 0, ECS_INTERNAL_ERROR, NULL);
#if defined(ECS_TARGET_WINDOWS)
    return bind(sock, addr, addr_len);
#else
    return bind(sock, addr, flecs_ito(uint32_t, addr_len));
#endif
}

static bool http_socket_is_valid(
    ecs_http_socket_t sock)
{
#if defined(ECS_TARGET_WINDOWS)
    return sock != INVALID_SOCKET;
#else
    return sock >= 0;
#endif
}

#if defined(ECS_TARGET_WINDOWS)
#define HTTP_SOCKET_INVALID INVALID_SOCKET
#else
#define HTTP_SOCKET_INVALID (-1)
#endif

static void http_close(
    ecs_http_socket_t *sock)
{
    ecs_assert(sock != NULL, ECS_INTERNAL_ERROR, NULL);

#if defined(ECS_TARGET_WINDOWS)
    closesocket(*sock);
#else
    ecs_dbg_2("http: closing socket %d", (int)*sock);
    shutdown(*sock, SHUT_RDWR);
    close(*sock);
#endif
    *sock = HTTP_SOCKET_INVALID;
}

static ecs_http_socket_t http_accept(
    ecs_http_socket_t sock,
    struct sockaddr* addr,
    ecs_size_t *addr_len)
{
    socklen_t len = (socklen_t)addr_len[0];
    ecs_http_socket_t result = accept(sock, addr, &len);
    addr_len[0] = (ecs_size_t)len;
    if (http_socket_is_valid(result)) {
        http_sock_cloexec(result);
    }
    return result;
}

static void http_reply_fini(ecs_http_reply_t* reply) {
    ecs_assert(reply != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_os_free(reply->body.content);
}

static void http_connection_free(ecs_http_connection_impl_t *conn) {
    ecs_assert(conn != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(conn->pub.id != 0, ECS_INTERNAL_ERROR, NULL);
    uint64_t conn_id = conn->pub.id;

    if (http_socket_is_valid(conn->sock)) {
        http_close(&conn->sock);
    }

    ecs_http_request_impl_t *req = &conn->request;
    if (req->poll && req->cancel) {
        conn->pub.server->dispatch_depth ++;
        req->cancel(&req->pub, req->ctx);
        conn->pub.server->dispatch_depth --;
    }

    ecs_os_free(conn->request.res);
    flecs_sparse_remove_t(&conn->pub.server->connections, 
        ecs_http_connection_impl_t, conn_id);
}

// https://stackoverflow.com/questions/10156409/convert-hex-string-char-to-int
static char http_hex_2_int(char a, char b){
    int ia = (a <= '9') ? (a - '0') : ((a & 0x7) + 9);
    int ib = (b <= '9') ? (b - '0') : ((b & 0x7) + 9);
    if (ia < 0) {
        return 0;
    }

    return (char)((ia << 4) + ib);
}

static void http_decode_url_str(
    char *str) 
{
    char ch, *ptr, *dst = str;
    for (ptr = str; (ch = *ptr); ptr++) {
        if (ch == '%' && ptr[1]) {
            dst[0] = http_hex_2_int(ptr[1], ptr[2]);
            dst ++;
            if (!ptr[2]) {
                break;
            }

            ptr += 2;
        } else if (ch == '+') {
            dst[0] = ' ';
            dst ++;
        } else {
            dst[0] = ptr[0];
            dst ++;
        }
    }

    dst[0] = '\0';
}

static ecs_http_method_t http_parse_method(
    const char *method,
    int32_t length)
{
    static const struct {
        const char *name;
        ecs_http_method_t kind;
    } methods[] = {
        {"GET", EcsHttpGet}, {"POST", EcsHttpPost}, {"PUT", EcsHttpPut},
        {"DELETE", EcsHttpDelete}, {"OPTIONS", EcsHttpOptions}
    };
    for (int32_t i = 0; i < 5; i ++) {
        if (ecs_os_strlen(methods[i].name) == length &&
            !ecs_os_memcmp(method, methods[i].name, length))
        {
            return methods[i].kind;
        }
    }

    return EcsHttpMethodUnsupported;
}

static uint64_t http_request_key_hash(const void *ptr) {
    const ecs_http_request_key_t *key = ptr;
    const char *array = key->array;
    int32_t count = key->count;
    return flecs_hash(array, count * ECS_SIZEOF(char));
}

static int http_request_key_compare(const void *ptr_1, const void *ptr_2) {
    const ecs_http_request_key_t *type_1 = ptr_1;
    const ecs_http_request_key_t *type_2 = ptr_2;

    int32_t count_1 = type_1->count;
    int32_t count_2 = type_2->count;

    if (count_1 != count_2) {
        return (count_1 > count_2) - (count_1 < count_2);
    }

    return ecs_os_memcmp(type_1->array, type_2->array, count_1);
}

static ecs_http_request_entry_t* http_find_request_entry(
    ecs_http_server_t *srv,
    const char *array,
    int32_t count)
{
    ecs_http_request_key_t key;
    key.array = array;
    key.count = count;

    ecs_time_t t = {0, 0};
    ecs_http_request_entry_t *entry = flecs_hashmap_get(
        &srv->request_cache, &key, ecs_http_request_entry_t);

    if (entry) {
        double tf = ecs_time_measure(&t);
        if ((tf - entry->time) < srv->cache_timeout) {
            return entry;
        }
    }

    return NULL;
}

static void http_request_entry_fini(
    ecs_http_request_entry_t *entry)
{
    ecs_os_free(entry->content);
    ecs_os_free(entry->status);
    ecs_os_free(entry->content_type);
}

static void http_reply_from_entry(
    ecs_http_reply_t *reply,
    const ecs_http_request_entry_t *entry)
{
    reply->body = ECS_STRBUF_INIT;
    reply->code = entry->code;
    reply->status = entry->status;
    reply->content_type = entry->content_type;
    reply->headers = ECS_STRBUF_INIT;
    ecs_strbuf_appendstrn(&reply->body,
        entry->content, entry->content_length);
}

static void http_insert_request_entry(
    ecs_http_server_t *srv,
    ecs_http_request_impl_t *req,
    ecs_http_reply_t *reply)
{
    int32_t content_length = ecs_strbuf_written(&reply->body);
    if (!content_length) {
        return;
    }

    ecs_http_request_key_t key;
    key.array = req->res;
    key.count = req->req_len;
    ecs_http_request_entry_t *entry = flecs_hashmap_get(
        &srv->request_cache, &key, ecs_http_request_entry_t);
    if (!entry) {
        flecs_hashmap_result_t elem = flecs_hashmap_ensure(
            &srv->request_cache, &key, ecs_http_request_entry_t);
        ecs_http_request_key_t *elem_key = elem.key;
        elem_key->array = ecs_os_memdup_n(key.array, char, key.count);
        entry = elem.value;
    } else {
        http_request_entry_fini(entry);
    }

    ecs_time_t t = {0, 0};
    entry->time = ecs_time_measure(&t);
    entry->content_length = ecs_strbuf_written(&reply->body);
    entry->content = ecs_strbuf_get(&reply->body);
    entry->code = reply->code;
    entry->status = reply->status ? ecs_os_strdup(reply->status) : NULL;
    entry->content_type = reply->content_type ?
        ecs_os_strdup(reply->content_type) : NULL;
    ecs_strbuf_appendstrn(&reply->body, 
            entry->content, entry->content_length);
}

static char* http_decode_request(
    ecs_http_request_impl_t *req,
    ecs_http_fragment_t *frag)
{
    ecs_os_zeromem(req);
    char *res = ecs_strbuf_get(&frag->buf);
    if (!res || frag->invalid) {
        ecs_os_free(res);
        return NULL;
    }

    char *target = strchr(res, ' ') + 1;
    char *end = strchr(target, ' ');
    char *line = strstr(end, "\r\n") + 2;
    *end = '\0';
    req->pub.method = frag->method;
    req->pub.path = target + 1;
    req->res = res;
    req->req_len = flecs_ito(int32_t, end - res + 1);
    char *key = target;
    for (char *p = target; p != end; p ++) {
        char c = *p;
        if (c != '?' && c != '&' && c != '=') {
            continue;
        }

        int32_t count = req->pub.param_count;
        if (count < ECS_HTTP_QUERY_PARAM_COUNT_MAX) {
            *p = '\0';
            if (c == '=') {
                req->pub.params[count].key = key;
                req->pub.params[count].value = p + 1;
                req->pub.param_count ++;
                key = target;
            } else {
                key = p + 1;
            }
        } else if (c == '&') {
            *p = '\0';
        }
    }

    http_decode_url_str(req->pub.path);
    for (int32_t i = 0; i < req->pub.param_count; i ++) {
        http_decode_url_str(ECS_CONST_CAST(char*, req->pub.params[i].value));
    }

    while (line < res + frag->body_offset - 2) {
        char *next = strstr(line, "\r\n");
        *next = '\0';
        char *value = strchr(line, ':');
        if (value && req->pub.header_count < ECS_HTTP_HEADER_COUNT_MAX) {
            *value ++ = '\0';
            if (*value == ' ') {
                value ++;
            }

            if (*value) {
                int32_t h = req->pub.header_count ++;
                req->pub.headers[h].key = line;
                req->pub.headers[h].value = value;
            }
        }

        line = next + 2;
    }
    if (frag->content_length) {
        req->pub.body = res + frag->body_offset;
        req->pub.body[frag->content_length] = '\0';
    }

    return res;
}

static ecs_http_request_entry_t* http_enqueue_request(
    ecs_http_connection_impl_t *conn,
    ecs_http_fragment_t *frag)
{
    ecs_http_server_t *srv = conn->pub.server;

    ecs_os_mutex_lock(srv->lock);
    ecs_http_request_impl_t req;
    char *res = http_decode_request(&req, frag);
    if (!res) {
        http_connection_free(conn);
    } else {
        req.pub.conn = (ecs_http_connection_t*)conn;

        /* Check cache for GET requests */
        if (req.pub.method == EcsHttpGet) {
            ecs_http_request_entry_t *entry =
                http_find_request_entry(srv, res, req.req_len);
            if (entry) {
                /* If an entry is found, don't enqueue a request. Instead
                 * return the cached response immediately. */
                ecs_os_free(res);
                return entry;
            }
        }

        req.pub.id = conn->pub.id;
        conn->request = req;
        ecs_os_linc(&ecs_http_request_received_count);
    }

    ecs_os_mutex_unlock(srv->lock);
    return NULL;
}

static bool http_parse_request(
    ecs_http_fragment_t *frag,
    const char *req_frag,
    ecs_size_t req_frag_len)
{
    if (req_frag_len < 0 || req_frag_len >
        ECS_HTTP_REQUEST_LEN_MAX - ecs_strbuf_written(&frag->buf))
    {
        frag->invalid = true;
        return false;
    }

    ecs_strbuf_appendstrn(&frag->buf, req_frag, req_frag_len);
    char *buf = frag->buf.content;
    int32_t length = ecs_strbuf_written(&frag->buf);
    while (!frag->body_offset && frag->scan < length) {
        char *nl = memchr(buf + frag->scan, '\n',
            flecs_ito(size_t, length - frag->scan));
        if (!nl) {
            frag->scan = length;
            break;
        }

        int32_t end = flecs_ito(int32_t, nl - buf);
        frag->scan = end + 1;
        if (end == frag->line_offset || nl[-1] != '\r') {
            frag->invalid = true;
            return false;
        }

        char *line = buf + frag->line_offset;
        int32_t line_length = end - frag->line_offset - 1;
        if (memchr(line, 0, flecs_ito(size_t, line_length))) {
            frag->invalid = true;
            return false;
        }

        if (!frag->line_offset) {
            char *space = memchr(line, ' ', flecs_ito(size_t, line_length));
            if (!space || space[1] == ' ' || !memchr(space + 1, ' ',
                flecs_ito(size_t, nl - space - 2)))
            {
                frag->invalid = true;
                return false;
            }

            frag->method = http_parse_method(line,
                flecs_ito(int32_t, space - line));
            frag->invalid = frag->method == EcsHttpMethodUnsupported;
        } else if (!line_length) {
            frag->body_offset = end + 1;
        } else if (line_length >= 15 &&
            !ecs_os_memcmp(line, "Content-Length:", 15))
        {
            char saved = nl[-1];
            nl[-1] = '\0';
            int64_t content_length = strtoll(line + 15, NULL, 10);
            nl[-1] = saved;
            if (content_length < 0 || content_length > ECS_HTTP_REQUEST_LEN_MAX) {
                frag->invalid = true;
                return false;
            }

            frag->content_length = flecs_ito(int32_t, content_length);
        }

        frag->line_offset = end + 1;
    }
    return frag->body_offset &&
        length - frag->body_offset >= frag->content_length;
}

static ecs_http_send_request_t* http_send_queue_post(
    ecs_http_server_t *srv)
{
    /* This function should only be called while the server is locked. Before 
     * the lock is released, the returned element should be populated. */
    ecs_http_send_queue_t *sq = &srv->send_queue;
    int32_t next = (sq->head + 1) % ECS_HTTP_SEND_QUEUE_MAX;
    if (next == sq->tail) {
        return NULL;
    }

    /* Don't enqueue new requests if server is shutting down */
    if (!srv->should_run) {
        return NULL;
    }

    /* Return element at end of the queue */
    ecs_http_send_request_t *result = &sq->requests[sq->head];
    sq->head = next;
    return result;
}

static ecs_http_send_request_t* http_send_queue_get(
    ecs_http_server_t *srv)
{
    ecs_os_mutex_lock(srv->lock);
    ecs_http_send_queue_t *sq = &srv->send_queue;
    if (sq->tail == sq->head) {
        return NULL;
    }

    int32_t next = (sq->tail + 1) % ECS_HTTP_SEND_QUEUE_MAX;
    ecs_http_send_request_t *result = &sq->requests[sq->tail];
    sq->tail = next;
    return result;
}

static void* http_server_send_queue(void* arg) {
    ecs_http_server_t *srv = arg;
    int32_t wait_ms = srv->send_queue.wait_ms;

    /* Run for as long as the server is running or there are messages. When the
     * server is stopping, no new messages will be enqueued */
    while (srv->should_run || (srv->send_queue.head != srv->send_queue.tail)) {
        ecs_http_send_request_t* r = http_send_queue_get(srv);
        if (!r) {
            ecs_os_mutex_unlock(srv->lock);
            /* If the queue is empty, wait so we don't run too fast */
            if (srv->should_run) {
                ecs_os_sleep(0, wait_ms * 1000 * 1000);
            }
        } else {
            ecs_http_socket_t sock = r->sock;
            char *headers = r->headers;
            int32_t headers_length = r->header_length;
            char *content = r->content;
            int32_t content_length = r->content_length;
            ecs_os_mutex_unlock(srv->lock);

            if (http_socket_is_valid(sock)) {
                bool error = false;

                http_sock_nonblock(sock, false);

                /* Write headers */
                ecs_size_t written = http_send(sock, headers, headers_length, 0);
                if (written != headers_length) {
                    ecs_err("http: failed to write HTTP response headers: %s",
                        ecs_os_strerror(errno));
                    ecs_os_linc(&ecs_http_send_error_count);
                    error = true;
                } else if (content_length >= 0) {
                    /* Write content */
                    written = http_send(sock, content, content_length, 0);
                    if (written != content_length) {
                        ecs_err("http: failed to write HTTP response body: %s",
                            ecs_os_strerror(errno));
                        ecs_os_linc(&ecs_http_send_error_count);
                        error = true;
                    }
                }

                if (!error) {
                    ecs_os_linc(&ecs_http_send_ok_count);
                }

                http_close(&sock);
            } else {
                ecs_err("http: invalid socket\n");
            }

            ecs_os_free(content);
            ecs_os_free(headers);
        }
    }
    return NULL;
}

static void http_append_send_headers(
    ecs_strbuf_t *hdrs,
    int code, 
    const char* status, 
    const char* content_type,  
    ecs_strbuf_t *extra_headers,
    ecs_size_t content_len,
    bool preflight)
{
    ecs_strbuf_appendlit(hdrs, "HTTP/1.1 ");
    ecs_strbuf_appendint(hdrs, code);
    ecs_strbuf_appendch(hdrs, ' ');
    ecs_strbuf_appendstr(hdrs, status);
    ecs_strbuf_appendlit(hdrs, "\r\n");

    if (content_type) {
        ecs_strbuf_appendlit(hdrs, "Content-Type: ");
        ecs_strbuf_appendstr(hdrs, content_type);
        ecs_strbuf_appendlit(hdrs, "\r\n");
    }

    if (content_len >= 0) {
        ecs_strbuf_appendlit(hdrs, "Content-Length: ");
        ecs_strbuf_append(hdrs, "%d", content_len);
        ecs_strbuf_appendlit(hdrs, "\r\n");
    }

    ecs_strbuf_appendlit(hdrs, "Access-Control-Allow-Origin: *\r\n");
    if (preflight) {
        ecs_strbuf_appendlit(hdrs, "Access-Control-Allow-Private-Network: true\r\n");
        ecs_strbuf_appendlit(hdrs, "Access-Control-Allow-Methods: GET, PUT, DELETE, OPTIONS\r\n");
        ecs_strbuf_appendlit(hdrs, "Access-Control-Max-Age: 600\r\n");
    }

    ecs_strbuf_mergebuff(hdrs, extra_headers);

    ecs_strbuf_appendlit(hdrs, "\r\n");
}

static void http_send_reply(
    ecs_http_connection_impl_t* conn, 
    ecs_http_reply_t* reply,
    bool preflight) 
{
    ecs_strbuf_t hdrs = ECS_STRBUF_INIT;
    int32_t content_length = reply->body.length;
    char *content = ecs_strbuf_get(&reply->body);

    /* Use asynchronous send queue for outgoing data so send operations won't
     * hold up main thread */
    ecs_http_send_request_t *req = NULL;

    if (!preflight) {
        req = http_send_queue_post(conn->pub.server);
        if (!req) {
            reply->code = 503; /* queue full, server is busy */
            ecs_os_linc(&ecs_http_busy_count);
        }
    }

    http_append_send_headers(&hdrs, reply->code, reply->status, 
        reply->content_type, &reply->headers, content_length, preflight);
    ecs_size_t headers_length = ecs_strbuf_written(&hdrs);
    char *headers = ecs_strbuf_get(&hdrs);

    if (!req) {
        ecs_size_t written = http_send(conn->sock, headers, headers_length, 0);
        if (written != headers_length) {
            ecs_err("http: failed to send reply to '%s:%s': %s",
                conn->pub.host, conn->pub.port, ecs_os_strerror(errno));
            ecs_os_linc(&ecs_http_send_error_count);
        }

        ecs_os_free(content);
        ecs_os_free(headers);
        http_close(&conn->sock);
        return;
    }

    /* Enqueue send request for response */
    req->sock = conn->sock;
    req->headers = headers;
    req->header_length = headers_length;
    req->content = content;
    req->content_length = content_length;

    /* Take ownership of values */
    reply->body.content = NULL;
    conn->sock = HTTP_SOCKET_INVALID;
}

static void http_receiver_free(
    ecs_http_server_t *srv,
    ecs_http_receiver_t *r,
    bool close_conn)
{
    if (close_conn) {
        ecs_os_mutex_lock(srv->lock);
        http_connection_free(r->conn);
        ecs_os_mutex_unlock(srv->lock);
    }

    ecs_strbuf_reset(&r->frag.buf);
    ecs_os_free(r);
}

static bool http_receiver_read(
    ecs_http_server_t *srv,
    ecs_http_receiver_t *r,
    char *recv_buf)
{
    ecs_http_connection_impl_t *conn = r->conn;
    ecs_size_t bytes_read = http_recv(
        conn->sock, recv_buf, ECS_HTTP_SEND_RECV_BUFFER_SIZE, 0);
    if (bytes_read < 0 && http_would_block()) {
        return false;
    }

    if (bytes_read <= 0) {
        http_receiver_free(srv, r, true);
        return true;
    }

    if (!http_parse_request(&r->frag, recv_buf, bytes_read)) {
        if (!r->frag.invalid) {
            return false;
        }

        ecs_os_linc(&ecs_http_request_invalid_count);
        http_receiver_free(srv, r, true);
        return true;
    }

    if (r->frag.method == EcsHttpOptions) {
        ecs_http_reply_t reply;
        reply.body = ECS_STRBUF_INIT;
        reply.code = 200;
        reply.content_type = NULL;
        reply.headers = ECS_STRBUF_INIT;
        reply.status = "OK";
        http_send_reply(conn, &reply, true);
        ecs_os_linc(&ecs_http_request_preflight_count);
        http_receiver_free(srv, r, true);
        return true;
    }

    ecs_http_request_entry_t *entry = http_enqueue_request(conn, &r->frag);
    if (entry) {
        ecs_http_reply_t reply;
        http_reply_from_entry(&reply, entry);
        http_send_reply(conn, &reply, false);
        http_connection_free(conn);

        /* Lock was transferred from enqueue_request */
        ecs_os_mutex_unlock(srv->lock);
    }

    http_receiver_free(srv, r, false);
    return true;
}

static bool http_receiver_expired(
    ecs_http_server_t *srv,
    ecs_http_receiver_t *r)
{
    ecs_time_t t = r->accepted;
    if (ecs_time_measure(&t) <= srv->recv_timeout) {
        return false;
    }

    ecs_dbg("http: no complete request from '%s:%s' within %.1fs",
        r->conn->pub.host, r->conn->pub.port, srv->recv_timeout);
    http_receiver_free(srv, r, true);
    return true;
}

static ecs_http_receiver_t* http_init_connection(
    ecs_http_server_t *srv, 
    ecs_http_socket_t sock_conn,
    struct sockaddr_storage *remote_addr, 
    ecs_size_t remote_addr_len) 
{
    http_sock_keep_alive(sock_conn);
    http_sock_nonblock(sock_conn, true);

    /* Create new connection */
    ecs_os_mutex_lock(srv->lock);
    ecs_http_connection_impl_t *conn = flecs_sparse_add_t(
        &srv->connections, ecs_http_connection_impl_t);
    conn->pub.id = flecs_sparse_last_id(&srv->connections);
    conn->pub.server = srv;
    conn->sock = sock_conn;
    ecs_os_mutex_unlock(srv->lock);

    char *remote_host = conn->pub.host;
    char *remote_port = conn->pub.port;

    /* Fetch name & port info */
    if (http_getnameinfo((struct sockaddr*) remote_addr, remote_addr_len,
        remote_host, ECS_SIZEOF(conn->pub.host),
        remote_port, ECS_SIZEOF(conn->pub.port),
            NI_NUMERICHOST | NI_NUMERICSERV))
    {
        ecs_os_strcpy(remote_host, "unknown");
        ecs_os_strcpy(remote_port, "unknown");
    }

    ecs_dbg_2("http: connection established from '%s:%s' (socket %d)", 
        remote_host, remote_port, (int)sock_conn);

    ecs_http_receiver_t *result = ecs_os_calloc_t(ecs_http_receiver_t);
    result->conn = conn;
    ecs_time_measure(&result->accepted);
    return result;
}

static void http_receive_requests(
    ecs_http_server_t *srv)
{
    ecs_vec_t receivers, fds;
    ecs_vec_init_t(NULL, &receivers, ecs_http_receiver_t*, 0);
    ecs_vec_init_t(NULL, &fds, ecs_http_pollfd_t, 0);
    char *recv_buf = ecs_os_malloc_n(char, ECS_HTTP_SEND_RECV_BUFFER_SIZE);

    while (srv->should_run) {
        int32_t i, count = ecs_vec_count(&receivers);
        ecs_http_receiver_t **rs = ecs_vec_first_t(
            &receivers, ecs_http_receiver_t*);
        ecs_vec_set_count_t(NULL, &fds, ecs_http_pollfd_t, count + 1);
        ecs_http_pollfd_t *pfd = ecs_vec_first_t(&fds, ecs_http_pollfd_t);
        pfd[0].fd = srv->sock;
        pfd[0].events = POLLIN;
        pfd[0].revents = 0;
        for (i = 0; i < count; i ++) {
            pfd[i + 1].fd = rs[i]->conn->sock;
            pfd[i + 1].events = POLLIN;
            pfd[i + 1].revents = 0;
        }

        if (http_poll(pfd, count + 1, ECS_HTTP_POLL_INTERVAL) < 0) {
            if (!http_would_block()) {
                ecs_err("http: poll failed: %s", ecs_os_strerror(errno));
                break;
            }
            continue;
        }

        for (i = count - 1; i >= 0; i --) {
            ecs_http_receiver_t *r = rs[i];
            if ((pfd[i + 1].revents && http_receiver_read(srv, r, recv_buf)) ||
                http_receiver_expired(srv, r))
            {
                ecs_vec_remove_t(&receivers, ecs_http_receiver_t*, i);
            }
        }

        if (pfd[0].revents & (POLLERR | POLLNVAL)) {
            ecs_err("http: error on listening socket");
            break;
        }

        if (!(pfd[0].revents & POLLIN)) {
            continue;
        }

        struct sockaddr_storage remote_addr;
        ecs_size_t remote_addr_len = ECS_SIZEOF(remote_addr);
        ecs_http_socket_t sock_conn = http_accept(srv->sock,
            (struct sockaddr*) &remote_addr, &remote_addr_len);

        if (!http_socket_is_valid(sock_conn)) {
            if (srv->should_run && !http_would_block()) {
                ecs_dbg("http: connection attempt failed: %s",
                    ecs_os_strerror(errno));
            }

            continue;
        }

        ecs_vec_append_t(NULL, &receivers, ecs_http_receiver_t*)[0] =
            http_init_connection(srv, sock_conn, &remote_addr,
                remote_addr_len);
    }

    int32_t i, count = ecs_vec_count(&receivers);
    ecs_http_receiver_t **rs = ecs_vec_first_t(
        &receivers, ecs_http_receiver_t*);
    for (i = 0; i < count; i ++) {
        http_receiver_free(srv, rs[i], true);
    }

    ecs_os_free(recv_buf);
    ecs_vec_fini_t(NULL, &fds, ecs_http_pollfd_t);
    ecs_vec_fini_t(NULL, &receivers, ecs_http_receiver_t*);
}

static int http_accept_connections(
    ecs_http_server_t* srv, 
    const struct sockaddr* addr, 
    ecs_size_t addr_len) 
{
#ifdef ECS_TARGET_WINDOWS
    /* If on Windows, test if winsock needs to be initialized */
    SOCKET testsocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (INVALID_SOCKET == testsocket && WSANOTINITIALISED == WSAGetLastError()){
        WSADATA data = { 0 };
        int result = WSAStartup(MAKEWORD(2, 2), &data);
        if (result) {
            ecs_warn("http: WSAStartup failed with GetLastError = %d\n", 
                (int)GetLastError());
            return 0;
        }
    } else {
        http_close(&testsocket);
    }
#endif

    /* Resolve name + port (used for logging) */
    char addr_host[256];
    char addr_port[20];

    int ret = 0; /* 0 = ok, 1 = port occupied */

    ecs_http_socket_t sock = HTTP_SOCKET_INVALID;
    ecs_assert(srv->sock == HTTP_SOCKET_INVALID, ECS_INTERNAL_ERROR, NULL);

    if (http_getnameinfo(
        addr, addr_len, addr_host, ECS_SIZEOF(addr_host), addr_port, 
        ECS_SIZEOF(addr_port), NI_NUMERICHOST | NI_NUMERICSERV))
    {
        ecs_os_strcpy(addr_host, "unknown");
        ecs_os_strcpy(addr_port, "unknown");
    }

    ecs_os_mutex_lock(srv->lock);
    if (srv->should_run) {
        ecs_dbg_2("http: initializing connection socket");

        sock = socket(addr->sa_family, SOCK_STREAM, IPPROTO_TCP);
        if (!http_socket_is_valid(sock)) {
            ecs_err("http: unable to create new connection socket: %s", 
                ecs_os_strerror(errno));
            ecs_os_mutex_unlock(srv->lock);
            goto done;
        }

        http_sock_cloexec(sock);

        int reuse = 1, result;
        result = setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, 
            (char*)&reuse, ECS_SIZEOF(reuse)); 
        if (result) {
            ecs_warn("http: failed to setsockopt: %s", ecs_os_strerror(errno));
        }

        if (addr->sa_family == AF_INET6) {
            int ipv6only = 0;
            if (setsockopt(sock, IPPROTO_IPV6, IPV6_V6ONLY, 
                (char*)&ipv6only, ECS_SIZEOF(ipv6only)))
            {
                ecs_warn("http: failed to setsockopt: %s", 
                    ecs_os_strerror(errno));
            }
        }

        result = http_bind(sock, addr, addr_len);
        if (result) {
            if (errno == EADDRINUSE) {
                ret = 1;
                ecs_warn("http: address '%s:%s' in use, retrying with port %d", 
                    addr_host, addr_port, srv->port + 1);
            } else {
                ecs_err("http: failed to bind to '%s:%s': %s", 
                    addr_host, addr_port, ecs_os_strerror(errno));
            }

            http_close(&sock);
            ecs_os_mutex_unlock(srv->lock);
            goto done;
        }

        http_sock_nonblock(sock, true);

        srv->sock = sock;

        result = listen(srv->sock, SOMAXCONN);
        if (result) {
            ecs_warn("http: could not listen for SOMAXCONN (%d) connections: %s", 
                SOMAXCONN, ecs_os_strerror(errno));
        }

        ecs_trace("http: listening for incoming connections on '%s:%s'",
            addr_host, addr_port);
    } else {
        ecs_dbg_2("http: server shut down while initializing");
    }

    ecs_os_mutex_unlock(srv->lock);

    if (http_socket_is_valid(srv->sock)) {
        http_receive_requests(srv);
    }

done:
    ecs_os_mutex_lock(srv->lock);
    if (http_socket_is_valid(srv->sock)) {
        http_close(&srv->sock);
    }

    ecs_os_mutex_unlock(srv->lock);

    ecs_trace("http: no longer accepting connections on '%s:%s'",
        addr_host, addr_port);

    return ret;
}

static void* http_server_thread(void* arg) {
    ecs_http_server_t *srv = arg;
    struct sockaddr_in addr;
    ecs_os_zeromem(&addr);
    addr.sin_family = AF_INET;

    int retries = 0;
retry:
    addr.sin_port = htons(srv->port);

    if (!srv->ipaddr) {
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
    } else {
        inet_pton(AF_INET, srv->ipaddr, &(addr.sin_addr));
    }

    if (http_accept_connections(
        srv, (struct sockaddr*)&addr, ECS_SIZEOF(addr)) == 1) 
    {
        srv->port ++;
        retries ++;
        if (retries < 10) {
            goto retry;
        } else {
            ecs_err("http: failed to connect (retried 10 times)");
        }
    }

    return NULL;
}

int ecs_http_reply_defer(
    const ecs_http_request_t *request,
    ecs_http_reply_action_t poll,
    ecs_http_cancel_action_t cancel,
    void *ctx)
{
    if (!request || !request->conn || !poll) {
        return -1;
    }

    ecs_http_connection_impl_t *conn = (ecs_http_connection_impl_t*)request->conn;
    ecs_http_request_impl_t *req = &conn->request;
    if (&req->pub != request || req->poll || !conn->pub.server->dispatch_depth) {
        return -1;
    }

    req->poll = poll;
    req->cancel = cancel;
    req->ctx = ctx;
    return 0;
}

static void http_dispatch(
    ecs_http_server_t *srv,
    ecs_http_request_impl_t *req,
    ecs_http_reply_t *reply)
{
    ecs_check(srv != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(srv->callback != NULL, ECS_INVALID_OPERATION, 
        "missing request handler for server");

    bool deferred = req->poll != NULL;
    srv->dispatch_depth ++;
    bool handled = deferred
        ? req->poll(&req->pub, reply, req->ctx)
        : srv->callback(&req->pub, reply, srv->ctx);
    srv->dispatch_depth --;

    if (deferred && handled) {
        req->poll = NULL;
    }

    if (req->poll) {
        ecs_strbuf_reset(&reply->body);
        ecs_strbuf_reset(&reply->headers);
        return;
    }

    if (!handled) {
        reply->code = 404;
        reply->status = "Resource not found";
        ecs_os_linc(&ecs_http_request_not_handled_count);
    } else if (reply->code >= 400) {
        ecs_os_linc(&ecs_http_request_handled_error_count);
    } else {
        ecs_os_linc(&ecs_http_request_handled_ok_count);
    }

    if (req->pub.method == EcsHttpGet) {
        http_insert_request_entry(srv, req, reply);
    }

error:
    return;
}

static void http_handle_request(
    ecs_http_server_t *srv,
    ecs_http_request_impl_t *req)
{
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_http_connection_impl_t *conn = 
        (ecs_http_connection_impl_t*)req->pub.conn;

    ecs_assert(req->pub.method != EcsHttpOptions, ECS_INTERNAL_ERROR, NULL);

    if (req->poll) {
        char ch;
        ecs_size_t n = http_recv(conn->sock, &ch, 1, MSG_PEEK);
        if (!n || (n < 0 && !http_would_block())) {
            http_connection_free(conn);
            return;
        }
    }

    http_dispatch(srv, req, &reply);
    if (req->poll) {
        return;
    }

    http_send_reply(conn, &reply, false);
    ecs_dbg_2("http: reply sent to '%s:%s'", conn->pub.host, conn->pub.port);

    http_reply_fini(&reply);
    http_connection_free(conn);
}

static void http_purge_request_cache(
    ecs_http_server_t *srv,
    bool fini)
{
    ecs_time_t t = {0, 0};
    double time = ecs_time_measure(&t);
    ecs_map_iter_t it = ecs_map_iter(&srv->request_cache.impl);
    while (ecs_map_next(&it)) {
        ecs_hm_bucket_t *bucket = ecs_map_ptr(&it);
        while (bucket) {
            ecs_hm_bucket_t *next = bucket->next;
            ecs_http_request_entry_t *entry = flecs_hm_bucket_value(
                &srv->request_cache, bucket);
            if (fini || ((time - entry->time) > srv->cache_purge_timeout)) {
                ecs_http_request_key_t *key = flecs_hm_bucket_key(bucket);
                ecs_os_free(ECS_CONST_CAST(char*, key->array));
                http_request_entry_fini(entry);
                flecs_hm_bucket_remove(&srv->request_cache, bucket,
                    ecs_map_key(&it));
            }

            bucket = next;
        }
    }

    if (fini) {
        flecs_hashmap_fini(&srv->request_cache);
    }
}

static int32_t http_dequeue_requests(
    ecs_http_server_t *srv)
{
    ecs_os_mutex_lock(srv->lock);

    int32_t request_count = 0;
    int32_t count = flecs_sparse_count(&srv->connections);
    for (int32_t i = count - 1; i >= 1; i --) {
        ecs_http_connection_impl_t *conn = flecs_sparse_get_dense_t(
            &srv->connections, ecs_http_connection_impl_t, i);
        if (conn->request.res) {
            http_handle_request(srv, &conn->request);
            request_count ++;
        }
    }

    http_purge_request_cache(srv, false);
    ecs_os_mutex_unlock(srv->lock);

    return request_count;
}

const char* ecs_http_get_header(
    const ecs_http_request_t* req,
    const char* name) 
{
    for (ecs_size_t i = 0; i < req->header_count; i++) {
        if (!ecs_os_strcmp(req->headers[i].key, name)) {
            return req->headers[i].value;
        }
    }

    return NULL;
}

const char* ecs_http_get_param(
    const ecs_http_request_t* req,
    const char* name) 
{
    for (ecs_size_t i = 0; i < req->param_count; i++) {
        if (!ecs_os_strcmp(req->params[i].key, name)) {
            return req->params[i].value;
        }
    }

    return NULL;
}

ecs_http_server_t* ecs_http_server_init(
    const ecs_http_server_desc_t *desc) 
{
    ecs_http_server_t* srv = ecs_os_calloc_t(ecs_http_server_t);
    if (ecs_os_has_threading()) {
        srv->lock = ecs_os_mutex_new();
    }

    srv->sock = HTTP_SOCKET_INVALID;

    srv->should_run = false;

    srv->cache_timeout = desc->cache_timeout;
    srv->cache_purge_timeout = desc->cache_purge_timeout;
    srv->recv_timeout = desc->recv_timeout;
    if (ECS_EQZERO(srv->recv_timeout)) {
        srv->recv_timeout = ECS_HTTP_REQUEST_RECV_TIMEOUT;
    }

    if (!ECS_EQZERO(srv->cache_timeout) && 
         ECS_EQZERO(srv->cache_purge_timeout)) 
    {
        srv->cache_purge_timeout = srv->cache_timeout * 10;
    }

    srv->callback = desc->callback;
    srv->ctx = desc->ctx;
    srv->port = desc->port;
    srv->ipaddr = desc->ipaddr;
    srv->send_queue.wait_ms = desc->send_queue_wait_ms;
    if (!srv->send_queue.wait_ms) {
        srv->send_queue.wait_ms = 1;
    }

    flecs_sparse_init_t(&srv->connections, NULL, NULL, ecs_http_connection_impl_t);

    /* Start at id 1 */
    flecs_sparse_new_id(&srv->connections);

    /* Initialize request cache */
    flecs_hashmap_init(&srv->request_cache, 
        ecs_http_request_key_t, ecs_http_request_entry_t,
        http_request_key_hash, http_request_key_compare, NULL);

#ifndef ECS_TARGET_WINDOWS
    /* Ignore pipe signal. SIGPIPE can occur when a message is sent to a client
     * but the client already disconnected. */
    signal(SIGPIPE, SIG_IGN);
#endif

    return srv;
}

void ecs_http_server_fini(
    ecs_http_server_t* srv) 
{
    if (srv->should_run) {
        ecs_http_server_stop(srv);
    }

    if (ecs_os_has_threading()) {
        ecs_os_mutex_free(srv->lock);
    }

    http_purge_request_cache(srv, true);
    flecs_sparse_fini(&srv->connections);
    ecs_os_free(srv);
}

int ecs_http_server_start(
    ecs_http_server_t *srv)
{
    ecs_check(srv != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!srv->should_run, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!srv->thread, ECS_INVALID_PARAMETER, NULL);
    ecs_check(ecs_os_has_threading(), ECS_UNSUPPORTED,
        "missing OS API implementation");

    srv->should_run = true;

    ecs_dbg("http: starting server thread");

    srv->thread = ecs_os_thread_new(http_server_thread, srv);
    if (!srv->thread) {
        goto error;
    }

    srv->send_queue.thread = ecs_os_thread_new(http_server_send_queue, srv);
    if (!srv->send_queue.thread) {
        goto error;
    }

    return 0;
error:
    return -1;
}

void ecs_http_server_stop(
    ecs_http_server_t* srv) 
{
    ecs_check(srv != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(srv->should_run, ECS_INVALID_PARAMETER, 
        "cannot stop HTTP server: already stopped/stopping");
    ecs_check(ecs_os_has_threading(), ECS_UNSUPPORTED,
        "missing OS API implementation");

    /* Stop server thread */
    ecs_dbg("http: shutting down server thread");

    ecs_os_mutex_lock(srv->lock);
    srv->should_run = false;
    ecs_os_mutex_unlock(srv->lock);

    ecs_os_thread_join(srv->thread);
    ecs_os_thread_join(srv->send_queue.thread);
    ecs_trace("http: server threads shut down");

    int32_t i, count = flecs_sparse_count(&srv->connections);
    for (i = count - 1; i >= 1; i --) {
        http_connection_free(flecs_sparse_get_dense_t(
            &srv->connections, ecs_http_connection_impl_t, i));
    }

    ecs_assert(flecs_sparse_count(&srv->connections) == 1, 
        ECS_INTERNAL_ERROR, NULL);

    srv->thread = 0;
error:
    return;
}

void ecs_http_server_dequeue(
    ecs_http_server_t* srv,
    ecs_ftime_t delta_time)
{
    ecs_check(srv != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(srv->should_run, ECS_INVALID_PARAMETER, NULL);
    
    srv->dequeue_timeout += (double)delta_time;
    srv->stats_timeout += (double)delta_time;

    if ((1000 * srv->dequeue_timeout) > (double)ECS_HTTP_MIN_DEQUEUE_INTERVAL) {
        srv->dequeue_timeout = 0;

        ecs_time_t t = {0};
        ecs_time_measure(&t);
        int32_t request_count = http_dequeue_requests(srv);
        srv->requests_processed += request_count;
        double time_spent = ecs_time_measure(&t);
        srv->request_time += time_spent;
        srv->dequeue_count ++;
    }

    if ((1000 * srv->stats_timeout) > (double)ECS_HTTP_MIN_STATS_INTERVAL) {
        srv->stats_timeout = 0;
        ecs_dbg("http: processed %d requests in %.3fs (avg %.3fs / dequeue)",
            srv->requests_processed, srv->request_time, 
            (srv->request_time / (double)srv->dequeue_count));
        srv->requests_processed = 0;
        srv->request_time = 0;
        srv->dequeue_count = 0;
    }

error:
    return;
}

int ecs_http_server_http_request(
    ecs_http_server_t* srv,
    const char *req,
    ecs_size_t len,
    ecs_http_reply_t *reply_out)
{
    if (!len) {
        len = ecs_os_strlen(req);
    }

    ecs_http_fragment_t frag = {0};
    if (!http_parse_request(&frag, req, len)) {
        ecs_strbuf_reset(&frag.buf);
        reply_out->code = 400;
        return -1;
    }

    ecs_http_request_impl_t request;
    char *res = http_decode_request(&request, &frag);
    if (!res) {
        reply_out->code = 400;
        return -1;
    }

    ecs_http_request_entry_t *entry = 
        http_find_request_entry(srv, request.res, request.req_len);
    if (entry) {
        http_reply_from_entry(reply_out, entry);
    } else {
        http_dispatch(srv, &request, reply_out);
    }

    ecs_os_free(res);

    http_purge_request_cache(srv, false);

    return (reply_out->code >= 400) ? -1 : 0;
}

int ecs_http_server_request(
    ecs_http_server_t* srv,
    const char *method,
    const char *req,
    const char *body,
    ecs_http_reply_t *reply_out)
{
    ecs_check(srv != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(method != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(req != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(reply_out != NULL, ECS_INVALID_PARAMETER, NULL);

    const char *http_ver = " HTTP/1.1\r\n";
    int32_t method_len = ecs_os_strlen(method);
    int32_t req_len = ecs_os_strlen(req);
    int32_t body_len = body ? ecs_os_strlen(body) : 0;
    int32_t http_ver_len = ecs_os_strlen(http_ver);
    char reqbuf[1024], *reqstr = reqbuf;
    char content_length[32] = {0};

    if (body_len) {
        ecs_os_snprintf(content_length, 32, 
            "Content-Length: %d\r\n\r\n", body_len);
    }

    int32_t content_length_len = ecs_os_strlen(content_length);

    int32_t len = method_len + req_len + content_length_len + body_len + 
        http_ver_len;

    len += 3;

    if (len >= 1024) {
        reqstr = ecs_os_malloc(len);
    }

    char *ptr = reqstr;
    ecs_os_memcpy(ptr, method, method_len); ptr += method_len;
    ptr[0] = ' '; ptr ++;
    ecs_os_memcpy(ptr, req, req_len); ptr += req_len;
    ecs_os_memcpy(ptr, http_ver, http_ver_len); ptr += http_ver_len;

    if (body) {
        ecs_os_memcpy(ptr, content_length, content_length_len);
        ptr += content_length_len;
        ecs_os_memcpy(ptr, body, body_len);
        ptr += body_len;
    }

    ptr[0] = '\r';
    ptr[1] = '\n';

    int result = ecs_http_server_http_request(srv, reqstr, len, reply_out);
    if (reqbuf != reqstr) {
        ecs_os_free(reqstr);
    }

    return result;
error:
    return -1;
}

void* ecs_http_server_ctx(
    ecs_http_server_t* srv)
{
    return srv->ctx;
}

#endif
