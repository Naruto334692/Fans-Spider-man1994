# v1.5 incremental patch

The full patch is split into four Base64 text chunks: `patch.part01.b64` through `patch.part04.b64`. From the repository root, rebuild and verify the TAR.XZ archive with:

```bash
python Scripts/reassemble_v15_patch.py --parts release/v1.5 --output WebCityChronicles_v1.5_incremental_patch.tar.xz
```

Expected SHA-256: `185636aef2745dcd94f67a0bc53873b0c2024cb3f22d5bd88f595b4918a9771e`.

Apply the patch over a restored full v1.3 source snapshot. The patch contains the v1.4 combat policy update and the v1.5 Unreal component adapter, but it is not a complete standalone Unreal project archive.

Unreal Engine 5.3 build/PIE remains unverified. See `RELEASE_NOTES_v1.5_RU.md` and `TEST_RESULTS.md`.
