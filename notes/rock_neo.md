# ROCK_NEO.EXE (main game)

Loaded by the shim with `LoadExec("cdrom:\ROCK_NEO.EXE;1", 0x801fff00, 0)`.

**Status: byte-identical rebuild** (SHA-1 `ffc08fd2b6113e84dc0e75ba63a4feaca0eb1d46`), split into
Capcom's source files ([rock_neo_files.md](rock_neo_files.md)). In C: the `cd` file
(`src/rock_neo.exe/cd.c`); see "Function status". Build with `./tools/rebuild.sh rock_neo.exe`.

## Header and build

- **Confirmed:** load `0x80010000`, `t_size` `0xC9000` (file `0xC9800` = 825,344 bytes, matching the
  file table's entry 1), image end `0x800D9000`, entry `0x80068000` (`start`), stack `0x801FFFF0`
  (overridden by the shim's `LoadExec` to `0x801FFF00`). Header data/BSS fields are zero. Ghidra
  reports PsyQ 4.0.0.
- **Confirmed:** timestamp `Aug 16 1998 12:31:28`, 3 min 48 s before the shim's `12:35:16`: the same
  build session. The timestamp (`build_timestamp`, 0x800806C8, `"CAPCOM"` on both sides) and
  the string `MEGAMAN LEGENDS MASTER VERSION 1998/5/13` (`version_str`, 0x80080704) are `main`'s
  `.data`, around the primitive buffer table `Prim_buf_tbl`; nothing reads either string.
- **Confirmed: `-G32`** (`gp` = `0x80097864`; the limit is pinned by string literals). How the
  build reproduces it (`-G32` to `cc1` and maspsx, `-G0` to GNU `as`): [toolchain.md](toolchain.md).

## Layout

| File offset | Address | Contents |
|---|---|---|
| `0x800` | `0x80010000` | Capcom rodata (13 objects' worth; see below) |
| `0x1CB8` | `0x800114B8` | PsyQ rodata (17 objects) |
| `0x2490` | `0x80011C90` | **Capcom code** from `main`, to `0x80067FF7` |
| `0x587F8` | `0x80067FF8` | PsyQ `2MBYTE.OBJ` (`__main`, `start`, `stup1`, `stup0`; `0xC4` bytes) |
| `0x588BC` | `0x800680BC` | **More Capcom code**, to `0x80069037` |
| `0x59838` | `0x80069038` | PsyQ libraries (from `ADDDF3`; 105 objects), to `0x800806C3` |
| `0x70EC4` | `0x800806C4` | Data (timestamp string at `0x800806C8`, as in the shim): Capcom's to about `0x8009039C`, PsyQ's from `0x80090454` |
| `0x88064` | `0x80097864` | Small data (`.sdata`), starting **at** `gp` (see below) |
| `0x88958` | `0x80098158` | BSS, `0x2D530` bytes, cleared by `start`; **stored as zeros in the file** |
| `0xB5E88` | `0x800C5688` | Tail, to `0x800D8FFF`: heap start; zeros except `0x04` at `0x800D8800` |

- **Confirmed: `.sdata` starts at `gp` (`0x80097864`), not at `gp` − `0x8000`.** All 182 variables
  reached through `$gp` lie in `0x80097864`–`0x80098B6C`, the lowest exactly at `gp` (offset 0; no
  negative offsets anywhere). `0x8008F864`–`0x80097863`, once typed `sdata` in the yaml, is ordinary
  `.data`: PsyQ, which never uses `$gp`, has 190 variables there. Initialized small data is
  `0x80097864`–`0x80098157` (40 `$gp` variables), `.sbss` follows from `0x80098158` (142). The bytes
  are the same either way, so matching is unaffected; it matters once data moves into C. The yaml
  now has one `data` subsegment from `0x70EC4` and `sdata` from `0x88064`.
- **Link order:** Capcom's link placed `2MBYTE.OBJ` among its own objects: a second Capcom block
  follows it (uses `Player_work`, `Map_prim_ptr`; Ghidra hadn't disassembled all of it).
- **Capcom source files:** the two code ranges are split into 29 files in the yaml, one of them
  Capcom's hand-written assembly (`asm_fastmem`); evidence and confidence per file in
  [rock_neo_files.md](rock_neo_files.md).
- **Every Capcom file is C** (`src/rock_neo.exe/<file>.c`), with an `INCLUDE_ASM` stub per function
  not yet decompiled (1,040). splat wrote the stubs, and wrote the 35 empty functions (`jr ra; nop`) as
  C itself. Unmigrated rodata uses `INCLUDE_RODATA` (`scene.c`: the path strings `D_800102B0`).
  Each file's small data (`.sdata`, `.sbss`) is defined at the top of its C file, so its `$gp`
  accesses come out right; small commons use tentative definitions (rock_neo_files.md, "Small data
  in C").
- **The tail's one byte:** `0x04` at `0x800D8800`, the SHL overlay's load address, at the start of
  the file's last sector. **Suspected:** connected to why the BSS is in the file (a link that laid
  out overlay/heap regions after BSS); check the SHL overlay's first byte.
- **Libraries of note:** soft-float `double` routines (`__adddf3` ...); libsnd's sequencer
  (`SsSeqOpen`, MIDI); libgte math; libpad; libcd; and SN host file I/O (`PCopen`, `PCread`), a
  development leftover. `MSC00.OBJ` starts with two data words, then `InitGeom`. libcd's rodata:
  `EVENT` `0x1ED8`, `SYS` `0x202C` (name a guess, as in the shim), `BIOS` `0x20A8`.
- **PsyQ object marker:** some PsyQ objects begin with the 8 bytes `50 73 xx 15  9C xx 40 00`
  (seen at `MSC00`'s start, `0x8007A4E8`, and at `0x8007FEA0` after `GPU_cw`, an unlabeled object
  merged into `SYS_2`). Purpose unknown; useful for placing unlabeled object boundaries.

## References outside the image

splat writes these to `build/rock_neo.exe/undefined_*_auto.txt`, which the link includes.

- **Overlay code and data**, confirming ChrisNonyminus's load addresses ([disc.md](disc.md)): stage
  code (`func_80101D94`), SUPPORT code (`sup_init`, `sup_run`), stage `HED`
  (`0x80139F04`, `0x8013A004`), `IDX` (`0x8015C000`–`0x8015D7A4`), `MDT` (`0x80164004`–`0x80164008`).
- **The SHL area**, just past the image end: `0x800D9B00`–`0x800DD600`.
- **Thread data, `0x801F8xxx`** (`0x801F8100`–`0x801F8300` referenced so far), just below the
  stack; `Thread_current` is at `0x801F8300` (see "Threads").
- **`D_87654321`** is the constant `0x87654321`, not an address; a `reloc_addrs` entry can make it a
  plain number later.

## splat settings that took work

- `ld_gp_expression: "0x80097864"`: quoted (splat wants a string); the literal value, since `gp` is
  `0x8000` above the small data, not the classic `0x7FF0`.
- `align: 1` on `main`: splat rounds a segment's end to 16 by default; the original link didn't
  (`main` ends at `0xB5E88`). A fact about the layout, not a hack.
- Per-target `undefined_*_auto_path` and `asset_path`, so the two executables' files stay apart.
- `section_order` lays out a segment **by section type**, so subsegment types decide placement,
  not just file order (see the BSS hack).

## Hacks to revisit

- **BSS typed as `sdata`** (`[0x88958, sdata, 88958]`). splat can't express BSS that occupies file
  bytes: `bss_size` is required, and it then also counts the file range, doubling the size. Typed
  `data`, it was laid out *before* the small data (section order) and broke every `$gp` access;
  typed `sdata`, it lands after it. C globals in that range stay defined in assembly and declared
  `extern` until fixed. **Proper fix**, when C first needs real BSS: a splat extension segment type
  (`extensions_path`) that emits a `NOLOAD` `.bss` accounting for its file bytes, or an upstream
  splat option on `bss` subsegments. Understand first why the original stores BSS in the file
  (likely the overlay layout).

## Shared code (shim and ROCK_NEO)

- **Confirmed: the CD module is shared.** The shim's CD code and ROCK_NEO's `cd` file compile
  identically for `Cd_init`, `Cd_sync_cb`, `Cd_control_retry`, `Cd_controlb_retry`, `Cd_set_mode`,
  `Cd_read_sync2`, and their offsets and constants agree (`find_dupes.py --imm`), so
  `include/cd.h` is shared. `cd.c` was ported from the shim's C with `find_dupes.py --map`.
- **Two source differences between "identical" functions** (Capcom kept two versions of these
  files):
  - `Cd_cmd_dequeue`'s terminator: the shim stores it to `p[1].type`, ROCK_NEO to `p->type`.
  - `Disp_env_init`: the shim calls `ClearOTag`, ROCK_NEO (`0x8001215C`) `ClearOTagR`.
- **When `--map` pairs two different real names** (a call to `ClearOTag` lining up with
  `ClearOTagR`), the source differs there; port that line by hand.
- Pad structs differ: `Joy1`/`Joy2` are 0x158 apart in the shim, 0x168 in ROCK_NEO.
- **Names:** the shim's former `Cmd_` names were renamed to Capcom's `Cd_` module prefix
  (`Cd_cmd_exec`, `Cd_cmd_dequeue`, ...). `Cd_read_sync2` is a real Capcom name (ChrisNonyminus,
  matched to the TCRF source).
- **Names synced between both:** `Cd_xa_state`, `Cd_play_mode` with `CD_PLAY_MOVI`E for the shim's
  value 3, `Cd_head_state`, `Cd_ring_write`, `Cd_muted`, `Cd_unused`.

## Sound

- **Confirmed:** `Sound_work` (`0x800AD140`, type `SOUND_WORK`, size `0x24`,
  `include/rock_neo.exe/sound.h`) belongs to the sound module (row 7, `sound`); the `cd` file
  only uses it. Field widths come from the loads and stores; most fields are still unkXX (except serial_vol, the CD audio volume through the SPU, zeroed while muted).
- Flag bits in `flags` (`+0x02`): `SOUND_FLAG_MONO` (`0x0001`, `Cd_set_volume` mixes both inputs to
  both outputs) and `SOUND_FLAG_CD_OFF` (`0x8000`, set when CD audio is stopped: `Cd_stop`,
  `cd_subcmd_xa_stop`, `cd_subcmd_xa_pause`, `cd_subcmd_mute`; cleared when `cd_cmd_xa_play` starts XA).

## Threads

- **Confirmed:** a cooperative thread system on the BIOS's `ChangeTh`. `Thread_wait(n)`
  (`0x80012E98`, in `main`) stores `n` and `1` in the current thread's record (`+0x2`, `+0x0`), then
  calls `ChangeTh(0xFF000000)`: yields to the main thread.
- `Thread_current` (`0x801F8300`, `absolute:True`) points at the running thread's record; the
  `0x801F8xxx` area below it is thread data.
- In C, `Thread_current` and `THREAD_TBL` (`0x801F8100`, 4 records of 0x80) are literal-address
  macros (`system.h`): the target builds them with `lui 0x801f` / `ori 0x8300` and accesses at offset
  0, which only a constant gives. Using the `extern` symbol in `Thread_exit` gives `%hi`/`%lo`.
- `thread_dispatch` (`0x80012C80`) is the scheduler pass: for each record whose `flags` is 2, 4 or
  0x7F (or 1 with `wait` counted down to 0) it sets `flags` = 0x7F and `ChangeTh`s to it; when
  `unk70` is set it stops callbacks around the switch and restores `Vsync_handler` after. If the
  thread called `Thread_change(func)`, its thread is reopened at `func`.
- Thread records hold PsyQ's `EXEC` at `+0x14` (`exec.gp` at `+0x44` is OpenTh's gp):
  `Thread_open_file` (`0x80012FEC`) and `Thread_exec_file` (`0x800130D0`) load a PS-X EXE from
  the host PC (`PCopen`/`PCread`/`PCclose`, development leftovers) into it, then open the thread
  at / restart the current thread at `exec.pc0`. `wait` is `sint16` (the countdown tests it with `sll`).
- `Cd_read_sync` waits for the CD queue to drain, calling `Thread_wait(1)` on each pass;
  `Cd_read_sync2` only tests whether the queue is empty.

## CD module

Constants, types and variables: `include/cd.h` (shared with the shim). This section is the map.

- `Cd_file_tbl` (`0x80082CD0`, `CD_FILE[248]`): **confirmed identical** to the shim's ([disc.md](disc.md)).
- **Command queue.** Request functions (`Cd_<verb>`) queue a `CD_CMD`; `Cd_cmd_exec` runs
  `cd_cmd_tbl[type]` once per frame. Each command type has its own argument layout, the
  `CD_CMD_ARGS` union's members; `args.word[]` is the raw view, used when entries are moved.

| Type | Constant | Handler | Queued by | Does |
|---|---|---|---|---|
| 0, 3 | `CD_CMD_END`, (none) | `cd_cmd_nop` | | 0 ends the queue; 3 unused |
| 1 | `CD_CMD_READ` | `cd_cmd_read` | `Cd_read(file, buf)` | Read a file into a buffer (`Cd_read_start_buf`) |
| 2 | `CD_CMD_SUBCMD` | `cd_cmd_subcmd` | `Cd_subcmd` | `cd_subcmd_tbl[args.subcmd.sub]()` (below) |
| 4 | `CD_CMD_XA_PLAY` | `cd_cmd_xa_play` | `Cd_xa_play`, `Cd_xa_play_id` | Play an XA track (below) |
| 5 | `CD_CMD_PLAY_MOVIE` | `cd_cmd_nop` | | The shim's movie command; unused here |
| 6 | `CD_CMD_READ_COMB` | `cd_cmd_read_comb` | `Cd_read_comb(file)` | Read a combined file through the ring (below) |
| 7 | `CD_CMD_SEEK` | `cd_cmd_seek` | `Cd_seek(sector)`, `Cd_seek_file`, `Cd_xa_seek_id` | `CdlSeekL`; `Cd_seek` first drops queued seeks |

- **Subcommands** (`cd_subcmd_tbl`, by `args.subcmd.sub`): 0 `cd_subcmd_nop`; 1, 2 stop CD audio,
  wait for `Cd_sync_done`, set `Cd_xa_state` to `CD_XA_STOPPED` / `CD_XA_PAUSED`
  (`cd_subcmd_xa_stop`, `cd_subcmd_xa_pause`); 3 `cd_subcmd_mute` toggles `Cd_muted`, saving and
  restoring `Sound_work.serial_vol` in `Cd_mute_save`.
- **XA playback.** `cd_cmd_xa_play` sets the channel filter (`CD_XA_FILE_NO`, channel from
  `args.xa.start.b.chan`), seeks, starts `CdlReadS`, waits for `CdlStatRead`, fades the volume in.
  `Cd_xa_state`: `CD_XA_PLAYING`, `STOPPED` (next play restarts), `PAUSED` (next play resumes
  without seeking), `OFF` (initial, and set when a data read starts). While `Cd_play_mode` is
  `CD_PLAY_XA`, `Cd_cmd_exec` polls the position (`CdlGetlocP`) into `Cd_xa_sector`; at
  `Cd_xa_end_sector` it replays `Cd_xa_id` if `Cd_xa_flags & CD_XA_LOOP`, else stops.
- **XA track references** (`Cd_xa_play_id`, `Cd_xa_seek_id`): a packed word, bits 0-15 track,
  16-27 file, 28-29 group, 30 loop (`CD_XA_NUM`/`FILE`/`GROUP`, `CD_XA_LOOP`). The group and file
  select a `Cd_file_tbl` index in `Cd_xa_file_tbl`, and a `CD_XA_TRACK` (start, end) in
  `Cd_xa_track_tbl`. `Cd_xa_seek_id` uses the group unmasked (4 bits).
- **Reads.** `Cd_read_start_buf` reads a file into `Cd_read_buf` (`Cd_ready_cb_buf`, checking the
  file's first word against `CD_FILE.head` via `Cd_head_state`); `Cd_read_start_ring` streams into
  the 10-slot ring `Cd_ring_buf` (`Cd_ready_cb_ring` fills `Cd_ring_write`; the reader consumes
  `Cd_ring_read`, clearing `Cd_ring_ready[slot]`). `Cd_ring_buf` is shared memory (see "To do").
- **Combined ("comb") files** (`cd_cmd_read_comb`): one file packs several entries, each a header
  sector (`CD_COMB_HEAD`: type, byte size, sector count, per-type arguments, image data at
  +0x100) and its data sectors. `Cd_head_state` is 0 while a header is expected, else the entry's
  type + 1; `Cd_comb_type` and `Cd_comb_work` (`CD_COMB_WORK`, a union by type) hold the entry.
  Types (`CD_COMB_*`): -1 end; 0 bytes to an address; 1 backgrounds and object textures, CLUT plus tiles;
  3 tiles only; 4, 9 palettes, 10 one image in the header (10: 64 wide); 5 a VAB (header to the VAB
  header buffer and `SsVabOpenHeadSticky`, body with `SsVabTransBodyPartly`; slot 4 is skipped
  if it already holds that bank, unless `Sound_flags & 0x800`); 7, 8 SEPs sound data, copied only when
  the number in `Sound_seq_tbl[i]` changes; 2 and 6 only set the state. **Very likely the format of
  the `CDDATA/DAT/*.BIN` archives** ([disc.md](disc.md), "Overlay chunk format"). 2, 4, 6, 7 never appear
- **CLUT buffer.** Images with x < 0x140 (type 1 CLUTs) or < `CLUT_BUF_COLS` (types 4, 9, 10) go to
  `Clut_buf`, a RAM copy of VRAM rows 0xF0-0xFF and 0x1F0-0x1FF, setting the row's bit in
  `Clut_buf_dirty`. `Clut_buf_copy_dirty` (asm_fastmem) copies the dirty rows to a second copy
  0x4000 bytes on, in RAM (double buffering?); the upload to VRAM is elsewhere.
- **Errors:** `Cd_error_flags` bits are `CD_ERR_*` in `cd.h` (ring full, command timeout, ready,
  sync, stream timeout, bad data, wrong sector).
- `Cd_unused` is cleared by `Cd_init` and never read, in either program.

## Prior work: ChrisNonyminus/mml1

A 2023 decompilation attempt on GitHub; no matched C, last commit 2023-07. **No license**, so use its
findings (facts) only; don't copy its files. **His names are references, not authority:** use one
when the code supports it, and prefer the TCRF source's and the evidence here. His names are in
`config/rock_neo.exe/symbol_addrs.txt`. **Audited (2026-11-15):** of the ~400 names imported from him, the
non-library ones are either confirmed by `disc/tcrf.txt` or siblings of confirmed names in the same
style (`Sce_flag_off`, `Sce_flag`, `MojiTaskExec`, `Moji_work`, `Scene_work`, `Game_main_tbl`,
`Debug_work`, `main`); the rest went: his file name `Code800133D8` is now `code_800133D8`, its
placeholders `Code800133D8_work`/`_main_tbl` are back to `D_80098AA8`/`D_80080950`, `p_Player_work`
is `Player_work_ptr` (like `Disp_env_ptr`), `Player_work2` is `Player_work[1]` (`Player_work` is
`size:0xBE8`), and the unused `SHL_PROGBIN_LOAD_ADDRESS` is gone. His `Map_prim_ptr` was right
(Capcom's, `POLY_FT4 *`); our `Scratch_prim_ptr` macro took that name. His layout and `gp` are confirmed (above); his file starts were
checked in [rock_neo_files.md](rock_neo_files.md); the rest is **suspected** until verified.

- **Names** (~330), many matched to the TCRF source: all `Sub_screen_*` functions
  (`sub_screen_cancel_check` `0x80060E64` …), `Map_screen_init` `0x8006259C`, `Map_screen_task`
  `0x800625DC`, `Sound_call` `0x8001A008`, `Cd_read_comb` `0x8001D440`, `Cd_read_sync2`
  `0x8001D838`, `Sce_flag_test` `0x8001DA58`, `Model_Shadow_Trans` `0x8002C8CC`, `MojiTaskKill`
  `0x80053A30`, `main` `0x80011C90`, init `0x80011F04`, vsync callback `0x800123FC`.
- **Globals:** `Player_work` `0x800B51B0` (`0x5F4` bytes, a second at `0x800B57A4`), `Game_work`
  `0x800C1B10` (`0x210`), `Moji_work` `0x800BB6B8`, `Map_screen_work` `0x800987F0`, `Moji_flag`
  `0x80098A58`, `Sce_flag` `0x800BE378`, `Rock_buster_parts_tbl` `0x8008FE64`.
- **Scratchpad:** `System_timer` `0x1F800002`, `Map_prim_ptr` `0x1F800070`.
- His `scommon` `0x88958` and `bss` `0x8B648` are a guess at the small-BSS/BSS split.
- **Flags guessed:** see [toolchain.md](toolchain.md) (untested).

## Function status

`cd` (`src/rock_neo.exe/cd.c`): every function is banked except two parked ones.

- **Notes on banked ones:**
  - `Cd_cmd_dequeue`, `Cd_subcmd`, `Cd_seek`: queue entries are copied word by word
    (`args.word[0..2]`), not as structs (credit: the decomp community); `Cd_seek` and
    `Cd_subcmd` test `q + 1 < Cd_cmd_write_ptr` directly, with no `end` local.
  - `Cd_stop`, `cd_subcmd_mute`: parked until `Sound_work` existed (see `CLAUDE.md`, "Revisit
    parked functions").
  - `Cd_set_volume` needs the local `SOUND_WORK *sw = &Sound_work;` for `CdMix(&sw->atv)`.
  - `Cd_ready_cb_buf`, `Cd_ready_cb_ring`: shared exits through `goto error` / `stop`; the ring
    callback's bytes require both labels, and the buf callback mirrors it (it also matches
    without `stop:`). See `CLAUDE.md`, "Shared error exits".
  - `Cd_read_start_ring` clears `Cd_ring_ready` through a descending pointer (an indexed loop
    doesn't match).
- **Parked:**
  - `Cd_xa_play_id`, `Cd_xa_seek_id`: the target extracts the group and file fields, then scales
    each separately (`srl 28; andi 3; sll 2`, `sll 4; srl 20; sll 2`); GCC's combiner folds both.
    Ruled out: bit-fields, a union over the id, `uint16`/`uint8` locals, and the flags
    `-fno-expensive-optimizations`, `-fno-strength-reduce`, `-fno-rerun-cse-after-loop`,
    `-fno-cse-follow-jumps`. `Cd_xa_play_id` also has a store-order difference after that.
    Permuter queue. Note: the parked `Cd_xa_seek_id` attempt uses `CD_XA_GROUP` (masked `& 3`),
    but the target shifts the group without a mask (`srl 28; sll 2`); use `id >> 28` there.
  - `cd_cmd_read_comb` (banked): `tiles` keeps `col`/`row` at the same offsets as `tim`
    (`pad[6]`); type 10 computes the height before the width; the CLUT row must be the
    `CLUT_BUF_ROW` macro (it re-reads `head->arg[1]` at each use).

`sound` (`src/rock_neo.exe/sound.c`), parked: `Sound_call2` (8-register difference only): the
target keeps the queue pointer in `v0` and the loaded `args[0]` in `v1`, and stores `args[1]`
before the pointer increment (`nop; sw v1,8(v0)`); ours puts the pointer in `v1` and hoists the
`arg2` store to after the global store. Tried: local pointer, `args++`, `&p[1]`, `+= 1`.

`sound`, more parked (banked this round: `pitch_scale`, `fade_step`):
- `Sound_stage_play`: body is right except that the target reloads `Game_work+0x50`/`+0x51` with a
  fresh `lui` each (we keep the base in `s0`, +1 saved reg), and keeps the `id != 0xFFFF` test as
  a value in `v0` (ours: `a1`). Since `Sound_call` takes `uint16 id`, `uint16 id` matches the
  whole `lhu`/`xori 0xFFFF`/call sequence (and makes `id != 0xFFFF` meaningful); only the
  `Game_work+0x50` base kept in `s0` remains. Tried: local func pointer, `ok` flag, `&&` form,
  `sint32` id.
- `Sound_update`: target hoists both table bases (`Sound_call_info_tbl`, `Sound_call_func_tbl`) into `s2`/`s1`
  after the loop pre-test; ours hoists only `Sound_call_func_tbl` and folds `Sound_call_info_tbl` as `lui at`.
  Tried: sized array, local `uint8 (*)[4]`, `SOUND_CALL_INFO` struct (the current attempt).
- `pitch_interp`: target copies `a` (`pitch_scale(x)`) into `s2` right after call 1, keeping `x`
  live in `s0`; ours sinks the copy and reuses `s0`. Signed `/ 128` is right.
- `Sound_seq_stop_all`: banked in the consolidation pass (see `volume_update` below).

`sound`, this round: banked `key_on_tone` (key on one tone: `SpuSetKeyOnWithAttr`), `Sound_stage_slot_set`
(per-stage sound id slots by Sce flags), `voice_check` (voice priority / distance check against
the player). `key_on_tone`'s first parameter is `uint16` (the caller zero-extends). Parked:
- `Sound_stage_check`: same shape as `Sound_stage_play` but with `Room_entry_stage`/`Room_entry_room` as the "old" stage. Body
  is right; target keeps `list` in `a0`, `changed` in `a1`, the table base in `v1` (ours `v1`,
  `a0`, `a1`) and loads `Game_work+0x50`, then (after the `addu`) `+0x51`. Tried: declaration
  orders, local for the inner list (hoists the loads: worse), operand order of `!=`, if/else flip.
- `Sound_call_play`: loop is right (`uint16 voice` even reproduces the `andi 0xff`). Target
  computes `bank * VAB_HEAD_SIZE` first and adds it last to `&base[idx]` (`a2 = 0x8014B820`);
  ours folds it into the base. Tried: `VAB_HEAD` struct indexing, local `vab`, two-step pointer,
  `uint32` cast with an `off` local; target also assigns `info`=s2, `tone`=s1, `voice`=s3.
- `Sound_init`: all stores right, but the scheduler order differs: target emits `li v1,0x7f`
  before the first store and `li v0,0xf` before the `Sound_fade_flags` store, with the `Sound_fade_flags` /
  `Sound_flags` stores ahead of the `0x7F` stores; ours hoists the `0x7F` stores above them and
  loads `0xf` late. Source order of the stores makes no difference; a `vol` local is folded away.
  Also tried (consolidation pass): one chained assignment for the six `0x7F` stores (right order,
  same hoisting).

`main` (`src/rock_neo.exe/main.c`), this round: banked `Disp_env_setup` (display buffers at `0x800C0C48`,
`extern DISP_ENV Disp_env[2]`: the extern symbol is needed, an absolute-address cast loses the shared
base), `Pad_repeat_update`/`pad_repeat_button` (auto-repeat; ROCK_NEO's `PAD_WORK` adds
`rep_state[8]` at +0x38 and `rep_count[8]` at +0x40 to the shim's layout; `mask` is `sint32`), `Thread_open`
(`OpenTh` from the thread record's `sp`/`gp`), `main_task` (thread entry: dispatch through
`Main_routine_tbl[Main_routine]`, then `Thread_wait(1)`). Parked: `thread_init` (thread table init). The
table base `*(TCB **)0x110` must be written via a `TCB **kp = (TCB **)0x100` local (`kp[4]`) to get
the `li t2,0x100` / `lw 0x10(t2)` split, and `gp` read into a local before the loop. Still different:
target reloads `THREAD_TBL[i].tcb` from memory before storing `->reg[R_SR]` (ours reuses the register), and the
loop counter/giv are scheduled differently. Tried: `uint32` field with a cast, `[0x25]` word index.

Parked: `debug_mem_dump` (`0x80012A5C`, debug dump of 16 eight-byte lines as words/halfwords/bytes
through `Print`). **The code is byte-identical** (`uint32 mode`: the switch has no lower-bound
test; addresses as `addr[i * 8 + k]`, since a walking `addr += 8` grows a second pointer giv). Only
the rodata order differs: its 45-byte format string `Exception_fmt_row_bytes` comes out of `main.o` ahead of
`D_80010000`, which `exception_handler`'s `INCLUDE_ASM` still supplies (`.rodata` 0x800-0x870 = 0x40 +
0x30). A named `const char Exception_fmt_row_bytes[]` placed after that stub lands first too. Bank it with
`exception_handler`, or once `D_80010000` is defined in C.

Parked: `exception_handler` (`0x8001246C`, the exception handler that `exception_init` installs with
`OpenEvent`; never returns). It copies the current TCB (`TCB_CURRENT`, the `TCBH` entry that 0x108 points to),
then each frame prints the exception name (`names[(cause >> 2) & 0xF]`, the initialized local whose
copy is `D_80010000`), the break code (`*(u32 *)epc >> 6`: 0x1C00 = break 7, divide by zero; 0x1800
= break 6, overflow), the labels `Exception_text_tbl[37]` and the registers. Select on controller 2 cycles
`mode` (0 = registers, 1-3 = `debug_mem_dump` mode - 1); triangle toggles the dump address between
main RAM and the scratchpad. The NON_MATCHING C is 3 instructions long. Found so far: the label
table base needs a `DEBUG_TEXT *msg` local set before the loop, the break code and the register
column are one local (`n`, in `s1`), and `for (i = 0, n = 0; ...)` gives the target's init order.
Still different: the target keeps `Exception_fmt_word` in `s0` for the last five prints (ours reloads it
with `lui`/`addiu` each time; a `char *fmt` local gets hoisted out of the outer loop instead), and it
schedules the hoisted scratchpad base `lui 0x1F80` ahead of `msg`'s `la`.
Lead: holding the format in the loop counter (`i = (uint32)Exception_fmt_word;` before the last five
prints, passing `(char *)i`) gives the target's exact length (307 instructions) and its `$s0` reuse:
a variable set in several places gets no constant equivalence, so GCC neither hoists nor
rematerializes it. A separate `char *fmt` is hoisted. What's left is register allocation: the
target gives `i` (counter, format) `$s0` and `n` (break code, column) `$s1`, ours the reverse; moving
the break code into `i` fixes `i` but pushes the column to `$s2` (12 differing spots instead of 18).
Declaration order, `for (n = 0, i = 0; ...)` and a separate break-code local don't help. A
permuter run from the `i`-reuse version is the next step. Moving `msg`'s assignment into the loop
makes it longer (317).

## WORK_48 kinds

A slot of the effect pool `Effect_work_tbl` (`Open_EFFECT_WORK` / `Close_EFFECT_WORK`) is an object whose kind is `id_2`: the
pool update (game's `effect_stage_move`/`effect_common_move`) calls `handler[id_2]`, from the stage overlay's table (pointer at
scratchpad `0x1F800064`) for ids below 0x80, and from `D_80089858 + id * 4` for 0x80-0x8A (11 ROCK_NEO kinds). As
Capcom does with `EM_WORK` -> `MODEL_WORK`, each ROCK_NEO kind has its own full struct and its handlers take it; the
shared code takes the generic `WORK_48`, and callers cast at the boundary (`Close_EFFECT_WORK((WORK_48 *)wp)`).

| Id | Struct | Handler | Family | Kind-specific bytes |
|---|---|---|---|---|
| 0x80 | `W48_80_WORK` | `Effect_explosion` | model | `sound_C`/`size_D`/`variant_E`/`level_F`, `hw_44` |
| 0x81 | `W48_81_WORK` | `Effect_ghost` | model | `ptr_44` |
| 0x82 | `W48_82_WORK` | `Effect_buster_hit` | sprite | `field_C` (byte, from the spawner `buster_hit_effect`) |
| 0x83 | `W48_83_WORK` | `Effect_smoke` | sprite | |
| 0x84 | `W48_84_WORK` | `Effect_arm_hit` | sprite | `field_C` (byte) |
| 0x85 | `W48_85_WORK` | `Effect_shot_hit` | sprite | `add` 0x28, `spd` 0x30, `dir_40` |
| 0x86 | `W48_86_WORK` | `Effect_debris` | model (debris) | `ang_y_C`/`ang_x_E`, speed in the matrix's `t` bytes, `ptr_44` |
| 0x87 | `W48_87_WORK` | `Item_drop_move` | model (debris) | same as 0x86 |
| 0x88 | `W48_88_WORK` | `Effect_explosion2` | model, then sprite | `field_C` (byte), `hw_44`; `efc` union (routine 3 animates it as a sprite) |
| 0x89 | `W48_89_WORK` | `Effect_dash_spark` | sprite | `ang_28[8]`, `idx_38[8]` |
| 0x8A | `W48_8A_WORK` | `Effect_wall_spark` | sprite | `field_C`, `idx_D`, `timer_E` (records `W48_8A_REC`) |

The kinds come in two families laid over 0x14-0x43, the two halves of the `EFC` union that `WORK_48.efc` keeps for
the shared code (and `SHL_WORK.efc` at 0x88): `EFC_MODEL` (`data` from `Model_work_init`, `mtx`, `pos`, `rgbc`; bit 2
of `routine_0` set) and `EFC_SPRITE` (`code`, `rgbc`, `pos[3]`, two bytes and two halfwords, kind data from +0x14).
The kinds' own structs write them out at their offsets (`data_14`, `mtx`, `pos_38`, `rgbc_40`; `code_14`, `rgbc_18`,
`pos_1C[3]`, `field_22..26`). `shift_effect` moves `efc.model.pos` or `efc.sprite.pos` by that bit. The name follows Capcom's shot code (`wk_p->efc.model.m`, `.sv`, `.rgbc`). The debris kinds copy the whole
matrix as a `MATRIX` (`debris_tumble`), but keep their speed and acceleration in its `t` bytes, so their struct has
`m[3][3]` plus `vx_2C..az_36` and passes `(MATRIX *)wp->m`. `map_obj_debris` creates kinds 0x80 and 0x83 through one
reused local, so it stays generic. `debris_spawn` and `item_drop_set` are spawners (of 0x86 and 0x87), not
handlers. The overlays' kinds (below 0x80) use the generic type until they are decompiled. Older entries below use
the names from before this split (`u_18.s`, `u_18.mtx`, `field_C.rec`, `u_44`, `field_2`/`flag_3` = `id_2`/`type_3`).

## Shot pools: SHL_WORK and PL_SHL_WORK

Capcom's `SHL_WORK` (their shot 0x38: `be_flag`, `id`, `type`, `routine_0..2`, `pos_l`, `pos`, `efc.model.m` /
`.sv` / `.rgbc`, and `free[]`, over which `SHL38_FREE` is cast) is the slot of the pool `Shl_work_tbl[32]`, kind 0x60
(`Open_SHL_WORK` / `Close_SHL_WORK`; the scene code and the overlays). Ours: header, the `MODEL_WORK` layout to 0x87,
an `EFC` at 0x88 and `free[0x54]` at 0xB8, for the overlays' shot kinds to cast their own structs over. ROCK_NEO has
no per-kind code for this pool yet.

`EFC` (model or sprite) is the same type as `WORK_48.efc`: the player's shot stores the sprite one's packed start word
`0x3D48002E` at 0x88, the same value `WORK_48`'s sprite kinds store at 0x14, and the layout after it (code and colour,
position, two bytes, two halfwords) is the same. Where `EFC` starts and that `free` follows it are inferred from that
match and from `EFC_MODEL`'s size (0x30); Capcom's offsets for `SHL_WORK` aren't known.

The player's shots, pool `Pl_shl_work_tbl[16]` (kind 0x10, `Open_PL_SHL_WORK` / `Close_PL_SHL_WORK`, spawned by `pl_shot_set`),
have their own struct, `PL_SHL_WORK`: same layout, with the sprite `EFC` and the free block written out, because a
player's shot keeps its own bytes in both (the flight direction `dir_A4` in the EFC's kind bytes, `tgt_BC` and
`owner_C4` in the free block). Its `id_2` is byte 0xB of the player's action record (`Weapon_shot_kind`); the handlers are
`Pl_shl_normal_arm` and `Pl_shl_buster` (`pl_shl`, tables `Pl_shl_normal_arm_tbl`/`Pl_shl_buster_tbl`, `PL_SHL_FUNC`).

`SHL_WORK.field_C` stays a byte: `Open_SHL_WORK` clears 0x0C-0x0F with `*(uint32 *)&wp->field_C = 0`, and with a
`uint32` field the cast folds away and the store is scheduled one slot later.

## To do

- **Compiler:** test `-funsigned-char` with the first plain `char`.
- **Ghidra:** create the function at `0x800680BC` (code not disassembled); define `MSC00`'s first
  two words as data.
- Where the stage overlays are loaded from (ties to the SHL byte and the BSS-in-file question).
- **`Cd_ring_buf` (0x800B5DB0, 0x5000) is shared memory.** The CD ring uses all of it (10 slots of
  0x800), but other files keep data at fixed offsets inside it: `code_8006430C` (many fields, words
  and bytes from +0x100 to +0x1EE0), `player`, `scene`, `code_8003AC24`, `code_8005C258`. Since C
  variables can't overlap, the original had one buffer used for different things at different
  times (a union, or casts). Its real owner, and its name, are open until those users are decompiled.
- Verify the .BIN archives against the comb format; the sound file next (Sound_work’s fields,
  Sound_seq_stop_all and the two other sound wrappers, Sound_flags’s bits); Clut_buf’s second copy and
  where the VRAM upload happens

### sound.c: seq/pan/update (Sound_seq_play, Sound_sep_play, calc_vol banked)
- `Sound_seq_play`/`Sound_sep_play` (SEQ/SEP start) tail-call-merge two `SsSeqPlay`/`SsSepPlay` calls
  in an if/else (loop flag 0/1); both use a `SOUND_WORK *work = &Sound_work;` local (AC58 assigns it before `vab_find`).
- `calc_vol` angle needs `angle = a - f(); angle &= 0xFFF;` as two statements; `Game_work.mono` is sint8 at 0x58.
- `volume_update` and `Sound_seq_stop_all` banked (consolidation pass): the sequence-channel loop is
  `chan = Sound_seq_chan_tbl; for (i = 0; i < 4; chan++, i++)`. The pointer increment must come
  *before* `i++` in the for's step; with `i++, chan++` (or `chan++` at the end of the body) the
  delay slot after `SsSeqSetVol` gets `i++` instead. `Sound_seq_no` is GCC's second giv
  (`&chan->seq_num`), not a separate array.

`code_80037534` (`src/rock_neo.exe/code_80037534.c`): banked `Player_weapon_attack_calc`, `_80037604`,
`_80037634`, `_80037664` (four field readers of `Weapon_param_tbl[n][owner->rec[n].idx[k]].val[k]`).
`Map_obj_remove`, `Map_obj_life` and `Map_obj_hit_life` were parked over the `addu at,v0,at` operand
order; all three matched once the table was addressed by literal address (see the third pass).

`code_80037534` (second pass): banked `Player_weapon_init` (clears the 16 `TBL_IDX` records of an owner, then
reloads each `val`), `Map_obj_hit_damage`, `Map_obj_break_update` (pops `D_8009A376[Cell_stack_idx]` into `map_obj_break_spread`
until `Cell_stack_idx` is 0). Parked: `Player_weapon_refill` (target reads `Player_work+0x172` with its own `lui`,
then builds `&Player_work` again; ours folds both into one base), `map_obj_break` (target keeps arg in a2,
`li a0,4` in the delay slot, then `move a0,zero` on the fall-through; the address, `&Stage_idx_tbl[arg0].val`,
matches. Also tried `?:` (becomes `sltu`/`sll`) and an if/else with two calls).
`PL_WORK` gained `tbl_sel` (0x172) and `rec[16]` (0x4F4); `TBL_IDX` gained `val` (0x06). The functions
that take the record owner are passed `&Player_work`, so their parameter is `PL_WORK *`.

`code_80037534` (third pass): banked `map_obj_break_push`, `map_obj_damage`, `Shot_map_check`, `map_obj_break_spread`,
`map_obj_debris` (3 args: `kind`, count exponent, table index; `map_obj_break` passes its `arg0` as the third).
- **`addu at,idx,at` operand order = literal address.** maspsx only emits `addu $at,reg,$at` when the
  operand is a numeric constant > 32767 (`maspsx/__init__.py`, "lhu $2,49344($2)" case); an `extern`
  symbol gives `addu $at,$at,reg`. So the 12-byte table at `0x8015C000` is accessed as
  `((IDX_ENT *)0x8015C000)[n]` (`Stage_idx_tbl` in `stage.h`): the stage's `IDX` file, loaded there
  (`notes/disc.md`). The "table at `0x8015C006`" is the same entries' `val` field: `&Stage_idx_tbl[n].val`
  gives the target's literal `lui`/`ori 0x8015C006` (taking `&Stage_idx_tbl[n]` and adding 6 later does not).
- Scratchpad map window (`Map_org_x/y` 0x40/0x41, `Map_w/h` 0x44/0x46, `Map_cells` 0x48) in `stage.h`.
- `map_obj_break_spread` needs an unused 8-byte local (frame 0x20).
- `Camera_cmd_set` (`code_80037FB4`) takes one argument and passes it on to `camera_cmd_push`: its callers
  load an address into `a0`, and nothing in between touches `a0`, so the call has no argument setup. `map_obj_debris` angle `j * step` is
  strength-reduced by GCC (a separate `ang` accumulator puts its init before the zero-trip test).
- `Cell_stack` (`Cell_stack`) / `Cell_stack_idx` (`Cell_stack_idx`): stack of packed cells, see `renames.txt`.

`code_80037FB4`: `camera_now_set/C08/C54/CA0/CEC` each copy a `VECTOR` (struct assignment) to one of
`D_800A39A0/B0/C0/D0/E0` and store three ints beside it (`D_800A3964..` / `3970..` / `397C..` /
`3988..` / `3994..`): five slots of a table. `camera_rot_dist` (parked, `NON_MATCHING`): shortest
distance mod 0x1000 from arg0 to `D_800A3968`; GCC inverts the `a < b` test and swaps the two
branch bodies, `>=`, swapped names and `-=` forms were also tried.

`code_80043F34` (batch 20261117 #4, recovered from its session log after the timeout revert): banked
`Effect_smoke_move1`, `Effect_smoke_move2`, `Effect_smoke_move3` (near-twin per-frame steps of the sprite kinds:
`flag_3` picks how pos_1C, field_24 and the colour word move; `case 2:` shares `default:`), and parked
`Effect_explosion_move` (`NON_MATCHING`; register allocation only, in the distance test against Player_work: the
target keeps the player's coordinate in v1 and the three squares in a1/a0/t0, the attempt gives v0 and
a2/a1/a0). Consolidation retried six more shapes of the distance test (squares into locals, reversed
subtractions, the sum in a reused local, `r *= r`): all register-only differences. `Effect_explosion_size` (a jump-table function) was in progress when the session was killed; still
assembly. The sprite kinds that keep their position in `pos_1C` (`Effect_shot_hit_step_back`, `Effect_shot_hit_launch`,
`Effect_shot_hit_fly`) are kind 0x85 (`W48_85_WORK`): acceleration at 0x28 and speed at 0x30, unlike the debris
kinds 0x86/0x87, where 0x2C is the speed and 0x32 the acceleration (see "WORK_48 kinds").

`code_8003A3B4`: GTE lighting. Banked `Light_stage_init`: for each of the 0x800 `Stage_idx_tbl` entries
with a `ptr`, finds the `Stage_hed_tbl` entry (the stage HED file, `HED_ENT` = {id, model}, loaded at
`0x8013A000`) whose model has the same low 24 bits and copies `ptr->unk18[1]` into the entry's `val`,
then calls `light_init` and `light_model_set`. It was parked while the HED list was a `uint32 *` at
`0x8013A004`; with the 8-byte struct the plain `Stage_hed_tbl[j].model` loop matched. `light_init`
(banked) resets three light tables that `light_model_set`/`Light_player_set` hand to `SetLightMatrix`,
`SetColorMatrix` and `SetBackColor`: `SVECTOR Light_dir[3]` (light directions), `CVECTOR Light_color[3]`
(light colours, `<< 4` into the colour matrix's columns), `sint32 Light_ambient[3]` (back colour). Each is a
pool common, tentative in `code_8003A3B4.c`; `$gp` reaches only element 0, other elements are `sym+off`,
which splat labels separately (`D_80098872`, ...). Both (banked) then walk the six LOD words of
`STG_MODEL`s (`stage.h`): each LOD's header word holds its header length in words - 1 (low byte) and a
part count (bits 8-13), and each 8-byte part goes to `light_face_calc`. `Light_player_set` does this for
`Support_stg[1]` (SUPPORT's STG at `0x801F6000`; record 0 has id `0xFFFFFFFF`), `light_model_set` for every
model in the stage HED list. The target counts the LOD index 6..11 (the word index; map_blocks_draw also
reads words 6-8), hence `lod[lod - STG_LOD_WORD]`; a 0..5 counter adds an instruction. Parked
`light_face_calc` (`NON_MATCHING`): for each 16-byte face of `p[1]` (count in the top byte, address in the
low 24 bits) unless bit 26 is set without bit 24, it unpacks three byte vertices (y = `-(uint8)`), takes
the cross product (`OuterProduct0`), shifts it below 0x6883, `VectorNormal`s it and stores the
`NormalColorCol` colour in the face's low 24 bits. The target evaluates the inner "larger magnitude of
n.vx, n.vy" twice (for the outer compare against n.vz, then again for the result), which only a macro
does, so a MAX_ABS-like macro is original; its exact form is unknown. The left side of each compare is
evaluated once and the right side is branchy: all-ternary `ABS` expands the inner argument three times
(+40 instructions), all-builtin `abs()` compares with `slt`; builtin left + ternary right (the attempt,
macros local to the parked block) leaves one extra `move`. The flag test has to be written as sign tests
(`(sint32)(f[0] << 5) >= 0`); a mask test folds into one `and`/`beq`.

`code_8002E7A8.c` (batch 2): banked `player_view_mtx_get` (view matrix from `Player_work[n]`; `Player_work` is
now an array, the target indexes it by symbol; `unk56` read as `(uint16)` for `lhu`), `joint_mtx_calc`
(scratchpad matrix `0x1F8000C0` + `ApplyMatrix`/`RotMatrix`/`MulMatrix`), `Pl_special_shot_check` (counts
`Pl_shl_work_tbl[n]` by id into `pl_shl_count[16]`; `D_800BFB22` is declared as a second `SHL_WORK` array so
the access keeps its own `lui`), `Angle_xz_vector`, `Angle_xz_svector` (`catan` of the x/z delta).
Parked `lockon_probe_set` (`NON_MATCHING`; 4-entry table at `D_8009A306`, stride 0x14): the target keeps
`&D_8009A306` in a3 for the first compare and the loop; ours folds the first compare to `lui`+`%lo` and
rebuilds the base for the loop (local pointer, `e++`/flag pointer, index forms tried). Update: with
`base = &Lockon_probe_tbl[0].id_6` copied to a separate loop pointer (and `flag = base + 9`) only the loop counter
(target t0) and the `Lockon_probe_tbl[i]` offset (target a3) are swapped.

`code_8002E7A8.c` (batch 3): banked `pl_joint_calc` (joint matrix/position update on the player, `PL_WORK.joint_mtx`/`joint_pos`: scratchpad
matrix + `ApplyMatrix`/`RotMatrix`/`MulMatrix`/`ScaleMatrix`; the byte at `0x1F800074` is a shift count,
also written as `Scratch_scale_shift`; needs an unused 8-byte local), `Set_Atari` and `Set_Atari2`
(queue one/two `SLOT_REQ` entries in `Atari_queue[0x40]`, count in `Atari_count`, value in `Atari_flags[n]`,
then copy the vector or the midpoint into `Homing_target_tbl[slot] + 0xBC` for each slot bit of
`owner->mask_4 & Homing_target_used`; the register match needs a separate `mask` local and `i` used as the
`owner->mask_4` temp). Parked `fog_room_restore` (`NON_MATCHING`): copies the 0x28-byte block at
`Fog_room` to `Fog_cur` after `SetFarColor`/`SetFogNear`; the copy is right, but the target keeps
`&D_800BC818` in s0 from the start (also the copy end pointer) while ours rebuilds `D_800BC818-0x20`.
Parked `pl_shot_set` (`NON_MATCHING`; spawns a `SHL_WORK` slot from `PL_WORK`, claims a slot with
`homing_target_set`): the target computes `pl + sel * 8` at the end of each branch, ours once after the merge.
`homing_target_project` (GTE: projects each claimed slot's position at +0xBC through `Scratch_view_mtx`, then
clears it) banked with `psyq/inline_c.h`; its screen XY local is 8 bytes (frame 0x10), and `mask <<= 1`
sits at the end of the body.

`code_8002E7A8.c` (batch 4): banked `Obj_id_work` (id byte -> pointer into one of eight work pools,
kind from `Obj_id_class`; `kind` must be `sint32` for the `slti` switch), `Calc_arc_angle` (launch
angle from a delta, with an unused 8-byte `SVECTOR` local; `to->vy > from->vy` fixes the reg order),
`View_check_center` and `View_check_ang` (view-cone flags: same body, the first reads positions at 0xC4 and
the angle at 0x56, the second takes positions at 0x14 and the angle as the 5th argument). Both need
`m[0] = 0x1000` written after `sv.vz`, and each `|=` test written as `(x >= 0 && ...) || (x < 0 && ...)`,
which gives the shared `ori`; this probably also fixes parked `view_cone_check`. Parked `model_dir_search`
(`NON_MATCHING`; binds a table entry (kind, id, sub) to an object): only the entry pointer / counter
registers (a1/a2) are swapped. `homing_target_project` stays assembly (GTE, same decision as above).

`code_8002E7A8.c` (small functions): banked `Obj_id_class`, `Obj_pos_adj_round` (16.16 vector rounded to
`SVECTOR`), `Calc_degree_ratan` (`ratan2` of the x/z delta + 0x800), `Atari_init`, `Draw_dist_far`
(scratchpad fog setup, `SetFogNear(Fog_room_near, 0x180)`). Parked `Fog_color_get` (`NON_MATCHING`): copies
`Fog_color..74` into an `SVECTOR`; the target does load/store pair by pair, GCC hoists the later loads
above the earlier stores (struct, `sint16 *`, `*v++` and `volatile` forms tried).
Banked `Angle_diff_clamp` (signed angle difference on a 0x1000 circle, clamped to +-limit; `r = limit`
first, and the else-branch test written `limit > 0x1000 - d`). Parked (`NON_MATCHING`): `Pl_Char_Move_Upper`
(steps a `KEY_ENT` table; target loads `lbu 0x101` before `lw 0xFC` and keeps `ctl` in a2 with a copy in a1)
and the slot allocators `Open_EVE_WORK`, `Open_WORK_50` (pool bitmask scan; only the store order
differs: the target keeps the stores in source order around the mask update). A scratch test with the
mask as a struct member (`MEM_IN_STRUCT_P`, so the store aliases the `wp->` stores) gave exactly the
target order, so the mask words (`Eve_work_used`, `Work_50_used`) may be members of a pool struct; a scalar
`uint32` lets the scheduler hoist the `wp->` stores. The model-pool allocators `Open_EM_WORK`,
`Open_SHL_WORK` and `Open_PL_SHL_WORK` are banked: they matched once `field_74` (a `sint8`, read with `lb`
everywhere) was cleared with one word store over 0x74-0x77, like their other multi-field clears.

Banked `obj_part_split` (initialises a child object from slot n of a parent: copies the 32-byte block at
parent+0x240+n*32, position from parent+0x180+n*8, takes and clears the id at parent+0xF9+n*4; the id
field is `sint8` so the `-1` store is `li -1`) and `homing_target_set` (claims a free bit of `Homing_target_used`,
24 slots, records it in owner+4 and stores the value in `Homing_target_tbl[slot]`). Parked (`NON_MATCHING`):
`Open_WORK_5A4` (the `WORK_5A4` allocator: only its `field_2` halfword store is scheduled before the
`Work_5A4_used` update, where its three matched twins keep source order),
`Muku_elevation` (clamped angle step toward a target; target keeps the `limit` parameter in s2 and a copy
in s1, GCC merges them) and `Calc_local_vec` (rotates an offset (x, y, z) by an angle into a VECTOR; same
param/copy pair issue for x and z). Also parked (`NON_MATCHING`): `Angle_ck`, `Angle_range_check`,
`Angle_range_check2` (two-sector angle test, 1 if within +-half1 of center1 and +-half2 of center2; target
keeps the result in v0 and a copy of the angle in v1, GCC uses a scratch register), `Muku`
(`Muku_elevation` on `Angle_xz_svector`, same s2/s1 issue), `view_cone_check` (GTE view-cone test:
RotMatrixY/RotTrans, returns 0x10 behind, 2 inside; target stores `m[0]` late and shares one `ori 2`
between the x >= 0 / x < 0 paths) and `Calc_hit_side` (direction quantizer vs a base angle, returns
angle | side << 16; only the prologue order differs).

`code_8002E7A8.c` (batch 5): banked `obj_arc_angle_std` (`obj_arc_angle` with arc 0x100), `Obj_target_vel_set`
(velocity (+0x44..0x4A) toward a target at speed `s`: `d * s << 8 / dist`, time = dist / s; the three stores
must be written vx, vy, vz, time) and `Vec_turn_toward` (rotates unit vector `a` toward `b`: two
`OuterProduct12`, a scratchpad-like static matrix, `ApplyMatrix` twice, `VectorNormalS` of the closer result;
`angle` must be `sint32` and the `>> 16` chained `turn_vec_pos.vz = turn_vec_neg.vz = ...`, else GCC keeps `limit`
in an extra s-register). The `turn_mtx`..`D_80098654` statics are now `MATRIX`/`SVECTOR`/`VECTOR` objects.
`Player_work.pos` is an `SVECTOR` (the 8-byte copy in `Obj_player_dist_calc` only compiles with the unaligned
`lwl`/`lwr` per-access form from a struct member, not from a cast pointer). Parked (`NON_MATCHING`):
`Obj_player_dist_calc` (squared xz distance, `<< 2`, of every object in three pools to each of the two players, -1 when
over 0x10000000, stored at +0x80/+0x84; the target keeps `Em_work_tbl` in t6 across the outer loop, computes the
next-object pointer first (`a3 = a1 + size`) with the counter increment in the branch delay slot; ours moves the
pointer add into the delay slot and the counter to the loop tail; needs an unused 8-byte `SVECTOR` local) and
`Model_key_unpack` (unpacks 75 twelve-bit values from the 0x20-word block at `0x1F800180` into 25 `SVECTOR`s at
`0x1F800120`; the code is identical, only the register assignment differs: target d=a1, s=a2, counter=t0, ours
d=a3, s=t0, counter=a2). `homing_target_project` stays assembly (GTE; needs the repo-wide GTE decision above).

`code_8002E7A8.c` (consolidation): the player and every pool slot share one object header (routine_0,
kind_1, flags at 6, position at 0x14, 16.16 position at 0x1C, angle at 0x56, model data at 0x88/0x90-0xAC,
keyframes at 0xF8-0x106). `Obj_work_flag_change` and `Work_room_change` apply `obj_work_mask_set`/`shift_model`/
`shift_effect` to several pools, `model_dir_search` writes by kind, so `FLAG_WORK`, `MOVE_WORK`, `POS_WORK`,
`ATTACH_WORK`, `TURN_WORK` and `POS14_WORK` stay views until that header has a type. Merged: the keyframe and
joint views into `PL_WORK` (`tbl_F8`..`unk106`, `owner_188`, `base_mtx`, `joint_mtx[15]`, `joint_pos[15]`,
`pos_1C`, `pos_428`, `svec_438`), `OBJ_10C` into `SHL_WORK`, `shift_eve`'s pointer into `EVE_WORK`.
`Pl_Char_Move_Upper` is down to the order of its first two loads (lbu time before lw ent_FC) after reusing the
parameter as the copy of ctl.

`code_8002E7A8.c` (consolidation 2): the common header now has Capcom's type, `MODEL_WORK` (their source
passes `EM_WORK` to `Model_work_init`, `Obj_pos_set` and `EM_Char_Set` as `(MODEL_WORK *)`; field names from
it: `id`, `type`, `pos` 0x14, `pos_l` 0x1C, `old` 0x2C, `old_l` 0x34, `spd` 0x44 (pad = time), `add` 0x4C,
`ang` 0x54, `ang.vy` the facing). `ATTACH_WORK`, `FLAG_WORK`, `MOVE_WORK` and `POS14_WORK` merged into it;
`POS_WORK` into `WORK_48` (`shift_effect` only sees `WORK_48`/`WORK_50`). Like Capcom, the pool types keep
their own structs with the same leading layout: `SHL_WORK` (`pos`, `pos_l`, `old`, `old_l`, `ang`),
`WORK_3C0`/`WORK_5A4`/`EVE_WORK` (`pos`) and `PL_WORK` (`pos_1C` -> `pos_l`, `unk56` -> `ang`). Still views:
`TURN_WORK` (`Pl_pos_set`, only overlay callers; fields beyond MODEL_WORK at 0x428), `VIEW_WORK`
(position at 0xC4, overlay callers only; SHL_WORK has `owner_C4` there), `CHILD_WORK`
(`obj_part_split` has no callers; `CHILD_PARENT` was merged into `WORK_5A4`, see below; `CHILD_WORK` looks like a MODEL_WORK but writes a halfword at 0xAC, where
MODEL_WORK has the byte `idx_AC`). `SLOT_ENT`/`SLOT_VAL` merged into one `SLOT_ENT[4]` at `Lockon_probe_tbl`
(`lockon_search` uses that base; the old labels `D_8009A306`/`310`/`31A`/... are fields of it).
Retried with the new types (no new matches): `lockon_probe_set` (now two registers from matching),
`model_dir_search`, `EM_Char_Move2`, `Model_key_unpack`, `pl_shot_set`, `Obj_player_dist_calc` (unchanged).

`code_8005C258.c` (small functions): banked `Automap_update` (calls `automap_visit`, `automap_draw`),
`Pl_life_full` (`Player_work+0x6E = +0xB0`, then `Gauge_show_release`), `Gauge_boss_set` (arms slot
`Gauge_boss_active`..`E46`), `Gauge_show_hold`, `gauge_life_exec` (dispatch through `Gauge_life_routine_tbl[wp[4]]`).
Parked `gauge_show` (`NON_MATCHING`): the target loads and stores `Gauge_life_mode` through one `lui`+`addiu`
base register (`$v1`), but GCC folds `&Gauge_life_mode` into `lui`+`%lo` on each access; a pointer local and
a `volatile` pointer both fold the same way. The store to `Gauge_life_timer` uses its own `lui`. So `Gauge_life_timer`, `Gauge_life_mode`, ... are separate globals,
not fields of one struct (declared in `code_8005C258.h`). `gauge_life_exec`'s `wp` is the 9-byte object at
`Gauge_work` (byte +4 indexes `Gauge_life_routine_tbl`); it stays `uint8 *` until that object's layout is known.

`code_800456D8.c`: banked `Effect_debris_wait`/`Effect_debris_wait2` (`WORK_48.timer_B` countdown, then `routine_8`
+= 2 / += 1), `Effect_debris_vanish` (`Sound_call2(0xCF, &wp->pos_38)` then `Close_EFFECT_WORK`), `Effect_explosion2`
(`Effect_explosion2_tbl[wp->routine_8](wp)`). Parked `effect_param_select` and `effect_param_select2` (identical, `NON_MATCHING`):
the target is `Obj_id_class(wp->kind_1)` followed by `move v1,v0`; GCC drops the dead copy for a
`void` function with a local, and a `return` form emits no move either (also tried `register`).
Also banked: `Effect_dash_spark`/`Effect_wall_spark` (`Effect_dash_spark_tbl`/`Effect_wall_spark_tbl[wp->routine_8](wp)`), `Entry_walk`
(`Entry_walk_tbl[wp->flag_4](wp)`), `Effect_dash_spark_end`, `Item_drop_collect` (`WORK_48.flag_3` picks sound 0x9E/0x9D).
Banked `explosion2_burst_start`: copies `Explosion2_burst_tbl..CF` into `WORK_48`. It was parked over the `field_14`
word copy (the target does it third; GCC delayed it to the end), but it matches as written since the
later `WORK_48` type changes.
Parked `Effect_explosion2_init` (`NON_MATCHING`, spawn/init of a `WORK_48` by `flag_3`): all instructions match except the
tail layout. The target tests `flag_3 & 0x80` with `beqz` (`sub = 0` store, then `j` to the shared `Model_work_init`)
and keeps the `sub = 4/5/6` arms as three separate stubs; ours inverts the 0x80 test and merges the arms. Tried
flat if/else, nested, `goto init`, `sub = flag_3 & 0xF` vs constants.
Banked: `item_drop_spin` (matrix at `WORK_48+0x18` with diagonal `field_3E`, `RotMatrixY(field_C.angle)`, angle
+= 0x100; chained store `m00 = m11 = m22`), `Effect_debris_shrink`/`Item_drop_shrink` (same matrix with the diagonal
`pos_38.pad >> 1` for m00/m22; `field_2E += field_34`, `pos_38.vy += field_2E`,
`field_3E -= Debris_scale_tbl/Item_drop_scale_tbl[field_A] >> 3`, `routine_8++` once `field_2E >= 0`), `svec_distance`
(distance of two SVECTORs via `SquareRoot0`), `explosion2_burst_step` (steps through the 8-byte records at
`Explosion2_burst_tbl`; separate symbols indexed by `i * 8`). Parked `dash_spark_check` (`NON_MATCHING`; Player_work
`unk09 == 3` and `unk11C & unk128/unk12A` pad test, else `routine_8 = 2`; returns 1/0): the target ends the
two AND tests with `beqz`/`li 1`/`move 0`, GCC emits `sltu` for `hit != 0` (tried nested returns, a `hit`
local with `goto fail`, and `== 0` forms).

Batch (`item_drop_get`, `_8004602C`, `_80047EC8`): banked `item_drop_get` (proximity test like `debris_touch_check`, then
calls `Money_add`/`Pl_life_add` with `Item_zenny_tbl`/`Item_life_tbl[Game_work 0x5B][field_A]`; `field_A` is kept in a
local) and `Item_drop_move` (per-frame draw of the effect: `Item_drop_tbl[routine_8]`, then one `Billboard_alloc` primitive
filled from the four columns `Item_drop_glint_uv_tbl/C2/C4/C6`, each its own symbol). Parked `Effect_dash_spark_draw` (`NON_MATCHING`;
eight spark lines around the player's position at `Player_work+0x400`/`+0x418`): structure matches; the else-branch
angle `- 0x100 + rand` becomes `li 0xff00; addu` (as in `Effect_dash_spark_init`), the `y - (sin - 0x10)` is folded to
`y + 0x10 - sin` where the target keeps the `- 0x10` on the sine term, the primitive pointer is copied to `a2`, and one
`addu s0` has swapped operands.

Batch (`Effect_dash_spark_init`, `_80045BC8`, `_80046F38`, `_80045CE8`, `_800477A0`, `_80046B34`): banked
`debris_touch_check` (proximity test of the effect at `pos_38` against both players:
`(uint32)(dx + r + 0x32) <= 2r + 0x64` with `r = Debris_scale_tbl[field_A + 6]` as `uint32`; the second player is `Player_work[1]`). Parked, all `NON_MATCHING` with the best attempt kept:
- `Effect_dash_spark_init`: only `- 0x100 + (rand() & 0xFF)` differs (GCC folds it into `ori 0xff00`; the target does `addiu -0x100`
  then `addu`) and one `addu` operand order. The `Player_work` base is hoisted by taking the result of
  `dash_spark_check` in a `uint8` local first, then `pl = Player_work`.
- `item_drop_color_set` (samples four 32-word tables `Item_drop_color_tbl` at `(t + 10 * j) & 0x1F` into four rows of five words at
  `Item_drop_color`, `t` = scratchpad half-word `0x1F800002`, then copies each word of `Item_drop_energy_color_tbl[6]` into four words of
  `Item_drop_energy_color[6][4]`): the table reads match as plain 2D indexing; the target keeps `&Item_drop_color` in a register
  (+0x14 per row) for column 0 but reaches columns 1-4 with a `lui` each, and keeps loads and stores strictly
  alternating. Scalar externs for those columns let the scheduler reorder (non-struct stores do not alias the
  array loads); `volatile` made it worse.
- `debris_spawn` (spawns `count` effects round a circle; `weights` bytes pick one of five tables, `kind` picks a row of
  `Debris_size_tbl`): whole body matches; only the prologue move order (a2, a3, a1 vs a1, a2, a3) differs. What made the
  body match: `for (...; i++, ang += step)`, signed `switch` value, `(rnd & 3)` written inline (no local), stores
  in the order `field_A`, `field_3E`, `field_C`, `field_C+2`.
- `Effect_explosion2_size` (per-frame colour/scale fade of a `WORK_48`, `switch (flag_3 & 0xF)` with cases 0/3/default sharing
  code): prologue, sums and jump table match; the target keeps the five colour tails separate (each ends in a jump
  to one shared `or; sw`) with the channel in a2, GCC cross-jumps them. Separate locals per case did not help.
- `item_drop_set` (two bursts of effects, `spec` packs count/kind of each): only register allocation; the target
  spills the second burst's count and kind and both table pointers (frame 0x70), ours keeps `count2` in a register.
- `Obj_item_drop_n` (picks `D_800988xx[kind pool][field_2][n].spec`, calls `item_drop_set`): only the last add differs
  (`addu v1,v1,v0` in the target, `addu v0,v0,v1` here). `Obj_item_drop` (same with n = 0) and `Effect_debris_init` are banked.
`WORK_48` gained `field_2C`..`field_36`, `field_40`, the `u_44` union (`ptr` / `hw[2]`) and `pos_38` (an `SVECTOR`; its `pad` was `field_3E`).
The 8-byte `lwl`/`lwr` position copies are plain `SVECTOR` assignments (GCC copies a 2-aligned struct that way), so
the old `BYTES8` type is gone.

Bouncing-debris routines of `WORK_48` (`code_800456D8.c`): banked `Effect_debris_move` and `Item_drop_fall` (move by
`field_2C/2E/30`, collide with `Scr_move_check(&pos, &old, 1, HIT_ENT *)`, halve the vertical speed on a floor hit
(`0x1000`) and restart the matrix with `RotMatrixY(field_C.angle)`). Parked, `NON_MATCHING`: `Item_drop_blink` and
`Item_drop_wait` (same shape, ground-follow variant; `D_8008A622` is the +0xA halfword of `Item_drop_hit_box_tbl`'s 12-byte
records, read through its own symbol). Only a register differs: the target leaves `ground - (D + 1)` in v0 (copy
of the 8 bytes scheduled between the `D` load and the `addiu 1`); this build puts it in v1. `ground - (D + 1)`
written inline folds to `(ground - 1) - D`, so a local `h = D + 1` is needed to get the separate `addiu`.

`code_800456D8.c` (consolidation): `WORK_48`'s 0x18-0x37 is a union `u_18` by kind: `mtx` (the model kinds, with
bit 2 of `routine_0` set, position in `pos_38`; replaces the `(MATRIX *)&field_18` casts and the raw word stores of
`Effect_explosion2_init`) and `s` (`field_18`, `pos_1C` for the kinds without bit 2, which `shift_effect`/`POS_WORK` moves,
`field_22..24`, and the debris speed/acceleration `vx_2C..az_36`, which share the bytes of `mtx.t` while the debris
uses `mtx.m`). `HIT_ENT` (`Debris_hit_box_tbl`, `Item_drop_hit_box_tbl`) is three (min, max) halfword pairs; `D_8008A622` is written as
`Item_drop_hit_box_tbl[i][j].max_A` (same bytes; only the relocation symbol changes). Retried after the change, no new matches:
`Item_drop_wait`/`Item_drop_blink` (5 + 1 cycles: `ground - h` inline, copy order, `>` compare; the limit stays in the
wrong register), `Effect_explosion2_init` (4: if/else-if with its own call, value local `n` stored per case, a call per case;
GCC always cross-jumps the identical `sub` stores the target keeps separate), `debris_spawn` (clamp order: worse),
`item_drop_set` and `Obj_item_drop_n` (unchanged).

`pl_shl.c` (then `code_8004324C.c`; batch 1): banked `Pl_shot_busy` (player `unk174 & 0xC0 || unk177`; must be `if (a || b)
return 1; return 0;`: two separate `if`s fold the second test to `sltu`, a bare `return a || b` uses a temp),
`Money_check` (`-(Game_work.money < -amount)`: -1 when `money` can't cover a negative change; `money` at
`Game_work+0x1C`, capped at 999999 by `Money_add`), `Pl_shl_normal_arm` (`Pl_shl_normal_arm_tbl[wp->routine_8](wp)` on a
`SHL_WORK` of the `Pl_shl_work_tbl` pool), `Pl_shl_normal_arm_end`, `normal_arm_hit_effect` and `buster_hit_effect` (spawn a `WORK_48`
at the slot's position; in `buster_hit_effect` the `flag_3`/`field_C` stores are written after the position).
Batch 2: banked `Money_add` (0x80043294; `amount` added to `money`, clamped to 999999 when positive, reset to 0
on underflow when not, which also adds it to `Game_work+0x20`/`+0x24` by `c`; does nothing unless `b == 0`),
`Pl_life_add` (`Player_work[n].unk6E += amount`, capped at `unkB0`; player 0's losses are added to
`Game_work+0x4C`), `normal_arm_atari_set` and `buster_atari_set` (queue `x_14`/`pos_2C` with `Set_Atari2`; the source
has one call per value of the `0x6000`/`0x4000` argument, and `normal_arm_atari_set` repeats that `if` in both arms of
its `field_E` test: the target duplicates the `0x6000` setup). `field_C` is `sint8` (read with `lb`; the
`(uint8)` casts give the `andi`/`lbu` before `Obj_id_work`), and `Player_weapon_attack_calc` returns `sint32` (the caller
doesn't re-extend it).
`SHL_WORK.field_8` is split into `routine_8`/`field_9`/`field_A`/`timer_B`; `field_C` holds the owning player's
id (`Obj_id_work` returns a `PL_WORK`: `Pl_shl_normal_arm_init` reads its `joint_pos[11]`/`[14]`; `+0x198` is that
player's state flag for the slot).
Batch 3: banked `Pl_shl_normal_arm_init` (frame has 0x18 bytes of unused locals: an `SVECTOR` + `VECTOR`, like
`Pl_shl_buster_init`'s), `Pl_shl_normal_arm_main` (calls `Obj_id_work` twice: once kept for `unk198`, once for the copy of
`pos` to `old`), `Pl_shl_buster_init` (launch: direction `(0, 0, -0x1000)` rotated by `Camera_pitch_get()`/`field_64`,
speed `dir * Buster_speed_tbl[idx[2]] >> 4`, collision box `hit_78 = &Buster_shot_hit_box`; `field_88` is stored twice, the
constant first; `x_90 = pos.vx = pos_l.vx >> 16` is Capcom's chained form, cf. `efc.model.sv` in
`EM09_49.C`). `buster_dir_set` is empty but takes `(wp, &m)`: `Pl_shl_buster_init` passes both. `Player_weapon_dist_calc`
now returns `sint32` (as `Player_weapon_attack_calc`): `Pl_shl_buster_main` compares it without re-extending.
Parked `Pl_shl_buster_main` (homing flight toward `tgt_BC`, `+0xBC`, the vector `homing_target_project` projects): GCC
store-flags the 0/1 argument of `buster_hit_effect` (`id != 0x7FFF`) into `xori`/`sltu` where the target
branches; if/else, switch, ternary, goto and two calls (not cross-jumped) all tried. The speed multiplies
also differ by a v0/v1 swap (target loads the table byte before `dir.vx`). The rest, including the
`if (...) {...} else { close: ...; return; } buster_atari_set(wp);` layout, matches.
Banked `Pl_shl_buster` (the shot's update: `Pl_shl_buster_tbl[wp->routine_8](wp)`, a table of `Pl_shl_buster_init` and
`Pl_shl_buster_main`, then `Solid_mover_set(wp)`, which the player code also calls: it pushes the object on the
list at `Solid_mover_ptr` when `routine_0 & 3`, and clears `+0x7C`).
`SHL_WORK` fields from these: `spd`/`add` (0x44/0x4C, MODEL_WORK's), `hit_78` (`HIT_ENT *`, read by
`Scr_line_check`), `field_7C`, `field_88`, `rgbc_8C`, `x_90`..`z_94`, `field_96`/`97`, `field_9A`, `dir_A4`,
`tgt_BC` (tested as two words, Capcom's `*(uint32 *)&v.vx` idiom).

`code_800680BC.c` (event steps): `Event_scene_script` is an event table of 8-byte entries (`u8`, `u8`, `s16` frame,
step function), installed as `Scene_work+0xA4` by `event_scene_init` (from `Event_scene_main`, a `Event_scene_tbl`
scene routine called with `&Scene_work`). `Sce_event_update` advances it when `Scene_work.frame_10` reaches the
entry's frame and resets the timer. Entry bytes 0 and 1 are copied to `Scene_work.cut_no_8`/`sub_no_9`;
`cut_frame_18` restarts when `cut_no_8` changes and `sub_frame_1C` when either changes. `Sce_event_set(table, arg)`
(called only from overlays ST15/ST1B/ST1E) installs a table and sets `D_800BC7F0 = arg`; `Sce_event_timer_clear`
(many overlays) clears the timers and both bytes. Banked steps `Event_scene_step_9`, `Event_scene_step_10` (calls stage code
`func_80101D94` at frame 10), `Event_scene_step_11`, `Event_scene_step_12`, `Event_scene_step_18`, `Event_scene_step_20`: at frame 0
each sets `field_9` (and clears `field_A`) of one of `Scene_work.obj_24[0..2]`. `obj_24` is `void *[16]`:
`slot_alloc` fills it from four pools by the kind byte of each object entry, and this scene's entries
(`Event_scene_slots`, opened by `event_scene_init`) make `[0]` a `WORK_3C0`, `[1]`/`[2]` `WORK_5A4`, `[3]` a `WORK_50`.
The object must be read into a local of that type: the byte stores alias the array.
Entries are typed `EVENT_ENT` (`scene.h`); `event_step_call` (0x80068D64) runs the current entry's function
unless `cut_no_8` is 0xFF. Also banked: steps `Event_scene_step_2`, `Event_scene_step_6` (sets `obj_24[3]->field_E` and
`Scene_work.field_64`), `Event_scene_step_7`, and `event_scene_init` (the scene's setup: resets the camera
with `Sce_camera_start(0, 0, 0)`, installs camera script `Event_scene_camera` in `Sce_camera_work.arg_C0` (a `uint32 *`
command list stepped by `Sce_camera_script_exec`) and event table `Event_scene_script`, opens the four `SCENE_OBJ_ENT`s of
`Event_scene_slots` with `Sce_slot_open`, clears `field_64`); `event_room_set(arg)` resets the bytes/halfwords `Room_entry_dest_x`-`Room_entry_fade_out`
(`Room_entry_room = arg`, `Room_entry_stage = 0x18`); `part_col_step(obj, n)` steps
`WORK_5A4.pos_180[n].col` by 0x421 up to 0x4210 (an RGB555 fade on `obj_24[1]`). It matches only with the
field written at each use: a `sint16 *col = &wp->pos_180[n].col` local adds an `addiu 0x180`. Its 8-byte
frame comes for free: no unused local needed.
Also banked: `Event_scene_step_0`, `Event_scene_step_4`, `Event_scene_step_13`, `Event_scene_step_14`, `Event_scene_step_16`,
`Event_scene_step_17`: call `event_room_set(0/1/2)` and set or clear bit 1 (sometimes bit 0) of
`obj_24[0..2]->routine_0`. `Event_scene_step_4` tests `Scene_work.field_0C` (0x0C, otherwise only cleared by
`Sce_event_start`) instead of `timer_10`. Two matching idioms: when two objects clear bit 1, the mask is an
`int` local (`mask = ~2`; a literal folds to `andi 0xFD` at each use, the target loads -3 once), and the
register split shows which objects shared one pointer local (`obj_24[0]` separate, `[1]`/`[2]` one local).
Also banked: steps `Event_scene_step_1`, `Event_scene_step_3`, `Event_scene_step_8`, `Event_scene_step_15`, `Event_scene_step_19`,
`Event_scene_step_5` (frames 14-20 run `part_col_step` on ten parts of `obj_24[1]`; frames 90-120 raise
`Scene_work.field_68`/`6C`/`70` by 9, clamped to 0xFF together: probably an RGB fade level).
`Event_scene_step_3` writes `obj_24[1]`'s per-part entries (`WORK_5A4.slot_F8[n].field_3`, `pos_180[n].col`).
WORK_5A4 has 24 parts: `slot_F8[24]` (4 bytes), `pos_180[24]` (8 bytes), then 0x300 bytes to `base` at
0x540, which is `CHILD_PARENT.blk_240` as 24 entries of 0x20. **Merged:** `CHILD_PARENT` was a view of
WORK_5A4 (the same parts at the same offsets; `blk_240[24]` fills 0x240-0x53F exactly), so
`obj_part_split` takes a `WORK_5A4 *` and WORK_5A4 has `info_88` and `blk_240[24]`.
`screen_tile_draw(r, g, b, abr)` (0x80068120, called by `Event_scene_main`) links a semi-transparent
320x240 `TILE` and a `DR_MODE` (tpage `abr << 5 | 0xF`) into `Disp_env_ptr->ot[1]`. Each primitive
takes 0x28 bytes from the scratchpad pointer `Map_prim_ptr` (0x1F800070, Capcom's name), whatever its size.
`Disp_env_ptr` (0x80098934) is the shim's name for the current `DISP_ENV`.
Banked `Event_scene_main(sw)` (0x80068DAC), the scene's main routine, a switch on `Scene_work.routine_4`:
0 waits for `Player_control_off(Player_work)`, clears bits 0-1 of `Player_work[0].unk00` and plays XA
`0x2001000B`; 1 waits for `Sce_cd_reading`, sets `field_0C = 30`; 2 counts `field_0C` down, then
`Fade_start(2)`; 3 `event_scene_init` and falls through to 4 (ends when `Fade_busy == 0` and the
event table reached its 0xFF entry or `Sce_skip_check` says START skipped, `Fade_start(10)`) and 5:
the per-frame work (`event_step_call`, `screen_tile_draw(field_68, 6C, 70, 74)` while `field_64`, the
camera, `Sce_event_update`, the empty `event_scene_nop` at `timer_14 == 0x4680`, 5 minutes). In 5 with
`Fade_busy == 0` it sets the `Room_entry_dest_x`.. block for the next stage (0x1B, 6), clears `unk00`, pauses
the CD (`Cd_subcmd(0, 1, 0)`), restores the player (`Player_control_on`), `Sce_flag_select(0x2EB)`,
`Sce_flag_on(0x55)`, `Sce_no_advance`. So `screen_tile_draw` takes `uint8` r, g, b (the caller loads
the low bytes of the `uint32` fields with `lbu`), and the stores only match with `Room_entry_mode = 2`
written first (its constant is loaded before the others; its store stays in place).

`scene.c` (0x8001D928..0x8001F798): banked `sce_work_reset(keep)` (clears `Sce_flag_600[16]` unless `keep`,
then `Scene_work` bytes 0-3 with one word store and `Room_work`/`_9FC`/`_A00`; the clear loop only
matches as a walking pointer `*p++ = 0`, the indexed loop comes out descending), `Sce_event_start(arg)`
(unless `Player_work[0].unk6E < 0`: `event_on_0 = 1`, `event_no_1 = arg`, clears the event bytes, timers and
`obj_24[]`; needs a local `sw = &Scene_work` for `event_on_0` and the `obj_24` loop only, the target's loop base
is `sw + 0x3C` with offset 0x24), `Sce_skip_check` (1 if `Joy1` START is pressed and `Game_work.unk05A` or
scene flag `0x380 + Scene_work.event_no_1` is set; nested `if`s, a single condition gives `sltu`),
`Sce_stage_file_seek` (seeks `Cd_seek_file` to the stage's first file from `Sce_stage_file_tbl[Room_entry_stage]` unless
`Game_work.unk068` already has it, else to entry `Room_entry_room + 1` unless negative or equal to `unk06A`; one
call with a `file` local; `Room_entry_room` is read into a local before the first test), `sce_stage_file_reset(n)`
(halfword copy job `Sce_stage_file_def_tbl[n]`, `HALF_COPY_ENT`). Parked `Sce_event_next` (`NON_MATCHING`; the event-table
step of `Sce_event_update` without the frame test): only the first four instructions differ. GCC keeps the
address of `Scene_work.script_A4` in a register for the load and the store; the target uses `lui` + `%lo`
for each. Experiments: in GCC 2.7 the *first* load/store pair on one constant address in a function gets
the shared address register (also seen for `Game_work.unk053++` in the banked `Sce_no_advance`, and for
`frame_total_14++` in a reconstruction of `Sce_event_update`, whose target also avoids it). A dead read of another
global before it (`dead = Scene_work.frame_10;`) gives the target's code exactly, so the source probably had
some statement that compiled away; an unused `&Scene_work` local, a parameter, `++` forms, a pre-read of
`cut_no_8` and a pre-increment inside the condition don't do it. Same probably applies to `Sce_event_update`.
Update: banked `Sce_event_update` (per-frame tick: `frame_total_14`, `cut_frame_18`, `sub_frame_1C`, `frame_10` `++`, then
the step when `script_A4->frame_2` (not -1) equals `frame_10`) matches with a local
`SCENE_WORK *sw = &Scene_work` used for every access: the shared address register disappears. Reading
`Scene_work.script_A4` into an `EVENT_ENT *` local moves the shared register onto `script_A4` instead.
The step has to read `sw->script_A4->ev_0` after `sw->script_A4++` (old pointer + 8), not a stepped local.
Banked `Sce_event_next` the same way: written exactly as `Sce_event_update`'s step through `sw`, it matches.

Also banked in `scene.c`: `sce_stage_init` (`sce_stage_file_reset(Game_work.unk050)`, then
`Sce_stage_init_tbl[unk050]()`, `STAGE_FUNC`), `Sce_pl_parts_load` (reloads three files with `Cd_read_comb` when
they change: `Sce_helmet_file_tbl[Player_work.helmet]` → `Game_work.file_070`,
`Sce_foot_file_tbl[(sint8)foot_flags >> 1]` → `file_072`, and when `tbl_sel >= 2`, `Sce_weapon_file_tbl[tbl_sel]` →
`file_074`; the `file` local must be `sint32`, a `sint16` reloads the table for the store),
`Sce_flag_off` (clears the bit; for flags 0x500-0x51F also removes `flag - 0x4FF` from
`Player_work[0].ids_454[32]` and `ids_450[3]`; needs `p = Sce_flag; p += flag >> 3;` and `mask`/`bit`
locals assigned in that order), and the camera pair on `Sce_camera_work` (`SCENE_CAM_WORK`, `scene.h`; one
object from 0x800BC730 to at least 0x800BC7F3, which splat splits into many labels; `D_800BC7F0` is its
`arg_C0`): `Sce_camera_apply` hands position and angles (`Camera_pos_set`) or look-at point
(`Camera_look_at2`, whose second argument is a `VECTOR *`) to the camera code, through a local
`cp = &Sce_camera_work` (CSE turns the accesses before the first join into `%lo(sym+off)`, the later ones
keep the base register, as in the target); the high halfwords at `ang_40 + 2/6/0xA` are plain
`vx >> 16`, which GCC narrows to `lh`. `Sce_camera_start(x, y, z)` resets it from the current camera
(`D_800A39A0`, angles `D_800A3968/396C/3964 & 0xFFF` into vx/vy/vz); `D_800A395C = 3` only schedules
right when written after the first `ofs_A0` store.

`moji.c` (message control codes): banked `Moji_cmd_speed` (`timer_4 = unk_3F = get_le16(arg)`, chained),
`Moji_cmd_se` (`Sound_call(get_le16(arg), 0, 0)`), `Moji_text_option_bright`, `Moji_text_locate` (cursor x/y from two
16-bit arguments), `Moji_cmd_list_msg` (the `cmd_ptr_6C` twin of `Moji_text_list_msg`; `unk_72` is `sint8`, `lb`).
`MOJI_CMD_WORK` was merged into `MOJI_WORK`: `Moji_work` is an array of 0xC4-byte entries
(`Moji_update` walks it in 0xC4 steps; `Moji_cmd_grid_item` gets the entry index as `wp - Moji_work`, an
exact division by 0xC4), and the two views' fields don't overlap. Each entry has two read pointers with
their own call stacks: `mes_ptr_14`/`call_stk_18`/`call_sp_BE` (text) and `cmd_ptr_6C`/`call_stk_4C`/
`call_sp_C0` (commands). Also banked, all matching at once: `Moji_cmd_window_rect`, `Moji_cmd_call` and
`Moji_text_call` (call into a message of `mes_file_44`, or of `Moji_mes_tbl` when it's NULL), `Moji_cmd_grid_item`,
`Moji_cmd_list_clear` (fills `Moji_list[0..0x7F]` with 0xFF; GCC reverses the loop), `two_digit_set` (two
digits from `Moji_digit_tbl`, leading 0 replaced by font code 0x4F).
`Moji_cmd_se` zero-extends the id (`andi 0xFFFF`), so `Sound_call`'s `id` is `uint16`, not `sint16`
(`sound.c` still matches). Parked `Moji_cmd_camera_end` (`NON_MATCHING`; if `flags_0 & 0x10000`, call
`Camera_return_resume` and clear the bit; then step 1): only the tail differs, the read pointer gets `$v0` where the
target has `$v1` and `li $v0,1` in the load delay slot. Banked later: the cause was the callee's return
type (see the `Money_add` paragraph below); `Camera_return_resume` is now declared `sint32`.
Also banked, matching at once: `Moji_cmd_scroll_item` (the `Moji_cmd_grid_item` twin with flags `0x402800`; sets pool
byte `Moji_swap_item` to 0xFF), `Moji_cmd_sync` (fails, returns 0, while `Moji_work[arg]` has bit 31 set and
bit 17 clear), `Moji_cmd_window` and `Moji_cmd_window_close` (call `Moji_window_type_tbl[win_type_7C]`, a handler table splat
split into several labels), `Moji_cmd_ranking_name` (writes the low bytes of `Game_work.ranking[Moji_weapon].name`
into its own command's argument bytes; `sltiu`, so the counter is unsigned) and `Moji_cmd_list_choice`.
`Moji_cmd_window_close` needs the bit-set path written first.
Also banked, matching: `Moji_cmd_flag_off` (`Sce_flag_off` of the 16-bit argument), `Moji_cmd_room_branch` and
`Moji_cmd_light_branch` (pick byte 3 or 4 as a message of `mes_file_44` by `Game_work.unk050/051` equal to bytes
1/2, or `Game_work.light` within [byte 1, byte 2]; 0xFF skips; `cmd_top_48 = cmd_ptr_6C = ...`, chained, so
`cmd_ptr_6C` is stored first), `Moji_task_kill` (`MojiTaskKill` for one entry `n`; clears Moji_flag bits
`0x403E0000` and `0x08000000 >> n`), `Moji_cmd_flag_call`/`Moji_text_flag_call` (command/text twins: push, then call into
`D_8008BAA4[flag]` if scene flag `flag` is set, else `Moji_mes_empty`; both `get_le16` calls cast to `uint16`). Pool bytes `D_800987F8`, `Moji_shop_kind`,
`Moji_swap_item` are separate commons (`$gp` at an odd address), now tentative in `moji.c`.
Banked, matching at once: `Moji_cmd_wait` (wait command: loads `timer_4` (`sint16`, `lh`) from the 16-bit
argument once, under flags_0 bit `0x01000000`, sets bit `0x10000000`, counts down, steps 3 at 0; returns 0),
`Moji_cmd_flag_branch` (the `Moji_cmd_room_branch` twin choosing byte 3 or 4 by `Sce_flag_test` of the 16-bit argument),
`Moji_cmd_shop_check` (`Moji_shop_item = Moji_list[Moji_list_top + unk_71] + arg`; `Moji_shop_can_buy = 1` when scene flag
0x2EE is clear and `Money_check(-Shop_parts_price_tbl[Moji_shop_item])`, i.e. the money can't cover that price; pool
bytes `Moji_shop_item`/`Moji_shop_can_buy` now tentative in `moji.c`).
Parked, then banked: `Moji_cmd_money_add`/`Moji_cmd_money_sub` (`Money_add(±Moji_amount, 0, 0)`, step 1)
and `Moji_cmd_fill_pay` (`Money_add` of `-(Game_work.unk07D - unk07C) * 10` or of `-money`, then `unk07C =
unk07D` in each branch (the target duplicates the tail), step 2). Only the tail differs: `cmd_ptr_6C` in `$v0`
where the target has `$v1` with `li $v0,1` in the load delay slot. **Cause: the callee's return type.** With
a `void` prototype GCC 2.7 treats `$v0` as free right after the `jal` and loads the pointer into it; with an
`int`-returning callee (`call_value`) it picks `$v1`. So Capcom's `moji.c` called `Money_add` and
`Camera_return_resume` as `int` functions (undeclared, implicit `int`), although neither returns a value. Both are now
declared `sint32` (no `return`); all four functions match, as do `Money_add`'s other callers. Watch for this
tail pattern (`$v0`/`$v1` swap right after a call to a `void` function) elsewhere.
Banked, matching: `Moji_init` (moji init: `Cd_read_comb(30)` + `Cd_read_sync`, then for each of the 5
entries clears `flags_0`, `cmd_ptr_6C`, `cmd_top_48` and sets `no_6` to its index (`sint16` counter); clears
pool words `Moji_cursor` (bytes OR'd in per entry by `Moji_update`, read as bytes at `+1`/`+2` elsewhere),
`Moji_flag` and `Moji_timer` (frame counter bumped by `Moji_update`). Only `cmd_ptr_6C` is stored through a
`&Moji_work[i]` pointer; the other fields by index), `MojiTaskKill` (ORs and clears every entry's `flags_0`,
`mes_no_C2 = 0xFF`, XA stop if bit `0x40000` was set, `Moji_flag = 0`; `MOJI_WORK_MAX` = 5),
`Moji_cmd_full_branch` (byte 1 or 2 as message by `Game_work.unk07D == unk07C`, falls back to `Moji_mes_tbl` without
a file; `cmd_ptr_6C = cmd_top_48 = ...`, so `cmd_top_48` is stored first; clears `unk_3E`, `unk_3C`,
`unk_72`), `Moji_cmd_voice_wait` (`Moji_cmd_wait`'s wait, also ending once bit `0x40000` (XA) clears; clears bits
`0x11000000`), and the twins `Moji_cmd_part_name`/`Moji_text_part_name` (push, then call into `Moji_item_name_tbl[id - 1]` with
`id = Player_work[0].ids_454[arg2 + Moji_list_top]` if `arg1`, else `ids_450[arg2]` after setting the code's
byte -1 to 0 (or 3 when `Moji_flag & 0x20000` and the next byte equals `unk_71`). The id bytes load with
`lb`: cast to `sint8`, since typing the fields `sint8` breaks `Sce_flag_off`).
Banked, this round: `Moji_cmd_voice` (XA wait command: first pass sets bit `0x01000000` and starts
`Cd_xa_play_id(get_le32(arg))`; then once `Sce_cd_reading()` (`Cd_stat & 0x20`) is set, `timer_4 = 5`,
`Moji_flag |= 0x100000`, flags `|= 0x40000` and `&= ~0x01000000` in one expression, step 5; always sets
`0x10000000`, returns 0), `Moji_cmd_page_wait` (the `Moji_cmd_wait` wait, but at 0 it also sets `timer_4 = 5`,
clears `unk_71..73`, sets `cmd_top_48` to the stepped `cmd_ptr_6C`, `unk_3C = unk_3E`, `Moji_flag |=
0x200000`), `Moji_cmd_list_bits` (lists the set bits of `Sce_flag[0x63]` (flags 0x318-0x31F) into
`Moji_list`, terminated by 8, then takes `cmd_ptr_6C[count]` as message; 0xFF steps 9. Needs a local
`flag = &Sce_flag[0x63]` assigned first: with `Sce_flag[0x63]` written inline the hoisted address moves
after the counter inits), `Moji_text_list_from_flags` (text twin over 64 flags from `Sce_flag[0xA8]` (0x540-0x57F),
count in pool word `Moji_list_count`, now tentative in `moji.c`; rest of `Moji_list[0..0x7F]` set to 0xFF),
`Moji_cmd_level_branch` (push, then message byte 2, 3 or 4 of the command by `Weapon_price_tbl[Moji_weapon][n]`: `[0]`
zero, `[Player_work[0].rec[r].idx[n]]` zero (r = 0, or `Moji_weapon + 1`), or neither; clears/sets `Moji_flag`
bit `0x20000`). Parked `six_digit_set` (`NON_MATCHING`; six digits of `n` by `Moji_num_place_tbl` (100000..1),
leading zeros as `Moji_num_pad_tbl[pad]` until a nonzero digit (flag in `.sbss` `num_started[0]`), terminator
`Moji_digit_tbl[0]` at [6]). Best attempt (index loop, `uint32 i`) is 4 bytes long: the loop end is built as
`lui/addiu %lo(Moji_num_place_tbl+0x18)`, where the target computes `addiu t3,t0,0x18` from the table register.
Tried: a pointer loop (`for`, gets a pre-test; `do/while`), a local table pointer indexed or walked
(`*place++` with `dst[i]` gives the right shape but the end from `dst + 6`), walking both pointers, `sint32 i`.
Banked, matching: the `six_digit_set` text codes `Moji_text_amount` (`Moji_amount`), `Moji_text_money`
(`money_40 = Game_work.money`, then prints it; the target reloads `money_40`) and `Moji_text_fill_cost`
(`(Game_work.unk07D - unk07C) * 10`), each writing at `++mes_ptr_14`; `Moji_cmd_scroll` (scroll command:
like `Moji_cmd_wait`'s wait, but also `unk_3B++` on the first pass; each frame after the countdown
`scroll_38 -= unk_3A` until `timer_4 * unk_3A < -(unk_3B * 12)`, then `scroll_38 += unk_3B * 12`, clears
`unk_71..73`/`unk_3B`/bit `0x01000000`, `cmd_top_48 = cmd_ptr_6C += 3`, `unk_3C = unk_3E`; `unk_3B` is
`sint8`, `lb`); `Moji_window_set` (window state in `unk_7D`: 0 sets flags `0x06000000`, margins
`unk_B4 = unk_B6 = arg`, `Moji_flag |= 0x200000` and the four `corner_88` points from the margins and
`unk_7E`/`unk_7F` * 12; 2 sets `0x10000000` and clears `0x06000000`; void, in a data table).
Parked `Moji_cmd_repair_cost` (`NON_MATCHING`; prints `Moji_repair_cost_tbl[i] - Game_work.unk028[i]` for `i =
Moji_list[arg] < 4`, else `unk062[9 - i] * Moji_repair_cost_tbl[i] - unk028[9 - i]`, at `cmd + 7`, then calls into
`Moji_repair_name_tbl[i]`). Only the else branch differs: the target reuses the `i * 4` computed for
`Moji_repair_cost_tbl[i]`; ours recomputes it (best form `(&arr[9])[-i]`, which at least folds the 9 into the
symbol offset as the target does).

`code_8002D9A0.c`: banked `Model_poly_group_get` (overlay accessor: returns a 16-byte `BLK_ENT` from block
`src->blk_tbl[blk]`, entry `idx` after the header; needs one reused `uint32 *p` and one reused word
local) and `billboard_draw` (projects the `BILLBOARD`s queued by `Billboard_alloc` in `Billboard_queue`, links
them as POLY_FT4 into `Scratch_ot[z / 8]`, depth cue and fog CLUT unless flag 8; the list entry is
re-read through `Billboard_queue[i]` for the flag and `rgbc`, and the three `vz` stores are one chained
assignment). Neither function has a caller in the code or data (dead, or reached some other way).
Parked `mesh_draw` (`NON_MATCHING`; draws a textured `MESH`: RTPT three vertices at a time into
scratchpad sxy/sz arrays, then back-face-culled POLY_FT3/FT4 from its triangle and quad lists). The
target reaches every scratchpad item off one register holding `0x1F800100` (prim pointer at -0x90, OT at
-0xC4, sz array as a hoisted base +0x200). GCC only does that when the source derives them from one
pointer: integer-constant addresses each get their own `lui` (tested), and a scratchpad struct at
`0x1F800000` gives that base instead. The best attempt (the `SXY_*` macros off a local `sxy`) has the
right size. Still different: the sz base is folded into the `lhu` offsets instead of held in its own
register (t6); the target hoists `0x07000000`, `0xFFFFFF` and the OT address into s0/s2/s4 (5 saved
registers, frame 0x38, `otz` at sp+0x14); loop 1 walks copies of the sxy/sz bases; and the face pointer
is a plain `f` with offsets 0/2/4/8 where ours strength-reduces it to `&f->uv[2]`.
Parked `parts_model_draw` (`NON_MATCHING`; draws a `PARTS_WORK`, the 0x560-byte objects `parts_model_draw_all`
walks from `Work_5A4_tbl` (4) and `Em_work_tbl` (16): projects `pos` (culls by depth and screen
bounds), picks a level of detail of `model_80` by z (> 0x708, > 0x2BC), depth-cues the RGB555
colour `col_55E`, then per visible part `gte_MulMatrix0`s the view matrix by `part_mtx[i]`, adds the
rotated `part_pos[i]` to the view translation and calls `mesh_draw`). Everything matches except
the fog CLUT lookup in `Fog_clut_tbl`: the target builds the address with `lui`/`ori` in `$at`, then
`addu $at,$at,v0` and `lbu 0($at)`, the only such sequence in ROCK_NEO. maspsx gives a constant base
`lui`, `addu $at,v0,$at`, `lbu %lo($at)` (one instruction shorter) and a symbol `%hi`/`%lo`; neither
fits, so matching needs a toolchain change (an ASPSX expansion maspsx doesn't model). Found on the way:
the 0x560 stride conflicts with `WORK_5A4 Work_5A4_tbl[]` and `WORK_3C0 Em_work_tbl[]` (settled: dead
code, see below); the per-part
colour needs a `sint32` local (`lh`, not `lhu`); the `mesh_draw` argument is an integer sum with the
offset first (`addu a0,a0,v0`); `gte_lddp` is passed `&Scratch_dp`, the address, not the value.
Parked `parts_model_draw_all` (`NON_MATCHING`; draws, last to first, the `PARTS_WORK`s with bit 1 of
`flags` set in `Parts_work_tbl0` (0x800C3580, 4) and `Parts_work_tbl1` (0x8009F108, 16), both by
constant address (`lui`/`ori`)). The C (`i = n; while (i != 0) { i--; ... tbl[i] ... }`) gives every
instruction but the two counter loads: the target has `ori $s1,$zero,4` / `ori $s1,$zero,0x10`, where
ASPSX 2.56 gives `addiu`. In all of ROCK_NEO only this function and `parts_model_draw` (`ori $v0,$zero,
0x30`, plus its odd `$at` expansion) use `ori` for a small `li`: these two (0x8002DE5C-) were likely
assembled with another ASPSX version (maspsx's default, pre-2.56, gives `ori`), i.e. a separate
object with its own assembler setting. Matching needs a per-file toolchain change (owner's call).
**`parts_model_draw_all`, `parts_model_draw` and `mesh_draw` are dead code.** Nothing calls
`parts_model_draw_all`: no `jal`, no data table, no stage overlay (`tools/callers.py`), and it is
`parts_model_draw`'s only caller, which is `mesh_draw`'s only caller. Its arrays are not the live
pools: `Work_5A4_tbl` and `Em_work_tbl` hold `WORK_5A4[4]` and `WORK_3C0[16]` (cleared as 0x168C and
0x3BFC bytes and allocated by `Open_WORK_5A4`/`Open_EM_WORK` at those sizes), while the 0x560 stride
would put the 16th entry's end at 0x800A4708, over `Cd_cmd_queue` (0x800A3A40). So `PARTS_WORK` is
the layout of an older build, not a view of `WORK_5A4`/`WORK_3C0`; the stale object would also
explain the two functions' `ori` encodings.
Banked by `tools/twins.py` (byte-identical to a matched function; C copied, build-checked):
`scr_area_ret0` (same code as `Moji_cmd_halt`: `return 0;`), `Moji_window_set2` (same code as
`Moji_window_set`), and after the twins run below `Fade_effect_freeze2`, `Moji_window_open_v`, `Card_screen_load`.
Named `Sce_cd_read_wait` -> `Sce_read_sync`: waits a frame at a time (`Thread_wait(1)`) until
`Cd_read_sync2()` reports the CD queue empty. Same purpose as `Cd_read_sync`, different code (it calls
`Cd_read_sync2` instead of comparing the queue pointers); its caller is in `code_800133D8`
(`Title_task`), which loads `a0 = 1` in the call's delay slot, so Capcom's version probably took an
argument it never used.

Twins run (one of each all-assembly twin group, then `twins.py --apply`):
- `title_fade_wait_next` (`code_800133D8`; `routine_1++` of `D_80098AA8` unless `Fade_busy`) and its
  game.c copies `fade_wait_next`/`fade_wait_next2`, the same bytes on `Game_work` (`GAME_WORK.routine_0`/`_1`,
  `Game_task` runs `Game_main_tbl[routine_0]` on it). Written by hand, since the types differ.
- `Card_screen_save` (`code_8006430C`; runs `Card_sub_tbl[routine_1]` of its module state `Card_work`,
  `CODE_8006430C_WORK`); routines 1 and 2 of `Card_screen_tbl` are the same code.
- `Fade_effect_freeze` (`code_8001786C`, `Fade_effect_step_tbl[0]`): once `Dbl_buff_idx` is 1, zeroes both buffers'
  vertical offsets, clip y and the isbg/dfe flags, `MojiTaskKill`, sets three pool words, calls
  `screen_tile_uv_set`. `Dbl_buff_idx`/`Vsync_wait` added to ROCK_NEO's `scratch.h` (the shim's names).
- `Moji_window_fade` (moji window kind 0): opens a window from a flat line `unk_85` (8) pixels a frame, then
  closes it. New `MOJI_WORK.unk_80`/`unk_85`; `unk_A` is `sint16` (`lh`). Matching needed `unk_7D++` at the
  end of state 1's block and `c[0][1] > c[2][1]` (not `<` swapped) in state 2.
- Parked `map_blocks_draw` and its twin `map_blocks_draw2` (`NON_MATCHING`, same attempt): draws the map
  blocks (`Map_blocks`, `MAP_BLOCK`) whose bits are set in a row mask, LOD by depth, through
  `Map_block_draw_tbl[kind][bit 31]`. Only the prologue differs: ours copies `rows` (a0) to s4 before setting
  `sxy = 0x1F800100` in s3. Needed: the first row's `&= 0x7FFFFFFF` before the loop, `row_end` set
  inside the `if`, the inner loop as `for (...; bits <<= 1, b++)`, the table indexed inline, and the
  drawn word read back into the `lod` local. Permuter candidate.
- Not attempted: `quad_split2`/`quad_split3` (0x540 bytes) and `map_quad_draw`/`map_quad_draw2`
  (0x7C4): scratchpad polygon subdivision with GTE, every access off one 0x1F800100 base register, the
  same pattern that parks `mesh_draw`.
