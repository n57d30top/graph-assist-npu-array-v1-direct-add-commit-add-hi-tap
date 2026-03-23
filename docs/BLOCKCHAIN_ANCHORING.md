# Blockchain Anchoring

This repository is published as open source software. Copyright protection for software generally arises automatically; publishing a hash on-chain is best understood as evidence of existence and integrity, not as a substitute for legal advice, patent filing strategy, or jurisdiction-specific registration.

## Recommended anchor target

If you want one canonical on-chain anchor, use the SHA-256 of the release ZIP asset for a tagged release.

Why this is the best single file:

- it captures the exact published package users can download
- it is easier to verify later than a loose collection of source files
- it ties naturally to a Git tag, release page, and release notes

## Stronger evidence set

For a stronger provenance record, keep these three identifiers together:

1. the Git tag, for example `v0.1.0`
2. the Git commit SHA for that tag
3. the SHA-256 of the uploaded release ZIP asset

Optionally, also anchor the SHA-256 of the checksum file that lists the release asset hash.

## What not to anchor as the only proof

Avoid using only one small source file, the README, or a screenshot. Those do not capture the full release boundary well enough for later integrity checks.

## Verification workflow

1. Download the release ZIP from GitHub Releases.
2. Compute its SHA-256 locally.
3. Compare it to the checksum file included with the release.
4. Compare that digest to the value anchored on-chain.
