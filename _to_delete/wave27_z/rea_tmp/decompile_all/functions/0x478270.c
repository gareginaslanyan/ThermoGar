// rea decompile_all
// name: std::__verify_grouping
// address: 0x478270
// body: available
// range: 0x478270-0x4782a2 inclusive
// range: 0x4782b0-0x478306 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::__verify_grouping(char const*, unsigned int, std::string const&) */

bool std::__verify_grouping(char *param_1,uint param_2,string *param_3)

{
  char *pcVar1;
  uint uVar2;
  int in_EAX;
  uint *puVar3;
  uint uVar4;
  int in_EDX;
  char cVar5;
  bool bVar6;
  uint local_18;
  uint local_14;
  
  puVar3 = &local_18;
  pcVar1 = *(char **)param_1;
  local_18 = in_EDX - 1U;
  local_14 = *(int *)(pcVar1 + -0xc) - 1;
  if (local_14 <= in_EDX - 1U) {
    puVar3 = &local_14;
  }
  uVar2 = *puVar3;
  uVar4 = 0;
  bVar6 = true;
  if (uVar2 != 0) {
    do {
      bVar6 = *(char *)(in_EAX + uVar4) == pcVar1[local_14];
      uVar4 = uVar4 + 1;
      local_14 = local_14 - 1;
      if (uVar2 <= uVar4) break;
    } while (bVar6);
  }
  if ((local_14 == 0) || (bVar6 == false)) {
    cVar5 = *(char *)(in_EAX + uVar2);
  }
  else {
    cVar5 = *(char *)(in_EAX + uVar2);
    do {
      bVar6 = pcVar1[local_14] == cVar5;
      local_14 = local_14 - 1;
      if (local_14 == 0) break;
    } while (bVar6);
  }
  if (cVar5 < *pcVar1) {
    bVar6 = false;
  }
  return bVar6;
}

