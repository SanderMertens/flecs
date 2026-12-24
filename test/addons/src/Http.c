#include <addons.h>
#ifndef _WIN32
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#endif

static bool OnRequest(
    const ecs_http_request_t* request, 
    ecs_http_reply_t *reply,
    void *ctx)
{
    return true;
}

static bool OnRequestEcho(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    ecs_strbuf_appendstr(&reply->body, request->path);
    const char *q = ecs_http_get_param(request, "q");
    if (q) {
        ecs_strbuf_appendch(&reply->body, '|');
        ecs_strbuf_appendstr(&reply->body, q);
    }
    return true;
}

static bool OnRequestBody(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    ecs_strbuf_appendstr(&reply->body, request->body);
    return true;
}

static int32_t http_param_count;

static bool OnRequestParamCount(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    http_param_count = request->param_count;
    test_str(ecs_http_get_param(request, "p31"), "x");
    return true;
}

void Http_decode_plus(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27754,
        .callback = OnRequestEcho
    });

    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/foo+bar?q=hello+world", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "foo bar|hello world");
    ecs_os_free(reply_str);

    ecs_http_server_fini(srv);
}

void Http_query_params_max(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27754,
        .callback = OnRequestParamCount
    });

    test_assert(srv != NULL);

    http_param_count = 0;
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/?p0=x&p1=x&p2=x&p3=x&p4=x&p5=x&p6=x&p7=x&p8=x&p9=x&"
        "p10=x&p11=x&p12=x&p13=x&p14=x&p15=x&p16=x&p17=x&p18=x&p19=x&"
        "p20=x&p21=x&p22=x&p23=x&p24=x&p25=x&p26=x&p27=x&p28=x&p29=x&"
        "p30=x&p31=x&p32=x", NULL, &reply));
    test_int(http_param_count, ECS_HTTP_QUERY_PARAM_COUNT_MAX);

    ecs_http_server_fini(srv);
}

void Http_teardown(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27750,
        .callback = OnRequest
    });

    test_assert(srv != NULL);
    
    ecs_http_server_fini(srv);
}

void Http_teardown_started(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27751,
        .callback = OnRequest
    });

    test_assert(srv != NULL);

    test_int(ecs_http_server_start(srv), 0);
    
    ecs_http_server_fini(srv);
}

void Http_teardown_stopped(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27752,
        .callback = OnRequest
    });

    test_assert(srv != NULL);

    test_int(ecs_http_server_start(srv), 0);
    ecs_http_server_stop(srv);
    
    ecs_http_server_fini(srv);
}

void Http_stop_start(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27753,
        .callback = OnRequest
    });

    test_assert(srv != NULL);

    test_int(ecs_http_server_start(srv), 0);
    ecs_http_server_stop(srv);
    test_int(ecs_http_server_start(srv), 0);
    
    ecs_http_server_fini(srv);
}

static bool OnRequestHeadersBody(
    const ecs_http_request_t *request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    int32_t *header_count = ctx;
    test_int(request->method, EcsHttpPost);
    test_str(request->path, "hello world");
    test_str(ecs_http_get_param(request, "a"), "one two");
    test_str(ecs_http_get_param(request, "b"), "three four");
    test_str(request->body, "abc\r\nxyz");
    test_int(request->header_count, *header_count);
    test_str(request->headers[0].key, "X-Header");
    test_str(request->headers[0].value, "value");
    ecs_strbuf_appendstr(&reply->body, request->body);
    return true;
}

static void Http_headers_body_request(int32_t count) {
    ecs_set_os_api_impl();
    int32_t expected_count = count + 1;
    if (expected_count > ECS_HTTP_HEADER_COUNT_MAX) {
        expected_count = ECS_HTTP_HEADER_COUNT_MAX;
    }
    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .callback = OnRequestHeadersBody,
        .ctx = &expected_count
    });
    test_assert(srv != NULL);
    ecs_strbuf_t req = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&req,
        "POST /hello+world?a=one%20two&b=three+four HTTP/1.1\r\n");
    for (int32_t i = 0; i < count; i ++) {
        ecs_strbuf_appendstr(&req, "X-Header: value\r\n");
    }
    ecs_strbuf_appendstr(&req, "Content-Length:8\r\n\r\nabc\r\nxyz");
    char *text = ecs_strbuf_get(&req);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(ecs_http_server_http_request(srv, text, 0, &reply), 0);
    test_int(reply.code, 200);
    char *body = ecs_strbuf_get(&reply.body);
    test_str(body, "abc\r\nxyz");
    ecs_os_free(body);
    ecs_os_free(text);
    ecs_http_server_fini(srv);
}

void Http_headers_and_body(void) {
    Http_headers_body_request(1);
}

