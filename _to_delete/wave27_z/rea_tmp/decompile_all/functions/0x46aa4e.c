// rea decompile_all
// name: updatx
// address: 0x46aa4e
// body: available
// range: 0x46aa4e-0x46adcf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0046ad4d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* updatx */

undefined4 __cdecl updatx(int param_1,int *param_2)

{
  double dVar1;
  int iVar2;
  
  _ispe = 0;
  for (updatx::icmp = 1; updatx::icmp <= _nc_db; updatx::icmp = updatx::icmp + 1) {
    *(undefined8 *)(&updatx::xloc + updatx::icmp * 8) = 0;
    *(undefined8 *)(updatx::icmp * 8 + param_1) = 0;
  }
  _denom = 0.0;
  for (updatx::isub = 1; updatx::isub <= *(int *)(&_numsl + *param_2 * 4);
      updatx::isub = updatx::isub + 1) {
    _sumvac = *(double *)(&_subcnc + (*param_2 * 5 + updatx::isub) * 8);
    for (updatx::ispec = 1; updatx::ispec <= *(int *)(&_sublat + (*param_2 * 5 + updatx::isub) * 4);
        updatx::ispec = updatx::ispec + 1) {
      _ispe = updatx::ispec + *(int *)(&_offset + (*param_2 * 5 + updatx::isub) * 4);
      iVar2 = *param_2 * 0x5a + _ispe;
      updatx::iabcmp =
           (*(int *)(&_majarr + iVar2 * 4) >> 0x1f ^ *(uint *)(&_majarr + iVar2 * 4)) -
           (*(int *)(&_majarr + iVar2 * 4) >> 0x1f);
      if ((updatx::iabcmp == 9999) || (updatx::iabcmp == 0)) {
        if (updatx::iabcmp == 9999) {
          _sumvac = _sumvac - *(double *)(&_subcnc + (*param_2 * 5 + updatx::isub) * 8) *
                              *(double *)(&_sitefr + (*param_2 * 0x5a + _ispe) * 8);
        }
      }
      else {
        *(double *)(&updatx::xloc + *(int *)(&_jcomp2 + updatx::iabcmp * 4) * 8) =
             *(double *)(&updatx::xloc + *(int *)(&_jcomp2 + updatx::iabcmp * 4) * 8) +
             *(double *)(&_subcnc + (*param_2 * 5 + updatx::isub) * 8) *
             *(double *)(&_sitefr + (*param_2 * 0x5a + _ispe) * 8);
      }
    }
    _denom = _denom + _sumvac;
  }
  _runtot = 0.0;
  for (updatx::icmp = 1; updatx::icmp <= _ncomp; updatx::icmp = updatx::icmp + 1) {
    for (updatx::icmp2 = 1; updatx::icmp2 <= _nc_db; updatx::icmp2 = updatx::icmp2 + 1) {
      if (*(int *)(&_jcomp + updatx::icmp * 4) == updatx::icmp2) {
        *(double *)(updatx::icmp * 8 + param_1) =
             *(double *)(&updatx::xloc + updatx::icmp2 * 8) / _denom;
        _runtot = _runtot + *(double *)(updatx::icmp * 8 + param_1);
      }
    }
  }
  if (0.0 <= _runtot - 1.0) {
    dVar1 = _runtot - 1.0;
  }
  else {
    dVar1 = -(_runtot - 1.0);
  }
  if ((__balance_toler < dVar1) && (0 < _dbgflg)) {
    printf(&DAT_004c3f0b);
    for (updatx::icmp = 1; updatx::icmp <= _ncomp; updatx::icmp = updatx::icmp + 1) {
      printf("%-6.5f ",*(undefined8 *)(updatx::icmp * 8 + param_1));
    }
    printf(&DAT_004c3f16);
  }
  return 0;
}

