#include <addons.h>
#ifndef _WIN32
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#endif

void Rest_teardown(void) {
    ecs_world_t *world = ecs_init();

    ecs_singleton_set(world, EcsRest, {27760});

    ecs_fini(world);

    test_assert(true); // Ensure teardown was successful
}

void Rest_get(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/entity/flecs/core?label=true", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
            "{\"parent\":\"flecs\", \"name\":\"core\", \"tags\":[\"flecs.core.Module\"]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_get_cached(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, 
        &(ecs_http_server_desc_t){
            .cache_timeout = 1.0
        });
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/entity/flecs/core", NULL, &reply));
        test_int(reply.code, 200);
        
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str,
            "{\"parent\":\"flecs\", \"name\":\"core\", \"tags\":[\"flecs.core.Module\"]}");
        ecs_os_free(reply_str);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/entity/flecs/core", NULL, &reply));
        test_int(reply.code, 200);
        
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str,
            "{\"parent\":\"flecs\", \"name\":\"core\", \"tags\":[\"flecs.core.Module\"]}");
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_get_cached_invalid(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, 
        &(ecs_http_server_desc_t){
            .cache_timeout = 1.0
        });
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/entity/flecs/core/Wor", NULL, &reply));
        test_int(reply.code, 404);
        
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str,
            "{\"error\":\"entity \'flecs/core/Wor\' not found\"}");
        ecs_os_free(reply_str);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/entity/flecs/core/Wor", NULL, &reply));
        test_int(reply.code, 404);
        
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str,
            "{\"error\":\"entity \'flecs/core/Wor\' not found\"}");
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_try_query(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/query?expr=Foo", NULL, &reply));
        test_int(reply.code, 400); // No try, should error
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/query?expr=Foo&try=true", NULL, &reply));
        test_int(reply.code, 200); // With try, should not error
        ecs_strbuf_reset(&reply.body);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Position", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"results\":[{\"name\":\"e\", \"fields\":{\"values\":[0]}}]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_named_query(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_COMPONENT(world, Position);

    ecs_query(world, {
        .entity = ecs_entity(world, { .name = "position_query" }),
        .terms = {
            { .id = ecs_id(Position) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?name=position_query", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"results\":[{\"name\":\"e\", \"fields\":{\"values\":[0]}}]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_call(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run(world, NULL,
        "fn add(arg_1: i32, arg_2: i32) -> i32 { arg_1 + arg_2 }",
        NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/call/add?arg_1=10&arg_2=20", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "30");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_string(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run(world, NULL,
        "fn echo(value: string) -> string { value }", NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/call/echo?value=hello%20world", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "\"hello world\"");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_missing_argument(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run(world, NULL,
        "fn add(arg_1: i32, arg_2: i32) -> i32 { arg_1 + arg_2 }",
        NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/call/add?arg_1=10", NULL, &reply));
    test_int(reply.code, 400);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"missing argument 'arg_2'\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_not_found(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/call/missing", NULL, &reply));
    test_int(reply.code, 404);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"entity 'missing' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_entity_not_found_w_dot_sep(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "foo" });
    ecs_entity(world, { .name = "bar", .parent = parent });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/entity/foo.bar", NULL, &reply));
    test_int(reply.code, 404);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"entity 'foo.bar' not found, "
        "did you mean '/entity/foo/bar'?\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_tables(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/tables", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_components(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/components", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_type_info_non_existing_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/type_info/transform/DoesNotExist", NULL, &reply));
    test_int(reply.code, 404);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"error\":\"entity 'transform/DoesNotExist' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_type_info_not_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "NotAComponent" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/type_info/NotAComponent", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "0");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_type_info_component_without_reflection(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_component(world, {
        .entity = ecs_entity(world, { .name = "NoReflection" }),
        .type = {
            .size = ECS_SIZEOF(ecs_i32_t),
            .alignment = ECS_ALIGNOF(ecs_i32_t)
        }
    });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/type_info/NoReflection", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "0");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_type_info_component_with_reflection(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t transform = ecs_entity(world, { .name = "transform" });
    test_assert(transform != 0);

    ecs_entity_t position_component = ecs_struct(world, {
        .entity = ecs_entity(world, {
            .name = "PositionComponent",
            .parent = transform
        }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    test_assert(position_component != 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/type_info/transform/PositionComponent", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"x\":[\"float\"], \"y\":[\"float\"]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_commands(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str, "{\"frame\":0}");
        ecs_os_free(reply_str);
    }

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_frame_begin(world, 0);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e1, Position, {10, 20});
    ecs_set(stage_1, e2, Position, {20, 30});
    ecs_merge(stage_1);
    ecs_frame_end(world);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_commands_2_syncs(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str, "{\"frame\":0}");
        ecs_os_free(reply_str);
    }

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_frame_begin(world, 0);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e1, Position, {10, 20});
    ecs_merge(stage_1);
    ecs_world_t *stage_2 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_2, e2, Position, {20, 30});
    ecs_merge(stage_2);
    ecs_frame_end(world);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_commands_no_frames(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 404);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_commands_no_commands(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str, "{\"frame\":0}");
        ecs_os_free(reply_str);
    }

    ecs_frame_begin(world, 0);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_merge(stage_1);
    ecs_frame_end(world);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_commands_garbage_collect(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str, "{\"frame\":0}");
        ecs_os_free(reply_str);
    }

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_frame_begin(world, 0);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e1, Position, {10, 20});
    ecs_set(stage_1, e2, Position, {20, 30});
    ecs_merge(stage_1);
    ecs_frame_end(world);

    /* Retained for a minute at 60 FPS */
    for (int i = 0; i < 60 * 60; i ++) {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);

        ecs_progress(world, 0.016);
    }

    /* New request hits garbage collection */
    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_str(reply_str, "{\"frame\":3601}");
        ecs_os_free(reply_str);
    }

    /* Garbage collected */
    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 404);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    /* Garbage collected */
    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/frame/3601", NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_error(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main.flecs", .sep = "/" }),
        .code = ""
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_log_set_level(-4);
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/script/main.flecs?code=struct%20Position%20%7B%0A%20%20x%20%3A%0A%7D",
            NULL, &reply));
        test_int(reply.code, 400);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_error_new_script_deferred(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_log_set_level(-4);
        ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/script/main.flecs?code=foo%2B%7B",
            NULL, &reply));
        ecs_merge(stage_1);
        test_int(reply.code, 400);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_update(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main.flecs", .sep = "/" }),
        .code = ""
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/script/main.flecs?code=e%20%7B%7D",
            NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_str(reply_str, "{}");
        test_assert(ecs_lookup(world, "e") != 0);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_update_w_body(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main.flecs", .sep = "/" }),
        .code = ""
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/script/main.flecs", "e {}", &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_str(reply_str, "{}");
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_import_rest_after_mini(void) {
    ecs_world_t *world = ecs_mini();

    ECS_IMPORT(world, FlecsRest);

    test_assert(ecs_id(EcsRest) != 0);

    ecs_fini(world);
}

static void Move(ecs_iter_t *it) { }

void Rest_get_pipeline_stats_after_delete_system(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_SYSTEM(world, Move, EcsOnUpdate, Position, Velocity);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_progress(world, 1.0);

    ecs_delete(world, ecs_id(Move));

    ecs_progress(world, 1.0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/stats/pipeline?name=all&period=1m", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_world_summary_before_monitor_sys_run(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/entity/flecs/core/World?values=NULL, true", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_escape_backslash(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo/bar" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/entity/foo%5C%2Fbar", NULL, &reply));
    test_int(reply.code, 200);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"name\":\"foo/bar\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_entity_name_w_spaces(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo bar" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/entity/foo+bar", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"name\":\"foo bar\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_w_spaces(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {1, 2});

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Position,+Velocity", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"results\":[{\"name\":\"e\", \"fields\":{\"values\":[0, 0]}}]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_small_buffer_plus_one(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main.flecs", .sep = "/" }),
        .code = ""
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    const char *payload = 
        "e0_0 { }; e0_1 { }; e0_2 { }; e0_3 { }; e0_4 { }; e0_5 { }; e0_6 { }; e0_7 { }; e0_8 { }; e0_9 { };\n"
        "e1_0 { }; e1_1 { }; e1_2 { }; e1_3 { }; e1_4 { }; e1_5 { }; e1_6 { }; e1_7 { }; e1_8 { }; e1_9 { };\n"
        "e2_0 { }; e2_1 { }; e2_2 { }; e2_3 { }; e2_4 { }; e2_5 { }; e2_6 { }; e2_7 { }; e2_8 { }; e2_9 { };\n"
        "e3_0 { }; e3_1 { }; e3_2 { }; e3_3 { }; e3_4 { }; e3_5 { }; e3_6 { }; e3_7 { }; e3_8 { }; e3_9 { };\n"
        "e4_0 { }; e4_1 { }; e4_2 { }; e4_3 { }; e4_4 { }; e4_5 { }; e4_6 { }; e4_7 { }; e4_8 { }; e4_9 { };\n"
        "e5_0 { }; e5_1 { }; e5_2 { }; e5_3 { }; e5_4 { }; e5_5 { }; e5_6 { }; e5_7 { }; e5_8 { }; e5_9 { };\n"
        "e6_0 { }; e6_1 { }; e6_2 { }; e6_3 { }; e6_4 { }; e6_5 { }; e6_6 { }; e6_7 { }; e6_8 { }; e6_9 { };\n"
        "e7_0 { }; e7_1 { }; e7_2 { }; e7_3 { }; e7_4 { }; e7_5 { }; e7_6 { }; e7_7 { }; e7_8 { }; e7_9 { };\n"
        "e8_0 { }; e8_1 { }; e8_2 { }; e8_3 { }; e8_4 { }; e8_5 { }; e8_6 { }; e8_7 { }; e8_8 { }; e8_9 { };\n"
        "e9_0 { }; e9_1 { }; e9_2 { }; e9_3 { }; e9_4 {}; e9_5 {}; e9_6 {};\n";

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_log_set_level(-4);
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/script/main.flecs",
            payload, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_str(reply_str, "{}");
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_ending_in_pct(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo/bar" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/entity/foo%", NULL, &reply));
    test_int(reply.code, 404);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"entity 'foo%' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_ending_in_2_pct(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo/bar" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/entity/foo%%", NULL, &reply));
    test_int(reply.code, 404);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"entity 'foo' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_ending_in_pct_single_digit(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo/bar" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/entity/foo%9", NULL, &reply));
    test_int(reply.code, 404);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"entity 'foo`' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_ending_in_pct_invalid_code(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo/bar" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/entity/foo%--", NULL, &reply));
    test_int(reply.code, 404);
    
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str, "{\"error\":\"entity 'foo' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_has_build_info(void) {
    ecs_world_t *world = ecs_mini();

    ECS_IMPORT(world, FlecsRest);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t build_info = ecs_lookup(world, "flecs.core.BuildInfo");
    test_assert(build_info != 0);
    test_assert(ecs_has_id(world, EcsWorld, build_info));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_default(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/world", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    test_int(0, ecs_world_to_json_buf(world, &buf, NULL));
    char *expect = ecs_strbuf_get(&buf);
    test_str(reply_str, expect);
    ecs_os_free(expect);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_builtin(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/world?builtin=true", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);

    ecs_world_to_json_desc_t desc = { .serialize_builtin = true };
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    test_int(0, ecs_world_to_json_buf(world, &buf, &desc));
    char *expect = ecs_strbuf_get(&buf);
    test_str(reply_str, expect);
    ecs_os_free(expect);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_modules(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/world?modules=true", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);

    ecs_world_to_json_desc_t desc = { .serialize_modules = true };
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    test_int(0, ecs_world_to_json_buf(world, &buf, &desc));
    char *expect = ecs_strbuf_get(&buf);
    test_str(reply_str, expect);
    ecs_os_free(expect);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_builtin_and_modules(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/world?builtin=true&modules=true", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);

    ecs_world_to_json_desc_t desc = {
        .serialize_builtin = true,
        .serialize_modules = true
    };
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    test_int(0, ecs_world_to_json_buf(world, &buf, &desc));
    char *expect = ecs_strbuf_get(&buf);
    test_str(reply_str, expect);
    ecs_os_free(expect);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_explicit_false(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/world?builtin=false&modules=false", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    test_int(0, ecs_world_to_json_buf(world, &buf, NULL));
    char *expect = ecs_strbuf_get(&buf);
    test_str(reply_str, expect);
    ecs_os_free(expect);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_update_new_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/script/main.flecs?code=e%20%7B%7D",
            NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_str(reply_str, "{}");
        test_assert(ecs_lookup(world, "e") != 0);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_error_restores_log(void) {
    ecs_world_t *world = ecs_init();
    ecs_query_t *q = ecs_query(world, {
        .entity = ecs_entity(world, {.name = "Q"}),
        .expr = "(ChildOf, $parent)"
    });
    test_assert(q != NULL);
    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);
    ecs_os_api_log_t prev_log = ecs_os_api.log_;

    for (int nested = 0; nested < 2; nested ++) {
        if (nested) {
            ecs_log_start_capture(true);
        }
        ecs_os_api_log_t active_log = ecs_os_api.log_;
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_http_server_request(srv, "GET",
            "/query?name=Q&vars=parent:&try=true", NULL, &reply);
        test_int(reply.code, 400);
        test_assert(ecs_os_api.log_ == active_log);
        char *body = ecs_strbuf_get(&reply.body);
        test_assert(body != NULL);
        test_assert(strstr(body, "error") != NULL);
        ecs_os_free(body);
        ecs_strbuf_reset(&reply.headers);

        if (nested) {
            ecs_err("outer capture survived");
            char *err = ecs_log_stop_capture();
            test_str(err, "outer capture survived");
            ecs_os_free(err);
        }
        test_assert(ecs_os_api.log_ == prev_log);
    }

    ecs_rest_server_fini(srv);
    ecs_query_fini(q);
    ecs_fini(world);
}

void Rest_call_zero_arguments(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run(world, NULL,
        "fn answer() -> i32 { 42 }", NULL), 0);
    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(ecs_http_server_request(srv, "GET", "/call/answer", NULL, &reply), 0);
    test_int(reply.code, 200);
    char *body = ecs_strbuf_get(&reply.body);
    test_str(body, "42");
    ecs_os_free(body);
    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_invalid_argument_after_string(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run(world, NULL,
        "fn echo(value: string, count: i32) -> string { value }", NULL), 0);
    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(ecs_http_server_request(srv, "GET",
        "/call/echo?value=hello&count=invalid", NULL, &reply), -1);
    test_int(reply.code, 400);
    char *body = ecs_strbuf_get(&reply.body);
    test_str(body, "{\"error\":\"invalid value for argument 'count'\"}");
    ecs_os_free(body);
    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_argument_expression(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run(world, NULL,
        "fn square(value: i32) -> i32 { value * value }", NULL), 0);
    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(ecs_http_server_request(srv, "GET",
        "/call/square?value=3%2B4", NULL, &reply), 0);
    test_int(reply.code, 200);
    char *body = ecs_strbuf_get(&reply.body);
    test_str(body, "49");
    ecs_os_free(body);
    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

static void Rest_return_type_ctor_illegal_func(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
}

void Rest_call_return_type_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    ecs_entity_t f = ecs_function_init(world, &(ecs_function_desc_t){
        .name = "g",
        .return_type = t,
        .callback = Rest_return_type_ctor_illegal_func
    });
    test_assert(f != 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/call/g", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_app_enable_rest(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_app_run(world, &(ecs_app_desc_t){
        .enable_rest = true,
        .port = 27761,
        .frames = 1
    }), 0);

    const EcsRest *rest = ecs_get(world, EcsWorld, EcsRest);
    test_assert(rest != NULL);
    test_uint(rest->port, 27761);
    test_assert(rest->impl != NULL);
    test_assert(rest->impl->srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(ecs_http_server_request(rest->impl->srv, "GET",
        "/entity/flecs/core", NULL, &reply), 0);
    test_int(reply.code, 200);
    char *body = ecs_strbuf_get(&reply.body);
    test_assert(body != NULL);
    ecs_os_free(body);

    ecs_fini(world);
}

void Rest_readonly(void) {
    ecs_world_t *world = ecs_init();

    ecs_singleton_set(world, EcsRest, { .port = 27762, .readonly = true });

    const EcsRest *rest = ecs_singleton_get(world, EcsRest);
    test_assert(rest != NULL);
    test_assert(rest->impl != NULL);
    test_bool(rest->impl->readonly, true);
    ecs_http_server_t *srv = rest->impl->srv;
    test_assert(srv != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "GET",
            "/entity/foo", NULL, &reply), 0);
        test_int(reply.code, 200);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "PUT",
            "/entity/bar", NULL, &reply), -1);
        test_int(reply.code, 403);
        ecs_os_free(ecs_strbuf_get(&reply.body));
        test_assert(ecs_lookup(world, "bar") == 0);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "DELETE",
            "/entity/foo", NULL, &reply), -1);
        test_int(reply.code, 403);
        ecs_os_free(ecs_strbuf_get(&reply.body));
        test_assert(ecs_is_alive(world, e));
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "PUT",
            "/script/my_script.flecs", "bar {}", &reply), -1);
        test_int(reply.code, 403);
        ecs_os_free(ecs_strbuf_get(&reply.body));
        test_assert(ecs_lookup(world, "my_script.flecs") == 0);
        test_assert(ecs_lookup(world, "bar") == 0);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "GET",
            "/call/flecs/script/math/sqr?v=7", NULL, &reply), -1);
        test_int(reply.code, 403);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    ecs_fini(world);
}

