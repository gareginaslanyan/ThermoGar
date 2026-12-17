// rea decompile_all
// name: print_subl_info
// address: 0x46263c
// body: available
// range: 0x46263c-0x46276c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* print_subl_info() */

void print_subl_info(void)

{
  int iVar1;
  int local_14;
  int local_8;
  
  fprintf(_stream,"[Sublattice information - start]\n");
  for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
    fprintf(_stream,"%-12s: %i: ",
            *(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + local_8 * 4) * 4),
            *(undefined4 *)(&DAT_00530ba4 + *(int *)(&_jpha2 + local_8 * 4) * 0x28));
    local_14 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha2 + local_8 * 4) * 0x28);
    iVar1 = local_14 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha2 + local_8 * 4) * 0x28) + -1;
    for (; local_14 <= iVar1; local_14 = local_14 + 1) {
      fprintf(_stream,"%8.4f");
      if (local_14 == iVar1) {
        fprintf(_stream,&DAT_004c3bb3);
      }
    }
  }
  fprintf(_stream,"[Sublattice information - end]\n\n");
  return;
}

