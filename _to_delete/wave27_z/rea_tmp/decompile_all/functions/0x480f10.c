// rea decompile_all
// name: std::string::compare
// address: 0x480f10
// body: available
// range: 0x480f10-0x480f78 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::compare(char const*) const */

int __thiscall std::string::compare(string *this,char *param_1)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  bool bVar6;
  bool bVar7;
  byte *in_stack_00000008;
  uint local_18;
  uint local_14;
  
  pbVar5 = *(byte **)param_1;
  uVar1 = *(uint *)(pbVar5 + -0xc);
  local_14 = uVar1;
  local_18 = strlen();
  puVar2 = &local_18;
  if (uVar1 <= local_18) {
    puVar2 = &local_14;
  }
  uVar4 = *puVar2;
  bVar6 = false;
  bVar7 = true;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    bVar6 = *pbVar5 < *in_stack_00000008;
    bVar7 = *pbVar5 == *in_stack_00000008;
    pbVar5 = pbVar5 + 1;
    in_stack_00000008 = in_stack_00000008 + 1;
  } while (bVar7);
  iVar3 = (int)(char)((!bVar6 && !bVar7) - bVar6);
  if (iVar3 == 0) {
    iVar3 = uVar1 - local_18;
  }
  return iVar3;
}