void Rest_command_new_session(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    test_assert(ecs_is_alive(world, (ecs_entity_t)session));
    test_assert(ecs_has(world, (ecs_entity_t)session, EcsCommandSession));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "parent.child" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "ls parent", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{\"type\":\"flecs.script.typecache.vector<entity>\", "
        "\"result\":[\"parent.child\"], \"more\":false}], \"errors\":[]}");
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "pwd", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{\"type\":\"flecs.meta.entity\", "
        "\"result\":\"#0\"}], \"errors\":[]}");
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "rm parent.child",
        &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{}], \"errors\":[]}");
    ecs_os_free(reply_str);
    test_assert(ecs_lookup(world, "parent.child") == 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path, "foo", &reply));
    test_int(reply.code, 400);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{}], \"errors\":[\"unknown command 'foo'\"]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run_offset_limit(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "parent.a" });
    ecs_entity(world, { .name = "parent.b" });
    ecs_entity(world, { .name = "parent.c" });
    ecs_entity(world, { .name = "parent.d" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu?offset=1&limit=2",
        session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "ls parent", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{"
        "\"type\":\"flecs.script.typecache.vector<entity>\", "
        "\"result\":[\"parent.b\", \"parent.c\"], \"more\":true}], "
        "\"errors\":[]}");
    ecs_os_free(reply_str);

    ecs_os_snprintf(path, 128, "/shell/session/%llu?offset=2&limit=2",
        session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "ls parent", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{"
        "\"type\":\"flecs.script.typecache.vector<entity>\", "
        "\"result\":[\"parent.c\", \"parent.d\"], \"more\":false}], "
        "\"errors\":[]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run_string_lines(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    test_int(ecs_script_run(world, NULL,
        "struct A(x: f32)\n"
        "struct B(a: A)\n"
        "struct C(b: B)\n", NULL), 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu?offset=1&limit=1",
        session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "schema C", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{\"type\":\"flecs.meta.string\", "
        "\"result\":\"struct B(a: A)\\n\", \"more\":true}], \"errors\":[]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_history(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    const char *cmds[] = { "pwd", "ls", "tree" };
    int i;
    for (i = 0; i < 3; i ++) {
        reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT", path, cmds[i], &reply));
        ecs_strbuf_reset(&reply.body);
    }

    ecs_os_snprintf(path, 128, "/shell/session/%llu/history", session);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"history\":[\"pwd\", \"ls\", \"tree\"], \"more\":false}");
    ecs_os_free(reply_str);

    ecs_os_snprintf(path, 128, "/shell/session/%llu/history?limit=2",
        session);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"history\":[\"pwd\", \"ls\"], \"more\":true}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_history_results(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    const char *cmds[] = { "pwd", "unknown" };
    int i;
    for (i = 0; i < 2; i ++) {
        reply = ECS_HTTP_REPLY_INIT;
        ecs_http_server_request(srv, "PUT", path, cmds[i], &reply);
        ecs_strbuf_reset(&reply.body);
    }

    ecs_os_snprintf(path, 128,
        "/shell/session/%llu/history?results=true", session);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"history\":[\"pwd\", \"unknown\"], \"results\":["
        "{\"scope\":\"#0\", \"type\":\"flecs.meta.entity\", "
        "\"result\":\"#0\", \"errors\":[]}, "
        "{\"scope\":\"#0\", \"errors\":[\"unknown command 'unknown'\"]}], "
        "\"more\":false}");
    ecs_os_free(reply_str);

    ecs_os_snprintf(path, 128,
        "/shell/session/%llu/history?results=true&offset=1&limit=1",
        session);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"history\":[\"unknown\"], \"results\":["
        "{\"scope\":\"#0\", \"errors\":[\"unknown command 'unknown'\"]}], "
        "\"more\":false}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_delete_session(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "DELETE", path, NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);
    test_assert(!ecs_is_alive(world, (ecs_entity_t)session));

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path, "pwd", &reply));
    test_int(reply.code, 404);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid command session\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_invalid_session(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t e = ecs_new(world);
    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%u", (uint32_t)e);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path, "pwd", &reply));
    test_int(reply.code, 404);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid command session\"}");
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/shell/session/foo/history", NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

#define REST_FS_MAX (16)

typedef struct Rest_fs_file_t {
    char path[128];
    char *data;
    size_t size;
    size_t pos;
    bool used;
} Rest_fs_file_t;

typedef struct Rest_fs_dir_t {
    char path[128];
    bool used;
} Rest_fs_dir_t;

static Rest_fs_file_t Rest_fs_files[REST_FS_MAX];
static Rest_fs_dir_t Rest_fs_dirs[REST_FS_MAX];

static Rest_fs_file_t* Rest_fs_file_find(const char *path) {
    int32_t i;
    for (i = 0; i < REST_FS_MAX; i ++) {
        if (Rest_fs_files[i].used && !strcmp(Rest_fs_files[i].path, path)) {
            return &Rest_fs_files[i];
        }
    }
    return NULL;
}

static Rest_fs_dir_t* Rest_fs_dir_find(const char *path, size_t len) {
    int32_t i;
    for (i = 0; i < REST_FS_MAX; i ++) {
        if (Rest_fs_dirs[i].used && strlen(Rest_fs_dirs[i].path) == len &&
            !strncmp(Rest_fs_dirs[i].path, path, len))
        {
            return &Rest_fs_dirs[i];
        }
    }
    return NULL;
}

