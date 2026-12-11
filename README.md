# HyperRPCBench

HyperRPCBench is an RPC benchmark that reproduces the RPC traffic of a hyperscale
datacenter fleet on a single machine or a pair of machines. It runs on x86 and on
RISC-V, and can offload serialization, compression and encryption to
RISC-V RoCC accelerators. 
HyperRPCBench adds RISC-V support, accelerator integration, and more realistic
payload data, on top of synthetic payloads and gRPC traffic driver/

## Components

1. **Synthetic RPC payloads** (`fleetbench/rpc/protos/`). Protobuf request and response
   messages synthesized from the 10 services that generate the most RPC traffic in
   Google's fleet (`P0`–`P9`), plus a fleet-wide mix (`P10`, "Fleet").
   - **Accelerator-friendly messages.** All messages are merged into `RequestMessage.proto`
     and `ResponseMessage.proto`, and repeated sub-messages are turned into optional ones
     (`protos/process.sh`), so the protobuf serialization accelerator can handle them.
   - **Realistic string data.** String fields are filled with data from
     [HyperCompressBench](https://github.com/google/HyperCompressBench) instead of random
     bytes (`protos/strings/`).
2. **Traffic driver** (`fleetbench/rpc/rpcperf_main`). A gRPC client and server that
   send the synthetic payloads, in one of two modes:
   - **Local mode:** client and server in one process, over loopback. This isolates
     software overheads.
   - **Networked mode:** client and server on separate nodes. This includes the Linux
     network stack, NIC driver, NIC and network.

   You can set the number of connections, RPCs in flight, request/response delay
   distributions, and which service's payloads to send.
3. **Non-gRPC microbenchmarks** (`fleetbench/rpc/proto_main_random_tput*`,
   `test_all_proto_runtimes`). They run the serialization → compression → encryption
   chain without gRPC or networking, to stress the accelerators directly.

## Repository layout

| Path | Contents |
|---|---|
| `fleetbench/rpc/` | Traffic driver, gRPC client/server, microbenchmarks |
| `fleetbench/rpc/protos/` | Synthetic payloads |
| `third_party/grpc-public/` | gRPC v1.64.1 with hooks for the serialization and compression accelerators |
| `third_party/sharedapi/` | Accelerator API and accelerator scheduler (Bazel repo `@local_rocc`) |
| `third_party/HyperCompressBench/` | HyperCompressBench, the source of the payload string data |
| `toolchain/` | x86_64 and riscv64 GCC toolchain definitions for Bazel |
| `marshal-configs/` | Build/run scripts for x86 and FireMarshal workloads for RISC-V |

The build also fetches two forks: protobuf v26.1 with accelerator descriptors
(`sagark/protobuf-library-for-accel-ae`), and BoringSSL with an AES accelerator hook.

## Building

HyperRPCBench builds with Bazel 6.4.0, with Bzlmod disabled (set in `.bazelrc`). The
`chipyard` build config (`--config=chipyard`) selects the toolchains in `toolchain/`:
- **x86:** GCC from `$CONDA_PREFIX`.
- **RISC-V:** `riscv64-unknown-linux-gnu` GCC from `$RISCV`.

The shell fragments in `marshal-configs/common-*.sh` collect the usual flag sets: base
flags, the RISC-V cross-compile, and enabling all accelerators.

Accelerator use and the scheduling policy are chosen at compile time:

| Define | Effect |
|---|---|
| `USE_PROTO_SER_ACC`, `USE_PROTO_DES_ACC` | Protobuf (de)serialization accelerator |
| `USE_COMPRESS_ACC`, `USE_DECOMPRESS_ACC` | Compression accelerator |
| `USE_ENCRYPT_ACC`, `USE_DECRYPT_ACC` | AES accelerator (via BoringSSL) |
| `USE_REROCC`, `USE_MLOCK` | ReRoCC accelerator sharing, page pinning |
| `FCFS_SKIP` (and other `FCFS_*`) | Accelerator scheduling policy |
| `ACC_SPEEDUP=<n>` | Assumed accelerator speedup used by the scheduler |
| `USE_TLS` | Enable TLS (credentials in `marshal-configs/tlscreds/`) |

With no defines, everything runs on the CPU.

## Using HyperRPCBench with Chipyard

HyperRPCBench is meant to run on RISC-V SoCs generated with
[Chipyard](https://github.com/ucb-bar/chipyard), simulated in
[FireSim](https://github.com/firesim/firesim). In a Chipyard checkout, this repository
sits at `software/fleetbench`, and the accelerators are Chipyard generators.

A typical experiment:

1. **Build the SoC.** Generate a Chipyard SoC with the accelerators you want to study
   (protobuf, compression, AES, shared through ReRoCC) and build it for FireSim.
2. **Build the workload.** The FireMarshal workloads in `marshal-configs/` each define a
   `host-init` script:
   - `grpc-localhost.yaml`: local mode on one node.
   - `grpc-two-node.yaml`: networked mode on two nodes.
   - `grpc-base.yaml`: shared base image.

   The script cross-compiles `rpcperf_main` with Chipyard's RISC-V toolchain and the
   chosen accelerator defines, then copies the binary (and TLS credentials) into the
   Linux image overlay.
3. **Run.** Launch the FireMarshal image on FireSim:
   - **Local mode:** one simulated node.
   - **Networked mode:** two nodes connected by FireSim's simulated network.

   Spike can be used for functional testing. The run scripts in the overlay start the
   server and client, and FireMarshal collects `client.txt` and `server.txt` (throughput
   and latency statistics) as workload outputs.
4. **Compare.** Rebuild with different accelerator defines or scheduling policies and
   compare against the CPU-only build. The `*-x86/` folders in `marshal-configs/` run
   the same driver natively on x86 machines as a baseline.

## Payload string data

The HyperCompressBench data used in string fields is already embedded in
`fleetbench/rpc/protos/strings/`, so no extra step is needed to build. To regenerate
it:
1. Run `fleetbench/rpc/inject_hcb.py` against the `third_party/HyperCompressBench`
   submodule. It uses `fleetbench/rpc/mapping` to choose which HyperCompressBench file
   feeds each string field.
2. Run `protos/strings/htocc.sh`, then `htoextern.sh`. These split the generated headers
   into the `.h`/`.cc` pairs that Bazel builds.

## Citation

```
TODO: paper citation
```

## License

Apache-2.0, see `LICENSE`. Based on Fleetbench (Copyright The Fleetbench Authors).
Third-party components keep their own licenses: gRPC (Apache-2.0), protobuf
(BSD-3-Clause), BoringSSL (OpenSSL/ISC), HyperCompressBench (see its repository),
`concurrentqueue.h` (BSD/Boost).
