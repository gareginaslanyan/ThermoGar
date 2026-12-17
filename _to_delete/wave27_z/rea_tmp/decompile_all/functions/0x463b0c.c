// rea decompile_all
// name: mdp_
// address: 0x463b0c
// body: available
// range: 0x463b0c-0x463f70 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* mdp_ */

undefined4 __cdecl
mdp_(int *param_1,int *param_2,int *param_3,int param_4,int param_5,int param_6,int param_7,
    int param_8,int param_9)

{
  int *piVar1;
  int iVar2;
  
  param_9 = param_9 + -4;
  param_8 = param_8 + -4;
  param_7 = param_7 + -4;
  param_5 = param_5 + -4;
  param_4 = param_4 + -4;
  mdp_::tag = *(int *)(*param_2 * 4 + param_9);
  mdp_::li = *param_2;
  mdp_::ilpmax = *(int *)(*param_2 * 4 + param_7);
  if (0 < mdp_::ilpmax) {
    for (mdp_::ilp = 1; mdp_::ilp <= mdp_::ilpmax; mdp_::ilp = mdp_::ilp + 1) {
      mdp_::i = mdp_::li;
      mdp_::li = *(int *)(mdp_::li * 4 + param_5);
      mdp_::vi = *(int *)(mdp_::li * 4 + param_4);
      if (*(int *)(mdp_::vi * 4 + param_7) != 0) {
        if (*(int *)(mdp_::vi * 4 + param_7) < 1) {
          *(undefined4 *)(*(int *)(mdp_::vi * 4 + param_7) * -4 + param_6 + -4) =
               *(undefined4 *)(mdp_::vi * 4 + param_8);
        }
        else {
          *(undefined4 *)(*(int *)(mdp_::vi * 4 + param_7) * 4 + param_8) =
               *(undefined4 *)(mdp_::vi * 4 + param_8);
        }
        if (0 < *(int *)(mdp_::vi * 4 + param_8)) {
          *(undefined4 *)(*(int *)(mdp_::vi * 4 + param_8) * 4 + param_7) =
               *(undefined4 *)(mdp_::vi * 4 + param_7);
        }
      }
      mdp_::ls = mdp_::vi;
      iVar2 = mdp_::ls;
      while( true ) {
        mdp_::ls = iVar2;
        mdp_::s = mdp_::ls;
        iVar2 = *(int *)(mdp_::ls * 4 + param_5);
        if (iVar2 == 0) break;
        mdp_::es = *(int *)(iVar2 * 4 + param_4);
        if (mdp_::tag <= *(int *)(mdp_::es * 4 + param_9)) {
          mdp_::free = iVar2;
          *(undefined4 *)(mdp_::ls * 4 + param_5) = *(undefined4 *)(iVar2 * 4 + param_5);
          mdp_::ls = mdp_::s;
          iVar2 = mdp_::ls;
        }
      }
      mdp_::lvi = *(int *)(mdp_::vi * 4 + param_5);
      mdp_::ls = iVar2;
      if (mdp_::lvi == 0) {
        *(undefined4 *)(mdp_::i * 4 + param_5) = *(undefined4 *)(mdp_::li * 4 + param_5);
        mdp_::li = mdp_::i;
        *param_1 = *param_1 + 1;
        *(int *)(mdp_::vi * 4 + param_8) = -*param_1;
        piVar1 = (int *)(*param_2 * 4 + param_7);
        *piVar1 = *piVar1 + -1;
      }
      else {
        if ((*(int *)(mdp_::lvi * 4 + param_5) == 0) &&
           (mdp_::evi = *(int *)(mdp_::lvi * 4 + param_4), *(int *)(mdp_::evi * 4 + param_8) < 0)) {
          if (*(int *)(mdp_::evi * 4 + param_9) < 0) {
            *(undefined4 *)(mdp_::vi * 4 + param_7) = 0;
            piVar1 = (int *)(mdp_::evi * 4 + param_9);
            *piVar1 = *piVar1 + -1;
          }
          else {
            *(int *)(mdp_::vi * 4 + param_7) = mdp_::evi;
            *(undefined4 *)(mdp_::evi * 4 + param_9) = 0xffffffff;
            *(int *)(*param_3 * 4 + param_5) = mdp_::li;
            *param_3 = mdp_::li;
            *(undefined4 *)(mdp_::i * 4 + param_5) = *(undefined4 *)(mdp_::li * 4 + param_5);
            mdp_::li = mdp_::i;
          }
        }
        else {
          *(int *)(mdp_::vi * 4 + param_7) = -*param_2;
        }
        *(int *)(mdp_::free * 4 + param_4) = *param_2;
        *(undefined4 *)(mdp_::free * 4 + param_5) = *(undefined4 *)(mdp_::vi * 4 + param_5);
        *(int *)(mdp_::vi * 4 + param_5) = mdp_::free;
      }
    }
  }
  *(undefined4 *)(*param_3 * 4 + param_5) = 0;
  return 0;
}

