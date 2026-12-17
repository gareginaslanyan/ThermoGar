// rea decompile_all
// name: sro_
// address: 0x46438e
// body: available
// range: 0x46438e-0x4647f2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* sro_ */

undefined4 __cdecl
sro_(int *param_1,int param_2,int *param_3,int param_4,int param_5,int param_6,int param_7,
    int *param_8)

{
  int *piVar1;
  
  param_7 = param_7 + -4;
  param_6 = param_6 + -4;
  param_5 = param_5 + -8;
  param_4 = param_4 + -4;
  param_2 = param_2 + -4;
  for (sro_::i = 1; sro_::i <= *param_1; sro_::i = sro_::i + 1) {
    *(undefined4 *)(sro_::i * 4 + param_6) = 0;
  }
  for (sro_::i = 1; sro_::i <= *param_1; sro_::i = sro_::i + 1) {
    sro_::j = param_3[sro_::i + -1];
    sro_::jmax = param_3[sro_::i] + -1;
    if (sro_::j <= sro_::jmax) {
      for (; sro_::j <= sro_::jmax; sro_::j = sro_::j + 1) {
        sro_::k = *(int *)(sro_::j * 4 + param_4);
        if (*(int *)(sro_::k * 4 + param_2) < *(int *)(sro_::i * 4 + param_2)) {
          *(int *)(sro_::j * 4 + param_4) = sro_::i;
        }
        if (*(int *)(sro_::i * 4 + param_2) <= *(int *)(sro_::k * 4 + param_2)) {
          sro_::k = sro_::i;
        }
        *(int *)(sro_::j * 4 + param_7) = sro_::k;
        piVar1 = (int *)(sro_::k * 4 + param_6);
        *piVar1 = *piVar1 + 1;
      }
    }
  }
  for (sro_::i = 1; sro_::i <= *param_1; sro_::i = sro_::i + 1) {
    param_3[sro_::i] = *(int *)(sro_::i * 4 + param_6) + param_3[sro_::i + -1];
    *(int *)(sro_::i * 4 + param_6) = param_3[sro_::i];
  }
  sro_::ilast = 0;
  sro_::jmax = param_3[*param_1] + -1;
  sro_::jdummy = *param_3;
  sro_::jmin = sro_::jdummy;
  sro_::j = sro_::jmax;
  for (; sro_::jdummy <= sro_::jmax; sro_::jdummy = sro_::jdummy + 1) {
    sro_::i = *(int *)(sro_::j * 4 + param_7);
    if (((*param_8 == 0) || (*(int *)(sro_::j * 4 + param_4) != sro_::i)) ||
       (sro_::i == sro_::ilast)) {
      piVar1 = (int *)(sro_::i * 4 + param_6);
      *piVar1 = *piVar1 + -1;
      *(undefined4 *)(sro_::j * 4 + param_7) = *(undefined4 *)(sro_::i * 4 + param_6);
    }
    else {
      *(int *)(sro_::j * 4 + param_7) = param_3[sro_::i + -1];
      sro_::ilast = sro_::i;
    }
    sro_::j = sro_::j + -1;
  }
  for (sro_::j = sro_::jmin; sro_::j <= sro_::jmax; sro_::j = sro_::j + 1) {
    while (*(int *)(sro_::j * 4 + param_7) != sro_::j) {
      sro_::k = *(int *)(sro_::j * 4 + param_7);
      *(undefined4 *)(sro_::j * 4 + param_7) = *(undefined4 *)(sro_::k * 4 + param_7);
      *(int *)(sro_::k * 4 + param_7) = sro_::k;
      sro_::jak = *(undefined4 *)(sro_::k * 4 + param_4);
      *(undefined4 *)(sro_::k * 4 + param_4) = *(undefined4 *)(sro_::j * 4 + param_4);
      *(undefined4 *)(sro_::j * 4 + param_4) = sro_::jak;
      _ak = *(undefined8 *)(sro_::k * 8 + param_5);
      *(undefined8 *)(sro_::k * 8 + param_5) = *(undefined8 *)(sro_::j * 8 + param_5);
      *(undefined8 *)(sro_::j * 8 + param_5) = _ak;
    }
  }
  return 0;
}

