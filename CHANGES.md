# Changes

## 0.0.2

- **`Fonts.width` and `Style.letter` now fail with `Unmeasured`** for a letter the table lacks, as everything else does. Before, the first counted it as half an em and the second as nothing, against what the README said. If you call them, add a `?` or a
  `catch`.

## 0.0.1

- The first version.
