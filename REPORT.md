Title: MST payload slot accounting leaks after failed link training: streams allocated past slot 63, monitors black until reboot (DCN 3.5, Synaptics MST hub, DSC)

## Summary

After a failed DP link training on an MST link, `mgr->payload_count` / `mgr->next_start_slot` of that connector's `drm_dp_mst_topology_mgr` stay permanently too high. Every later modeset on that USB-C port allocates VC payloads starting at slot 32 instead of 1, so three streams end at slot 94 of a 63-slot MTP. The monitors stay black while the connectors report connected / enabled / DPMS On / link-status Good and DSC enabled. Unplug/replug and DPMS off/on do not recover it; the other USB-C port (its own mgr) works immediately; a reboot clears it.

## System

- Framework Laptop 13 (AMD Ryzen AI 300 Series), Ryzen AI 9 HX 370 / Radeon 890M, BIOS 04.02
- Kernel 7.3.6 (Arch-based distro build `7.3.6-15-omarchy`), linux-firmware 20261124, Mesa 26.3.1
- Compositor: Hyprland 0.57.2 (aquamarine 0.16.0), atomic KMS
- Dock: Dell Pro Smart Dock SD25 on USB-C DP alt mode, 2 lanes HBR3 (`DM_MST: DP14, 2-lane link detected`), Synaptics MST hub (branch OUI 90-cc-24, sw 9.4), dock firmware current per fwupd
- 3x Acer V277U 2560x1440 (two on DP at 75 Hz, one on the dock's HDMI port at 70 Hz, "DP LEGACY CONV"). Needs DSC on all three streams to fit.

## Broken state (`amdgpu_mst_topology`, connector 2)

```
payload_mask: 7, max_payloads: 4, start_slot: 1, pbn_div: 29
 # port vcpi  slots    pbn  dsc
 1    2    1  32 - 52   604   Y   Remote   V277U
 2    3    2  53 - 74   633   Y   Remote   V277U
 3    4    3  75 - 94   578   Y   Remote   V277U
payload table (DPCD 0x2c1..): 03 00 x31 | 01 x21 02 x11
```

Slots 1-31 are empty in the hub's table, VCPI 1 has 32-52, VCPI 2 only 53-63, VCPI 3 nothing.

After `dpms off` for all outputs the table goes to `payload_mask: 0` and all-zero; on `dpms on` the first stream is again allocated at `32 - 69` (pbn 1101, no DSC yet), then the final state above returns. So with zero payloads in the atomic state, `payload_count` is still non-zero and `next_start_slot` is still 31 too high (otherwise `drm_dp_add_payload_part1()` would have reset it to `start_slot`).

Same dock moved to the other USB-C port (connector 1), same session, seconds later:

```
payload_mask: 7, max_payloads: 4, start_slot: 1, pbn_div: 29
 1    2    1  23 - 43   604   Y
 2    3    2  01 - 22   633   Y
 3    4    3  44 - 63   578   Y
```

and all three monitors show a picture.

## Suspected trigger and leak path

31 slots = one uncompressed 2560x1440@60 stream on this link (pbn 891 / pbn_div 29), which is what the first modeset of a hotplug uses before DSC is enabled. At boot, with the dock already attached to that port, link training failed:

```
07:38:16.431 [drm] DM_MST: starting TM on aconnector: 00000000815ef8dd [id: 474]
07:38:16.436 [drm] DM_MST: DP14, 2-lane link detected
07:38:17.802 amdgpu 0000:c1:00.0: [drm] *ERROR* dpcd_set_link_settings:1123: core_link_write_dpcd (DP_DOWNSPREAD_CTRL) failed
07:38:17.825 amdgpu 0000:c1:00.0: [drm] *ERROR* dpcd_set_link_settings:1128: core_link_write_dpcd (DP_LANE_COUNT_SET) failed
07:38:17.848 amdgpu 0000:c1:00.0: [drm] *ERROR* dpcd_set_link_settings:1156: core_link_write_dpcd (DP_LINK_BW_SET) failed
   (the three lines above repeat 3 times)
07:38:19.549 amdgpu 0000:c1:00.0: [drm] perform_link_training_with_retries: Link(2) training attempt 4 of 4 failed @ rate(30) x lane(2) @ spread = 10 : fail reason:(1)
07:38:19.750 amdgpu 0000:c1:00.0: [drm] enabling link 2 failed: 15
07:38:19.843 amdgpu 0000:c1:00.0: [drm] *ERROR* Failure: unknown encoding format
07:38:19.869 [drm] DM_MST: stopping TM on aconnector: 00000000815ef8dd [id: 474]
07:38:21.347 [drm] DM_MST: starting TM on aconnector: 00000000815ef8dd [id: 474]
...
07:38:37.158 amdgpu 0000:c1:00.0: [drm] *ERROR* Failure: pbn_per_slot==0 not allowed. Cannot continue, returning DC_UNSUPPORTED_VALUE.
```

Reading v7.3.6 (master is the same in these functions):

1. `allocate_mst_payload()` (dc/link/link_dpms.c) first calls `dm_helpers_dp_mst_write_payload_allocation_table(..., true)` -> `drm_dp_add_payload_part1()`, which does `mgr->payload_count++; mgr->next_start_slot += payload->time_slots;` unconditionally (before its own port validation).
2. It then returns `DC_ERROR_UNEXPECTED` with "Failure: unknown encoding format" because `cur_link_settings` is empty after the failed training. That is the message logged at 07:38:19.843.
3. On teardown, `deallocate_mst_payload()` has the same check (`DC_LOG_DEBUG("Unknown encoding format")`, return `DC_ERROR_UNEXPECTED`) placed *before* `dm_helpers_dp_mst_update_mst_mgr_for_deallocation()`, the only caller of `drm_dp_remove_payload_part2()`, which is the only place the two counters are decremented.
4. Nothing else resets them: not `drm_dp_mst_topology_mgr_set_mst(false)`, not suspend/resume, only `drm_dp_mst_topology_mgr_init()`.

So one failed enable leaves the mgr with payload_count = 1 and next_start_slot = start_slot + 31 for the lifetime of the driver. I have not instrumented the kernel to confirm step 3 was the path taken; the arithmetic and the log line match. A second candidate on the same day is the dock cable being pulled about 15 s after a hotplug bring-up (11:41:06), but the first black-screen plug-in was on this port after the 07:38 failure.

Also worth noting: nothing validates `vc_start_slot + time_slots <= 63` at commit time, so the overflow is programmed silently and all status reads healthy.

## Expected

Counters stay consistent with the payloads actually allocated when an enable fails or the link is lost (e.g. undo the part1 accounting on the allocate error path / always run the mgr deallocation update, and/or reset the counters when MST is torn down on the mgr), and an allocation past the last slot is rejected or at least logged.

## Reproduction

Not reproducible on demand yet. Seen on the port that had the boot-time link training failure. I can test patches and can capture `drm.debug` logs if told which categories are useful.

## Model check

A small user-space model of just the counter arithmetic (`drm_dp_add_payload_part1`, `drm_dp_remove_payload_part2`, `dm_helpers_construct_old_payload`) plus the two early returns reproduces the observed numbers exactly: one failed 31-slot enable, torn down through the early return, then a normal hotplug gives first stream `32-69`, final `32-52 / 53-74 / 75-94`. In the model, running the mgr deallocation update on the unknown-encoding path of `deallocate_mst_payload()` (or undoing the accounting on the allocate error path) keeps the counters consistent; zeroing the counters in `set_mst(false)` does not, because streams torn down after the unplug still decrement (u8 underflow to 255).
