# eBPF Packet Filtering Demo (AccuKnox Assignment)

This repository demonstrates packet filtering using Linux eBPF.

## Problem Statements Covered
1. Drop TCP packets on a configurable port using XDP
2. Port value configurable from userspace using BPF maps
3. Explanation of Go concurrency snippet (in docs)

## Why XDP?
- Runs at NIC level
- Faster than iptables
- Zero context switch

## Requirements
- Linux Kernel >= 5.8
- clang, llvm, libbpf
- Root access

## Build
```bash
make


---


```md
## Design Explanation

### Packet Filtering
XDP allows packet inspection at the earliest point in the kernel networking stack.

### Userspace Configuration
A BPF map is used to dynamically configure the blocked port without reloading the program.

### Process-Based Filtering
Process-based filtering cannot be done in XDP since process context is unavailable.
This requires cgroup socket hooks.

### Performance
XDP outperforms iptables and Netfilter due to reduced overhead.
