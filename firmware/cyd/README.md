# Standalone Goblin Village LCD-2 firmware

Build targets: `camp-s3-ant` and `camp-s3-cat`. King remains a separate device. Do not use legacy dashboard workflows to deploy this firmware.

Build with `pio run -d firmware/cyd -e camp-s3-ant -e camp-s3-cat` after restoring the private artwork inputs. The public repository intentionally excludes original and baked licensed artwork, including the embedded backdrop files, goblin_camp.bin, and generated animation arrays. Use the existing private staging area to restore these inputs; never commit them or device credentials. The checked-in local catalog preserves the stable save slots. The existing `animation_stills.py` script generates the build-time stills header.

This recovery branch is not a deployment authorization. Fresh builds were blocked by the local compiler environment; archived image checks and console tests passed. A clean build with the private inputs is required before automated OTA is enabled.
