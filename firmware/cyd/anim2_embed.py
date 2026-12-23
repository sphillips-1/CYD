"""Generate the optional private LCD-2 fallback from an ATK1 card bundle."""
import sys
import zlib
from pathlib import Path

raw = Path(sys.argv[1]).read_bytes()
if not raw.startswith(b"ATK1") or len(raw) > 2 * 1024 * 1024:
    raise ValueError("Expected ATK1 card data")
out = Path(__file__).parent / ".pio" / "anim2_private.inc"
out.parent.mkdir(exist_ok=True)
compressed = zlib.compress(raw, 9)
with out.open("w") as f:
    print(f"static constexpr size_t expandedSize = {len(raw)};", file=f)
    print("static const uint8_t compressed[] = {", file=f)
    for i in range(0, len(compressed), 32):
        print(",".join(map(str, compressed[i:i+32])) + ",", file=f)
    print("};", file=f)
