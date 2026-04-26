# LZ Compression Project

University project implementing LZ-style compression with suffix array + LCP
for LPF (longest previous factor) lookup.

## Files

- `lz_comp.hpp` - compressor/decompressor (`(from, len, next_symbol)` blocks)
- `suffix_array.hpp` - DC3/Karkkainen-Sanders suffix array + LCP
- `main.cpp` - demo: compress `inp.txt`, verify round-trip, write `out.txt`

## Build and run

```bash
g++ -std=c++20 -O2 main.cpp -o app
./app
```

## Notes

- Demo uses `LZ<std::uint8_t>` with `K = 255` (full byte range).
- Input is read in binary mode from `inp.txt`.
- `out.txt` stores `from len next_symbol`, where `next_symbol` is written as an integer byte value (`0..255`).
- Decompressor validates block indices and throws on invalid blocks.
