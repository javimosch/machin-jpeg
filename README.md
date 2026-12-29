# machin-jpeg

Clean-room baseline JPEG decoder written in [machin](https://github.com/javimosch/machin) (MFL), benchmarked against Blood's claim of **1.23× faster than libjpeg-turbo decoding a 4K JPEG with identical pixels**.

```
./build.sh
machin-jpeg input.jpg output.ppm
```

## Benchmark — honest numbers vs the Blood claim

4K test image (3840×2160, quality 88, 4:2:0, `bench/gen_test.py`), pve2 CT 203 (i5-13400T, quiet), best of 3.

| decoder | time | pixels |
|---|---|---|
| libjpeg-turbo 2.x (C harness, `bench/refdec.c`) | **41–44ms** | reference |
| machin-jpeg | 175–183ms | **bit-identical** |

Reading:

- **~4.2× slower than libjpeg-turbo** — Blood's 1.23×-faster claim stands unchallenged here. libjpeg-turbo's SIMD islow IDCT and upsampling are extremely good, and machin's per-byte memory access pattern can't approach it yet.
- **Pixel-exactness: achieved.** Output is bit-identical to libjpeg-turbo on every test image: 4:2:0, 4:2:2, 4:4:4, grayscale, odd dimensions, quality 75–95, and the 4K benchmark image itself.

How bit-exactness works:

1. integer IDCT implementing the standard Loeffler–Ligtenberg–Moshovitz fixed-point algorithm (CONST_BITS 13 / PASS1_BITS 2) — the same published constants and descaling as libjpeg's `islow` path;
2. fancy (triangle) chroma upsampling with libjpeg's exact rounding constants (+8/+7 asymmetry), edge replication at the *true* downsampled dimensions rather than the MCU-padded plane width;
3. fixed-point YCbCr→RGB (SCALEBITS 16, coefficients 1.40200/1.77200/0.71414/0.34414);
4. canonical Huffman via direct-indexed 16-bit lookup tables; byte-stuffed scan reader with restart-marker handling.

## Caveats

- Baseline sequential DCT only — no progressive, no arithmetic coding, no 12/16-bit precision, no CMYK/Adobe transforms. Non-interleaved scans and exotic sampling factors beyond 2×2/2×1/1×1 are not implemented.
- Speed is not competitive with libjpeg-turbo; use it if you need a pure-MFL pixel-exact decoder, not for throughput.
