// rea decompile_all
// name: std::ws<char,std::char_traits<char>>
// address: 0x4b3880
// body: available
// range: 0x4b3880-0x4b39c2 inclusive
// range: 0x4b39e9-0x4b3a52 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::istream& std::ws<char, std::char_traits<char> >(std::istream&) */

istream * std::ws<char,std::char_traits<char>>(istream *param_1)

{
  int *piVar1;
  byte *pbVar2;
  ctype *pcVar3;
  locale *this;
  uint uVar4;
  uint local_7c;
  locale local_2c [28];
  
  __Unwind_SjLj_Register();
  locale::locale((locale *)param_1,local_2c);
  pcVar3 = use_facet<std::ctype<char>>(local_2c);
  locale::~locale(this);
  piVar1 = *(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78);
  if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
    local_7c = (uint)*(byte *)piVar1[2];
  }
  else {
    local_7c = (**(code **)(*piVar1 + 0x24))();
  }
  while( true ) {
    if (local_7c == 0xffffffff) {
      ios::clear();
      __Unwind_SjLj_Unregister();
      return param_1;
    }
    if ((*(byte *)(*(int *)(pcVar3 + 0x18) + (local_7c & 0xff) * 2) & 8) == 0) break;
    local_7c = 0xffffffff;
    pbVar2 = (byte *)piVar1[2];
    if (pbVar2 < (byte *)piVar1[3]) {
      uVar4 = (uint)*pbVar2;
      piVar1[2] = (int)(pbVar2 + 1);
    }
    else {
      uVar4 = (**(code **)(*piVar1 + 0x28))();
    }
    if (uVar4 != 0xffffffff) {
      if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
        local_7c = (uint)*(byte *)piVar1[2];
      }
      else {
        local_7c = (**(code **)(*piVar1 + 0x24))();
      }
    }
  }
  __Unwind_SjLj_Unregister();
  return param_1;
}

