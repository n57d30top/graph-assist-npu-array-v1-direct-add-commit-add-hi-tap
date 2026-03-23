# Graph-Assist NPU Array V1

Curated open-source export for the frozen `direct-add-commit-add-hi-tap` branch of the Sovryn NPU Array V1 line.

This repository packages the exact self-contained RTL candidate, basic verification harnesses, and the most relevant physical-design evidence from the promoted backend run.

## Included

- self-contained RTL for the promoted candidate
- Verilator smoke test
- SymbiYosys formal harness
- compact metadata and handoff notes
- key OpenLane timing and antenna reports from the frozen run

## Canonical references

- candidate: `silicon-candidate:a086bece-9072-48c3-b99f-c7d9cdec16ad`
- mutation: `mutation:alpha:npu_array_v1:operand-bank-shell-readback-thin-lane-observe-tap-direct-add-commit-add-hi-tap`
- frozen run: `graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41`

## Repository layout

- `rtl/` promoted RTL payload
- `verification/` simulation and formal harnesses
- `metadata/` machine-readable provenance and report mapping
- `reports/` selected OpenLane outputs
- `docs/` operator-facing notes and anchoring guidance

## Quick start

```bash
verilator --cc rtl/graph_assist_npu_array_v1_direct_add_commit_add_hi_tap.v --exe verification/npu_array_v1_tb.cpp --top-module sovryn_pan_stem_npu_array_top
make -C obj_dir -f Vsovryn_pan_stem_npu_array_top.mk Vsovryn_pan_stem_npu_array_top
./obj_dir/Vsovryn_pan_stem_npu_array_top
```

## Formal check

```bash
sby -f verification/npu_array_v1.sby
```

## Release provenance

For the cleanest reproducible public checkpoint, use a tagged GitHub release plus the uploaded release ZIP asset.

If you want to anchor the release on an L2 chain, the best single digest to store is the SHA-256 of that release ZIP asset. For stronger evidence, keep the release tag, commit SHA, and ZIP SHA-256 together. Details are in `docs/BLOCKCHAIN_ANCHORING.md`.

Anchored release:

- release tag: `v0.1.0`
- release ZIP: `graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-v0.1.0.zip`
- SHA-256: `1da013937275b162f1022d6bd1330608566b102fd3afc5f6cdcff419da54a191`
- Base L2 transaction: `0x13ff9283f4d2ce6b9c81dd4502985ff56e23ba4a27bb09ddbe138a88543b7f95`
- explorer: `https://basescan.org/tx/0x13ff9283f4d2ce6b9c81dd4502985ff56e23ba4a27bb09ddbe138a88543b7f95`

The release ZIP is also kept in this repository as a convenience snapshot under `release-assets/`.

## Notes

- metadata copied from the source workspace was lightly sanitized to replace local absolute paths with placeholders
- `OPEN_SOURCE_NOTES.md` lists remaining publication decisions and caveats
- the repository uses a dual-license model described in `LICENSE`
