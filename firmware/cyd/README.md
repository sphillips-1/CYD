# Standalone Goblin Village LCD-2 firmware

Build targets: `camp-s3-ant` and `camp-s3-cat`. King remains a separate device. Do not use legacy dashboard workflows to deploy this firmware.

Build with `pio run -d firmware/cyd -e camp-s3-ant -e camp-s3-cat` after restoring the private artwork inputs. The public repository intentionally excludes original and baked licensed artwork, including the embedded backdrop files, goblin_camp.bin, and generated animation arrays. Use the existing private staging area to restore these inputs; never commit them or device credentials. The checked-in local catalog preserves the stable save slots. The existing `animation_stills.py` script generates the build-time stills header.

## Recovery validation

Both targets compiled successfully with the pinned GCC 8.4.0 toolchain in normal Windows PowerShell. The staged card and release image checks passed. Application object sections and relocations match the archived builds; final binaries are not byte-for-byte identical. A managed-execution compiler launch error does not reproduce in the normal Windows terminal. No hardware was flashed or tested during recovery.

This recovery branch is not a deployment authorization. The CI runner must obtain private inputs and build and validate both targets before approved OTA deployments are enabled.
