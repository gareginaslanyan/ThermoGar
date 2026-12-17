// rea decompile_all
// name: nroc_
// address: 0x46496e
// body: available
// range: 0x46496e-0x464bff inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* nroc_ */

undefined4 __cdecl
nroc_(int *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
     int param_8,int *param_9)

{
  param_8 = param_8 + -4;
  param_4 = param_4 + -4;
  nroc_::k = 1;
  do {
    if (*param_1 < nroc_::k) {
      *param_9 = 0;
      return 0;
    }
    nroc_::jmin = *(int *)(nroc_::k * 4 + param_3 + -4);
    nroc_::jmax = *(int *)(nroc_::k * 4 + param_3 + -4 + 4) + -1;
    if (nroc_::jmin <= nroc_::jmax) {
      *(int *)(*param_1 * 4 + param_8 + 4) = *param_1 + 1;
      for (nroc_::j = nroc_::jmin; nroc_::j <= nroc_::jmax; nroc_::j = nroc_::j + 1) {
        nroc_::newj = *(int *)(*(int *)(nroc_::j * 4 + param_4) * 4 + param_2 + -4);
        for (nroc_::i = *param_1 + 1; *(int *)(nroc_::i * 4 + param_8) < nroc_::newj;
            nroc_::i = *(int *)(nroc_::i * 4 + param_8)) {
        }
        if (*(int *)(nroc_::i * 4 + param_8) == nroc_::newj) {
          *param_9 = nroc_::k + *param_1;
          return 0;
        }
        *(undefined4 *)(nroc_::newj * 4 + param_8) = *(undefined4 *)(nroc_::i * 4 + param_8);
        *(int *)(nroc_::i * 4 + param_8) = nroc_::newj;
        *(undefined4 *)(nroc_::newj * 4 + param_6 + -4) = *(undefined4 *)(nroc_::j * 4 + param_4);
        *(undefined8 *)(nroc_::newj * 8 + param_7 + -8) =
             *(undefined8 *)(nroc_::j * 8 + param_5 + -8);
      }
      nroc_::i = *param_1 + 1;
      for (nroc_::j = nroc_::jmin; nroc_::j <= nroc_::jmax; nroc_::j = nroc_::j + 1) {
        nroc_::i = *(int *)(nroc_::i * 4 + param_8);
        *(undefined4 *)(nroc_::j * 4 + param_4) = *(undefined4 *)(nroc_::i * 4 + param_6 + -4);
        *(undefined8 *)(nroc_::j * 8 + param_5 + -8) = *(undefined8 *)(nroc_::i * 8 + param_7 + -8);
      }
    }
    nroc_::k = nroc_::k + 1;
  } while( true );
}