void Http_headers_max_with_body(void) {
    Http_headers_body_request(ECS_HTTP_HEADER_COUNT_MAX + 1);
}

void Http_empty_target_encoded_path(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27754,
        .callback = OnRequestEcho
    });

    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_http_request(srv,
        "GET  %41%41%41\r\nHost: x\r\n\r\n", 0, &reply));
    test_int(reply.code, 400);

    ecs_http_server_fini(srv);
}

#ifndef _WIN32
static void* Http_stop_thread(void *arg) {
    ecs_http_server_stop((ecs_http_server_t*)arg);
    return NULL;
}

void Http_stop_double_close(void) {
    ecs_set_os_api_impl();

    int probe = open("/dev/null", O_RDONLY);
    test_assert(probe >= 0);
    close(probe);
    int base = probe;

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27791,
        .callback = OnRequest
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    ecs_os_sleep(0, 200 * 1000 * 1000);
    probe = -1;
    {
        int fd;
        for (fd = base; fd < base + 16; fd ++) {
            struct stat st;
            if (!fstat(fd, &st) && S_ISSOCK(st.st_mode)) {
                probe = fd;
                break;
            }
        }
    }
    test_assert(probe != -1);

    ecs_os_thread_t stopper = ecs_os_thread_new(Http_stop_thread, srv);
    test_assert(stopper != 0);

    while (fcntl(probe, F_GETFD) != -1) { }

    int reused[8];
    int i;
    for (i = 0; i < 8; i ++) {
        reused[i] = open("/dev/null", O_RDONLY);
        test_assert(reused[i] >= 0);
    }

    ecs_os_thread_join(stopper);

    for (i = 0; i < 8; i ++) {
        test_assert(fcntl(reused[i], F_GETFD) != -1);
        close(reused[i]);
    }

    ecs_http_server_fini(srv);
}
#else
void Http_stop_double_close(void) { }
#endif

#ifndef _WIN32
void Http_request_headers_then_body(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27792,
        .callback = OnRequestBody
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);
    ecs_os_sleep(0, 200 * 1000 * 1000);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27792);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);

    const char *hdr = "PUT /body HTTP/1.1\r\nContent-Length: 8\r\n\r\n";
    test_int(send(sock, hdr, strlen(hdr), 0), (int)strlen(hdr));
    ecs_os_sleep(0, 50 * 1000 * 1000);
    test_int(send(sock, "abcdefgh", 8, 0), 8);

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.01);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nabcdefgh") != NULL);

    ecs_http_server_fini(srv);
}

void Http_request_body_in_chunks(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27793,
        .callback = OnRequestBody
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);
    ecs_os_sleep(0, 200 * 1000 * 1000);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27793);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);

    const char *hdr = "PUT /body HTTP/1.1\r\nContent-Length: 8\r\n\r\n";
    test_int(send(sock, hdr, strlen(hdr), 0), (int)strlen(hdr));
    const char *body = "abcdefgh";
    for (int i = 0; i < 8; i ++) {
        ecs_os_sleep(0, 30 * 1000 * 1000);
        test_int(send(sock, body + i, 1, 0), 1);
    }

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.01);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nabcdefgh") != NULL);

    ecs_http_server_fini(srv);
}
#else
void Http_request_headers_then_body(void) { }

void Http_request_body_in_chunks(void) { }
#endif

static bool OnRequestNotHandled(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    return false;
}

static bool OnRequestTextPlain(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    ecs_strbuf_appendstr(&reply->body, "hello");
    reply->content_type = "text/plain";
    return true;
}

static bool OnRequestBadRequest(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    ecs_strbuf_appendstr(&reply->body, "{\"error\":\"bad\"}");
    reply->code = 400;
    reply->status = "Bad Request";
    return true;
}

void Http_request_not_handled(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27754,
        .callback = OnRequestNotHandled
    });

    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", "/foo", NULL, &reply));
    test_int(reply.code, 404);
    test_str(reply.status, "Resource not found");
    ecs_strbuf_reset(&reply.body);

    ecs_http_server_fini(srv);
}

void Http_cached_reply_content_type(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27754,
        .callback = OnRequestTextPlain,
        .cache_timeout = 1000
    });

    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET", "/foo", NULL, &reply));
        test_int(reply.code, 200);
        test_str(reply.content_type, "text/plain");
        char *str = ecs_strbuf_get(&reply.body);
        test_str(str, "hello");
        ecs_os_free(str);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET", "/foo", NULL, &reply));
        test_int(reply.code, 200);
        test_str(reply.content_type, "text/plain");
        char *str = ecs_strbuf_get(&reply.body);
        test_str(str, "hello");
        ecs_os_free(str);
    }

    ecs_http_server_fini(srv);
}

