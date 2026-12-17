// rea decompile_all
// name: sprsin_
// address: 0x462bf4
// body: available
// range: 0x462bf4-0x462da6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* sprsin_ */

undefined4 __cdecl
sprsin_(int param_1,undefined4 param_2,int *param_3,double *param_4,int param_5,int param_6,
       int param_7)

{
  double dVar1;
  int local_10;
  
  local_10 = 0;
  for (sprsin_::i = 1; sprsin_::i <= *param_3; sprsin_::i = sprsin_::i + 1) {
    sprsin_::i_flag_ija = 1;
    for (sprsin_::j = 1; sprsin_::j <= *param_3; sprsin_::j = sprsin_::j + 1) {
      if (0.0 <= *(double *)((sprsin_::i * 0x15e + sprsin_::j) * 8 + param_1)) {
        dVar1 = *(double *)((sprsin_::i * 0x15e + sprsin_::j) * 8 + param_1);
      }
      else {
        dVar1 = -*(double *)((sprsin_::i * 0x15e + sprsin_::j) * 8 + param_1);
      }
      if (*param_4 < dVar1) {
        local_10 = local_10 + 1;
        *(undefined8 *)(local_10 * 8 + param_5 + -8) =
             *(undefined8 *)((sprsin_::i * 0x15e + sprsin_::j) * 8 + param_1);
        if (sprsin_::i_flag_ija == 1) {
          sprsin_::i_flag_ija = 0;
          *(int *)(sprsin_::i * 4 + param_6 + -4) = local_10;
        }
        *(int *)(local_10 * 4 + param_7 + -4) = sprsin_::j;
      }
    }
    if (sprsin_::i_flag_ija == 1) {
      printf("no entry in sprsin ! %i\n",sprsin_::l);
    }
  }
  *(int *)(*param_3 * 4 + param_6 + -4 + 4) = local_10 + 1;
  return 0;
}

