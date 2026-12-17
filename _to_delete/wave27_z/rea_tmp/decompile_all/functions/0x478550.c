// rea decompile_all
// name: std::ctype<char>::ctype
// address: 0x478550
// body: available
// range: 0x478550-0x4785de inclusive
// range: 0x4785e0-0x4785ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ctype<char>::ctype(unsigned short const*, bool, unsigned int) */

void __thiscall std::ctype<char>::ctype(ctype<char> *this,ushort *param_1,bool param_2,uint param_3)

{
  undefined3 in_stack_00000009;
  int in_stack_00000010;
  
  *(undefined ***)param_1 = &PTR__ctype_004c66a8;
  *(uint *)(param_1 + 2) = (uint)(in_stack_00000010 != 0);
  if ((_param_2 == 0) || ((char)param_3 == '\0')) {
    *(undefined1 *)(param_1 + 6) = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
  }
  else {
    param_1[8] = 0;
    param_1[9] = 0;
    *(undefined1 *)(param_1 + 6) = 1;
    param_1[10] = 0;
    param_1[0xb] = 0;
  }
  if (_param_2 == 0) {
    _param_2 = classic_table();
  }
  *(int *)(param_1 + 0xc) = _param_2;
  memset((int)param_1 + 0x1d,0,0x100);
  *(undefined1 *)(param_1 + 0xe) = 0;
  memset((int)param_1 + 0x11d,0,0x100);
  *(undefined1 *)((int)param_1 + 0x21d) = 0;
  return;
}

