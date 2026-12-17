// rea decompile_all
// name: sparce_ordering_
// address: 0x462f1e
// body: available
// range: 0x462f1e-0x4631c4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* sparce_ordering_ */

undefined4 __cdecl
sparce_ordering_(int *param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                undefined4 param_6,int *param_7,int param_8,int *param_9,int *param_10)

{
  int iVar1;
  undefined4 local_c;
  
  iVar1 = param_8 + -4;
  *param_10 = 0;
  if ((*param_9 < 1) || (5 < *param_9)) {
    *param_10 = *param_1 * 0xb + 1;
    return 0;
  }
  if ((*param_9 + -4) * (*param_9 + -1) * (*param_9 + -2) == 0) {
    sparce_ordering_::max = (*param_7 - *param_1) / 2;
    sparce_ordering_::v = 1;
    sparce_ordering_::l = sparce_ordering_::max + 1;
    sparce_ordering_::head = sparce_ordering_::max + sparce_ordering_::l;
    _next = sparce_ordering_::head + *param_1;
    if (sparce_ordering_::max < *param_1) goto LAB_00463186;
    md_(param_1,param_2,param_3,&sparce_ordering_::max,param_8,sparce_ordering_::l * 4 + iVar1,
        sparce_ordering_::head * 4 + iVar1,param_5,param_6,param_8,param_10);
    if (*param_10 != 0) {
      return 0;
    }
  }
  if ((*param_9 + -5) * (*param_9 + -2) * (*param_9 + -3) * (*param_9 + -4) != 0) {
    return 0;
  }
  sparce_ordering_::tmp = (*param_7 - *param_1) + 1;
  sparce_ordering_::q = (sparce_ordering_::tmp - *(int *)(*param_1 * 4 + param_2)) + 1;
  if (0 < sparce_ordering_::q) {
    local_c = 0;
    if ((*param_9 == 4) || (*param_9 == 5)) {
      local_c = 1;
    }
    _dflag = local_c;
    sro_(param_1,param_6,param_2,param_3,param_4,sparce_ordering_::tmp * 4 + iVar1,
         sparce_ordering_::q * 4 + iVar1,&sparce_ordering_::dflag);
    return 0;
  }
LAB_00463186:
  *param_10 = *param_1 * 10 + 1;
  return 0;
}

