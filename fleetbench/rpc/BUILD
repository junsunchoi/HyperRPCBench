load("@com_github_grpc_grpc//bazel:cc_grpc_library.bzl", "cc_grpc_library")
load("@rules_cc//cc:defs.bzl", "cc_proto_library")

package(default_visibility = ["//visibility:private"])

proto_library(
    name = "distributionargs",
    srcs = ["distributionargs.proto"],
)

cc_proto_library(
    name = "distributionargs_cc_proto",
    deps = [":distributionargs"],
)

proto_library(
    name = "fleetbenchservice",
    srcs = ["fleetbenchservice.proto"],
    deps = ["//fleetbench/rpc/protos:{}_Message_proto".format(typ) for typ in [
        "request",
        "response",
    ]],
)

cc_proto_library(
    name = "fleetbenchservice_cc_proto",
    deps = [":fleetbenchservice"],
)

cc_grpc_library(
    name = "fleetbenchservice_grpc",
    srcs = [":fleetbenchservice"],
    grpc_only = True,
    deps = [":fleetbenchservice_cc_proto"],
)

# core defs

cc_library(
    name = "rpc_counters",
    srcs = [
        "rpc_counters.cc",
    ],
    hdrs = [
        "rpc_counters.h",
    ],
    deps = [
        "@com_google_absl//absl/log",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/strings:string_view",
        "@com_google_absl//absl/synchronization",
    ],
)


cc_library(
    name = "loadhelper",
    srcs = [
        "loadhelper.cc",
    ],
    hdrs = [
        "loadhelper.h",
    ],
)

cc_library(
    name = "parse",
    srcs = [
        "parse.cc",
    ],
    hdrs = [
        "parse.h",
        "@com_google_absl//absl/strings",
    ],
)

cc_library(
    name = "grpc_client",
    srcs = [
        "grpc_client.cc",
    ],
    hdrs = [
        "grpc_client.h",
    ],
    deps = [
        ":fleetbenchservice_grpc",
        ":generator_process",
        ":rpc_counters",
        ":loadhelper",
        "//fleetbench/rpc/protos:combo",
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc_scheduler",
        "@local_rocc//:hacks",
        "@com_github_grpc_grpc//:grpc++",
        "@com_github_grpc_grpc//:grpc_security_base",
        "@com_google_absl//absl/algorithm:container",
        "@com_google_absl//absl/flags:flag",
        "@com_google_absl//absl/log",
        "@com_google_absl//absl/log:check",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/strings:string_view",
        "@com_google_absl//absl/synchronization",
        "@com_google_absl//absl/time",
    ],
)

cc_library(
    name = "grpc_server",
    srcs = [
        "grpc_server.cc",
    ],
    hdrs = [
        "grpc_server.h",
    ],
    deps = [
        ":fleetbenchservice_grpc",
        ":generator_process",
        ":rpc_counters",
        "//fleetbench/rpc/protos:combo",
        "//fleetbench/rpc/protos:response_Message_cc_proto",
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc_scheduler",
        "@local_rocc//:hacks",
        "@com_github_grpc_grpc//:grpc++",
        "@com_github_grpc_grpc//:grpc_security_base",
        "@com_google_absl//absl/hash",
        "@com_google_absl//absl/log:check",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/strings:string_view",
        "@com_google_absl//absl/time",
    ],
)

cc_library(
    name = "generator_process",
    srcs = [
        "generator_process.cc",
    ],
    hdrs = [
        "generator_process.h",
    ],
    deps = [
        ":distributionargs_cc_proto",
        "@com_google_absl//absl/log",
        "@com_google_absl//absl/random",
        "@com_google_absl//absl/random:distributions",
        "@com_google_absl//absl/strings",
    ],
)

cc_library(
    name = "util",
    srcs = [
        "util.cc",
    ],
    hdrs = [
        "util.h",
    ],
    deps = [
        "@com_google_absl//absl/log",
        "@com_google_absl//absl/status",
        "@com_google_absl//absl/strings",
        "@com_google_protobuf//:protobuf",
        "@com_google_protobuf//src/google/protobuf/io",
    ],
)

cc_library(
    name = "rpcperf",
    srcs = [
        "rpcperf.cc",
    ],
    hdrs = [
        "rpcperf.h",
    ],
    visibility = ["//fleetbench:__pkg__"],
    deps = [
        ":generator_process",
        ":grpc_client",
        ":grpc_server",
        ":util",
        ":loadhelper",
        "@com_github_grpc_grpc//:grpc++",
        "@com_google_absl//absl/flags:flag",
        "@com_google_absl//absl/log",
        "@com_google_absl//absl/random",
        "@com_google_absl//absl/status",
        "@com_google_absl//absl/strings",
        "@com_google_protobuf//:protobuf",
    ],
)

cc_binary(
    name = "rpcperf_main",
    srcs = [
        "rpcperf_main.cc",
    ],
    args = ["--grpc_experiments=-work_serializer_dispatch"],
    deps = [
        ":grpc_client",
        ":grpc_server",
        ":rpcperf",
        "@local_rocc//:hacks",
        "@com_google_absl//absl/flags:flag",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/time",
    ],
)

