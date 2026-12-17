// rea decompile_all
// name: refsp
// address: 0x45ceee
// body: available
// range: 0x45ceee-0x45d1fb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* refsp */

undefined4 __cdecl refsp(int param_1,undefined4 param_2,int *param_3)

{
  for (refsp::k = 1; refsp::k < 6; refsp::k = refsp::k + 1) {
    *(undefined8 *)(refsp::k * 8 + param_1) = 0;
  }
  refsp::j = 1;
  while( true ) {
    if (_nc_db < refsp::j) {
      return 0;
    }
    if ((*(int *)(&_ipref + (*param_3 * 0x1d + refsp::j) * 4) != 0) &&
       (*(int *)(&_istch + (*param_3 * 0x1f + refsp::j) * 4) != 0)) break;
LAB_0045d1e4:
    refsp::j = refsp::j + 1;
  }
  refsp::m = *(int *)(&_ipref + (*param_3 * 0x1d + refsp::j) * 4) +
             *(int *)(refsp::j * 0xc + 0x15245e8) + -1;
  refsp::m1 = *(int *)(&DAT_01524768 + refsp::m * 0xc);
  refsp::m2 = *(int *)(&DAT_01524764 + refsp::m * 0xc) + *(int *)(&DAT_01524768 + refsp::m * 0xc) +
              -1;
  if (__t < *(double *)(&_phasta + refsp::m1 * 0x80)) {
    refsp::m2 = refsp::m1;
    warnga(2,&_t,&_phasta + refsp::m1 * 0x80,&refsp::j,param_2);
  }
  else if (__tmax < __t) {
    refsp::m1 = refsp::m2;
    warnga(2,&_t,&_phasta + refsp::m2 * 0x80,&refsp::j,param_2);
  }
  refsp::m = refsp::m1;
LAB_0045d0cf:
  if (refsp::m <= refsp::m2) {
    if ((refsp::m != refsp::m2) && ((double)(&DAT_008999a0)[refsp::m * 0x10] < __t))
    goto LAB_0045d1d9;
    for (refsp::k = 1; refsp::k < 6; refsp::k = refsp::k + 1) {
      _gc = 0.0;
      for (refsp::it = 1; refsp::it <= _ntu; refsp::it = refsp::it + 1) {
        _gc = _gc + *(double *)(&_phasta + (refsp::m * 0x10 + refsp::it) * 8) *
                    *(double *)(&_tmat + (refsp::k * 0xf + refsp::it) * 8);
      }
      *(double *)(refsp::k * 8 + param_1) =
           *(double *)(refsp::k * 8 + param_1) +
           (double)*(int *)(&_istch + (*param_3 * 0x1f + refsp::j) * 4) * _gc;
    }
  }
  goto LAB_0045d1e4;
LAB_0045d1d9:
  refsp::m = refsp::m + 1;
  goto LAB_0045d0cf;
}

