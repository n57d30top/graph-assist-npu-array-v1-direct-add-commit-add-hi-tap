# Manifest

## Required technical files

- `rtl/graph_assist_npu_array_v1_direct_add_commit_add_hi_tap.v`
- `verification/npu_array_v1_tb.cpp`
- `verification/npu_array_v1_formal.sv`
- `verification/npu_array_v1.sby`

## Helpful provenance files

- `metadata/graph_assistive_policy_schema.ts`
- `metadata/npu-array-v1-add-hi-tap-backend-handoff-packet.json`
- `metadata/npu-array-v1-add-hi-tap-backend-closure-target.json`
- `metadata/remote-report-manifest.json`
- `docs/npu-array-v1-add-hi-tap-backend-handoff-packet.md`
- `docs/npu-array-v1-add-hi-tap-backend-closure-targets.md`

## Physical evidence files

- `reports/12-openroad-staprepnr__summary.rpt`
- `reports/39-openroad-checkantennas__antenna_summary.rpt`
- `reports/43-openroad-repairantennas__antenna_summary.rpt`
- `reports/48-openroad-checkantennas-1__antenna_summary.rpt`
- `reports/57-openroad-stapostpnr__summary.rpt`
- `reports/openlane.log`

## Why these files

- The RTL file is the exact promoted branch payload.
- The verification files are the minimum set to reproduce simulation and formal checks.
- The handoff and target files explain what the branch is and what the backend results mean.
- The report set captures the pre-PNR, post-PNR, and antenna evidence for the frozen run.