void Http_cached_reply_status(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27754,
        .callback = OnRequestBadRequest,
        .cache_timeout = 1000
    });

    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET", "/foo", NULL, &reply));
        test_int(reply.code, 400);
        test_str(reply.status, "Bad Request");
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET", "/foo", NULL, &reply));
        test_int(reply.code, 400);
        test_str(reply.status, "Bad Request");
        ecs_strbuf_reset(&reply.body);
    }

    ecs_http_server_fini(srv);
}

#ifndef _WIN32
void Http_request_after_delay(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27794,
        .callback = OnRequestBody
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);
    ecs_os_sleep(0, 200 * 1000 * 1000);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27794);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);

    ecs_os_sleep(0, 500 * 1000 * 1000);

    const char *req = "PUT /body HTTP/1.1\r\nContent-Length: 8\r\n\r\nabcdefgh";
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nabcdefgh") != NULL);

    ecs_http_server_fini(srv);
}

void Http_request_after_dequeues(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27795,
        .callback = OnRequestBody
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);
    ecs_os_sleep(0, 200 * 1000 * 1000);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27795);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);

    ecs_os_sleep(0, 50 * 1000 * 1000);
    for (int i = 0; i < 20; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)1.0);
    }

    const char *req = "PUT /body HTTP/1.1\r\nContent-Length: 8\r\n\r\nabcdefgh";
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)1.0);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nabcdefgh") != NULL);

    ecs_http_server_fini(srv);
}

void Http_idle_connection_does_not_block(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27796,
        .callback = OnRequestBody
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);
    ecs_os_sleep(0, 200 * 1000 * 1000);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27796);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int idle = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(idle >= 0);
    test_int(connect(idle, (struct sockaddr*)&addr, sizeof(addr)), 0);
    ecs_os_sleep(0, 50 * 1000 * 1000);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);
    const char *req = "PUT /body HTTP/1.1\r\nContent-Length: 3\r\n\r\nfoo";
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nfoo") != NULL);

    req = "PUT /body HTTP/1.1\r\nContent-Length: 3\r\n\r\nbar";
    test_int(send(idle, req, strlen(req), 0), (int)strlen(req));

    len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ssize_t n = recv(idle, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(idle);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nbar") != NULL);

    ecs_http_server_fini(srv);
}

void Http_recv_timeout(void) {
    ecs_set_os_api_impl();

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27797,
        .callback = OnRequestBody,
        .recv_timeout = 0.2
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);
    ecs_os_sleep(0, 200 * 1000 * 1000);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    struct timeval tv = { .tv_sec = 10 };
    test_int(setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)), 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27797);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    ecs_time_t t = {0};
    ecs_time_measure(&t);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);

    char buf[16];
    test_int(recv(sock, buf, sizeof(buf), 0), 0);
    test_assert(ecs_time_measure(&t) >= 0.2);
    close(sock);

    ecs_http_server_fini(srv);
}
#else
void Http_request_after_delay(void) { }

void Http_request_after_dequeues(void) { }

void Http_idle_connection_does_not_block(void) { }

void Http_recv_timeout(void) { }
#endif

static int32_t http_defer_polls = 0;
static int32_t http_defer_cancels = 0;
static int http_defer_result = 0;

static bool OnDeferPoll(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    http_defer_polls ++;
    if (http_defer_polls < 3) {
        ecs_strbuf_appendlit(&reply->body, "discarded");
        return false;
    }

    ecs_strbuf_appendstr(&reply->body, ctx);
    return true;
}

static bool OnDeferPollNever(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    http_defer_polls ++;
    return false;
}

static void OnDeferCancel(
    const ecs_http_request_t* request,
    void *ctx)
{
    http_defer_cancels ++;
}

static bool OnRequestDefer(
    const ecs_http_request_t* request,
    ecs_http_reply_t *reply,
    void *ctx)
{
    if (!strcmp(request->body, "now")) {
        ecs_strbuf_appendstr(&reply->body, request->body);
        return true;
    }

    http_defer_result = ecs_http_reply_defer(request,
        strcmp(request->body, "wait") ? OnDeferPoll : OnDeferPollNever,
        OnDeferCancel, ECS_CONST_CAST(char*, request->body));
    ecs_strbuf_appendlit(&reply->body, "sync");
    return true;
}

void Http_deferred_reply_not_on_connection(void) {
    ecs_set_os_api_impl();

    http_defer_result = 0;
    http_defer_cancels = 0;

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27809,
        .callback = OnRequestDefer
    });
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(ecs_http_server_request(srv, "PUT", "/body", "foo", &reply), 0);
    test_assert(http_defer_result != 0);
    char *body = ecs_strbuf_get(&reply.body);
    test_str(body, "sync");
    ecs_os_free(body);
    test_int(http_defer_cancels, 0);

    ecs_http_server_fini(srv);
}

