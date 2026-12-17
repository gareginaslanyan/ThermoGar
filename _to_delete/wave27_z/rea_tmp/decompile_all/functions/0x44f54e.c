// rea decompile_all
// name: initialise
// address: 0x44f54e
// body: available
// range: 0x44f54e-0x44f883 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* initialise */

undefined4 __cdecl initialise(void)

{
  __mat_min = 0x30fc45016d841baa;
  __mat_max = 0x4ee21c81f7dd43a7;
  __mat_min_sq = 0x38754484932d2e72;
  __mat_max_sq = 0x476812f9cf7920e3;
  __component_cutoff = 0x3abef2d0f5da7dd9;
  __conc_cutoff = 0x30fc45016d841baa;
  __major_species_fraction = 0x3fefae147ae147ae;
  __minim_toler = 0x4024000000000000;
  __minim_delta = 0x3eb0c6f7a0b5ed8d;
  __minim_small = 0x3ee4f8b588e368f1;
  __minim_zero = 0x3ddb7cdfd9d7bdbb;
  __balance_toler = 0x3eb0c6f7a0b5ed8d;
  for (initialise::i = 1; initialise::i <= _number_coefficient_lines;
      initialise::i = initialise::i + 1) {
    *(undefined8 *)(&DAT_00798be8 + initialise::i * 0x18) = 0;
    *(undefined8 *)(&DAT_00798bf0 + initialise::i * 0x18) = 0;
    for (initialise::j = 1; initialise::j < 7; initialise::j = initialise::j + 1) {
      *(undefined8 *)(&_coeff + (initialise::i * 7 + initialise::j) * 8) = 0;
    }
    for (initialise::j = 1; initialise::j <= _nc_db; initialise::j = initialise::j + 1) {
      *(undefined4 *)(&_ipref + (initialise::i * 0x1d + initialise::j) * 4) = 0;
      *(undefined4 *)(&_istch + (initialise::i * 0x1f + initialise::j) * 4) = 0;
    }
  }
  for (initialise::i = 1; initialise::i < 0x122; initialise::i = initialise::i + 1) {
    *(undefined8 *)(&_asubl + initialise::i * 8) = 0;
    for (initialise::j = 1; initialise::j < 5; initialise::j = initialise::j + 1) {
      *(undefined4 *)(&_isubl + (initialise::i * 7 + initialise::j) * 4) = 0;
    }
  }
  for (initialise::i = 1; initialise::i <= _np_db; initialise::i = initialise::i + 1) {
    for (initialise::j = 1; initialise::j < 9; initialise::j = initialise::j + 1) {
      *(undefined4 *)(&_iphas + (initialise::i * 10 + initialise::j) * 4) = 0;
    }
  }
  for (initialise::i = 1; initialise::i <= _nc_db; initialise::i = initialise::i + 1) {
    *(undefined4 *)(&DAT_015245e4 + initialise::i * 0xc) = 0;
    *(undefined4 *)(initialise::i * 0xc + 0x15245e8) = 0;
  }
  for (initialise::i = 1; initialise::i <= _np_db; initialise::i = initialise::i + 1) {
    *(undefined4 *)(&DAT_01524764 + initialise::i * 0xc) = 0;
    *(undefined4 *)(&DAT_01524768 + initialise::i * 0xc) = 0;
  }
  for (initialise::i = 1; initialise::i < 0x5221; initialise::i = initialise::i + 1) {
    for (initialise::j = 0; initialise::j < 0xf; initialise::j = initialise::j + 1) {
      *(undefined8 *)(&_phasta + (initialise::i * 0x10 + initialise::j) * 8) = 0;
    }
  }
  return 0;
}

