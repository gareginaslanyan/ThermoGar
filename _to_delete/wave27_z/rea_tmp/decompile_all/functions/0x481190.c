// rea decompile_all
// name: std::string::compare
// address: 0x481190
// body: available
// range: 0x481190-0x481252 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::compare(unsigned int, unsigned int, std::string const&, unsigned int, unsigned int)
   const */

int __thiscall
std::string::compare
          (string *this,uint param_1,uint param_2,string *param_3,uint param_4,uint param_5)

{
  uint uVar1;
  int iVar2;
  string *psVar3;
  string **ppsVar4;
  byte *pbVar5;
  byte *pbVar6;
  bool bVar7;
  bool bVar8;
  string *psStack00000018;
  string *local_18;
  
  uVar1 = param_4;
  if (*(uint *)(*(int *)param_1 + -0xc) < param_2) {
    __throw_out_of_range("basic_string::compare");
    iVar2 = *(int *)uVar1;
    if (param_5 <= *(uint *)(iVar2 + -0xc)) goto LAB_004811ba;
  }
  else {
    iVar2 = *(int *)param_4;
    if (param_5 <= *(uint *)(iVar2 + -0xc)) goto LAB_004811ba;
  }
  __throw_out_of_range("basic_string::compare");
  iVar2 = *(int *)uVar1;
LAB_004811ba:
  local_18 = param_3;
  psVar3 = (string *)(*(int *)(*(int *)param_1 + -0xc) - param_2);
  if (psVar3 <= param_3) {
    local_18 = psVar3;
  }
  param_3 = local_18;
  psVar3 = (string *)(*(int *)(iVar2 + -0xc) - param_5);
  if (psVar3 <= psStack00000018) {
    psStack00000018 = psVar3;
  }
  ppsVar4 = &psStack00000018;
  if (local_18 <= psStack00000018) {
    ppsVar4 = &param_3;
  }
  psVar3 = *ppsVar4;
  bVar7 = false;
  bVar8 = true;
  pbVar5 = (byte *)(*(int *)param_1 + param_2);
  pbVar6 = (byte *)(iVar2 + param_5);
  do {
    if (psVar3 == (string *)0x0) break;
    psVar3 = psVar3 + -1;
    bVar7 = *pbVar5 < *pbVar6;
    bVar8 = *pbVar5 == *pbVar6;
    pbVar5 = pbVar5 + 1;
    pbVar6 = pbVar6 + 1;
  } while (bVar8);
  iVar2 = (int)(char)((!bVar7 && !bVar8) - bVar7);
  if (iVar2 == 0) {
    iVar2 = (int)local_18 - (int)psStack00000018;
  }
  return iVar2;
}

