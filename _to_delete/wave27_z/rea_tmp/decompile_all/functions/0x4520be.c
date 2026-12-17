// rea decompile_all
// name: major_reset
// address: 0x4520be
// body: available
// range: 0x4520be-0x452280 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00452208) */
/* major_reset */

undefined4 __cdecl major_reset(undefined4 param_1,int *param_2)

{
  int iVar1;
  double adStack_93c [290];
  double local_2c;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  local_2c = 0.6;
  *param_2 = 0;
  for (local_1c = 1; local_1c <= _npha2; local_1c = local_1c + 1) {
    local_10 = 0;
    for (local_18 = 1; local_18 <= *(int *)(&_numsl + local_1c * 4); local_18 = local_18 + 1) {
      adStack_93c[local_18] = 0.0;
      for (local_20 = 1; local_20 <= *(int *)(&_sublat + (local_1c * 5 + local_18) * 4);
          local_20 = local_20 + 1) {
        local_10 = local_10 + 1;
        iVar1 = *(int *)(&_offset + (local_1c * 5 + local_18) * 4);
        local_14 = local_20 + iVar1;
        if (*(int *)(&_majarr + (local_1c * 0x5a + local_10) * 4) < 0) {
          if ((&_phapre)[local_1c] == -3) {
            (&_phapre)[local_1c] = 0;
          }
          adStack_93c[local_18] =
               adStack_93c[local_18] +
               *(double *)(&_sitefr + (local_1c * 0x5a + local_20 + iVar1) * 8);
        }
      }
      if (((adStack_93c[local_18] < local_2c) &&
          (((adStack_93c[local_18] != 0.0 || (NAN(adStack_93c[local_18]))) &&
           ((&_phapre)[local_1c] == 0)))) && (*param_2 = local_1c, (&_phapre)[local_1c] != -2)) {
        if (*(int *)(&_pripha + local_1c * 4) == 1) {
          local_24 = -local_1c;
        }
        else {
          local_24 = local_1c;
        }
        ingues(param_1,&local_24);
      }
    }
  }
  return 0;
}

