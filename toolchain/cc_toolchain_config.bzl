load("@bazel_tools//tools/build_defs/cc:action_names.bzl", "ACTION_NAMES")
load(
        "@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
        "feature",
        "flag_group",
        "flag_set",
        "tool_path",
)

all_link_actions = [
        ACTION_NAMES.cpp_link_executable,
        # ACTION_NAMES.cpp_link_static_library, # this action occurs when archiving, not linking
        ACTION_NAMES.cpp_link_dynamic_library,
        ACTION_NAMES.cpp_link_nodeps_dynamic_library,
]

def _impl(ctx):
        toolchain_type = "x86_64-conda-linux-gnu"
        toolchain_version = "13.2.0"
        env = ctx.configuration.default_shell_env
        conda_path = env['CONDA_PREFIX']
        conda_bin_path = conda_path + "/bin"
        tools = ["gcc", "ld", "ar", "cpp", "gcov", "nm", "objdump", "strip"]
        tool_paths = [tool_path(name=t, path=conda_bin_path + "/" + t) for t in tools]
        features = [
                feature(
                        name = "default_linker_flags",
                        enabled = True,
                        flag_sets = [
                                flag_set(
                                actions = all_link_actions,
                                        flag_groups = ([
                                                flag_group(
                                                        flags = [
                                                                "-lstdc++",
                                                                "-lm",
                                                                "-static",
                                                        ],
                                                ),
                                        ]),
                                ),
                        ],
                ),
                feature(
                        name = "static_linking_mode",
                        enabled = True,
                ),
        ]

        return cc_common.create_cc_toolchain_config_info(
                ctx = ctx,
                features = features,
                cxx_builtin_include_directories = [
                        conda_path + "/lib/gcc/" + toolchain_type + "/" + toolchain_version + "/include",
                        conda_path + "/lib/gcc/" + toolchain_type + "/" + toolchain_version + "/include-fixed",
                        conda_path + "/" + toolchain_type + "/include",
                        conda_path + "/" + toolchain_type + "/sysroot/usr/include",
                        conda_path + "/include",
                        "/usr/include",
                ],
                toolchain_identifier = "x86_64-toolchain",
                host_system_name = "local",
                target_system_name = "local",
                target_cpu = "x86_64",
                target_libc = "unknown",
                compiler = "gcc",
                abi_version = "unknown",
                abi_libc_version = "unknown",
                tool_paths = tool_paths,
        )

def _rv64_impl(ctx):
        toolchain_type = "riscv64-unknown-linux-gnu"
        toolchain_version = "13.2.0"
        env = ctx.configuration.default_shell_env
        conda_path = env['CONDA_PREFIX']
        riscv_path = env['RISCV']
        riscv_bin_path = riscv_path + "/bin"
        tools = ["gcc", "ld", "ar", "cpp", "gcov", "nm", "objdump", "strip"]
        tool_paths = [tool_path(name=t, path=riscv_bin_path + "/" + toolchain_type + "-" + t) for t in tools]
        features = [
                feature(
                        name = "default_linker_flags",
                        enabled = True,
                        flag_sets = [
                                flag_set(
                                actions = all_link_actions,
                                        flag_groups = ([
                                                flag_group(
                                                        flags = [
                                                                "-lstdc++",
                                                                "-lm",
                                                                 "-static",
                                                        ],
                                                ),
                                        ]),
                                ),
                        ],
                ),
                feature(
                        name = "static_linking_mode",
                        enabled = True,
                ),
        ]

        return cc_common.create_cc_toolchain_config_info(
                ctx = ctx,
                features = features,
                cxx_builtin_include_directories = [
                        riscv_path + "/lib/gcc/" + toolchain_type + "/" + toolchain_version + "/include",
                        riscv_path + "/lib/gcc/" + toolchain_type + "/" + toolchain_version + "/include-fixed",
                        riscv_path + "/" + toolchain_type + "/include",
                        riscv_path + "/sysroot/usr/include",
                        conda_path + "/include",
                        "/usr/include",
                ],
                toolchain_identifier = "riscv64-toolchain",
                host_system_name = "local",
                target_system_name = "local",
                target_cpu = "riscv64",
                target_libc = "unknown",
                compiler = "gcc",
                abi_version = "unknown",
                abi_libc_version = "unknown",
                tool_paths = tool_paths,
        )

cc_toolchain_config = rule(
        implementation = _impl,
        attrs = {},
        provides = [CcToolchainConfigInfo],
)

riscv64_cc_toolchain_config = rule(
        implementation = _rv64_impl,
        attrs = {},
        provides = [CcToolchainConfigInfo],
)