static bool Rest_fs_parent_exists(const char *path) {
    const char *sep = strrchr(path, '/');
    return !sep || Rest_fs_dir_find(path, (size_t)(sep - path)) != NULL;
}

static FILE* Rest_fs_fopen(const char *path, const char *mode) {
    Rest_fs_file_t *f = Rest_fs_file_find(path);
    if (!strchr(mode, 'w')) {
        if (f) {
            f->pos = 0;
        }
        return (FILE*)f;
    }

    if (!Rest_fs_parent_exists(path)) {
        return NULL;
    }

    if (!f) {
        int32_t i;
        for (i = 0; i < REST_FS_MAX; i ++) {
            if (!Rest_fs_files[i].used) {
                f = &Rest_fs_files[i];
                break;
            }
        }

        test_assert(f != NULL);
        test_assert(strlen(path) < sizeof(f->path));
        strcpy(f->path, path);
        f->used = true;
    }

    free(f->data);
    f->data = NULL;
    f->size = 0;
    f->pos = 0;
    return (FILE*)f;
}

static size_t Rest_fs_fread(void *ptr, size_t size, size_t count, FILE *file) {
    Rest_fs_file_t *f = (Rest_fs_file_t*)file;
    size_t requested = size * count;
    if (requested > (f->size - f->pos)) {
        requested = f->size - f->pos;
    }

    if (requested) {
        memcpy(ptr, &f->data[f->pos], requested);
    }
    f->pos += requested;
    return size ? requested / size : 0;
}

static size_t Rest_fs_fwrite(
    const void *ptr,
    size_t size,
    size_t count,
    FILE *file)
{
    Rest_fs_file_t *f = (Rest_fs_file_t*)file;
    size_t len = size * count;
    if (!len) {
        return count;
    }
    f->data = realloc(f->data, f->pos + len);
    memcpy(&f->data[f->pos], ptr, len);
    f->pos += len;
    if (f->pos > f->size) {
        f->size = f->pos;
    }
    return count;
}

static void Rest_fs_fclose(FILE *file) {
    test_assert(file != NULL);
}

static int Rest_fs_mkdir(const char *path) {
    if (Rest_fs_dir_find(path, strlen(path))) {
        return 0;
    }

    if (!Rest_fs_parent_exists(path)) {
        return -1;
    }

    int32_t i;
    for (i = 0; i < REST_FS_MAX; i ++) {
        if (!Rest_fs_dirs[i].used) {
            test_assert(strlen(path) < sizeof(Rest_fs_dirs[i].path));
            strcpy(Rest_fs_dirs[i].path, path);
            Rest_fs_dirs[i].used = true;
            return 0;
        }
    }

    test_assert(false);
    return -1;
}

static int Rest_fs_rmdir(const char *path) {
    Rest_fs_dir_t *d = Rest_fs_dir_find(path, strlen(path));
    if (!d) {
        return -1;
    }

    size_t len = strlen(path);
    int32_t i;
    for (i = 0; i < REST_FS_MAX; i ++) {
        if (Rest_fs_files[i].used && !strncmp(Rest_fs_files[i].path, path, len) &&
            Rest_fs_files[i].path[len] == '/')
        {
            return -1;
        }
        if (Rest_fs_dirs[i].used && !strncmp(Rest_fs_dirs[i].path, path, len) &&
            Rest_fs_dirs[i].path[len] == '/')
        {
            return -1;
        }
    }

    d->used = false;
    return 0;
}

static int Rest_fs_remove(const char *path) {
    Rest_fs_file_t *f = Rest_fs_file_find(path);
    if (!f) {
        return -1;
    }

    free(f->data);
    memset(f, 0, sizeof(*f));
    return 0;
}

static int32_t Rest_fs_file_count(void) {
    int32_t i, count = 0;
    for (i = 0; i < REST_FS_MAX; i ++) {
        count += Rest_fs_files[i].used;
    }
    return count;
}

static int32_t Rest_fs_dir_count(void) {
    int32_t i, count = 0;
    for (i = 0; i < REST_FS_MAX; i ++) {
        count += Rest_fs_dirs[i].used;
    }
    return count;
}

void Rest_setup(void) {
    memset(Rest_fs_files, 0, sizeof(Rest_fs_files));
    memset(Rest_fs_dirs, 0, sizeof(Rest_fs_dirs));

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.fopen_ = Rest_fs_fopen;
    os_api.fread_ = Rest_fs_fread;
    os_api.fwrite_ = Rest_fs_fwrite;
    os_api.fclose_ = Rest_fs_fclose;
    os_api.mkdir_ = Rest_fs_mkdir;
    os_api.rmdir_ = Rest_fs_rmdir;
    os_api.remove_ = Rest_fs_remove;
    ecs_os_set_api(&os_api);
}


static void Rest_resource_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)argv;
    ecs_shell_resource_create(ctx->world,
        ecs_shell_get_session(ctx->world), "text/plain", "Hello", 5,
        result->ptr);
}

void Rest_shell_resource(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    ecs_shell_resource_t r = {0};
    test_int(0, ecs_shell_resource_create(world, (ecs_entity_t)session,
        "text/plain", "Hello World", 11, &r));
    test_str(r.name, "1");

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/%s",
        session, r.name);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    test_str(reply.content_type, "text/plain");
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "Hello World");
    ecs_os_free(reply_str);

    ecs_os_free(r.name);
    ecs_os_free(r.content_type);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_resource_binary(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    const unsigned char data[] = { 0x89, 'P', 'N', 'G', 0, 1, 2, 0, 0xff };
    test_int(0, ecs_shell_resource_create(world, (ecs_entity_t)session,
        "image/png", data, ECS_SIZEOF(data), NULL));

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/1", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    test_str(reply.content_type, "image/png");
    test_int(ecs_strbuf_written(&reply.body), ECS_SIZEOF(data));
    reply_str = ecs_strbuf_get(&reply.body);
    test_assert(!memcmp(reply_str, data, sizeof(data)));
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_resource_unknown(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    test_int(0, ecs_shell_resource_create(world, (ecs_entity_t)session,
        "text/plain", "Hello", 5, NULL));

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/2", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 404);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid resource\"}");
    ecs_os_free(reply_str);

    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/../%llu/1",
        session, session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_resource_other_session(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session_a = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session_a), 1);
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session_b = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session_b), 1);
    ecs_os_free(reply_str);

    test_int(0, ecs_shell_resource_create(world, (ecs_entity_t)session_a,
        "text/plain", "Hello", 5, NULL));

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/1", session_b);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/1", session_a);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "Hello");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_resource_deleted_session(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    test_int(0, ecs_shell_resource_create(world, (ecs_entity_t)session,
        "text/plain", "Hello", 5, NULL));

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "DELETE", path, NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    char file[128];
    ecs_os_snprintf(file, 128, ".flecs/shell/%llu/1", session);
    test_assert(ecs_os_fopen(file, "rb") == NULL);
    test_int(Rest_fs_file_count(), 0);
    test_int(Rest_fs_dir_count(), 2);

    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/1", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 404);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid command session\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_resource_command(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    ecs_entity_t commands = ecs_entity(world, { .name = "commands" });
    ecs_function(world, {
        .name = "capture",
        .parent = commands,
        .return_type = ecs_id(ecs_shell_resource_t),
        .callback = Rest_resource_callback
    });

    EcsScriptShell *shell = ecs_singleton_ensure(world, EcsScriptShell);
    ecs_vec_append_t(NULL, &shell->command_paths, ecs_entity_t)[0] = commands;
    ecs_singleton_modified(world, EcsScriptShell);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "capture", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":[{"
        "\"type\":\"flecs.script.shell.resource\", "
        "\"result\":{\"name\":\"1\", \"content_type\":\"text/plain\"}}], "
        "\"errors\":[]}");
    ecs_os_free(reply_str);

    ecs_os_snprintf(path, 128, "/shell/session/%llu/resource/1", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    test_str(reply.content_type, "text/plain");
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "Hello");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run_multiple(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "parent.child" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path,
        "cd parent; rm child; ls", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":["
        "{\"type\":\"flecs.meta.entity\", \"result\":\"parent\"}, "
        "{}, "
        "{\"type\":\"flecs.script.typecache.vector<entity>\", "
        "\"result\":[], \"more\":false}], \"errors\":[]}");
    ecs_os_free(reply_str);
    test_assert(ecs_lookup(world, "parent.child") == 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run_multiple_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "parent.child" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path,
        "pwd; foo; rm parent.child", &reply));
    test_int(reply.code, 400);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":["
        "{\"type\":\"flecs.meta.entity\", \"result\":\"#0\"}, {}], "
        "\"errors\":[\"unknown command 'foo'\"]}");
    ecs_os_free(reply_str);
    test_assert(ecs_lookup(world, "parent.child") != 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_run_multiple_offset_limit(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "foo.a" });
    ecs_entity(world, { .name = "foo.b" });
    ecs_entity(world, { .name = "bar.c" });
    ecs_entity(world, { .name = "bar.d" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu?limit=1", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path,
        "ls foo; ls bar", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"results\":["
        "{\"type\":\"flecs.script.typecache.vector<entity>\", "
        "\"result\":[\"foo.a\"], \"more\":true}, "
        "{\"type\":\"flecs.script.typecache.vector<entity>\", "
        "\"result\":[\"bar.c\"], \"more\":true}], \"errors\":[]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_root_shell_instructions(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", "/", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(strstr(reply_str, "PUT /shell/session\n") != NULL);
    test_assert(strstr(reply_str, "PUT /shell/session/<id>\n") != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_get_stats_wo_stats_import(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/stats/world", NULL, &reply));
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_http_reply_t reply_2 = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/stats/pipeline", NULL, &reply_2));
    test_int(reply_2.code, 400);
    ecs_strbuf_reset(&reply_2.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_get_pretty(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/entity/flecs/core?pretty=true", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\n"
        "  \"parent\": \"flecs\",\n"
        "  \"name\": \"core\",\n"
        "  \"tags\": [\n"
        "    \"flecs.core.Module\"\n"
        "  ]\n"
        "}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_pretty(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Foo);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Foo&pretty=true", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\n"
        "  \"results\": [\n"
        "    {\n"
        "      \"name\": \"e\",\n"
        "      \"fields\": {}\n"
        "    }\n"
        "  ]\n"
        "}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_world_pretty(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/world?pretty=true", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);

    char *compact = ecs_world_to_json(world, NULL);
    test_assert(compact != NULL);
    char *expect = ecs_json_pretty(compact);
    test_str(reply_str, expect);
    ecs_os_free(expect);
    ecs_os_free(compact);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_copy_illegal(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_COPY_ILLEGAL
    });

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=Position&value=%7B%22x%22%3A10%7D",
        NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"error\":\"values of type 'Position' cannot be copied\"}");
    ecs_os_free(reply_str);

    test_assert(!ecs_has(world, e, Position));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_copy_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_COPY_ILLEGAL | ECS_TYPE_HOOK_COPY_CTOR_ILLEGAL
    });

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=Position&value=%7B%22x%22%3A10%7D",
        NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"error\":\"values of type 'Position' cannot be copied\"}");
    ecs_os_free(reply_str);

    test_assert(ecs_has(world, e, Position));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main.flecs", .sep = "/" }),
        .code = "e {}"
    });
    test_assert(s != 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/main.flecs?component=flecs.script.Script&value=%7B%7D",
        NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"error\":\"values of type 'flecs.script.Script' cannot be copied\"}");
    ecs_os_free(reply_str);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->script != NULL);
    test_str(script->script->code, "e {}");

    test_int(0, ecs_script_update(world, s, 0, "f {}"));
    test_assert(ecs_lookup(world, "f") != 0);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=Position", NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"error\":\"values of type 'Position' cannot be constructed\"}");
    ecs_os_free(reply_str);

    test_assert(!ecs_has(world, e, Position));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_set_twice_releases_server(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, EcsRest, { .port = 27790 });

    const EcsRest *rest = ecs_get(world, e, EcsRest);
    test_assert(rest != NULL);
    ecs_rest_ctx_t *first = rest->impl;
    test_assert(first != NULL);
    test_int(first->rc, 1);

    first->rc ++;

    ecs_set(world, e, EcsRest, { .port = 27789 });

    rest = ecs_get(world, e, EcsRest);
    test_assert(rest != NULL);
    test_assert(rest->impl != NULL);
    test_assert(rest->impl != first);

    test_int(first->rc, 1);

    first->rc --;
    if (!first->rc) {
        ecs_rest_server_fini(first->srv);
    }

    ecs_fini(world);
}

