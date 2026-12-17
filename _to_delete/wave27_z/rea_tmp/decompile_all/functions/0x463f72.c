// rea decompile_all
// name: mdu_
// address: 0x463f72
// body: available
// range: 0x463f72-0x46438d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* mdu_ */

undefined4 __cdecl
mdu_(int *param_1,int *param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
    int param_8)

{
  int *piVar1;
  
  param_8 = param_8 + -4;
  param_7 = param_7 + -4;
  param_6 = param_6 + -4;
  param_4 = param_4 + -4;
  param_3 = param_3 + -4;
  mdu_::tag = *(int *)(*param_1 * 4 + param_8) - *(int *)(*param_1 * 4 + param_6);
  mdu_::i = *param_1;
  mdu_::ilpmax = *(int *)(*param_1 * 4 + param_6);
  if (0 < mdu_::ilpmax) {
    for (mdu_::ilp = 1; mdu_::ilp <= mdu_::ilpmax; mdu_::ilp = mdu_::ilp + 1) {
      mdu_::i = *(int *)(mdu_::i * 4 + param_4);
      mdu_::vi = *(int *)(mdu_::i * 4 + param_3);
      if (*(int *)(mdu_::vi * 4 + param_6) < 0) {
        mdu_::tag = mdu_::tag + 1;
        mdu_::dvi = *(int *)(*param_1 * 4 + param_6);
        mdu_::s = *(int *)(mdu_::vi * 4 + param_4);
LAB_004640a6:
        while (mdu_::s = *(int *)(mdu_::s * 4 + param_4), mdu_::s != 0) {
          mdu_::equiv_0 = *(int *)(mdu_::s * 4 + param_3);
          if (-1 < *(int *)(mdu_::equiv_0 * 4 + param_7)) goto LAB_004640f9;
          if (*(int *)(mdu_::equiv_0 * 4 + param_8) < 0) {
            *(undefined4 *)(mdu_::vi * 4 + param_6) = 0;
            piVar1 = (int *)(mdu_::equiv_0 * 4 + param_8);
            *piVar1 = *piVar1 + -1;
            while (mdu_::s = *(int *)(mdu_::s * 4 + param_4), mdu_::s != 0) {
              mdu_::equiv_0 = *(int *)(mdu_::s * 4 + param_3);
              if (*(int *)(mdu_::equiv_0 * 4 + param_8) < 0) {
                piVar1 = (int *)(mdu_::equiv_0 * 4 + param_8);
                *piVar1 = *piVar1 + -1;
              }
            }
            mdu_::s = 0;
            goto LAB_0046437b;
          }
          mdu_::blpmax = *(int *)(mdu_::equiv_0 * 4 + param_6);
          mdu_::b = mdu_::equiv_0;
          for (mdu_::blp = 1; mdu_::blp <= mdu_::blpmax; mdu_::blp = mdu_::blp + 1) {
            mdu_::b = *(int *)(mdu_::b * 4 + param_4);
            mdu_::vb = *(int *)(mdu_::b * 4 + param_3);
            if (*(int *)(mdu_::vb * 4 + param_8) < mdu_::tag) {
              *(int *)(mdu_::vb * 4 + param_8) = mdu_::tag;
              mdu_::dvi = mdu_::dvi + 1;
            }
          }
        }
        mdu_::s = 0;
LAB_004642d7:
        *(undefined4 *)(mdu_::vi * 4 + param_7) = *(undefined4 *)(mdu_::dvi * 4 + param_5 + -4);
        *(int *)(mdu_::dvi * 4 + param_5 + -4) = mdu_::vi;
        *(int *)(mdu_::vi * 4 + param_6) = -mdu_::dvi;
        if (0 < *(int *)(mdu_::vi * 4 + param_7)) {
          *(int *)(*(int *)(mdu_::vi * 4 + param_7) * 4 + param_6) = mdu_::vi;
        }
        if (mdu_::dvi < *param_2) {
          *param_2 = mdu_::dvi;
        }
      }
      else if (*(int *)(mdu_::vi * 4 + param_6) != 0) {
        mdu_::evi = *(int *)(mdu_::vi * 4 + param_6);
        mdu_::dvi = *(int *)(*param_1 * 4 + param_6) + *(int *)(mdu_::evi * 4 + param_6) +
                    *(int *)(mdu_::evi * 4 + param_8);
        *(undefined4 *)(mdu_::evi * 4 + param_8) = 0;
        goto LAB_004642d7;
      }
LAB_0046437b:
    }
  }
  return 0;
LAB_004640f9:
  *(int *)(mdu_::equiv_0 * 4 + param_8) = mdu_::tag;
  mdu_::dvi = mdu_::dvi + 1;
  goto LAB_004640a6;
}

