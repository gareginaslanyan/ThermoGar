// rea decompile_all
// name: md_
// address: 0x4631c6
// body: available
// range: 0x4631c6-0x463518 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* md_ */

undefined4 __cdecl
md_(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
   undefined4 param_6,int param_7,int param_8,int param_9,int param_10,int *param_11)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = param_9 + -4;
  iVar2 = param_8 + -4;
  iVar3 = param_7 + -4;
  md_::tag = 0;
  mdi_(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,param_10,&md_::tag,
       param_11);
  if (*param_11 == 0) {
    md_::k = 0;
    md_::dmin = 1;
    while (md_::k < *param_1) {
      for (; *(int *)(md_::dmin * 4 + iVar3) < 1; md_::dmin = md_::dmin + 1) {
      }
      md_::equiv_0 = *(int *)(md_::dmin * 4 + iVar3);
      *(undefined4 *)(md_::dmin * 4 + iVar3) = *(undefined4 *)(md_::equiv_0 * 4 + iVar1);
      if (0 < *(int *)(md_::dmin * 4 + iVar3)) {
        *(int *)(*(int *)(md_::dmin * 4 + iVar3) * 4 + iVar2) = -md_::dmin;
      }
      md_::k = md_::k + 1;
      *(int *)(md_::equiv_0 * 4 + iVar1) = -md_::k;
      *(int *)(md_::equiv_0 * 4 + iVar2) = md_::dmin + -1;
      md_::tag = md_::tag + *(int *)(md_::equiv_0 * 4 + iVar2);
      *(int *)(md_::equiv_0 * 4 + param_10 + -4) = md_::tag;
      mdm_(&md_::equiv_0,&md_::tail,param_5,param_6,param_8,param_9,param_10);
      mdp_(&md_::k,&md_::equiv_0,&md_::tail,param_5,param_6,param_7,param_8,param_9,param_10);
      mdu_(&md_::equiv_0,&md_::dmin,param_5,param_6,param_7,param_8,param_9,param_10);
    }
    for (md_::k = 1; md_::k <= *param_1; md_::k = md_::k + 1) {
      *(int *)(md_::k * 4 + iVar1) = -*(int *)(md_::k * 4 + iVar1);
      *(int *)(*(int *)(md_::k * 4 + iVar1) * 4 + iVar2) = md_::k;
    }
  }
  return 0;
}

