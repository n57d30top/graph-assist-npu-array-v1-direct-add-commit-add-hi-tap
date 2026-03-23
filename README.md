## Graph-Assist NPU Array V1 Direct Add Commit Add Hi Tap

This bundle is a curated open-source export for the frozen `direct-add-commit-add-hi-tap` NPU Array V1 line.

Included:

- the exact self-contained RTL candidate used for the promoted branch
- a C++ Verilator smoke test
- a SymbiYosys formal harness
- backend handoff notes and compact machine-readable metadata
- the key OpenLane report artifacts for the frozen run

Reference IDs:

- candidate: `silicon-candidate:a086bece-9072-48c3-b99f-c7d9cdec16ad`
- mutation: `mutation:alpha:npu_array_v1:operand-bank-shell-readback-thin-lane-observe-tap-direct-add-commit-add-hi-tap`
- frozen run: `graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-2026-03-22T14-14-52-fetch-2026-03-22T14-29-41`

Quick start:

```bash
verilator --cc rtl/graph_assist_npu_array_v1_direct_add_commit_add_hi_tap.v --exe verification/npu_array_v1_tb.cpp --top-module sovryn_pan_stem_npu_array_top
make -C obj_dir -f Vsovryn_pan_stem_npu_array_top.mk Vsovryn_pan_stem_npu_array_top
./obj_dir/Vsovryn_pan_stem_npu_array_top
```

Formal:

```bash
sby -f verification/npu_array_v1.sby
```

The copied metadata was lightly sanitized to replace local repo and runner absolute paths with placeholders.
Review [OPEN_SOURCE_NOTES.md](/C:/claude/SovrynClean/outputs/share/graph-assist-npu-array-v1-direct-add-commit-add-hi-tap-open-source-20260323/OPEN_SOURCE_NOTES.md) before publishing.
