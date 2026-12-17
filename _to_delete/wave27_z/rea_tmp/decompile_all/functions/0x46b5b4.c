// rea decompile_all
// name: step_value
// address: 0x46b5b4
// body: available
// range: 0x46b5b4-0x46b6fc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* step_value */

float10 __cdecl step_value(double *param_1,double param_2,char param_3)

{
  int local_110;
  undefined8 local_10c [31];
  char local_d;
  
  local_d = param_3;
  if (param_3 == 't') {
    __t = param_2 * __tstepsz + __tstart;
    if (((_typflg == 0xb) && (__t < __tend)) && (_p_boundary == '\0')) {
      __t = __tend;
    }
    *param_1 = __t;
  }
  if (param_3 == 'x') {
    for (local_110 = 1; local_110 <= _ncomp2; local_110 = local_110 + 1) {
      *(double *)(&_x + local_110 * 8) =
           *(double *)(&_x_in + local_110 * 8) + *(double *)(&_xstepsz + local_110 * 8) * param_2;
    }
    *param_1 = *(double *)(&_x + _indx1 * 8);
    if (_comp_unit == 1) {
      convert_at_wt(local_10c,&_x,&_elem_name_in,_ncomp2,1);
      for (local_110 = 1; local_110 <= _ncomp2; local_110 = local_110 + 1) {
        *(undefined8 *)(&_x + local_110 * 8) = local_10c[local_110];
      }
    }
  }
  return (float10)0;
}

