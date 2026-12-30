# Supported 6502 Blood Subset (`sdk`)

Games built with `u64x_sdk` are written in **valid Blood** (checked by `blood check` and testable via `blood test`) restricted to a statically compilable, zero-allocation subset that transpiles cleanly to C99 for 6502 targets.

## Supported Features (Milestone 0)

- **Modules & declarations:**
  - `namespace <path>`
  - Top-level `const NAME: T = <expr>` (scalars and fixed-size arrays `[u8; N]`, `[u16; N]`, `[i16; N]`)
  - Flat POD `struct Name { field: T, ... }`
  - Fieldless `enum Name { VariantA, VariantB, ... }`
  - Top-level functions `fn` / `pub fn` / `priv fn` (with optional `@overflow(wrap)` / `@inline` attributes)
  - Mutable parameters `mut x: T` (passed by pointer in C; call-site `mut x` passes `&x` or forwards pointer)
- **Types:**
  - `bool` → `bool` (`stdbool.h`)
  - `u8`, `i8`, `u16`, `i16`, `u32`, `i32` → `uint8_t`, `int8_t`, `uint16_t`, `int16_t`, `uint32_t`, `int32_t`
  - Fixed-size arrays `[T; N]` (constants, locals, struct fields)
  - Read-only slices `[u8]` for constant asset parameters → `const uint8_t *`
  - Flat structs and fieldless enums
- **Statements & expressions:**
  - `let x: T = expr` / `let x = expr` (locals are mutable in Blood)
  - Assignments: `=`, `+=`, `-=`, `&=`, `|=`, `^=`, `<<=`, `>>=`
  - Control flow: `if` / `else if` / `else`, `while`, `for i in a..b` (exclusive upper bound), `break`, `continue`, `return`
  - `match` on enums and integer literals (statement or expression)
  - Arithmetic & bitwise ops: `+`, `-`, `*`, `/`, `%`, `&`, `|`, `^`, `<<`, `>>`, unary `-`, `!`, `~`
  - Comparisons & logic: `==`, `!=`, `<`, `<=`, `>`, `>=`, `&&`, `||`
  - Numeric casts: `.to_u8()`, `.to_i8()`, `.to_u16()`, `.to_i16()`, `.to_u32()`, `.to_i32()`
  - Array indexing `arr[i]` and struct field access `s.field`
  - Struct literals `Point { x: 1u8, y: 2u8 }` and enum literals `.Variant` / `Enum.Variant`
  - `std64.*` hardware & Ultimate X SDK calls
  - Inline 6502 assembly via `std64.asm6502("...")` (emitted as backend asm block)
- **Arithmetic semantics (differential-tested):**
  - Unsigned arithmetic wraps modulo $2^N$ (matches `@overflow(wrap)` in Blood and C99 unsigned arithmetic).
  - Signed narrowing/widening casts preserve two's-complement bit patterns identically between native `blood test` and transpiled 6502 C.

## Unsupported Features (Rejected with `file:line:col` Diagnostics)

The following Blood features are intentionally excluded from the 6502 subset to guarantee zero heap allocation, no GC, and predictable RAM footprint:

- Dynamic containers (`Vec<T>`, `Bytes`, `Map`, `Set`, heap `str` manipulation)
- Floating-point (`f32`, `f64`) and 64-bit integers (`u64`, `i64`)
- Traits, generics, closures, and `extern service`
- Effect handlers (`needs`, `fails`, `provide`, `try`/`catch`, `?`)
- Payload enums (`Option<T>`, `Result<T, E>`, tagged unions) — planned only if a real showcase needs them
- `test "..."` blocks (skipped by the 6502 transpiler; executed natively via `blood test`)
