# How to decompile a function

This is a **source port by hand decompilation**: every PS3 PPU function of `GOW1.self` / `GOW2.self` is
rewritten as readable C++ that does exactly what the original does, and built natively for Windows x64.
Read `docs/ARCHITECTURE.md` first. Rules that are never bent:

- **No machine-translated code ships.** The disassembler is a reading aid. Write the
  C++ yourself: real control flow (no gotos unless the original logic needs one), real types, real names.
- **Behaviour must match the PS3 code exactly**, including odd cases (signed/unsigned compares, byte vs
  word reads, float vs double precision, the order of side effects, values left in globals). The
  disassembly is the reference. Keep genuine quirks instead of "fixing" them.
- Never write into the game dump `<your game copy>`; work on
  `work/bin/*.elf` only. Never touch running RPCS3 processes.

## Reading tools (run from the repo root with plain `python`, not `python -I`)

The disassembler needs the capstone package: `python -m pip install capstone`.

| Command | What it shows |
| --- | --- |
| `python tools/ppudis.py gow1 0016670c [n]` | annotated disassembly (TOC slots, strings, call names); `n` = instruction count |
| `python tools/who.py gow1 <addr> [...]` | callers of a function, data words holding its descriptor (vtables, callback tables), functions that load a global's TOC slot |
| `python tools/data.py gow1 <addr> [n]` | initialized data words (hex, float, what they point to); `--vt <addr>` lists a vtable's functions; `--str <addr>` |
| `python tools/calltree.py gow1 <addr> [depth]` | callee tree, `*` = not decompiled yet |
| `python tools/tumap.py gow1` | the code split into source-file units with the strings/imports they use (`work/gow1/tumap.txt`) |
| `python tools/progress.py [--missing gow1 N]` | progress; largest functions not done yet |
| `python tools/survey.py work/bin/GOW1.elf work/gow1` | writes the function list, imports and strings under `work/` (likewise for GOW2) |

Calling convention reminders (PPC64 ELF, 32-bit pointers): args in r3..r10, floats in f1..f13, result in
r3/f1; r2 = TOC; a call through a function pointer loads an OPD
descriptor `{u32 code, u32 toc}`. `clrldi rX, rX, 32` is a 32-bit pointer zero-extension, not logic.
`lwz/stw` are 32-bit, `ld/std` 64-bit (`be<u64>`), `lfs` float, `lfd` double, `lha` signed 16, `lhz`
unsigned 16, `lbz` unsigned 8 (`extsb` makes it signed). `fdiv/fmul/fadd` (no `s`) work in double precision.

## Where code goes

- GOW1 code in `src/gow1/<subsystem>/`, GOW2-only code in `src/gow2/<subsystem>/`, code moved out of GOW1 for
  both games in `src/shared/<subsystem>/`. Shared GOW1 code stays where it is (see "Code both games share").
- The game's own PS3-side system code (media, pads, trophies, sysutil) goes in a `system/` subsystem, apart from
  the Windows side in `src/platform/`.
- Namespace `gowc::<subsystem>` (e.g. `gowc::xml`, `gowc::fios`, `gowc::snd`).
- One subsystem per directory.

## Tags (how progress and names are tracked)

Put an address tag on the line right above every decompiled function, and on the line of every global:

```cpp
// @gow1 0016670c
int game_main(int argc, char** argv) { ... }

Registry g_registry;   // @gow1 00698748
```

- Several addresses on one function (identical copies, C1/C2 constructors, thunks): `// @gow1 00165c50 @gow1 00165c60`.
- A tag names a start in the function list. That list takes no start from an absolute branch (`ba`, `bla`) or from a
  branch word inside an embedded SPU image: those are data, so the middle of a function never gets a tag of its own.
- A function folded into another (an inlined helper, a static-init function the `_GLOBAL__I` wrapper calls):
  `// @gow1-inline 001660c4` above the function that contains its code.
- SDK library code replaced by a PC implementation (not decompiled): `// @lib gow1 0032cf04 malloc`.
- Then run `python tools/srcnames.py` so the tools show your names.
- GOW1 code that is also GOW2 code carries both tags on one line: `// @gow1 001f3a20 @gow2 00148c10`
  (`@gow2-inline`, `@lib gow2 Y name` likewise). `@gow2-open Y` / `@lib gow2-open Y name`: GOW2's function has
  the same code and constants, but a callee differs between the games; not counted as done (progress.py shows
  it apart) and gen_stubs still stubs it for gow2. These tags are written by `tools/gow2_tag.py`; do not
  hand-edit them (see below).

