// rea decompile_all
// name: nnsc_
// address: 0x4668ac
// body: available
// range: 0x4668ac-0x466bf9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* nnsc_ */

undefined4 __cdecl
nnsc_(int *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
     int param_8,int param_9,int param_10,int param_11,int param_12,int param_13,int param_14,
     int param_15)

{
  param_15 = param_15 + -8;
  for (nnsc_::k = 1; nnsc_::k <= *param_1; nnsc_::k = nnsc_::k + 1) {
    *(undefined8 *)(nnsc_::k * 8 + param_15) =
         *(undefined8 *)(*(int *)(nnsc_::k * 4 + param_2 + -4) * 8 + param_14 + -8);
  }
  for (nnsc_::k = 1; nnsc_::k <= *param_1; nnsc_::k = nnsc_::k + 1) {
    nnsc_::jmin = *(int *)(nnsc_::k * 4 + param_4 + -4);
    nnsc_::jmax = *(int *)(nnsc_::k * 4 + param_4 + -4 + 4) + -1;
    _tmpk = -*(double *)(nnsc_::k * 8 + param_8 + -8) * *(double *)(nnsc_::k * 8 + param_15);
    *(double *)(nnsc_::k * 8 + param_15) = -_tmpk;
    if (nnsc_::jmin <= nnsc_::jmax) {
      _ml = *(int *)(nnsc_::k * 4 + param_6 + -4) - nnsc_::jmin;
      for (nnsc_::j = nnsc_::jmin; nnsc_::j <= nnsc_::jmax; nnsc_::j = nnsc_::j + 1) {
        *(double *)(*(int *)((nnsc_::j + _ml) * 4 + param_5 + -4) * 8 + param_15) =
             *(double *)(*(int *)((nnsc_::j + _ml) * 4 + param_5 + -4) * 8 + param_15) +
             *(double *)(nnsc_::j * 8 + param_7 + -8) * _tmpk;
      }
    }
  }
  nnsc_::k = *param_1;
  for (nnsc_::i = 1; nnsc_::i <= *param_1; nnsc_::i = nnsc_::i + 1) {
    _sum = -*(double *)(nnsc_::k * 8 + param_15);
    nnsc_::jmin = *(int *)(nnsc_::k * 4 + param_9 + -4);
    nnsc_::jmax = *(int *)(nnsc_::k * 4 + param_9 + -4 + 4) + -1;
    if (nnsc_::jmin <= nnsc_::jmax) {
      _mu = *(int *)(nnsc_::k * 4 + param_11 + -4) - nnsc_::jmin;
      for (nnsc_::j = nnsc_::jmin; nnsc_::j <= nnsc_::jmax; nnsc_::j = nnsc_::j + 1) {
        _sum = _sum + *(double *)(nnsc_::j * 8 + param_12 + -8) *
                      *(double *)(*(int *)((nnsc_::j + _mu) * 4 + param_10 + -4) * 8 + param_15);
      }
    }
    *(double *)(nnsc_::k * 8 + param_15) = -_sum;
    *(double *)(*(int *)(nnsc_::k * 4 + param_3 + -4) * 8 + param_13) = -_sum;
    nnsc_::k = nnsc_::k + -1;
  }
  return 0;
}

