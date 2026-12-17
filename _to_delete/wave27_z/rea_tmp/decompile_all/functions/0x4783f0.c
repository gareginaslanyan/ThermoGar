// rea decompile_all
// name: std::ctype<char>::ctype
// address: 0x4783f0
// body: available
// range: 0x4783f0-0x47847e inclusive
// range: 0x478480-0x47849f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ctype<char>::ctype(int*, unsigned short const*, bool, unsigned int) */

void __thiscall
std::ctype<char>::ctype(ctype<char> *this,int *param_1,ushort *param_2,bool param_3,uint param_4)

{
  undefined3 in_stack_0000000d;
  int in_stack_00000014;
  
  *param_1 = (int)&PTR__ctype_004c66a8;
  param_1[1] = (uint)(in_stack_00000014 != 0);
  if ((_param_3 == 0) || ((char)param_4 == '\0')) {
    *(undefined1 *)(param_1 + 3) = 0;
    param_1[4] = 0;
    param_1[5] = 0;
  }
  else {
    param_1[4] = 0;
    *(undefined1 *)(param_1 + 3) = 1;
    param_1[5] = 0;
  }
  if (_param_3 == 0) {
    _param_3 = classic_table();
  }
  param_1[6] = _param_3;
  memset((int)param_1 + 0x1d,0,0x100);
  *(undefined1 *)(param_1 + 7) = 0;
  memset((int)param_1 + 0x11d,0,0x100);
  *(undefined1 *)((int)param_1 + 0x21d) = 0;
  return;
}

