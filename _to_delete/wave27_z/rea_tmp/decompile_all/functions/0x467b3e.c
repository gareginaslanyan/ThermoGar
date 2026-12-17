// rea decompile_all
// name: stability_check
// address: 0x467b3e
// body: available
// range: 0x467b3e-0x467dc0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00467c6f) */
/* WARNING: Removing unreachable block (ram,0x00467d38) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stability_check */

undefined4 __cdecl stability_check(undefined4 param_1,int param_2,undefined1 param_3)

{
  undefined4 local_c;
  int local_8;
  
  local_8 = 0;
  local_c = 0;
  _nos_phases_added = 0;
  _iter = 0;
  _fmax = __mat_min;
  _f = 0.0;
  stability_check::lowpha = 0;
  if (param_2 == 1) {
    for (stability_check::iphs = 1; stability_check::iphs <= _npha2;
        stability_check::iphs = stability_check::iphs + 1) {
      if (((((&_phapre)[stability_check::iphs] == 0) &&
           (minim(&stability_check::f,&stability_check::iphs), 0.0 < _f)) && (_fmax < _f)) &&
         ((&_dormant)[stability_check::iphs] == '\0')) {
        _fmax = _f;
        stability_check::lowpha = stability_check::iphs;
        _nos_phases_added = _nos_phases_added + 1;
      }
    }
    (&_phapre)[stability_check::lowpha] = 1;
    major_reset(param_1,&local_c);
    local_8 = local_8 + 1;
    if (1 < local_8) {
      return 0;
    }
  }
  if (param_2 == 2) {
    for (stability_check::iphs = 1; stability_check::iphs <= _npha2;
        stability_check::iphs = stability_check::iphs + 1) {
      if ((&_phapre)[stability_check::iphs] == 0) {
        _it = 0;
        minim(&stability_check::f,&stability_check::iphs);
        if ((0.0 < _f) && ((&_dormant)[stability_check::iphs] == '\0')) {
          *(undefined4 *)(&_phasechange + stability_check::iphs * 4) = 1;
          _nos_phases_added = _nos_phases_added + 1;
          (&_phapre)[stability_check::iphs] = 1;
        }
      }
    }
    major_reset(param_1,&local_c);
  }
  if (param_2 == 3) {
    minim(&stability_check::f,&param_3);
    __df_specific_phase = _f;
  }
  for (stability_check::iphs = 1; stability_check::iphs <= _npha2;
      stability_check::iphs = stability_check::iphs + 1) {
    if ((&_phapre)[stability_check::iphs] == 1) {
      *(undefined8 *)(&_drifrc + stability_check::iphs * 8) = 0;
    }
  }
  return 0;
}

