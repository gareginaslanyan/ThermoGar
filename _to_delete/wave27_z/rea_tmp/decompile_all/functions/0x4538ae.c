// rea decompile_all
// name: one_phase
// address: 0x4538ae
// body: available
// range: 0x4538ae-0x453a13 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004539e3) */
/* one_phase */

undefined4 __cdecl one_phase(int param_1,uint *param_2)

{
  undefined8 auStack_10c [30];
  undefined4 local_18;
  int local_14;
  int local_10 [3];
  
  local_10[0] = 0;
  for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
    *(undefined4 *)(&_phapre_begin + local_14 * 4) = (&_phapre)[local_14];
    (&_phapre)[local_14] = 0;
  }
  _npha = 1;
  DAT_00540ea4 = *(undefined4 *)
                  (&_jpha2 + (((int)*param_2 >> 0x1f ^ *param_2) - ((int)*param_2 >> 0x1f)) * 4);
  (&_phapre)[((int)*param_2 >> 0x1f ^ *param_2) - ((int)*param_2 >> 0x1f)] = 1;
  for (local_14 = 1; local_14 <= _ncomp2; local_14 = local_14 + 1) {
    auStack_10c[local_14] = *(undefined8 *)(local_14 * 8 + param_1);
  }
  s_to_c();
  _nsc = 1;
  eqcalc(local_10,param_1);
  local_18 = 2;
  hsval(2);
  c_to_s();
  for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
    (&_phapre)[local_14] = *(undefined4 *)(&_phapre_begin + local_14 * 4);
  }
  return 0;
}

