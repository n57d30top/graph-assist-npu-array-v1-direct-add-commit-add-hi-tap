# NPU Array V1 Add-Hi-Tap Backend Closure Targets, 22 March 2026

## Scope

This brief freezes the remaining physical closure targets on the promoted `add_hi_tap` mainline:

- `mutation:alpha:npu_array_v1:operand-bank-shell-readback-thin-lane-observe-tap-direct-add-commit-add-hi-tap`

Evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-backend-closure-target-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-placement-spread-alpha-comparison-latest.json`
- `artifacts/plans/npu-array-v1-mainline-add-hi-tap-physical-forensics-2026-03-22.md`

## Hard Readout

Frozen mainline:

- run root: `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41`
- `HPWL = 10937.14 um`
- `Average sink wire length = 312.92 um`
- placement slack band roughly `-3.00 .. -3.32 ns`
- post-PNR setup WNS `-7.9335 ns`
- `459` setup violations
- final antenna table: `0` offenders

## Remaining Transient Low-Metal Hotspots

The surviving physical pressure is concentrated on a narrow met3 hold-buffer cluster:

- `cmd_data[10] -> hold233/A`
- `cmd_addr[0] -> hold228/A`
- `cmd_data[4] -> hold231/A`
- `cmd_data[13] -> hold234/A`
- `cmd_data[15] -> hold232/A`
- `cmd_data[14] -> hold227/A`

All six hotspots are visible in the live OpenLane log as transient `P/R > 1.0` command-shell legs before later cleanup.

## Interpretation

This is no longer a branch-search or config-spread problem.

The promoted branch already wins the best available global trade:

- setup is better than the later placement-only descendants
- sink is dramatically better than all placement-spread descendants
- final antenna is already clean

What remains is a compact backend locality problem around the command-data shell and one `cmd_addr[0]` leg.

## Next Physical Work

If this line moves again, it should not be another RTL family.

It should be exactly one backend-oriented closure slice on the frozen branch:

1. inspect the placement/routing neighborhood around `hold233`, `hold228`, `hold231`, `hold234`, `hold232`, and `hold227`
2. verify whether those six legs share one narrow routing corridor or one poor clustering zone
3. if so, try only one physical fix round targeted at that locality

## Decision

- keep the promoted `add_hi_tap` branch frozen
- keep search closed
- treat the six `cmd_data[*]` / `cmd_addr[0]` transient hotspot legs as the only justified next backend targets