void Rest_put_component_size_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/Position?component=flecs.core.Component"
        "&value=%7B%22size%22%3A4096%2C%22alignment%22%3A8%7D",
        NULL, &reply));
    ecs_log_set_level(-1);
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"error\":\"cannot change size of component 'Position' while in use\"}");
    ecs_os_free(reply_str);

    const EcsComponent *c = ecs_get(world, ecs_id(Position), EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(Position));
    test_int(c->alignment, ECS_ALIGNOF(Position));

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(Position));
    test_assert(ti != NULL);
    test_int(ti->size, ECS_SIZEOF(Position));

    ecs_set(world, e, Position, {30, 40});
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

static void Rest_add_tag_on_set(ecs_iter_t *it) {
    ecs_entity_t tag = *(ecs_entity_t*)it->ctx;
    ecs_world_t *stage = ecs_get_stage(ecs_get_world(it->world), 0);
    for (int i = 0; i < it->count; i ++) {
        ecs_add_id(stage, it->entities[i], tag);
    }
}

void Rest_request_commands_nested_sync(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Rest_add_tag_on_set,
        .ctx = &Tag
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);
        ecs_strbuf_reset(&reply.body);
    }

    ecs_entity_t e = ecs_new(world);

    ecs_frame_begin(world, 0);
    ecs_world_t *stage = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage, e, Position, {10, 20});
    ecs_merge(stage);
    ecs_frame_end(world);

    test_assert(ecs_has_id(world, e, Tag));

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/frame/0", NULL, &reply));
        test_int(reply.code, 200);

        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        test_assert(strstr(reply_str, "\"Set\"") != NULL);
        test_assert(strstr(reply_str, "\"Add\"") != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_save_file(void) {
    ecs_world_t *world = ecs_init();

    test_int(0, ecs_os_mkdir("scripts"));
    FILE *f = ecs_os_fopen("scripts/main.flecs", "w");
    test_assert(f != NULL);
    ecs_os_fwrite("Foo {}", 6, 1, f);
    ecs_os_fclose(f);

    ecs_entity_t s = ecs_script(world, { .filename = "scripts/main.flecs" });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/script/scripts/main.flecs?save_file=true", "Bar {}", &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{}");
    ecs_os_free(reply_str);

    test_assert(ecs_lookup(world, "Bar") != 0);

    Rest_fs_file_t *file = Rest_fs_file_find("scripts/main.flecs");
    test_assert(file != NULL);
    test_int(file->size, 6);
    test_assert(!memcmp(file->data, "Bar {}", 6));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_script_save_file_open_fails(void) {
    ecs_world_t *world = ecs_init();

    test_int(0, ecs_os_mkdir("scripts"));
    FILE *f = ecs_os_fopen("scripts/main.flecs", "w");
    test_assert(f != NULL);
    ecs_os_fwrite("Foo {}", 6, 1, f);
    ecs_os_fclose(f);

    ecs_entity_t s = ecs_script(world, { .filename = "scripts/main.flecs" });
    test_assert(s != 0);

    test_int(0, ecs_os_remove("scripts/main.flecs"));
    test_int(0, ecs_os_rmdir("scripts"));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/script/scripts/main.flecs?save_file=true&try=true", "Bar {}", &reply));
    test_int(reply.code, 500);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(strstr(reply_str, "\"error\"") != NULL);
    test_assert(strstr(reply_str, "scripts/main.flecs") != NULL);
    ecs_os_free(reply_str);

    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_get_world_stats_missing_period(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t period = ecs_entity(world, {
        .parent = ecs_id(FlecsStats), .name = "PeriodFoo" });
    test_assert(!ecs_has_pair(world, EcsWorld, ecs_id(EcsWorldStats), period));

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/stats/world?period=Foo", NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_invalid_offset_limit(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ecs_new_w(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .entity = ecs_entity(world, { .name = "foo_q" }),
        .expr = "Foo"
    });
    test_assert(q != NULL);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/query?expr=Foo&limit=-1", NULL, &reply));
        test_int(reply.code, 400);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_str(reply_str, "{\"error\":\"invalid offset/limit parameter\"}");
        ecs_os_free(reply_str);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/query?name=foo_q&offset=-1", NULL, &reply));
        test_int(reply.code, 400);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_str(reply_str, "{\"error\":\"invalid offset/limit parameter\"}");
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_error_escapes_json(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/entity/a%22%2C%22injected%22%3A%22x", NULL, &reply));
    test_int(reply.code, 404);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"error\":\"entity 'a\\\",\\\"injected\\\":\\\"x' not found\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_readonly_get_does_not_modify(void) {
    ecs_world_t *world = ecs_init();

    ecs_singleton_set(world, EcsRest, { .port = 27763, .readonly = true });

    const EcsRest *rest = ecs_singleton_get(world, EcsRest);
    test_assert(rest != NULL);
    test_assert(rest->impl != NULL);
    ecs_http_server_t *srv = rest->impl->srv;
    test_assert(srv != NULL);

    test_assert(ecs_lookup(world, "flecs.script.shell") == 0);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "GET",
            "/shell/session/1/history", NULL, &reply), -1);
        test_int(reply.code, 404);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    test_assert(ecs_lookup(world, "flecs.script.shell") == 0);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply), -1);
        test_int(reply.code, 403);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    ecs_fini(world);
}

