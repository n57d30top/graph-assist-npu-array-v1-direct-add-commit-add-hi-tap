# NPU Array V1 Add-Hi-Tap Backend Handoff Packet, 23 March 2026

## Scope

This packet is the final operator-facing handoff for the frozen promoted closure branch:

- `mutation:alpha:npu_array_v1:operand-bank-shell-readback-thin-lane-observe-tap-direct-add-commit-add-hi-tap`

It is not a new search wave. It packages the already-proven mainline into one backend-target brief for the next native Alpha/OpenLane closure round.

Evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-backend-handoff-packet-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-backend-closure-target-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-placement-hotspot-forensics-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-hold-corridor-geometry-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-hold-corridor-neighborhood-latest.json`

## Frozen Mainline

Run root:

- `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41`

Closure baseline:

- `HPWL = 10937.14 um`
- `Average sink wire length = 312.92 um`
- placement slack band roughly `-3.00 .. -3.32 ns`
- post-PNR setup WNS `-7.9335 ns`
- `459` setup violations
- final antenna table: `0` offenders
- total wire length `70194 um`
- low-metal share `91.59%`

## Native Reports To Use

- `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41/remote-reports/openlane.log`
- `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41/remote-reports/57-openroad-stapostpnr__summary.rpt`
- `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41/remote-reports/48-openroad-checkantennas-1__antenna_summary.rpt`
- `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41/remote-reports/39-openroad-checkantennas__antenna_summary.rpt`
- `outputs/runtime/silicon-openlane-live-materialization/direct-alpha-runs/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41/remote-reports/43-openroad-repairantennas__antenna_summary.rpt`

## Backend Target Set

Priority order:

1. `cmd_data[10] -> hold233/A / met3 / P/R 1.25`
2. `cmd_addr[0] -> hold228/A / met3 / P/R 1.23`
3. `cmd_data[4] -> hold231/A / met3 / P/R 1.20`
4. `cmd_data[13] -> hold234/A / met3 / P/R 1.16`
5. `cmd_data[15] -> hold232/A / met3 / P/R 1.16`
6. `cmd_data[14] -> hold227/A / met3 / P/R 1.04`

Target cells:

- `hold233`
- `hold228`
- `hold231`
- `hold234`
- `hold232`
- `hold227`

Corridor interpretation:

- the six targets appear contiguously in the transient antenna ranking
- all six stay on `met3`
- five are `cmd_data[*]`
- one is `cmd_addr[0]`
- zero are `cmd_opcode[*]`

That means the next backend round should treat them as one compact command-shell corridor, not six unrelated hotspots.

Geometry:

- `minX = 551540`
- `maxX = 554760`
- `minY = 239360`
- `maxY = 353600`
- `spanX = 3220`
- `spanY = 114240`

The physical picture is therefore a narrow vertical corridor, not a broad shell cloud.

Locality note:

- `hold227` is the only width-expanding leg
- it sits beside `input9` and `input11`, unlike the five-cell spine legs
- if one local intervention is attempted first, `hold227` is the strongest starting point

## Exact Next Backend Round

1. Inspect placement locality around the six target hold cells on the frozen mainline.
2. Confirm whether they share one narrow met3 corridor or one poor local buffering zone.
3. Apply only one native backend intervention on that corridor.
4. Re-run against the frozen `add_hi_tap` baseline.

## Hard Guardrails

- no new RTL mutation family
- no new config-only spread/locality wave
- no HPWL-only promotion
- no branch comparison against older negative side lines instead of the frozen mainline

## Decision

Search is closed.

The only justified next move is one physical backend round on the six-leg command-data / command-address hotspot set of the frozen `add_hi_tap` branch.

## Update After The Hold227 Width-Relief Probe On 23 March 2026

Additional evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-hold227-width-relief-wave-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-hold227-width-relief-wave-verifications-latest.json`
- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-hold227-width-relief-alpha-comparison-latest.json`
- `artifacts/plans/npu-array-v1-mainline-add-hi-tap-hold227-width-relief-wave-2026-03-23.md`

Result:

- `hold227` remains the only width-expanding leg
- the native width-relief probe improves sink from `312.92 um` to `247.11 um`
- but regresses HPWL from `10937.14 um` to `12180.37 um`
- regresses setup WNS from `-7.9335 ns` to `-8.5081 ns`
- regresses setup violations from `459` to `504`
- stays final antenna-clean

Operational consequence:

- `hold227` is still the best first local probe point for native backend inspection
- but a standalone width-relief move on that leg is now closed as negative evidence
- the backend handoff remains frozen on the original `add_hi_tap` mainline rather than the width-relief derivative

## Update After The Direct Native Hold227 Spine ECO On 23 March 2026

Additional evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-hold227-native-eco-alpha-comparison-latest.json`
- `artifacts/plans/npu-array-v1-mainline-add-hi-tap-hold227-native-eco-2026-03-23.md`

