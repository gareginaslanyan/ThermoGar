// rea decompile_all
// name: calfun
// address: 0x43b00e
// body: available
// range: 0x43b00e-0x43b151 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* calfun */

float10 __cdecl calfun(int param_1,undefined4 param_2,uint *param_3)

{
  int local_8;
  
  __i_call_calfun = __i_call_calfun + 1;
  _npha = 1;
  DAT_00540ea4 = *(undefined4 *)(&_jpha2 + *param_3 * 4);
  _i_pol = 0;
  (&_phapre)[*param_3] = 1;
  local_8 = ((int)*param_3 >> 0x1f ^ *param_3) - ((int)*param_3 >> 0x1f);
  updatx(param_1,&local_8);
  s_to_c();
  phconc();
  _nsc = 10;
  eqcalc(param_2,param_1);
  DAT_01524e48 = 1.0 / DAT_01526d48;
  calfun::nfkt = 2;
  hsval(2);
  _ret_val = -(__h - __t * __s);
  for (calfun::icmp = 1; calfun::icmp <= _ncomp; calfun::icmp = calfun::icmp + 1) {
    _ret_val = _ret_val +
               *(double *)(&_muarra + *(int *)(&_jcomp + calfun::icmp * 4) * 8) *
               *(double *)(calfun::icmp * 8 + param_1);
  }
  _i_pol = 1;
  (&_phapre)[*param_3] = 0;
  return (float10)_ret_val;
}