void Rest_put_component_name_wo_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_remove_pair(world, e, ecs_id(EcsIdentifier), EcsName);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    char url[256];
    ecs_os_snprintf(url, 256, "/component/%%23%u?component="
        "(flecs.core.Identifier,flecs.core.Name)", (uint32_t)e);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", url, NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=(flecs.core.Identifier,flecs.core.Name)%2C%20!ChildOf(self%7Cup%2Cflecs)",
        NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_add_pair(world, e, EcsChildOf, ecs_new(world));
    ecs_set_name(world, e, "e");
    test_str(ecs_get_name(world, e), "e");

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_parent_wo_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/component/e?component=flecs.core.Parent", NULL, &reply));
    ecs_strbuf_reset(&reply.body);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", "/entity/e", NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=flecs.core.Parent", NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    test_assert(ecs_get_parent(world, e) == 0);
    test_str(ecs_get_name(world, e), "e");

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_history_offset_overflow(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "pwd", &reply));
    ecs_strbuf_reset(&reply.body);

    ecs_os_snprintf(path, 128,
        "/shell/session/%llu/history?results=true&offset=2147483647&limit=10",
        session);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", path, NULL, &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str,
        "{\"history\":[], \"results\":[], \"more\":false}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_component_endpoint_errors(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "foo" });
    ecs_entity(world, { .name = "bar", .parent = parent });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/component/foo/bar", NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"missing 'component' parameter\"}");
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/foo/bar", NULL, &reply));
    test_int(reply.code, 400);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"missing 'component' parameter\"}");
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/component/foo.bar?component=flecs.core.Identifier", NULL, &reply));
    test_int(reply.code, 404);
    reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"entity 'foo.bar' not found, "
        "did you mean '/component/foo/bar'?\"}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_script_sync_deleted_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t d = ecs_entity(world, { .name = "d" });
    test_assert(ecs_script_update(world, d, 0, "struct P(x: f32)") == 0);
    ecs_entity_t s = ecs_entity(world, { .name = "s" });
    test_assert(ecs_script_update(world, s, 0, "e { P: {1} }") == 0);
    test_assert(ecs_script_update(world, d, 0, "Q {}") == 0);
    test_assert(ecs_lookup(world, "P") == 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "script.sync s", &reply);
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);
    test_str(sc->code, "e { P: {1} }");

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_or_component_then_tag(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Position%20%7C%7C%20Foo", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_assert(strstr(reply_str, "\"name\":\"e\"") != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_input_state_removed(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "rm flecs.script.input.InputState flecs.script.input.InputState",
        &reply);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path, "input.click e", &reply);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_is_alive(world, e));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_and_from_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Foo);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/query?expr=Foo%2C%20and%20%7C%20Position", NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/query?expr=Foo%2C%20or%20%7C%20Position", NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_schema_type_wo_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Vec" }),
        .type = ecs_id(ecs_f32_t)
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path,
        "rm Vec flecs.meta.vector", &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path,
        "schema Vec", &reply));
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_enum_constant_w_string_value(void) {
    ecs_world_t *world = ecs_init();

    test_int(0, ecs_script_run(world, NULL,
        "enum Color(Red, Green)\n"
        "struct S(c: Color)\n"
        "e {}\n", NULL));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/entity/Color/Blue", NULL, &reply));
        test_int(reply.code, 200);
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_http_server_request(srv, "PUT",
            "/component/Color/Blue"
            "?component=(flecs.core.constant,flecs.meta.string)"
            "&value=%22Blue%22", NULL, &reply);
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=S&value=%7B%22c%22%3A%22Blue%22%7D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has_id(world, ecs_lookup(world, "e"),
        ecs_lookup(world, "S")));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_row_field_dont_fragment_inherit_wildcard(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "struct P(x: f32)\n"
        "P {\n"
        "  DontFragment\n"
        "  (OnInstantiate, Inherit)\n"
        "}\n"
        "Tgt {}\n"
        "e {\n"
        "  (P, Tgt): {4}\n"
        "}\n";
    test_int(0, ecs_script_run(world, NULL, code, NULL));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=(P,*)", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"results\":[{\"name\":\"e\", \"fields\":{\"ids\":[[\"P\",\"Tgt\"]], \"values\":[{\"x\":4}]}}]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_toggle_pair_without_component_record(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsCanToggle);
    ecs_entity(world, { .name = "Tgt" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/toggle/e?component=(Rel,Tgt)&enable=false", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_entity_t tgt = ecs_lookup(world, "Tgt");
    test_bool(false, ecs_is_enabled_id(world, e, ecs_pair(Rel, tgt)));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_get_pipeline_stats_deleted_system(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);
    ECS_COMPONENT(world, Position);

    ecs_system(world, {
        .entity = ecs_entity(world, { .name = "Move" }),
        .query.expr = "Position",
        .callback = Move,
        .phase = EcsOnUpdate
    });

    ecs_system(world, {
        .entity = ecs_entity(world, { .name = "Move2" }),
        .query.expr = "Position",
        .callback = Move,
        .phase = EcsOnUpdate
    });

    ecs_new_w(world, Position);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_progress(world, 1.0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "DELETE",
        "/entity/Move", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "DELETE",
        "/entity/Move2", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/stats/pipeline?name=flecs.pipeline.BuiltinPipeline", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_value_pair_transitive_relationship(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t tr = ecs_entity(world, { .name = "Tr" });
    ecs_add_id(world, tr, EcsTransitive);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "GET",
        "/query?expr=(Tr%2C%20%401234567)", NULL, &reply);
    test_assert(reply.code == 200 || reply.code == 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_member_term_without_struct_parent(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run(world, NULL,
        "e {}\n"
        "Mbr { flecs.meta.member: {type: flecs.meta.entity} }\n", NULL) == 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/query?expr=Mbr(%24x%2C%20e)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_member_term_without_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    typedef struct {
        ecs_entity_t tgt;
        float v;
    } RefC;

    ECS_COMPONENT(world, RefC);

    ecs_struct(world, {
        .entity = ecs_id(RefC),
        .members = {
            { "tgt", ecs_id(ecs_entity_t) },
            { "v", ecs_id(ecs_f32_t) }
        },
        .create_member_entities = true
    });

    ecs_entity_t t = ecs_entity(world, { .name = "t" });
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, RefC, {t, 1.5f});
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, RefC, {0, 0});

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/query?expr=RefC.tgt", NULL, &reply));
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_value_dtor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_DTOR_ILLEGAL
    });

    ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=Point&value={\"x\":1}", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_member_optional_any_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    typedef struct {
        ecs_entity_t tgt;
        float v;
    } RefC;

    ECS_COMPONENT(world, RefC);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(RefC),
        .members = {
            { "tgt", ecs_id(ecs_entity_t) },
            { "v", ecs_id(ecs_f32_t) }
        },
        .create_member_entities = true
    });

    ecs_entity_t t = ecs_entity(world, { .name = "t" });
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, RefC, {t, 1.5f});
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, RefC, {0, 0});
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_add(world, e3, Foo);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=%3F(RefC.tgt%2C%20_)", NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_childof_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=(ChildOf,e)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, e, EcsChildOf, e));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_isa_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=(IsA,e)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, e, EcsIsA, e));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_cached_wildcard_dont_fragment(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Frag);
    ecs_add_id(world, Frag, EcsDontFragment);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Foo);
    ecs_add(world, e1, Frag);

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add(world, e2, Bar);
    ecs_add(world, e2, Frag);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=*%2C%20%3FFoo(cascade)", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_assert(strstr(reply_str, "\"name\":\"e1\"") != NULL);
    test_assert(strstr(reply_str, "\"name\":\"e2\"") != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_opaque_collection_without_ensure_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_log_set_level(-4);
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=flecs.core.BuildInfo&value=%7B%22addons%22%3A%5B1%5D%7D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has_id(world, e, ecs_lookup(world, "flecs.core.BuildInfo")));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_value_copy_illegal_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = ecs_value_type(world, {
        .entity = ecs_entity(world, { .name = "V" })
    });
    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ "v", value }}
    });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_http_server_request(srv, "PUT",
            "/component/e?component=T&value="
            "%7B%22v%22%3A%7B%22flecs.script.Script%22%3A%7B%7D%7D%7D",
            NULL, &reply);
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=T&value="
            "%7B%22v%22%3A%7B%22flecs.script.Script%22%3A%7B%7D%7D%7D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has_id(world, e, t));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_name_poly_observer_without_observer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/component/e?component=(flecs.core.Poly,flecs.core.Observer)",
            NULL, &reply));
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/query?name=e", NULL, &reply));
        test_int(reply.code, 400);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_wildcard_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=(ChildOf,*)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, e, EcsChildOf, EcsWildcard));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_param_type_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    test_int(ecs_script_run(world, NULL,
        "fn f(p: Point) -> i32 { 0 }", NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/call/f?p={x:1}", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_get_component_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/component/e?component=%230", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_named_dont_fragment_invalid_vars(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_TAG(world, Frag);
    ecs_add_id(world, Frag, EcsDontFragment);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Frag);

    ecs_query_t *q = ecs_query(world, {
        .entity = ecs_entity(world, { .name = "Q" }),
        .expr = "Frag"
    });
    test_assert(q != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/query?name=Q", NULL, &reply));
        test_int(reply.code, 200);
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_log_set_level(-4);
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "GET",
            "/query?name=Q&vars=x:e", NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_get_copy_illegal_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t s = ecs_entity(world, { .name = "s" });
    test_assert(ecs_script_update(world, s, 0, "e {}") == 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "get s flecs.script.Script", &reply);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_script_update(world, s, 0, "f {}") == 0);
    test_assert(ecs_lookup(world, "f") != 0);
    test_int(reply.code, 400);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_value_poly_copy(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t q = ecs_entity(world, { .name = "q" });
    ecs_query(world, {
        .entity = q,
        .expr = "flecs.core.Component"
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/q?component=(flecs.core.Poly,flecs.core.Query)&value={}",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    const EcsPoly *poly = ecs_get_pair(world, q, EcsPoly, EcsQuery);
    test_assert(poly != NULL);
    test_assert(poly->poly != NULL);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_shell_session_parent_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", "/shell/session", NULL, &reply));
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "DELETE", "/entity/script/shell/sessions", NULL, &reply);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", "/shell/session", NULL, &reply);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

typedef struct {
    int32_t elems[3];
} ZzOpaqueArray;

static void* ZzOpaqueArray_ensure(void *ptr, size_t index) {
    ZzOpaqueArray *data = ptr;
    if (index >= 3) {
        return NULL;
    }
    return &data->elems[index];
}

void Rest_put_component_opaque_array_elem_out_of_bounds(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ZzOpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(ZzOpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = ZzOpaqueArray_ensure
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=ZzOpaqueArray&value=%5B1%2C2%2C3%2C4%5D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has(world, e, ZzOpaqueArray));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_shell_mv_wildcard_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t a = ecs_entity(world, { .name = "a" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "mv a *.x", &reply);
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, a, EcsChildOf, EcsWildcard));
    test_str(ecs_get_name(world, a), "a");

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

static size_t ZzRtElemVec_count(const void *ptr) {
    (void)ptr;
    return 0;
}

void Rest_put_component_opaque_collection_runtime_struct_elem_without_ensure_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t elem = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "ZzRtElem" }),
        .members = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t vec = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "ZzRtElemVec" }),
        .type.size = ECS_SIZEOF(ecs_vec_t),
        .type.alignment = ECS_ALIGNOF(ecs_vec_t)
    });

    ecs_opaque(world, {
        .entity = vec,
        .type.as_type = ecs_vector(world, { .type = elem }),
        .type.count = ZzRtElemVec_count
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=ZzRtElemVec&value="
            "%5B%7B%22b%22%3A10%7D%5D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has_id(world, e, vec));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

typedef struct {
    int32_t a;
    int32_t b;
} ZzElem;

typedef struct {
    int32_t count;
    ZzElem *elems;
} ZzElemVec;

static size_t ZzElemVec_count(const void *ptr) {
    return (size_t)((const ZzElemVec*)ptr)->count;
}

static int ZzElemVec_serialize(const ecs_serializer_t *s, const void *ptr) {
    (void)s; (void)ptr;
    return 0;
}

void Rest_put_component_opaque_collection_struct_elem_without_ensure_element(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ZzElem);
    ECS_COMPONENT(world, ZzElemVec);

    ecs_struct(world, {
        .entity = ecs_id(ZzElem),
        .members = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t) }
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(ZzElemVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ZzElem) }),
        .type.serialize = ZzElemVec_serialize,
        .type.count = ZzElemVec_count
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=ZzElemVec&value="
            "%5B%7B%22b%22%3A10%7D%5D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has(world, e, ZzElemVec));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_call_map_param_vector_expr(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run(world, NULL,
        "fn f(m: map(i32, i32)) -> i32 { 0 }", NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/call/f?m=%5B1%2C%202%5D.sort()", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_call_map_param_non_numeric_key_cast(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run(world, NULL,
        "enum Color(Red, Green)\n"
        "struct M(m: map(Color, i32))\n"
        "e { M: {m: [Red: 1]} }\n"
        "fn f(m: map(i32, i32)) -> i32 { 0 }", NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/call/f?m=e%5BM%5D.m", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_info_value_pair_target(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=(Rel,@100000)&query_info=true",
        NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_row_field_derived_sparse_component(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "struct Base(x: f32)\n"
        "Base {\n"
        "  Sparse\n"
        "}\n"
        "struct Derived : Base(y: f64)\n"
        "Derived {\n"
        "  Sparse\n"
        "}\n"
        "e {\n"
        "  Derived: {x: 1, y: 2}\n"
        "}\n";
    test_int(0, ecs_script_run(world, NULL, code, NULL));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Base", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"results\":[{\"name\":\"e\", \"fields\":{\"values\":[{\"x\":1, \"y\":2}]}}]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_call_function_without_return_type(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run(world, NULL, "fn f() { }", NULL), 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/call/f", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_invalid_parent_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=flecs.core.Parent&value={\"value\":\"e\"}",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_get_parent(world, e) == 0);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_parent_value_descendant(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_entity_t c = ecs_new_w_parent(world, e, "c");

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=flecs.core.Parent&value={\"value\":\"e.c\"}",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_get_parent(world, e) == 0);
    test_assert(ecs_get_parent(world, c) == e);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_parent_value_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=flecs.core.Parent&value={\"value\":0}",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_get_parent(world, e) == 0);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_parent_value_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_entity_t p = ecs_new(world);
    ecs_delete(world, p);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    char *req = flecs_asprintf(
        "/component/e?component=flecs.core.Parent&value={\"value\":%u}",
        (uint32_t)p);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", req, NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));
    ecs_os_free(req);

    test_assert(ecs_get_parent(world, e) == 0);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_shell_script_remove_zero_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t s = ecs_entity(world, { .name = "s" });
    test_assert(ecs_script_update(world, s, 0,
        "struct Position(x: f32, y: f32)\ne { Position: {1, 2} }") == 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "script.remove e 0", &reply);
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);
    test_str(sc->code, "struct Position(x: f32, y: f32)\ne { Position: {1, 2} }");

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_schema_value_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path,
        "schema_value Point", &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_toggle_builtin_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/toggle/flecs/core/ChildOf?enable=false", NULL, &reply));
        test_int(reply.code, 200);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/toggle/flecs/core/ChildOf?enable=true", NULL, &reply));
        test_int(reply.code, 400);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    test_assert(ecs_has_id(world, EcsChildOf, EcsDisabled));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_request_commands_capture_after_server_fini(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/commands/capture", NULL, &reply));
        test_int(reply.code, 200);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    ecs_rest_server_fini(srv);

    for (int i = 0; i < 3; i ++) {
        ecs_frame_begin(world, 0);
        ecs_entity_t e = ecs_new(world);
        ecs_world_t *stage = ecs_get_stage(world, 0);
        ecs_readonly_begin(world, false);
        ecs_add_id(stage, e, EcsPrefab);
        ecs_readonly_end(world);
        ecs_frame_end(world);
        test_assert(ecs_has_id(world, e, EcsPrefab));
    }

    ecs_fini(world);
}

void Rest_query_cache_many_up_traversals(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "Foo" });
    for (int i = 0; i < 16; i ++) {
        char name[8];
        ecs_os_snprintf(name, sizeof(name), "R%d", i);
        ecs_entity_t r = ecs_entity(world, { .name = name });
        ecs_add_id(world, r, EcsTraversable);
    }

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Foo(cascade)%2CFoo(up%20R0)%2CFoo(up%20R1)%2CFoo(up%20R2)"
        "%2CFoo(up%20R3)%2CFoo(up%20R4)%2CFoo(up%20R5)%2CFoo(up%20R6)"
        "%2CFoo(up%20R7)%2CFoo(up%20R8)%2CFoo(up%20R9)%2CFoo(up%20R10)"
        "%2CFoo(up%20R11)%2CFoo(up%20R12)%2CFoo(up%20R13)%2CFoo(up%20R14)"
        "%2CFoo(up%20R15)",
        NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_cache_wildcard_childof_after_wildcard(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "Rel" });
    ecs_entity(world, { .name = "Tag" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=(Rel%2C%20*)%2C%20(ChildOf%2C%20*)%2C%20Tag(cascade)",
        NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_transitive_lookup_var_src(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, rel, EcsTransitive);

    ecs_entity_t e = ecs_new_w_id(world, tag);
    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = e });
    ecs_add_pair(world, b, rel, e);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Tag%2C%20Rel(%24this.b%2C%20%24y)", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_toggle_id_with_flags(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsCanToggle);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/toggle/e?component=auto_override|Position&enable=false",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_is_enabled(world, e, Position));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_value_pair_source(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "Foo" });

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/query?expr=Foo(@1234567)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_match_entity_w_empty_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "e" });
    ecs_entity_t n = ecs_new(world);
    ecs_add_pair(world, n, ecs_id(EcsIdentifier), EcsName);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=%24this%20~%3D%20%22e%22", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(strstr(reply_str, "\"name\":\"e\"") != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_disable_module_rest_without_server(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsRest);

    ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/component/e?component=flecs.rest.Rest", NULL, &reply));
        test_int(reply.code, 200);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/component/flecs/rest?component=flecs.core.Disabled", NULL, &reply));
        test_int(reply.code, 200);
        ecs_os_free(ecs_strbuf_get(&reply.body));
    }

    test_assert(ecs_has_id(world, ecs_lookup(world, "flecs.rest"), EcsDisabled));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_exclusive_pair_on_builtin_entity(void) {
    test_quarantine("9 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/flecs/core/Prefab?component=(OnInstantiate,Inherit)",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, EcsPrefab, EcsOnInstantiate, EcsInherit));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_delete_component_childof_from_core_module(void) {
    test_quarantine("9 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE",
        "/component/flecs/core?component=(ChildOf,flecs)",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_has_pair(world, EcsFlecsCore, EcsChildOf, EcsFlecs));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_delete_dont_fragment_component_from_builtin_entity(void) {
    test_quarantine("9 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/component/flecs/core/Prefab?component=Position",
        NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE",
        "/component/flecs/core/Prefab?component=Position",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_has(world, EcsPrefab, Position));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_delete_dont_fragment_wildcard_pair_from_builtin_entity(void) {
    test_quarantine("9 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);
    ECS_TAG(world, Tgt);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/component/flecs/core/Prefab?component=(Rel,Tgt)",
        NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE",
        "/component/flecs/core/Prefab?component=(Rel,*)",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_has_pair(world, EcsPrefab, Rel, Tgt));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_delete_component_from_builtin_entity(void) {
    test_quarantine("9 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE",
        "/component/flecs/core/Identifier?component=flecs.core.Component",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_has(world, ecs_id(EcsIdentifier), EcsComponent));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_request_commands_frame_negative(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/commands/frame/-1", NULL, &reply));
    test_int(reply.code, 404);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_not_dont_fragment_wildcard_src(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_TAG(world, Frag);
    ecs_add_id(world, Frag, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Frag);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=!Frag(*)", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_set_value_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path,
        "set e Point \"{x: 1}\"", &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_id(world, e, t));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_result_type_deleted_in_batch(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, "main",
        "using flecs.meta\n"
        "struct Pos(x: f32)\n"
        "e { Pos: {1} }\n", NULL) == 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *json = ecs_strbuf_get(&reply.body);
    test_assert(json != NULL);
    test_assert(!strncmp(json, "{\"session\":", 11));
    ecs_entity_t session = strtoull(json + 11, NULL, 10);
    ecs_os_free(json);

    char url[64];
    ecs_os_snprintf(url, 64, "/shell/session/%llu", (unsigned long long)session);

    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", url, "get e Pos; rm Pos", &reply);
    json = ecs_strbuf_get(&reply.body);
    test_assert(json != NULL);
    ecs_os_free(json);

    test_assert(ecs_lookup(world, "Pos") == 0);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_toggle_after_this_entity_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tog = ecs_entity(world, { .name = "Tog" });
    ecs_add_id(world, tog, EcsCanToggle);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Rel(%24x%2C%20%24this)%2C%20Tog", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_this_entity_src_up_cached(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "Tag" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Tag(this%7Ccascade)", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_value_member_dtor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "C" }),
        .type.size = 4, .type.alignment = 4,
        .type.hooks.flags = ECS_TYPE_HOOK_DTOR_ILLEGAL
    });
    ecs_struct(world, { .entity = c, .members = {{ "x", ecs_id(ecs_i32_t) }} });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=flecs.meta.value&value="
        "%7B%22C%22%3A%7B%22x%22%3A1%7D%7D",
        NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has(world, e, ecs_value_t));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_isa_parent_prefab(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t p = ecs_entity(world, { .name = "P" });
    ecs_add_id(world, p, EcsPrefab);
    ecs_entity_t c = ecs_entity(world, { .name = "c", .parent = p });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/P/c?component=(flecs.core.IsA,P)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, c, EcsIsA, p));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_type_info_opaque_as_type_reset(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "struct S(x: f32)\n"
        "Op {\n"
        "  flecs.core.Component: {size: 4, alignment: 4}\n"
        "  flecs.meta.opaque: {as_type: S}\n"
        "}\n";
    test_int(0, ecs_script_run(world, NULL, code, NULL));

    ecs_log_set_level(-4);
    ecs_script_run(world, NULL,
        "Op { flecs.meta.opaque: {as_type: #0} }\n", NULL);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "GET", "/type_info/Op", NULL, &reply);
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_instantiate_prefab_w_failed_script_observer(void) {
    ecs_world_t *world = ecs_init();
    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", "/script/P",
        "e { Foo }\n", &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/component/P?component=flecs.core.Prefab", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", "/entity/i", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    int r = ecs_http_server_request(srv, "PUT",
        "/component/i?component=(flecs.core.IsA,P)", NULL, &reply);
    int code = reply.code;
    ecs_os_free(ecs_strbuf_get(&reply.body));
    if (r == 0) {
        test_int(code, 200);
    } else {
        test_int(r, -1);
        test_int(code, 400);
    }

    ecs_entity_t i = ecs_lookup(world, "i");
    test_assert(i != 0);
    test_assert(ecs_is_alive(world, i));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_value_pair_oneof_relationship(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, rel, EcsOneOf);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "GET",
        "/query?expr=(Rel%2C%20%401234567)", NULL, &reply);
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_query_none_sparse_field(void) {
    ecs_world_t *world = ecs_init();

    test_int(0, ecs_script_run(world, NULL,
    "struct S(x: f32)\n"
    "S { Sparse }\n"
    "e { S: {1} }\n", NULL));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path,
        "query \"[none] S\"", &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_delete_component_invalid_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity(world, { .name = "e" });

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE",
        "/component/e?component=(ChildOf,#0)", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_toggle_non_this_src(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t tgl = ecs_entity(world, { .name = "Tgl" });
    ecs_add_id(world, tgl, EcsCanToggle);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, tgl);
    ecs_enable_id(world, e, tgl, false);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/query?expr=Tgl(*)", NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET",
            "/query?expr=Tgl(%24x)", NULL, &reply));
        test_int(reply.code, 200);
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_assert(reply_str != NULL);
        ecs_os_free(reply_str);
    }

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_not_scope_this_entity_then_this_term(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity(world, { .name = "e" });
    ecs_new_w_id(world, tag);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=!%7BTag(e%2C%20%24this)%7D%2C%20Tag", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_add_childof_cycle(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "add e (flecs.core.ChildOf, e)", &reply);
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_pair(world, e, EcsChildOf, e));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_member_term_non_entity_value_as_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    test_assert(ecs_script_run(world, NULL,
        "Foo {}\n"
        "struct Pos {\n"
        "  x { member: {f32} }\n"
        "  y { member: {f32} }\n"
        "}\n"
        "e { Pos: {1, 2} }\n", NULL) == 0);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "GET",
        "/query?expr=Pos.x(%24y%2C%20%24x)%2C%20Foo(%24x)", NULL, &reply);
    test_assert(reply.code == 400 || reply.code == 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_entity_invalid_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/entity/#0", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_entity_wildcard_parent(void) {
    test_quarantine("9 Dec 2026");
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/entity/flecs/core/*/child", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_script_write_wildcard_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path,
        "script.write \"*\" \"e {}\"", &reply);
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has(world, EcsWildcard, EcsScript));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_vector_elem_dtor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_DTOR_ILLEGAL
    });

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "V" }),
        .type = t
    });

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", v }}
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=S&value="
            "%7B%22v%22%3A%5B%7B%22x%22%3A1%7D%5D%7D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has_id(world, e, s));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_shell_emit_wildcard_event(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    test_assert(e != 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128], cmd[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);
    ecs_os_snprintf(cmd, 128, "emit e #%u", (uint32_t)EcsWildcard);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path, cmd, &reply);
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_delete_entity_cached_up_term_traversal_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Tv);
    ecs_add_id(world, Tv, EcsTraversable);

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_add(world, p, Foo);
    ecs_entity_t c = ecs_entity(world, { .name = "c", .parent = p });
    ecs_add_pair(world, c, Tv, p);
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, EcsIsA, p);
    ecs_add_pair(world, e, Tv, c);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up Tv)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "DELETE", "/entity/p",
        NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_mv_builtin_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    ecs_log_set_level(-4);
    reply = ECS_HTTP_REPLY_INIT;
    ecs_http_server_request(srv, "PUT", path, "mv flecs x", &reply);
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_lookup(world, "flecs") == EcsFlecs);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_cache_up_trav_and_isa_same_table(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_entity_t Inheritable = ecs_entity(world, { .name = "Inheritable" });
    ecs_add_pair(world, Inheritable, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tv = ecs_entity(world, { .name = "Tv" });
    ecs_add_id(world, Tv, EcsTraversable);
    ecs_entity(world, { .name = "Bar" });

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_add_id(world, p, Inheritable);
    ecs_entity_t c = ecs_entity(world, { .name = "c" });
    ecs_add_pair(world, c, Tv, p);
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add_pair(world, e1, EcsIsA, p);
    ecs_add_pair(world, e1, Tv, c);
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_pair(world, e2, Tv, e1);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Inheritable(up%20Tv)%2C%20%3FBar(cascade)", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_assert(strstr(reply_str, "\"name\":\"c\"") != NULL);
    test_assert(strstr(reply_str, "\"name\":\"e1\"") != NULL);
    test_assert(strstr(reply_str, "\"name\":\"e2\"") != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_parent_without_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/component/e?component=flecs.core.Parent", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", "/world", NULL, &reply));
    test_int(reply.code, 200);
    char *json = ecs_strbuf_get(&reply.body);
    test_assert(strstr(json, "\"name\":\"e\"") != NULL);
    ecs_os_free(json);

    test_uint(0, ecs_get_parent(world, e));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_member_term_sparse_component(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run(world, NULL,
        "struct Ref {\n"
        "  tgt { member: {entity} }\n"
        "}\n"
        "Ref { Sparse }\n"
        "t {}\n"
        "e { Ref: {t} }\n", NULL) == 0);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=(Ref.tgt%2C%20t)", NULL, &reply));
    test_int(reply.code, 200);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(strstr(reply_str, "\"name\":\"e\"") != NULL);
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_delete_ordered_children_w_parent_component_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsOrderedChildren);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { parent });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    int r = ecs_http_server_request(srv, "DELETE",
        "/component/parent?component=flecs.core.OrderedChildren",
        NULL, &reply);
    int code = reply.code;
    ecs_os_free(ecs_strbuf_get(&reply.body));
    test_int(r, -1);
    test_int(code, 400);

    test_assert(ecs_has_id(world, parent, EcsOrderedChildren));
    test_assert(ecs_get_parent(world, child) == parent);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_delete_wildcard_w_ordered_children_w_parent_component_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsOrderedChildren);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { parent });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    int r = ecs_http_server_request(srv, "DELETE",
        "/component/parent?component=*", NULL, &reply);
    int code = reply.code;
    ecs_os_free(ecs_strbuf_get(&reply.body));
    test_int(r, -1);
    test_int(code, 400);

    test_assert(ecs_has_id(world, parent, EcsOrderedChildren));
    test_assert(ecs_get_parent(world, child) == parent);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_query_row_field_sparse_mismatch_derived_component(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "struct Base(x: f32)\n"
        "Base {\n"
        "  Sparse\n"
        "}\n"
        "struct Derived : Base(y: f64)\n"
        "e {\n"
        "  Derived: {x: 1, y: 2}\n"
        "}\n";
    test_int(0, ecs_script_run(world, NULL, code, NULL));

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=Base", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    test_str(reply_str,
        "{\"results\":[{\"name\":\"e\", \"fields\":{\"values\":[{\"x\":1, \"y\":2}]}}]}");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_query_pair_target_var_value_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ECS_TAG(world, Rel);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, ecs_value_pair(Rel, 100000));

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/query?expr=(Rel%2C%20%24x)%2C%20!Bar(%24x)", NULL, &reply));
    test_int(reply.code, 200);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_value_deleted_constraint(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t x = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "X" }),
        .members = {{ "a", ecs_id(ecs_i32_t) }}
    });

    ecs_entity_t v = ecs_value_type(world, {
        .entity = ecs_entity(world, { .name = "V" }),
        .type = x
    });

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", v }}
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "DELETE",
            "/entity/X", NULL, &reply));
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_is_alive(world, x));

    ecs_log_set_level(-4);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        /* value = {"v":5} */
        test_int(-1, ecs_http_server_request(srv, "PUT",
            "/component/e?component=S&value=%7B%22v%22%3A5%7D",
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    test_assert(!ecs_has_id(world, e, s));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_delete_entity_w_on_delete_panic(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, EcsOnDelete, EcsPanic);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE", "/entity/e",
        NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"cannot delete 'e': entity has the "
        "(OnDelete, Panic) trait\"}");
    ecs_os_free(reply_str);

    test_assert(ecs_is_alive(world, e));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_toggle_enable_builtin_entity_not_disabled(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/toggle/flecs/core/ChildOf?enable=true", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(!ecs_has_id(world, EcsChildOf, EcsDisabled));

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_get_component_invalid_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET",
        "/component/e?component=(ChildOf,%230)", NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid component '(ChildOf,#0)': "
        "invalid pair: second element is 0\"}");
    ecs_os_free(reply_str);

    test_int(ecs_get_type(world, e)->count, 1);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_component_invalid_id_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=%230", NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid component '#0': components "
        "cannot be 0 (is the component registered?)\"}");
    ecs_os_free(reply_str);

    test_int(ecs_get_type(world, e)->count, 1);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_toggle_invalid_id_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/toggle/e?component=%230", NULL, &reply));
    test_int(reply.code, 400);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"invalid component '#0': components "
        "cannot be 0 (is the component registered?)\"}");
    ecs_os_free(reply_str);

    test_int(ecs_get_type(world, e)->count, 1);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_put_entity_while_world_readonly(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_readonly_begin(world, false);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/entity/Foo", NULL, &reply));
    ecs_readonly_end(world);

    test_int(reply.code, 403);
    char *reply_str = ecs_strbuf_get(&reply.body);
    test_str(reply_str, "{\"error\":\"world is readonly\"}");
    ecs_os_free(reply_str);

    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_rest_server_fini(srv);

    ecs_fini(world);
}

