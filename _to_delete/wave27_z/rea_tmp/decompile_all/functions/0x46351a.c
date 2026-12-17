// rea decompile_all
// name: mdi_
// address: 0x46351a
// body: available
// range: 0x46351a-0x4638fe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* mdi_ */

undefined4 __cdecl
mdi_(int *param_1,int param_2,int param_3,int *param_4,int param_5,int param_6,int param_7,
    int param_8,int param_9,int param_10,undefined4 *param_11,int *param_12)

{
  int *piVar1;
  
  param_10 = param_10 + -4;
  param_7 = param_7 + -4;
  param_6 = param_6 + -4;
  param_5 = param_5 + -4;
  for (mdi_::vi = 1; mdi_::vi <= *param_1; mdi_::vi = mdi_::vi + 1) {
    *(undefined4 *)(mdi_::vi * 4 + param_10) = 1;
    *(undefined4 *)(mdi_::vi * 4 + param_6) = 0;
    *(undefined4 *)(mdi_::vi * 4 + param_7) = 0;
  }
  mdi_::sfs = *param_1 + 1;
  mdi_::vi = 1;
  do {
    if (*param_1 < mdi_::vi) {
      for (mdi_::vi = 1; mdi_::vi <= *param_1; mdi_::vi = mdi_::vi + 1) {
        mdi_::dvi = *(int *)(mdi_::vi * 4 + param_10);
        *(undefined4 *)(mdi_::vi * 4 + param_9 + -4) = *(undefined4 *)(mdi_::dvi * 4 + param_7);
        *(int *)(mdi_::dvi * 4 + param_7) = mdi_::vi;
        *(int *)(mdi_::vi * 4 + param_8 + -4) = -mdi_::dvi;
        mdi_::nextvi = *(int *)(mdi_::vi * 4 + param_9 + -4);
        if (0 < mdi_::nextvi) {
          *(int *)(mdi_::nextvi * 4 + param_8 + -4) = mdi_::vi;
        }
        *(undefined4 *)(mdi_::vi * 4 + param_10) = *param_11;
      }
      return 0;
    }
    mdi_::jmin = *(int *)(mdi_::vi * 4 + param_2 + -4);
    mdi_::jmax = *(int *)(mdi_::vi * 4 + param_2 + -4 + 4) + -1;
    if (mdi_::jmin <= mdi_::jmax) {
      for (mdi_::j = mdi_::jmin; mdi_::j <= mdi_::jmax; mdi_::j = mdi_::j + 1) {
        mdi_::vj = *(int *)(mdi_::j * 4 + param_3 + -4);
        if (mdi_::vj - mdi_::vi < 0) {
          mdi_::lvk = mdi_::vi;
          mdi_::kmax = *(int *)(mdi_::vi * 4 + param_10) + -1;
          if (mdi_::kmax != 0) {
            for (mdi_::k = 1; mdi_::k <= mdi_::kmax; mdi_::k = mdi_::k + 1) {
              mdi_::lvk = *(int *)(mdi_::lvk * 4 + param_6);
              if (*(int *)(mdi_::lvk * 4 + param_5) == mdi_::vj) goto LAB_004637da;
            }
          }
LAB_004636f4:
          if (*param_4 <= mdi_::sfs) {
            *param_12 = *param_1 * 9 + mdi_::vi;
            return 0;
          }
          piVar1 = (int *)(mdi_::vi * 4 + param_10);
          *piVar1 = *piVar1 + 1;
          *(int *)(mdi_::sfs * 4 + param_5) = mdi_::vj;
          *(undefined4 *)(mdi_::sfs * 4 + param_6) = *(undefined4 *)(mdi_::vi * 4 + param_6);
          *(int *)(mdi_::vi * 4 + param_6) = mdi_::sfs;
          mdi_::sfs = mdi_::sfs + 1;
          piVar1 = (int *)(mdi_::vj * 4 + param_10);
          *piVar1 = *piVar1 + 1;
          *(int *)(mdi_::sfs * 4 + param_5) = mdi_::vi;
          *(undefined4 *)(mdi_::sfs * 4 + param_6) = *(undefined4 *)(mdi_::vj * 4 + param_6);
          *(int *)(mdi_::vj * 4 + param_6) = mdi_::sfs;
          mdi_::sfs = mdi_::sfs + 1;
        }
        else if (mdi_::vj != mdi_::vi) goto LAB_004636f4;
LAB_004637da:
      }
    }
    mdi_::vi = mdi_::vi + 1;
  } while( true );
}

