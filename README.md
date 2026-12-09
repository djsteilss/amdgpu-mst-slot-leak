# amdgpu: MST payload slot accounting leak after failed link training

After a failed DisplayPort link training on an MST link (dock with an MST hub), the amdgpu driver leaves
`payload_count` / `next_start_slot` of that connector's MST manager too high. Every later modeset on that
port places its streams past the stale slots, eventually beyond slot 63, and the monitors stay black while
all connector status reads healthy. Only a reboot (or another port) recovers. Seen on Linux 7.3.6.

**Already fixed upstream:** `drm/amd/display: Abort DPMS ON when enabling the link fails`
(mainline ece3dae13fb1, stable 7.3.8 as 4aa51b904cac). It stops the payload from being allocated at all after a
failed MST link enable. Kernels 7.3.0-7.3.7 are affected (regression from 843049bac7c0).

- `REPORT.md` - full report: system, debugfs evidence, kernel log, analysis.
- `upstream-4aa51b904cac-backport-7.3.6.patch` - the upstream fix; applies unchanged to v7.3.6.
- `superseded/` - my own earlier candidate fix (release the accounting in `deallocate_mst_payload()`), written before
  I found the upstream commit. Do not combine it with the upstream fix.
- `harness/` - user-space harness that runs the kernel functions involved, extracted unmodified from v7.3.6
  (`k_*.inc`, GPL-2.0 / MIT as in the kernel tree), with the hardware stubbed. `make test` runs stock vs patched.
  `stock-output.txt` / `patched-output.txt` are the results.

Status: v7.3.6 plus the upstream fix builds as a full `amdgpu.ko`. Not yet run on hardware here. The harness
exercises the leak and the superseded fix; it does not model the upstream change, which is in `link_set_dpms_on()`.
