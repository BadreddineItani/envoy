load(
    "//bazel:envoy_build_system.bzl",
    "envoy_cc_extension",
    "envoy_extension_package",
)

licenses(["notice"])  # Apache 2

envoy_extension_package()

envoy_cc_extension(
    name = "grpc_sink_lib",
    srcs = ["grpc_sink_impl.cc"],
    hdrs = ["grpc_sink_impl.h"],
    deps = [
        "//envoy/registry",
        "//envoy/upstream:health_check_event_sink_interface",
        "//envoy/grpc:async_client_interface",
        "//envoy/local_info:local_info_interface",
        "//envoy/singleton:instance_interface",
        "//envoy/upstream:cluster_manager_interface",
        "//source/common/common:assert_lib",
        "//source/common/grpc:async_client_lib",
        "//source/common/protobuf:utility_lib",
        "@envoy_api//envoy/extensions/health_check/event_sinks/grpc/v3:pkg_cc_proto",        
    ],
)
