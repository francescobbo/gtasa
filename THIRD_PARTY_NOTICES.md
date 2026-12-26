# Third-party notices

The project's own contributions are dedicated under CC0 1.0 Universal (`LICENSE`).
The following components and reconstructed material have separate provenance.

## Bundled libraries

- `third_party/zlib-1.1.3/` — zlib 1.1.3. License terms are in
  `third_party/zlib-1.1.3/README` and the source headers.
- `third_party/libpng-1.0.12/` — libpng 1.0.12. License terms are in
  `third_party/libpng-1.0.12/LICENSE`.
- `third_party/jpeg-6b/` — Independent JPEG Group jpeg-6b. License terms are in
  `third_party/jpeg-6b/README` and the source headers.
- `tools/vc6/include/` — minimal C89 headers written for this project.

## Reconstructed from the original executable

- `third_party/rw-asm/` — RenderWare 3.6 hand-written assembly reconstructed from
  the original binary. RenderWare is proprietary technology; no upstream license is
  granted here.
- `third_party/hasp/` — reconstructed source for the unused Aladdin HASP API found
  in the original executable. The raw `_HaspCore` bytes (`core.bin`) are not
  included in this repository.
- `src/**/*Data.inc` and other extracted tables/constants describe data from the
  original game binary and remain subject to the rights of their original owners.

## Original game

No copy of the game executable, game assets, or game content is included. See the
legal notice in `README.md`.
