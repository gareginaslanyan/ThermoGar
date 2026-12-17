// rea decompile_all
// name: balance
// address: 0x43a94e
// body: available
// range: 0x43a94e-0x43ac60 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0043ab63) */
/* WARNING: Removing unreachable block (ram,0x0043ab7a) */
/* WARNING: Removing unreachable block (ram,0x0043ab93) */
/* WARNING: Removing unreachable block (ram,0x0043ab78) */
/* WARNING: Removing unreachable block (ram,0x0043abb2) */
/* WARNING: Removing unreachable block (ram,0x0043abb0) */
/* WARNING: Removing unreachable block (ram,0x0043abc8) */
/* WARNING: Removing unreachable block (ram,0x0043abf8) */
/* WARNING: Removing unreachable block (ram,0x0043ac0c) */
/* WARNING: Removing unreachable block (ram,0x0043ac3a) */
/* WARNING: Removing unreachable block (ram,0x0043ac46) */
/* WARNING: Removing unreachable block (ram,0x0043ac4e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* balance */

undefined4 __cdecl balance(int *param_1,int *param_2,int *param_3)

{
  _tmpsum = 0.0;
  for (balance::ispec = 1; balance::ispec <= *(int *)(&_sublat + (*param_3 * 5 + *param_1) * 4);
      balance::ispec = balance::ispec + 1) {
    balance::ispe = balance::ispec + *(int *)(&_offset + (*param_3 * 5 + *param_1) * 4);
    _tmpsum = _tmpsum + *(double *)(&_sitefr + (*param_3 * 0x5a + balance::ispe) * 8);
  }
  _sumnm1 = _tmpsum - *(double *)(&_sitefr + (*param_3 * 0x5a + *param_2) * 8);
  _delta = 1.0 - _tmpsum;
  if (_sumnm1 < __minim_zero) {
    _factor = 1.0;
  }
  else {
    _factor = _delta / _sumnm1 + 1.0;
  }
  for (balance::ispec = 1; balance::ispec <= *(int *)(&_sublat + (*param_3 * 5 + *param_1) * 4);
      balance::ispec = balance::ispec + 1) {
    balance::ispe = balance::ispec + *(int *)(&_offset + (*param_3 * 5 + *param_1) * 4);
    if (*param_2 != balance::ispe) {
      *(double *)(&_sitefr + (*param_3 * 0x5a + balance::ispe) * 8) =
           *(double *)(&_sitefr + (*param_3 * 0x5a + balance::ispe) * 8) * _factor;
    }
  }
  _sumtot = 0.0;
  for (balance::ispec = 1; balance::ispec <= *(int *)(&_sublat + (*param_3 * 5 + *param_1) * 4);
      balance::ispec = balance::ispec + 1) {
    balance::ispe = balance::ispec + *(int *)(&_offset + (*param_3 * 5 + *param_1) * 4);
    _sumtot = _sumtot + *(double *)(&_sitefr + (*param_3 * 0x5a + balance::ispe) * 8);
  }
  return 0;
}

