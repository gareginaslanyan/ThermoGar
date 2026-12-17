// rea decompile_all
// name: lowerCase
// address: 0x401df0
// body: available
// range: 0x401df0-0x401e6a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* lowerCase(std::string&) */

string * __thiscall lowerCase(void *this,string *param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  char *pcVar4;
  string *extraout_ECX;
  string *this_00;
  string *this_01;
  string *extraout_ECX_00;
  uint in_stack_00000008;
  int iVar5;
  int local_c;
  
  iVar2 = std::string::size(this);
  this_00 = extraout_ECX;
  for (local_c = 0; local_c <= iVar2; local_c = local_c + 1) {
    puVar3 = (undefined1 *)std::string::operator[](this_00,in_stack_00000008);
    iVar5 = local_c;
    pcVar4 = (char *)std::string::operator[](this_01,in_stack_00000008);
    uVar1 = tolower((int)*pcVar4,iVar5);
    *puVar3 = uVar1;
    this_00 = extraout_ECX_00;
  }
  std::string::string(this_00,param_1);
  return param_1;
}