void Rest_script_interpolated_query_unresolved_identifier(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", "/script/main.flecs",
        "const s = \"{new x { query q { Foo } }}\"", &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

static ecs_script_future_t *rest_async_futures[2];
static int32_t rest_async_count = 0;
static int32_t rest_async_cancelled = 0;

static void Rest_async_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    if (argc) {
        ecs_script_future_resolve(future, &argv[0]);
        ecs_script_future_release(future);
        return;
    }

    test_assert(rest_async_count < 2);
    rest_async_futures[rest_async_count ++] = future;
}

static void Rest_async_cancel(
    const ecs_function_ctx_t *ctx,
    ecs_script_future_t *future)
{
    int32_t i;
    for (i = 0; i < rest_async_count; i ++) {
        if (rest_async_futures[i] == future) {
            rest_async_futures[i] = NULL;
        }
    }

    rest_async_cancelled ++;
    ecs_script_future_release(future);
}

void Rest_command_async_sync_request(void) {
    rest_async_count = 0;
    rest_async_cancelled = 0;

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsScriptShell);

    ecs_async_function(world, {
        .name = "wait",
        .parent = ecs_lookup(world, "flecs.script.shell.commands.core"),
        .params = {{ "value", ecs_id(ecs_i32_t), true }},
        .return_type = ecs_id(ecs_i32_t),
        .callback = Rest_async_callback,
        .cancel = Rest_async_cancel
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    char path[128];
    ecs_os_snprintf(path, 128, "/shell/session/%llu", session);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", path, "wait 5", &reply));
    test_int(reply.code, 200);
    reply_str = ecs_strbuf_get(&reply.body);
    test_assert(strstr(reply_str, "\"result\":5") != NULL);
    test_assert(strstr(reply_str, "\"errors\":[]") != NULL);
    ecs_os_free(reply_str);

    reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", path, "wait; pwd", &reply));
    test_assert(reply.code >= 400);
    reply_str = ecs_strbuf_get(&reply.body);
    test_assert(strstr(reply_str, "\"errors\":[\"") != NULL);
    test_assert(strstr(reply_str, "wait") != NULL);
    ecs_os_free(reply_str);
    test_int(rest_async_count, 1);
    test_int(rest_async_cancelled, 1);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

#ifndef _WIN32
void Rest_command_async_resolve(void) {
    ecs_set_os_api_impl();
    rest_async_count = 0;
    rest_async_cancelled = 0;

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsScriptShell);

    ecs_async_function(world, {
        .name = "wait",
        .parent = ecs_lookup(world, "flecs.script.shell.commands.core"),
        .params = {{ "value", ecs_id(ecs_i32_t), true }},
        .return_type = ecs_id(ecs_i32_t),
        .callback = Rest_async_callback,
        .cancel = Rest_async_cancel
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world,
        &(ecs_http_server_desc_t){ .port = 27820 });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27820);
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
    char req[256];
    ecs_os_snprintf(req, 256, "PUT /shell/session/%llu HTTP/1.1\r\n"
        "Content-Length: 9\r\n\r\nwait; pwd", session);
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    for (int i = 0; i < 300 && !rest_async_count; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_int(rest_async_count, 1);

    char buf[1024];
    for (int i = 0; i < 5; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
    }
    test_assert(recv(sock, buf, sizeof(buf), MSG_DONTWAIT) < 0);

    int32_t value = 7;
    test_int(0, ecs_script_future_resolve(rest_async_futures[0],
        &(ecs_value_t){ ecs_id(ecs_i32_t), &value }));
    ecs_script_future_release(rest_async_futures[0]);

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
    test_assert(strstr(buf, "\"result\":7") != NULL);
    test_assert(strstr(buf, "\"type\":\"flecs.meta.entity\"") != NULL);
    test_assert(strstr(buf, "\"errors\":[]") != NULL);
    test_int(rest_async_cancelled, 0);

    const EcsCommandSession *s = ecs_get(
        world, (ecs_entity_t)session, EcsCommandSession);
    test_int(ecs_vec_count(&s->results), 2);
    test_assert(strstr(ecs_vec_get_t(&s->results, char*, 0)[0],
        "\"result\":7") != NULL);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_async_timeout(void) {
    ecs_set_os_api_impl();
    rest_async_count = 0;
    rest_async_cancelled = 0;

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsScriptShell);

    ecs_async_function(world, {
        .name = "wait",
        .parent = ecs_lookup(world, "flecs.script.shell.commands.core"),
        .params = {{ "value", ecs_id(ecs_i32_t), true }},
        .return_type = ecs_id(ecs_i32_t),
        .callback = Rest_async_callback,
        .cancel = Rest_async_cancel
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world,
        &(ecs_http_server_desc_t){ .port = 27821 });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27821);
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
    char req[256];
    ecs_os_snprintf(req, 256, "PUT /shell/session/%llu?timeout=0.2 HTTP/1.1\r\n"
        "Content-Length: 4\r\n\r\nwait", session);
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    char buf[1024];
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

    test_assert(strstr(buf, "HTTP/1.1 ") == buf);
    test_assert(strstr(buf, "HTTP/1.1 200") == NULL);
    test_assert(strstr(buf, "\"errors\":[\"") != NULL);
    test_int(rest_async_count, 1);
    test_int(rest_async_cancelled, 1);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_async_cancel_on_disconnect(void) {
    ecs_set_os_api_impl();
    rest_async_count = 0;
    rest_async_cancelled = 0;

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsScriptShell);

    ecs_async_function(world, {
        .name = "wait",
        .parent = ecs_lookup(world, "flecs.script.shell.commands.core"),
        .params = {{ "value", ecs_id(ecs_i32_t), true }},
        .return_type = ecs_id(ecs_i32_t),
        .callback = Rest_async_callback,
        .cancel = Rest_async_cancel
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world,
        &(ecs_http_server_desc_t){ .port = 27805 });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27805);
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
    char req[256];
    ecs_os_snprintf(req, 256, "PUT /shell/session/%llu HTTP/1.1\r\n"
        "Content-Length: 4\r\n\r\nwait", session);
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    for (int i = 0; i < 300 && !rest_async_count; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_int(rest_async_count, 1);
    test_int(rest_async_cancelled, 0);

    struct linger reset = { .l_onoff = 1, .l_linger = 0 };
    test_int(setsockopt(sock, SOL_SOCKET, SO_LINGER, &reset, sizeof(reset)), 0);
    close(sock);

    for (int i = 0; i < 300 && !rest_async_cancelled; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_int(rest_async_cancelled, 1);
    test_assert(rest_async_futures[0] == NULL);

    const EcsCommandSession *s = ecs_get(
        world, (ecs_entity_t)session, EcsCommandSession);
    test_int(ecs_vec_count(&s->results), 1);
    test_assert(strstr(ecs_vec_get_t(&s->results, char*, 0)[0],
        "\"errors\":[\"") != NULL);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_async_concurrent_sessions(void) {
    ecs_set_os_api_impl();
    rest_async_count = 0;
    rest_async_cancelled = 0;

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsScriptShell);

    ecs_async_function(world, {
        .name = "wait",
        .parent = ecs_lookup(world, "flecs.script.shell.commands.core"),
        .params = {{ "value", ecs_id(ecs_i32_t), true }},
        .return_type = ecs_id(ecs_i32_t),
        .callback = Rest_async_callback,
        .cancel = Rest_async_cancel
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world,
        &(ecs_http_server_desc_t){ .port = 27823 });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    unsigned long long sessions[2];
    for (int i = 0; i < 2; i ++) {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/shell/session", NULL, &reply));
        char *reply_str = ecs_strbuf_get(&reply.body);
        test_int(sscanf(reply_str, "{\"session\":%llu}", &sessions[i]), 1);
        ecs_os_free(reply_str);
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27823);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int socks[3];
    char req[256];
    for (int s = 0; s < 2; s ++) {
        socks[s] = -1;
        for (int c = 0; c < 500 && socks[s] < 0; c ++) {
            socks[s] = socket(AF_INET, SOCK_STREAM, 0);
            test_assert(socks[s] >= 0);
            if (connect(socks[s], (struct sockaddr*)&addr, sizeof(addr))) {
                close(socks[s]);
                socks[s] = -1;
                ecs_os_sleep(0, 10 * 1000 * 1000);
            }
        }
        test_assert(socks[s] >= 0);
        ecs_os_snprintf(req, 256, "PUT /shell/session/%llu HTTP/1.1\r\n"
            "Content-Length: 4\r\n\r\nwait", sessions[s]);
        test_int(send(socks[s], req, strlen(req), 0), (int)strlen(req));

        for (int i = 0; i < 300 && rest_async_count == s; i ++) {
            ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
            ecs_os_sleep(0, 10 * 1000 * 1000);
        }
        test_int(rest_async_count, s + 1);
    }

    socks[2] = socket(AF_INET, SOCK_STREAM, 0);
    test_assert(socks[2] >= 0);
    test_int(connect(socks[2], (struct sockaddr*)&addr, sizeof(addr)), 0);
    ecs_os_snprintf(req, 256, "PUT /shell/session/%llu HTTP/1.1\r\n"
        "Content-Length: 6\r\n\r\nwait 3", sessions[0]);
    test_int(send(socks[2], req, strlen(req), 0), (int)strlen(req));

    char bufs[3][1024];
    int32_t lens[3] = {0};
    bool done[3] = {false};
    for (int i = 0; i < 300 && !done[2]; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        for (int s = 0; s < 3; s ++) {
            if (done[s]) {
                continue;
            }
            ssize_t n = recv(socks[s], bufs[s] + lens[s],
                sizeof(bufs[s]) - 1 - lens[s], MSG_DONTWAIT);
            if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
                done[s] = true;
            } else if (n > 0) {
                lens[s] += (int32_t)n;
            }
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_bool(done[0], false);
    test_bool(done[1], false);
    test_bool(done[2], true);
    bufs[2][lens[2]] = '\0';
    test_assert(strstr(bufs[2], "\"result\":3") != NULL);
    test_assert(strstr(bufs[2], "\"errors\":[]") != NULL);

    int32_t value = 2;
    test_int(0, ecs_script_future_resolve(rest_async_futures[1],
        &(ecs_value_t){ ecs_id(ecs_i32_t), &value }));
    ecs_script_future_release(rest_async_futures[1]);

    for (int i = 0; i < 300 && !done[1]; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        for (int s = 0; s < 2; s ++) {
            if (done[s]) {
                continue;
            }
            ssize_t n = recv(socks[s], bufs[s] + lens[s],
                sizeof(bufs[s]) - 1 - lens[s], MSG_DONTWAIT);
            if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
                done[s] = true;
            } else if (n > 0) {
                lens[s] += (int32_t)n;
            }
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_bool(done[0], false);
    test_bool(done[1], true);
    bufs[1][lens[1]] = '\0';
    test_assert(strstr(bufs[1], "\"result\":2") != NULL);
    test_assert(strstr(bufs[1], "\"errors\":[]") != NULL);

    value = 1;
    test_int(0, ecs_script_future_resolve(rest_async_futures[0],
        &(ecs_value_t){ ecs_id(ecs_i32_t), &value }));
    ecs_script_future_release(rest_async_futures[0]);

    for (int i = 0; i < 300 && !done[0]; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ssize_t n = recv(socks[0], bufs[0] + lens[0],
            sizeof(bufs[0]) - 1 - lens[0], MSG_DONTWAIT);
        if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK)) {
            done[0] = true;
        } else if (n > 0) {
            lens[0] += (int32_t)n;
        }
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_bool(done[0], true);
    bufs[0][lens[0]] = '\0';
    test_assert(strstr(bufs[0], "\"result\":1") != NULL);
    test_assert(strstr(bufs[0], "\"errors\":[]") != NULL);

    for (int s = 0; s < 3; s ++) {
        close(socks[s]);
    }

    test_int(rest_async_cancelled, 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_command_async_server_fini(void) {
    ecs_set_os_api_impl();
    rest_async_count = 0;
    rest_async_cancelled = 0;

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsScriptShell);

    ecs_async_function(world, {
        .name = "wait",
        .parent = ecs_lookup(world, "flecs.script.shell.commands.core"),
        .params = {{ "value", ecs_id(ecs_i32_t), true }},
        .return_type = ecs_id(ecs_i32_t),
        .callback = Rest_async_callback,
        .cancel = Rest_async_cancel
    });

    ecs_http_server_t *srv = ecs_rest_server_init(world,
        &(ecs_http_server_desc_t){ .port = 27824 });
    test_assert(srv != NULL);
    test_int(ecs_http_server_start(srv), 0);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT",
        "/shell/session", NULL, &reply));
    char *reply_str = ecs_strbuf_get(&reply.body);
    unsigned long long session = 0;
    test_int(sscanf(reply_str, "{\"session\":%llu}", &session), 1);
    ecs_os_free(reply_str);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(27824);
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
    char req[256];
    ecs_os_snprintf(req, 256, "PUT /shell/session/%llu HTTP/1.1\r\n"
        "Content-Length: 4\r\n\r\nwait", session);
    test_int(send(sock, req, strlen(req), 0), (int)strlen(req));

    for (int i = 0; i < 300 && !rest_async_count; i ++) {
        ecs_http_server_dequeue(srv, (ecs_ftime_t)0.1);
        ecs_os_sleep(0, 10 * 1000 * 1000);
    }
    test_int(rest_async_count, 1);

    ecs_rest_server_fini(srv);
    test_int(rest_async_cancelled, 1);
    close(sock);

    ecs_fini(world);
}
#else
void Rest_command_async_resolve(void) { }

void Rest_command_async_timeout(void) { }

void Rest_command_async_cancel_on_disconnect(void) { }

void Rest_command_async_concurrent_sessions(void) { }

void Rest_command_async_server_fini(void) { }
#endif

void Rest_delete_entity_builtin(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_log_set_level(-4);
    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "DELETE",
        "/entity/flecs/core/Prefab", NULL, &reply));
    test_int(reply.code, 400);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_is_alive(world, EcsPrefab));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_components_wo_stats_module_in_other_world(void) {
    ecs_world_t *stats_world = ecs_init();
    ECS_IMPORT(stats_world, FlecsStats);

    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", "/components", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
    ecs_fini(stats_world);
}

void Rest_tables_wo_stats_module_in_other_world(void) {
    ecs_world_t *stats_world = ecs_init();
    ECS_IMPORT(stats_world, FlecsStats);

    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", "/tables", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
    ecs_fini(stats_world);
}

void Rest_queries_wo_stats_module_in_other_world(void) {
    ecs_world_t *stats_world = ecs_init();
    ECS_IMPORT(stats_world, FlecsStats);

    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET", "/queries", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
    ecs_fini(stats_world);
}

void Rest_put_script_wo_script_module(void) {
    ecs_world_t *world = ecs_mini();
    ECS_IMPORT(world, FlecsRest);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", "/script/foo", NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);
    test_assert(ecs_lookup(world, "foo") == 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_call_wo_script_module(void) {
    ecs_world_t *world = ecs_mini();
    ECS_IMPORT(world, FlecsRest);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "GET", "/call/foo", NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_session_wo_script_module(void) {
    ecs_world_t *world = ecs_mini();
    ECS_IMPORT(world, FlecsRest);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(-1, ecs_http_server_request(srv, "PUT", "/shell/session", NULL, &reply));
    test_int(reply.code, 404);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_shell_session_mini_world(void) {
    ecs_world_t *world = ecs_mini();
    ECS_IMPORT(world, FlecsScriptShell);
    ECS_IMPORT(world, FlecsRest);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "PUT", "/shell/session", NULL, &reply));
    test_int(reply.code, 200);
    ecs_os_free(ecs_strbuf_get(&reply.body));

    test_assert(ecs_lookup(world, "script.shell.sessions") != 0);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_entity_path_exceeds_max_depth(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_strbuf_t path = ECS_STRBUF_INIT;
    ecs_strbuf_appendlit(&path, "/entity/");
    for (int i = 0; i < FLECS_DAG_DEPTH_MAX + 2; i ++) {
        ecs_strbuf_appendlit(&path, "a/");
    }
    ecs_strbuf_appendlit(&path, "a");
    char *path_str = ecs_strbuf_get(&path);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_log_set_level(-4);
        test_int(-1, ecs_http_server_request(srv, "PUT", path_str,
            NULL, &reply));
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    ecs_os_free(path_str);
    ecs_rest_server_fini(srv);

    ecs_fini(world);
}


void Rest_put_script_clear_child_of_instantiated_prefab(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_add_id(world, p, EcsPrefab);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT", "/script/m",
            "template T {}\n"
            "f { T }\n", &reply));
        test_int(reply.code, 200);
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        ecs_log_set_level(-4);
        test_int(-1, ecs_http_server_request(srv, "PUT", "/script/c",
            "prefab p {\n  cld {}\n}\n"
            "prefab q : p {\n  child {}\n}\n"
            "f : q {}\n", &reply));
        ecs_log_set_level(-1);
        test_int(reply.code, 400);
        ecs_strbuf_reset(&reply.body);
    }

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_get_world_component_build_info_null_lists(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "PUT",
            "/component/e?component=BuildInfo", NULL, &reply));
        test_int(reply.code, 200);
        ecs_strbuf_reset(&reply.body);
    }

    {
        ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
        test_int(0, ecs_http_server_request(srv, "GET", "/world", NULL, &reply));
        test_int(reply.code, 200);
        ecs_strbuf_reset(&reply.body);
    }

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_parent_on_builtin_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/flecs/core/Prefab?component=Parent", NULL, &reply));
    ecs_log_set_level(-1);
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_components_pair_is_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, Rel, EcsPairIsTag);
    ecs_add_pair(world, ecs_new(world), Rel, Tgt);

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    test_int(0, ecs_http_server_request(srv, "GET",
        "/components", NULL, &reply));
    test_int(reply.code, 200);

    char *reply_str = ecs_strbuf_get(&reply.body);
    test_assert(reply_str != NULL);
    char *pair = strstr(reply_str, "{\"name\":\"(Rel,Tgt)\"");
    test_assert(pair != NULL);
    char *traits = strstr(pair, "\"traits\":");
    test_assert(traits != NULL);
    char *end = strchr(traits, '}');
    test_assert(end != NULL);
    *end = '\0';
    test_str(traits, "\"traits\":[\"PairIsTag\"]");
    ecs_os_free(reply_str);

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}

void Rest_put_component_singleton_on_other_entity(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSingleton);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_http_server_t *srv = ecs_rest_server_init(world, NULL);
    test_assert(srv != NULL);

    ecs_http_reply_t reply = ECS_HTTP_REPLY_INIT;
    ecs_log_set_level(-4);
    test_int(-1, ecs_http_server_request(srv, "PUT",
        "/component/e?component=Foo", NULL, &reply));
    ecs_log_set_level(-1);
    test_int(reply.code, 400);
    ecs_strbuf_reset(&reply.body);

    test_assert(!ecs_has(world, e, Foo));

    ecs_rest_server_fini(srv);
    ecs_fini(world);
}
