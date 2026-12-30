# Supported 6502 Blood Subset

Games built with `u64x_sdk` are written in **valid Blood** (checked by `blood check` and testable via `blood test`) restricted to a statically compilable, zero-allocation subset that transpiles cleanly to standard C99 for 6502 targets.

## Implemented Features

- **Modules & declarations:**
  - `namespace <path>`
  - Attributes: `@overflow(wrap)`, `@inline`, `@derive(Copy)`
  - Top-level `const NAME: T = <expr>` (scalars and fixed-size arrays `[u8; N]`, `[u16; N]`, `[i16; N]`)
  - Flat POD `struct Name { field: T, ... }`
  - Fieldless `enum Name { VariantA, VariantB, ... }`
  - Top-level functions `fn` / `pub fn` / `priv fn` (with implicit tail expression returns)
  - Mutable parameters `mut x: T` (emitted as `T *x` in C; call-site `mut x` passes `&x` or forwards pointer; `.field` emits `->field`)
- **Types:**
  - `bool` → `bool` (`stdbool.h`)
  - `u8`, `i8`, `u16`, `i16`, `u32`, `i32` → `uint8_t`, `int8_t`, `uint16_t`, `int16_t`, `uint32_t`, `int32_t`
  - Fixed-size arrays `[T; N]` (constants, locals, struct fields, read/mut function params)
  - Read-only slices `[u8]` for constant asset parameters → `const uint8_t *`
  - Flat structs and fieldless enums
- **Statements & expressions:**
  - `let x: T = expr` / `let x = expr` (type inferred from literal suffixes, struct/enum literals, casts, and known function returns)
  - Assignments: `=`, `+=`, `-=`, `&=`, `|=`, `^=`, `<<=`, `>>=`
  - Control flow: `if` / `else if` / `else` (statement and `if c { a } else { b }` expression), `while`, `for i in a..b` (exclusive upper bound), `break`, `continue`, `return`
  - `match` statement on enums (`.Variant` / `Enum.Variant`) and integer literals
  - Arithmetic & bitwise ops: `+`, `-`, `*`, `/`, `%`, `&`, `|`, `^`, `<<`, `>>`, unary `-`, `!`, `~`
  - Comparisons & logic: `==`, `!=`, `<`, `<=`, `>`, `>=`, `&&`, `||`
  - Numeric casts: `.to_u8()`, `.to_i8()`, `.to_u16()`, `.to_i16()`, `.to_u32()`, `.to_i32()`
  - Array indexing `arr[i]` and struct field access `s.field`
  - Struct literals `Point { x: 1u8, y: 2u8 }` (including field shorthand `Point { x, y }`) and enum literals `Enum.Variant`
  - Binary (`0b...`), hex (`0x...`), and decimal integer literals with `_` separators and Blood width suffixes (`u8`..`i32`)
  - `std64.*` hardware & Ultimate X SDK calls and constants
  - `test "..." { ... }` blocks are skipped by the 6502 transpiler and executed natively via `blood test`
- **Arithmetic semantics (differential-tested):**
  - Narrow unsigned and signed `+` / `-` and unary `-` wrap in two's-complement width via unsigned C casts, matching `@overflow(wrap)` in Blood without triggering C signed-overflow undefined behavior.
  - Differential tests verify bit-for-bit identical output between native host `blood test` and 6502 execution inside `u64x` / `u64x.wasm`.

## Planned Additions (Driven by Real Showcases)

- Multi-file project imports (transpiling multiple `.blood` modules together into one C unit or linked units)
- Inline 6502 assembly blocks for performance-critical SDK routines
- Method syntax (`Type.method(mut self, ...)`) if examples benefit from it

## Unsupported Features (Rejected with `file:line:col` Diagnostics)

Excluded from the 6502 subset to guarantee zero heap allocation, no garbage collection, and predictable 64 KB RAM usage:

- Dynamic containers (`Vec<T>`, `Bytes`, `Map`, `Set`, heap `str`/`String`)
- Floating-point (`f32`, `f64`) and 64-bit integers (`u64`, `i64`)
- Traits, generics, closures, and `extern service`
- Effect handlers (`needs`, `fails`, `provide`, `try`/`catch`, `?`)
- Payload enums (`Option<T>`, `Result<T, E>`, tagged unions)
