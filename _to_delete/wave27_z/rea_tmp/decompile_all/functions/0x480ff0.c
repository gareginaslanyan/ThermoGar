// rea decompile_all
// name: std::string::compare
// address: 0x480ff0
// body: available
// range: 0x480ff0-0x481069 inclusive
// range: 0x481070-0x48107f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::compare(unsigned int, unsigned int, char const*) const */

int __thiscall std::string::compare(string *this,uint param_1,uint param_2,char *param_3)

{
  char *pcVar1;
  char **ppcVar2;
  int iVar3;
  char *pcVar4;
  byte *pbVar5;
  bool bVar6;
  bool bVar7;
  byte *in_stack_00000010;
  char *local_14;
  
  iVar3 = *(int *)param_1;
  if (*(uint *)(iVar3 + -0xc) < param_2) {
    __throw_out_of_range("basic_string::compare");
    iVar3 = *(int *)param_1;
  }
  pcVar1 = (char *)(*(int *)(iVar3 + -0xc) - param_2);
  pcVar4 = param_3;
  if (pcVar1 <= param_3) {
    pcVar4 = pcVar1;
  }
  param_3 = pcVar4;
  local_14 = (char *)strlen(in_stack_00000010);
  ppcVar2 = &local_14;
  if (pcVar4 <= local_14) {
    ppcVar2 = &param_3;
  }
  pcVar1 = *ppcVar2;
  bVar6 = false;
  bVar7 = true;
  pbVar5 = (byte *)(iVar3 + param_2);
  do {
    if (pcVar1 == (char *)0x0) break;
    pcVar1 = pcVar1 + -1;
    bVar6 = *pbVar5 < *in_stack_00000010;
    bVar7 = *pbVar5 == *in_stack_00000010;
    pbVar5 = pbVar5 + 1;
    in_stack_00000010 = in_stack_00000010 + 1;
  } while (bVar7);
  iVar3 = (int)(char)((!bVar6 && !bVar7) - bVar6);
  if (iVar3 == 0) {
    iVar3 = (int)pcVar4 - (int)local_14;
  }
  return iVar3;
}

