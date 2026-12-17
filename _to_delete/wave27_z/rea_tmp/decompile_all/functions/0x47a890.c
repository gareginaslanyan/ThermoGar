// rea decompile_all
// name: std::__num_base::_S_format_float
// address: 0x47a890
// body: available
// range: 0x47a890-0x47a8fa inclusive
// range: 0x47a900-0x47a90a inclusive
// range: 0x47a910-0x47a923 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__num_base::_S_format_float(std::ios_base const&, char*, char) */

undefined4 __cdecl std::__num_base::_S_format_float(ios_base *param_1,char *param_2,char param_3)

{
  uint uVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  undefined4 uStack_c;
  
  uVar1 = *(uint *)(param_1 + 0xc);
  uStack_c = CONCAT13(param_3,(undefined3)uStack_c);
  *param_2 = '%';
  pcVar3 = param_2 + 1;
  if ((uVar1 & 0x800) != 0) {
    *pcVar3 = '+';
    pcVar3 = param_2 + 2;
  }
  if ((uVar1 & 0x400) != 0) {
    *pcVar3 = '#';
    pcVar3 = pcVar3 + 1;
  }
  *pcVar3 = '.';
  pcVar3[1] = '*';
  pcVar4 = pcVar3 + 2;
  if (param_3 != '\0') {
    *pcVar4 = param_3;
    pcVar4 = pcVar3 + 3;
  }
  if ((uVar1 & 0x104) == 4) {
    *pcVar4 = 'f';
    pcVar4[1] = '\0';
    return uStack_c;
  }
  if ((uVar1 & 0x104) == 0x100) {
    cVar2 = (-((uVar1 & 0x4000) == 0) & 0x20U) + 0x45;
  }
  else {
    cVar2 = (-((uVar1 & 0x4000) == 0) & 0x20U) + 0x47;
  }
  *pcVar4 = cVar2;
  pcVar4[1] = '\0';
  return uStack_c;
}

