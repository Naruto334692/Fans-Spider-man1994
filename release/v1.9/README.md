# v1.9 combat animation routing patch

Incremental source patch for the v1.8 repository state. Apply its files over the v1.8 source tree; it is not a standalone Unreal project archive.

The TAR.XZ archive is split into four Base64 text parts: patch.part01.b64 through patch.part04.b64. Reassemble from the repository root:

    python Scripts/reassemble_v19_patch.py --parts release/v1.9

The script verifies SHA-256, XZ/TAR integrity and required source files. See RELEASE_NOTES_v1.9_RU.md, TEST_RESULTS.md and SHA256SUMS.

Assign actual AnimMontage assets and verify compatible Skeleton/AnimBP slots in Unreal Editor. No animation assets are bundled.