## Code both games share (GOW2)

GOW2 (BCUS98229 `GOW2.self`, `work/bin/GOW2.elf`: entry 0x519570 -> crt 0x10230/0x10354, TOC r2 0x541128,
.ctors 0x510004-0x5102a4 (168, run from the end), main 0x25c444, data 0x510000) contains most of GOW1's
engine and libraries. Nothing is copied: the gow2 target compiles the GOW1 files whose code GOW2 has as it is.

- `python tools/gow2_share.py` builds the similarity table (`shape` / `near`) under `work/`; `python tools/gow2_seed.py`
  seeds the hand-checked pair and global tables under `work/` from the existing `@gow1` / `@gow2` tags and stub notes,
  then runs `python tools/gow2_pair.py`. Rejected false pairs live under `src/gow2/` (and optional local overrides under
  `work/`).
- `python tools/gow2_pair.py` builds the verified pair and global tables under `work/`. Every GOW2 function whose normalized words
  equal a GOW1 function's is checked field by field: li/lis/ori immediates, branch displacements, TOC
  constants, strings and rodata values read through TOC pointers must be equal; data addresses become the
  GOW1 -> GOW2 global map; callees must be pairs too. Classes: `closed` (shareable as is), `open` (a callee
  differs), `data` (equal code, different constants or globals: needs `GOWC_PICK` / per-game data),
  `shape` / `near` (similar code: decompile for GOW2 with the GOW1 C++ as a guide), `new`.
- `python tools/gow2_tag.py [--apply]` syncs the `@gow2` / `@gow2-open` tags with the pair table (re-run after
  `python tools/gow2_pair.py`; dry run without `--apply`); `--drop <addr>... [--apply]` removes named `@gow2` tags
  outside `src/gow2/` without needing the pair table, and inside it too with `--include-gow2`.
- `python tools/gow2_files.py` -> `src/gow2/shared_files.txt`: GOW1 .cpp files whose every function is
  `closed`. CMake adds them to gow2. To build gow2: `python tools/gen_stubs.py gow2`, build, then
  `python tools/gow2_link_stubs.py build` stubs what the gow2 objects call in not-shared GOW1 files (functions stop
  with the GOW2 address, globals are zeroed storage), then build again. gow2 is EXCLUDE_FROM_ALL, so it is built by
  name (`--target gow2`).
- **Per-game globals.** Code names PS3 globals; each game's executable has its own instance, so a named
  global in a shared file needs nothing. Its GOW2 address goes on its tag line (`@gow1 X @gow2 Y`, Y from
  gmap.tsv) when known. Placeholders keep GOW1 addresses in shared GOW1 files and in `src/shared`
  (`g_<gow1 address>`): gen_stubs gow2 fills their storage with the bytes of the GOW2 counterpart (gmap.tsv;
  inside a mapped constant pool the same offset when the bytes agree). In `src/gow2` placeholders use GOW2
  addresses. A name used in both domains is an error.
- **Per-game values.** A value that is the same operand but differs per game (an address used as a value, a
  size, a constant): `#include "gowc/game.h"` and write `GOWC_PICK(gow1, gow2)` (e.g. the effects DSP image
  `GOWC_PICK(0x4bd580, 0x4ffe80)` in scream/lr1_reverb.cpp). Larger differences: `#if GOWC_GAME == 2`.
  Never in src/sdk or src/platform (built once for both games).
- Several GOW2 copies of one GOW1 function are fine when their globals map alike (gow2_pair.py drops pairs
  whose globals disagree with the map: one native function has one set of globals).
- **Per-game struct layouts.** When GOW2 moved, added or resized fields, the struct keeps one definition
  with the GOW2-only or GOW1-only fields under `#if GOWC_GAME == 1/2` at their place, and array sizes with
  `GOWC_PICK`. Pin every offset the evidence shows with `GOWC_OFFSET(T, field, GOWC_PICK(gow1, gow2))`, so
  both builds check the layout. Then the C++ that names fields is the same for both games. Examples:
  - engine/model.h: ModelDef has one word less before `joint_ids` (+0x30 in GOW2); Model keeps
    `world_joints` at 0x54 in GOW2 instead of 0x8c.
  - sound/smpd.cpp SmpdState: `banks` at 0xf4 and `items` at 0x514 in both games, but the item slots are
    0x10 bytes in GOW1 and 0x20 in GOW2 (id, name[0x18], vol), then a 0x20 pad before `serial_copy` (0x5bc in GOW2);
    GOW2 keeps `collected[8]` at 0x814.
  - engine/level_set.h LevelSet: `top` (+0xc8) is an s32 in GOW1 and an s8 in GOW2 (lbz + extsb).
  - render/shader.h ShaderVt: GOW2 adds the vtable slot `can_batch` at 0x1c. Every vtable definition
    names it with `GOWC_SHADER_CAN_BATCH(fn)`, which is empty in GOW1.

  Evidence comes from the same field read at two displacements: `work/b68_imm.py <gow1> <gow2>` (the
  immediate map) and `b68_sem.py` (`lwz 2c` against `lwz 30`). A function whose GOW2 code differs in more
  than the layout gets its own GOW2 version in src/gow2.