Exact native move:

- `hold227`: `(554760, 242080)` -> `(551540, 242080)`

Measured result on the naked post-route OpenROAD path:

- total wire delta `0 um`
- `met3` delta `0 um`
- `cmd_data[14]` delta `0 um`
- `cmd_addr[0]` delta `0 um`
- final antenna delta `0 / 0`

Operational consequence:

- the direct native `hold227` spine move is now also closed as negative evidence
- `hold227` remains the visible width outlier but not a useful standalone backend lever
- the handoff stays frozen on the original `add_hi_tap` mainline, with no new `hold227`-specific branch justified

## Update After The Direct Native Corridor-Cluster ECO On 23 March 2026

Additional evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-corridor-cluster-native-eco-alpha-comparison-latest.json`
- `artifacts/plans/npu-array-v1-mainline-add-hi-tap-corridor-cluster-native-eco-2026-03-23.md`

Exact native move:

- `hold227`: `(554760, 242080)` -> `(551540, 242080)`
- `input9`: `(555680, 239360)` -> `(552920, 239360)`
- `input11`: `(555680, 244800)` -> `(552920, 244800)`

Measured result on the naked post-route OpenROAD path:

- total wire delta `0 um`
- `met3` delta `0 um`
- `cmd_data[13]` delta `0 um`
- `cmd_data[14]` delta `0 um`
- `cmd_data[15]` delta `0 um`
- `cmd_addr[0]` delta `0 um`
- final antenna delta `0 / 0`

Operational consequence:

- the whole lower-corridor local cluster move is now also closed as negative evidence
- the handoff stays frozen on the original `add_hi_tap` mainline
- no further small local corridor-compaction variant is justified from this branch

## Update After The Lower-Corridor Pre-Route ECO On 23 March 2026

Additional evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-lower-corridor-preroute-eco-alpha-comparison-latest.json`
- `artifacts/plans/npu-array-v1-mainline-add-hi-tap-lower-corridor-preroute-eco-2026-03-23.md`

Stage-correct intervention:

- on `33-openroad-detailedplacement`, only `input9` and `input11` exist from the intended lower-corridor local pocket
- `hold227`, `ANTENNA_30`, and `ANTENNA_fanout58_A` do not yet exist on that earlier DB

Measured result on the earlier-stage route probe:

- components remain `5466`
- nets remain `1273`
- pin-access groups change only `956 -> 957`
- the six target hot nets still do not receive detailed routes
- antenna remains `11` net / `11` pin violations

Operational consequence:

- the earlier-stage lower-corridor pre-route branch is also closed as negative evidence
- the handoff remains frozen on the original `add_hi_tap` mainline
- no further small scripted corridor move is justified, whether on the routed DB or the earlier detailed-placement DB

## Update After The Lower-Pocket Routed ECO On 23 March 2026

Additional evidence:

- `outputs/runtime/silicon-mutation-waves/npu-array-v1-mainline-add-hi-tap-lower-pocket-reroute-eco-alpha-comparison-latest.json`
- `artifacts/plans/npu-array-v1-mainline-add-hi-tap-lower-pocket-reroute-eco-2026-03-23.md`

Exact native intervention:

- moved the whole movable lower pocket around `hold227`, `input9`, `input10`, `input11`, `output33`, `ANTENNA_30`, and `ANTENNA_fanout58_A`
- left the local tapcells untouched because they are locked on the DB

Measured result on the naked post-route OpenROAD path:

- components remain `7271`
- nets remain `1516`
- pin-access groups change only `2463 -> 2461`
- total wire remains `70177.25 um`
- `met3` remains `2768.50 um`
- `cmd_data[13]`, `cmd_data[14]`, `cmd_data[15]`, and `cmd_addr[0]` remain unchanged
- final antenna remains `0 / 0`

Operational consequence:

- even the whole movable lower pocket is now closed as negative native evidence
- the handoff remains frozen on the original `add_hi_tap` mainline
- no further scripted lower-pocket or corridor-compaction move is justified from this branch

