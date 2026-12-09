# amdgpu: MST payload slot accounting leak after failed link training

After a failed DisplayPort link training on an MST link (dock with an MST hub), the amdgpu driver leaves
`payload_count` / `next_start_slot` of that connector's MST manager too high. Every later modeset on that
port places its streams past the stale slots, eventually beyond slot 63, and the monitors stay black while
all connector status reads healthy. Only a reboot (or another port) recovers. Seen on Linux 7.3.6; the code
is the same in mainline as of 2026-12-09.

- `REPORT.md` - full report: system, debugfs evidence, kernel log, analysis.
- `0001-...patch` - candidate fix (3 lines in `deallocate_mst_payload()`), against v7.3.6.
- `harness/` - user-space harness that runs the kernel functions involved, extracted unmodified from v7.3.6
  (`k_*.inc`, GPL-2.0 / MIT as in the kernel tree), with the hardware stubbed. `make test` runs stock vs patched.
  `stock-output.txt` / `patched-output.txt` are the results.

Status: the patch is compile-tested as a full `amdgpu.ko` against 7.3.6 and passes the harness. It has not
been run on hardware yet.