- **Hand-checked pairs (work/gow2/pairs_manual.tsv).** Columns: gow2, gow1, note, and an optional 4th column:
  - `size=<hex>`: the GOW2 function list cut the function short; its words over this size.
  - a callee map `gow2=gow1,...` (or `none` when GOW2 inlined every call): GOW2's calls given by hand (code that drops or adds calls under `#if`).
    `gow2=gow1!` also counts that callee pair as closed (the C++ calls a per-game helper there). `gow2=-` is a call only GOW2 makes (`#if GOWC_GAME == 2`).
    A GOW1-only call is left out of the map (`@gow2 002d6184`).
- **GOW2 vtables over shared code.** A GOW1 vtable stays in its GOW1 file; when GOW2 reaches a class whose
  file is not shared, its GOW2 table goes in src/gow2 (e.g. g_world_vt2, g_default_level_vt2, g_clock_vt2 in
  src/gow2/engine/class_manager.cpp) naming the shared C++ for closed slots and fn_ placeholders (GOW2
  addresses) for the rest; a shared constructor picks its table with `#if GOWC_GAME`.
- A GOW1-only version of a function GOW2 has its own copy of goes under `#if GOWC_GAME == 1` (for example
  render_passes.cpp shadow_volume_constants). gow2_files.py ignores names inside such blocks when it checks
  for clashes with src/gow2.

## Types and memory layout

The core types header in `src/gowc/`: `u8..u64 s8..s64 f32 f64`, `be<T>` (big-endian field), `bep<T>` (big-endian
32-bit pointer field, behaves like `T*`), `ptr<T>(u32)`, `addr_of(p)`, `GOWC_OFFSET`, `GOWC_SIZE`.

**Every game struct keeps its exact PS3 layout**: `be<>` for scalars, `bep<>` for pointers, `u8`/`char`
arrays as is, explicit padding (`u8 _pad[n]`, `u8 _unk_XX[n]` for unknown parts). Comment each field with
its offset and add `GOWC_OFFSET`/`GOWC_SIZE` checks. Reason: assets are loaded in place, many structures
are shared with data/GPU/SPU code, and exact offsets make every function checkable against the binary.
Local variables and function parameters use native types (`u32`, `float`, `T*`).

All game memory is below 4 GB (the arena and the exe image), so a `bep<T>` can hold any game pointer.
Allocate game objects with the game's own allocators (`gowc::mem::alloc`, pools, ...) or, for SDK-level
code, `gowc::sdk::malloc` - never `new`/`std::malloc` for anything a `bep<>` may point to.

### Classes with virtual functions

The PS3 object has a 4-byte vtable pointer at +0 (GCC ABI, no RTTI in these binaries). Keep that layout:
write the vtable as a struct of native function pointers and point to a `static const` instance (it lives in
the exe image, below 4 GB). Comment each slot with its PS3 byte offset (slot n = offset 4*n).

