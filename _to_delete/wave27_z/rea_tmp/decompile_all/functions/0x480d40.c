// rea decompile_all
// name: std::string::rfind
// address: 0x480d40
// body: available
// range: 0x480d40-0x480dbe inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::rfind(char const*, unsigned int, unsigned int) const */

uint __thiscall std::string::rfind(string *this,char *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  bool bVar6;
  uint in_stack_00000010;
  uint local_18;
  uint local_14;
  
  local_14 = *(uint *)(*(int *)param_1 + -0xc);
  if (in_stack_00000010 <= local_14) {
    local_14 = local_14 - in_stack_00000010;
    puVar2 = &param_3;
    if (local_14 <= param_3) {
      puVar2 = &local_14;
    }
    local_18 = *puVar2;
    do {
      uVar3 = local_18 - 1;
      bVar6 = true;
      uVar1 = in_stack_00000010;
      pcVar4 = (char *)(*(int *)param_1 + local_18);
      pcVar5 = (char *)param_2;
      do {
        if (uVar1 == 0) break;
        uVar1 = uVar1 - 1;
        bVar6 = *pcVar4 == *pcVar5;
        pcVar4 = pcVar4 + 1;
        pcVar5 = pcVar5 + 1;
      } while (bVar6);
      if (bVar6) {
        return local_18;
      }
      local_18 = uVar3;
    } while (uVar3 != 0xffffffff);
  }
  return 0xffffffff;
}