#ifndef _WIN32
void Http_deferred_reply(void) {
    ecs_set_os_api_impl();

    http_defer_polls = 0;
    http_defer_cancels = 0;
    http_defer_result = -1;

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27810,
        .callback = OnRequestDefer
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27810);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int sock = -1;
    for (int c = 0; c < 500 && sock < 0; c ++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        test_assert(sock >= 0);
        if (connect(sock, (struct sockaddr*)&addr, sizeof(addr))) {
            close(sock);
            sock = -1;
            ecs_os_sleep(0, 10 * 1000 * 1000);
        }
    }
    test_assert(sock >= 0);
    const char *req = "PUT /body HTTP/1.1\r\nContent-Length: 4\r\n\r\ndone";
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    int32_t polls = http_defer_polls;
    for (int i = 0; i < 5; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
    }
    test_int(http_defer_polls, polls);

    test_int(http_defer_result, 0);
    test_int(http_defer_cancels, 0);
    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\ndone") != NULL);
    test_assert(strstr(buf, "sync") == NULL);
    test_assert(strstr(buf, "discarded") == NULL);

    ecs_http_server_fini(srv);
}

void Http_deferred_reply_does_not_block(void) {
    ecs_set_os_api_impl();

    http_defer_polls = 0;
    http_defer_cancels = 0;

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27811,
        .callback = OnRequestDefer
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27811);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int waiting = -1;
    for (int c = 0; c < 500 && waiting < 0; c ++) {
        waiting = socket(AF_INET, SOCK_STREAM, 0);
        test_assert(waiting >= 0);
        if (connect(waiting, (struct sockaddr*)&addr, sizeof(addr))) {
            close(waiting);
            waiting = -1;
            ecs_os_sleep(0, 10 * 1000 * 1000);
        }
    }
    test_assert(waiting >= 0);
    const char *req = "PUT /body HTTP/1.1\r\nContent-Length: 4\r\n\r\nwait";
    test_int(send(waiting, req, strlen(req), 0), (int)strlen(req));

    for (int i = 0; i < 300 && !http_defer_polls; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_assert(http_defer_polls != 0);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(sock >= 0);
    test_int(connect(sock, (struct sockaddr*)&addr, sizeof(addr)), 0);
    req = "PUT /body HTTP/1.1\r\nContent-Length: 3\r\n\r\nnow";
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    char buf[512];
    int32_t len = 0;
    for (int i = 0; i < 300; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ssize_t n = recv(sock, buf + len, sizeof(buf) - 1 - len, MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            break;
        }
        if (n > 0) {
            len += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    buf[len] = '\0';
    close(sock);

    test_assert(strstr(buf, "HTTP/1.1 200 OK\r\n") == buf);
    test_assert(strstr(buf, "\r\n\r\nnow") != NULL);

    test_assert(recv(waiting, buf, sizeof(buf), MSG_DONTWAIT) < 0);
    test_int(http_defer_cancels, 0);

    ecs_http_server_fini(srv);
    test_int(http_defer_cancels, 1);
    close(waiting);
}

void Http_deferred_reply_cancel_on_close(void) {
    ecs_set_os_api_impl();

    http_defer_polls = 0;
    http_defer_cancels = 0;

    ecs_http_server_t *srv = ecs_http_server_init(&(ecs_http_server_desc_t){
        .port = 27812,
        .callback = OnRequestDefer
    });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27812);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int sock = -1;
    for (int c = 0; c < 500 && sock < 0; c ++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        test_assert(sock >= 0);
        if (connect(sock, (struct sockaddr*)&addr, sizeof(addr))) {
            close(sock);
            sock = -1;
            ecs_os_sleep(0, 10 * 1000 * 1000);
        }
    }
    test_assert(sock >= 0);
    const char *req = "PUT /body HTTP/1.1\r\nContent-Length: 4\r\n\r\nwait";
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    for (int i = 0; i < 300 && !http_defer_polls; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_assert(http_defer_polls != 0);
    test_int(http_defer_cancels, 0);

    close(sock);

    for (int i = 0; i < 300 && !http_defer_cancels; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_int(http_defer_cancels, 1);

    int32_t polls = http_defer_polls;
    for (int i = 0; i < 5; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
    }
    test_int(http_defer_polls, polls);

    ecs_http_server_fini(srv);
    test_int(http_defer_cancels, 1);
}
#else
void Http_deferred_reply(void) { }

void Http_deferred_reply_does_not_block(void) { }

void Http_deferred_reply_cancel_on_close(void) { }
#endif