cc_binary(
    name = "single_proto",
    srcs = [
        "single_proto.cc",
    ],
    deps = [
        "//fleetbench/rpc/protos:combo",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_binary(
    name = "protos_main_random",
    srcs = [
        "protos_main_random.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "//fleetbench/rpc/protos:combo",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_binary(
    name = "protos_main_random_tput",
    srcs = [
        "proto_main_random_tput.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "//fleetbench/rpc/protos:combo",
        "@boringssl//:ssl",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_binary(
    name = "test_all_proto_runtimes",
    srcs = [
        "test_all_proto_runtimes.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rocc_crypto",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@snappy",
        "//fleetbench/rpc/protos:combo",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_binary(
    name = "protos_main_random_tput_new",
    srcs = [
        "proto_main_random_tput_new.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "//fleetbench/rpc/protos:combo",
        "@boringssl//:ssl",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)



cc_binary(
    name = "protos_main",
    srcs = [
        "protos_main.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "//fleetbench/rpc/protos:combo",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_library(
    name = "ctpl",
    hdrs = [
        "ctpl_stl.h",
    ],
)

cc_library(
    name = "concurrentqueue",
    hdrs = [
        "concurrentqueue.h",
    ],
)

cc_library(
    name = "time_helpers",
    hdrs = [
        "time_helpers.h",
    ],
)

cc_binary(
    name = "modeling_poc_streamprespawned_cpuworkmisc",
    srcs = [
        "modeling-poc-streamprespawned-cpuworkmisc.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:hacks",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@local_rocc//:rerocc_scheduler",
        "@local_rocc//:injector",
        "//fleetbench/rpc/protos:combo",
        "//fleetbench/rpc:ctpl",
        "//fleetbench/rpc:time_helpers",
        "//fleetbench/rpc:parse",
        "//fleetbench/rpc:concurrentqueue",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
        "@oneTBB//:tbb",
    ],
)

cc_binary(
    name = "simple_compress_test",
    srcs = [
        "simple_compress_test.cc",
    ],
    deps = [
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
    ],
)

cc_binary(
    name = "modeling_poc_onlysrtf3_streamprespawned",
    srcs = [
        "modeling-poc-onlysrtf3-streamprespawned.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:hacks",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@local_rocc//:rerocc_scheduler",
        "@local_rocc//:injector",
        "//fleetbench/rpc/protos:combo",
        "//fleetbench/rpc:ctpl",
        "//fleetbench/rpc:parse",
        "//fleetbench/rpc:time_helpers",
        "//fleetbench/rpc:concurrentqueue",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/log",
        "@oneTBB//:tbb",
    ],
)

cc_binary(
    name = "modeling_poc_onlysrtf2_streamprespawned",
    srcs = [
        "modeling-poc-onlysrtf2-streamprespawned.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:hacks",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@local_rocc//:rerocc_scheduler",
        "@local_rocc//:injector",
        "//fleetbench/rpc/protos:combo",
        "//fleetbench/rpc:ctpl",
        "//fleetbench/rpc:parse",
        "//fleetbench/rpc:time_helpers",
        "//fleetbench/rpc:concurrentqueue",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/log",
        "@oneTBB//:tbb",
    ],
)

cc_binary(
    name = "modeling_poc_onlysrtf_streamprespawned_cpuworkthreadpool",
    srcs = [
        "modeling-poc-onlysrtf-streamprespawned-cpuworkthreadpool.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:hacks",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@local_rocc//:rerocc_scheduler",
        "@local_rocc//:injector",
        "//fleetbench/rpc/protos:combo",
        "//fleetbench/rpc:ctpl",
        "//fleetbench/rpc:parse",
        "//fleetbench/rpc:time_helpers",
        "//fleetbench/rpc:concurrentqueue",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_binary(
    name = "non_rpc_fuzzer_main",
    srcs = [
        "non_rpc_fuzzer_main.cc",
    ],
    deps = [
        "@local_rocc//:rocc_proto",
        "@local_rocc//:hacks",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@local_rocc//:rerocc_scheduler",
        "//fleetbench/rpc/protos:combo",
        "@snappy",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_binary(
    name = "encrypt_test",
    srcs = [
        "encrypt_test.cc",
    ],
    deps = [
        "@local_rocc//:rocc_crypto",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@boringssl//:ssl",
        "@com_google_absl//absl/flags:parse",
        "@com_google_absl//absl/log",
    ],
)

cc_library(
    name = "rpc_benchmark_lib",
    testonly = True,
    srcs = ["rpcperf_benchmark.cc"],
    visibility = ["//fleetbench:__pkg__"],
    deps = [
        ":grpc_client",
        ":grpc_server",
        ":rpcperf",
        "//fleetbench:benchmark_main",
        "//fleetbench:dynamic_registrar",
        "//fleetbench/rpc/protos:combo",
        "@com_google_absl//absl/log:check",
        "@com_google_absl//absl/strings",
        "@com_google_absl//absl/synchronization",
        "@com_google_benchmark//:benchmark",
    ],
    alwayslink = True,
)

cc_test(
    name = "rpc_benchmark",
    args = ["--grpc_experiments=-work_serializer_dispatch"],
    linkstatic = 1,
    deps = [
        ":rpc_benchmark_lib",
        "//fleetbench:benchmark_main",
    ],
)

cc_binary(
    name = "protos_debug",
    srcs = [
        "protos_debug.cc",
    ],
    deps = [
        "//fleetbench/rpc/protos:debug_cc_proto",
        "@local_rocc//:rocc_proto",
        "@local_rocc//:rocc_compress",
        "@local_rocc//:rerocc",
        "@local_rocc//:helpers",
        "@local_rocc//:descriptor_printer",
        "@com_google_absl//absl/log",
    ],
)
