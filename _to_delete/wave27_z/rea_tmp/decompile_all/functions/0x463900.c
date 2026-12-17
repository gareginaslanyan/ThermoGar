// rea decompile_all
// name: mdm_
// address: 0x463900
// body: available
// range: 0x463900-0x463b0b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* mdm_ */

undefined4 __cdecl
mdm_(int *param_1,int *param_2,int param_3,int param_4,int param_5,int param_6,int param_7)

{
  int iVar1;
  
  param_7 = param_7 + -4;
  param_4 = param_4 + -4;
  mdm_::tag = *(int *)(*param_1 * 4 + param_7);
  *param_2 = *param_1;
  mdm_::ls = *(int *)(*param_1 * 4 + param_4);
  while (mdm_::s = mdm_::ls, mdm_::ls != 0) {
    iVar1 = *(int *)(mdm_::ls * 4 + param_4);
    mdm_::equiv_0 = *(int *)(mdm_::ls * 4 + param_3 + -4);
    mdm_::ls = iVar1;
    if (*(int *)(mdm_::equiv_0 * 4 + param_6 + -4) < 0) {
      mdm_::lb = *(int *)(mdm_::equiv_0 * 4 + param_4);
      mdm_::blpmax = *(int *)(mdm_::equiv_0 * 4 + param_5 + -4);
      for (mdm_::blp = 1; mdm_::blp <= mdm_::blpmax; mdm_::blp = mdm_::blp + 1) {
        mdm_::b = mdm_::lb;
        iVar1 = *(int *)(mdm_::lb * 4 + param_4);
        mdm_::vb = *(int *)(mdm_::lb * 4 + param_3 + -4);
        mdm_::lb = iVar1;
        if (*(int *)(mdm_::vb * 4 + param_7) < mdm_::tag) {
          *(int *)(mdm_::vb * 4 + param_7) = mdm_::tag;
          *(int *)(*param_2 * 4 + param_4) = mdm_::b;
          *param_2 = mdm_::b;
        }
      }
      *(int *)(mdm_::equiv_0 * 4 + param_7) = mdm_::tag;
    }
    else {
      *(int *)(mdm_::equiv_0 * 4 + param_7) = mdm_::tag;
      *(int *)(*param_2 * 4 + param_4) = mdm_::s;
      *param_2 = mdm_::s;
    }
  }
  *(undefined4 *)(*param_2 * 4 + param_4) = 0;
  return 0;
}

