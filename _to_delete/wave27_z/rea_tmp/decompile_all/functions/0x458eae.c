// rea decompile_all
// name: phconc
// address: 0x458eae
// body: available
// range: 0x458eae-0x45915b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* phconc */

undefined4 __cdecl phconc(void)

{
  for (phconc::j = 1; phconc::j < 0x1f; phconc::j = phconc::j + 1) {
    for (phconc::i = 1; phconc::i < 0x1f; phconc::i = phconc::i + 1) {
      *(undefined8 *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8) = 0;
    }
  }
  phconc::m1 = 0;
  for (phconc::i = 1; phconc::i <= _npha; phconc::i = phconc::i + 1) {
    phconc::k1 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + phconc::i * 4) * 0x28);
    phconc::k2 = phconc::k1 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + phconc::i * 4) * 0x28) + -1
    ;
    _sum = 0.0;
    for (phconc::j = 1; phconc::j <= _ncomp; phconc::j = phconc::j + 1) {
      *(undefined8 *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8) = 0;
      phconc::m = phconc::m1;
      for (phconc::k = phconc::k1; phconc::k <= phconc::k2; phconc::k = phconc::k + 1) {
        phconc::l = *(int *)(&DAT_0053ee68 + phconc::k * 0x1c);
        phconc::l2 = phconc::l + *(int *)(&DAT_0053ee64 + phconc::k * 0x1c) + -1;
        phconc::l1 = phconc::l;
        for (; phconc::l <= phconc::l2; phconc::l = phconc::l + 1) {
          phconc::m = phconc::m + 1;
          *(double *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8) =
               *(double *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8) +
               (double)*(int *)(&_istch + (phconc::l * 0x1f + *(int *)(&_jcomp + phconc::j * 4)) * 4
                               ) * *(double *)(&_conc + phconc::m * 8) *
               *(double *)(&_asubl + phconc::k * 8);
        }
      }
      _sum = _sum + *(double *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8);
    }
    phconc::m1 = phconc::m;
    *(double *)(&DAT_01526d40 + phconc::i * 8) = _sum;
    for (phconc::j = 1; phconc::j <= _ncomp; phconc::j = phconc::j + 1) {
      *(double *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8) =
           *(double *)(&_cmat + (phconc::j * 0x20 + phconc::i) * 8) / _sum;
    }
  }
  return 0;
}