```cpp
struct BehaviorType;
struct BehaviorTypeVt {
    void (*dtor)(BehaviorType* self);          // 0x00
    void (*destroy)(BehaviorType* self);       // 0x04
    void* (*create)(BehaviorType* self);       // 0x08
};
struct BehaviorType { bep<const BehaviorTypeVt> vt; };
const BehaviorTypeVt g_behavior_type_vt = {   // @gow1 004d50d0
    destruct, destroy, pure_virtual_create,
};
```
Derived classes: `struct Derived : Base` (Itanium layout matches the PS3's), a derived vtable struct that
extends the base one (`struct DerivedVt : BaseVt { ...extra slots }`), cast `vt` when calling an extra slot.
Tag the vtable instance with its PS3 address. An object's vtable word always gets the C++ table
(`addr_of(&table)`), never the PS3 address of the original table, and a pointer the code follows is never read from a
stub that holds PS3 data: the port does not map PS3 addresses, so either one crashes at the first use. Constructors/destructors become ordinary functions
(`construct(T*)`, `destruct(T*)`) unless the class is trivially used.

## Globals

Define each global once, in the subsystem that owns it (the code that uses its TOC slot/section anchor),
with its PS3 initial value (`python tools/data.py gow1 <addr>`) and a tag. Group globals that the code
reaches through one anchor register into a struct when they are clearly one object.

## Calling code nobody has decompiled yet

Declare it with C linkage under its address, in your own .cpp, with the best signature you can tell:

```cpp
extern "C" u32 fn_001beabc(u32 size);
extern "C" gowc::bep<Foo> g_00810340;
```

`python tools/gen_stubs.py gow1` generates link stubs (`src/gow1/gen/stubs.cpp`, do not edit): functions
abort with "not decompiled yet", globals get storage holding their PS3 initial bytes. When the real function gets
decompiled, callers are switched to the real name (gen_stubs reports them as `relink:`).

Each stubbed global gets its own 16-byte-aligned storage, so globals that sit next to each other on the PS3 do not
sit next to each other in the port. Code that reaches from one into the next (a copy longer than the first, a pointer
past its end) addresses each one by its own name instead.

A stub runs up to the next global the code uses. An array bound in an `extern` makes it longer, and the globals inside
it become parts of it. `gen_stubs` reads the bound as a byte count (`GOWC_PICK` bounds of `u32`, `s32`, `u16`, `s16`,
`u64` and `float` arrays as element counts), so the bound that sizes a stub is a `u8` array's: give it the PS3 size of
the object, no more (`extern gowc::u8 g_0052b59c[0x90];`).

`python tools/stub_reach.py` compiles each game file to LLVM IR (toolchain on the path, `build/` configured) and lists
the stubs the code declares or reaches past their storage. It must list none.

GOW2 stubs of shared GOW1 files hold the bytes of the GOW2 global that matches each GOW1 one. `gen_stubs` reads the
matches from `work/gow2/gmap.tsv`, or without it from the notes the GOW2 stubs already carry.

PS3 system functions (cellFs*, sys_lwmutex_*, cellSpurs*, ...): call them by their SDK name, declared in
the import header at the top of `src/sdk/` (add a declaration there if it is missing - one line, the SDK
signature). They are implemented natively in `src/sdk/`, one folder per library, (tagged `// @sdk name`); gen_stubs stubs the ones not implemented yet.
Inline system calls (`sc` with r11 = number) also map to their SDK function (e.g. 0x93 =
`sys_time_get_timebase_frequency`).

## SPURS and SPU programs

SPURS is re-implemented natively in `src/sdk/` (SDK names, PS3 object sizes; the port keeps its
state in a side table). Every SPU program is decompiled to C++ and described by a `const gowc::ps3::SpuProgram`
(`spu_<name>`, declared with SPURS); where the PS3 code passed the address of an embedded SPU ELF to
`cellSpursCreateTask`, pass `&spu_<name>`. A task runs on its own host thread; its code calls
`gowc::ps3::spurs_task::*` (task id, argument, exit, LFQueue pop/push) and the same event-flag functions as
the PPU. DMA between local store and main memory becomes `memcpy` (PS3 addresses are host addresses).

## C library and STL

The games link Dinkumware's libc/libstdc++. String/memory functions (`strlen`, `memcpy`, `strncmp`, ...)
become the host C runtime calls. `malloc`/`free` family → `gowc::sdk::malloc` etc. `printf`-style debug
output → `gowc::log`. Template instantiations of std containers inside game code operate on PS3-layout
containers: use the PS3-layout containers under `src/sdk/`, and write out one that is not there yet (e.g. a
vector is `bep<T> first, last, end` - check the offsets in the code).

## Done means

1. Every function in your range is tagged in `src/` (`python tools/progress.py`), including tiny ones,
   dead ones, thunks and static-init wrappers.
2. Your files compile. To check them without the full build (bash):
   `export PATH="/c/msys64/clang64/bin:$PATH"; for f in src/gow1/<yours>/*.cpp; do clang++ -std=c++20 -fsyntax-only -Wall -Wno-unused-variable -Wno-unused-function -fno-strict-aliasing -Isrc -DGOWC_GAME=1 "$f" || echo "FAIL $f"; done`
3. `python tools/srcnames.py` was run.
4. All three exes build (CLAUDE.md, Testing).
