package(default_visibility = ["//visibility:public"])
load(":cc_toolchain_config.bzl", "cc_toolchain_config")
load(":cc_toolchain_config.bzl", "riscv64_cc_toolchain_config")

filegroup(name = "empty")

cc_toolchain_config(name = "x86_64_toolchain_config")
riscv64_cc_toolchain_config(name = "riscv64_toolchain_config")

cc_toolchain(
	name = "x86_64_toolchain",
	toolchain_identifier = "x86_64-toolchain",
	toolchain_config = ":x86_64_toolchain_config",
	all_files = ":empty",
	compiler_files = ":empty",
	dwp_files = ":empty",
	linker_files = ":empty",
	objcopy_files = ":empty",
	strip_files = ":empty",
	supports_param_files = 0,
)

cc_toolchain(
	name = "riscv64_toolchain",
	toolchain_identifier = "riscv64-toolchain",
	toolchain_config = ":riscv64_toolchain_config",
	all_files = ":empty",
	compiler_files = ":empty",
	dwp_files = ":empty",
	linker_files = ":empty",
	objcopy_files = ":empty",
	strip_files = ":empty",
	supports_param_files = 0,
)

cc_toolchain_suite(
	name = "gcc_suite",
	toolchains = {
		"x86_64": ":x86_64_toolchain",
		"riscv64": ":riscv64_toolchain",
		"k8": ":riscv64_toolchain",
	},
)
