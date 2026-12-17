// rea decompile_all
// name: std::filebuf::_M_seek
// address: 0x49fc6c
// body: available
// range: 0x49fc6c-0x49fcb4 inclusive
// range: 0x49fcbc-0x49fd3c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::_M_seek(long long, std::_Ios_Seekdir, int) */

undefined4 * __thiscall std::filebuf::_M_seek(filebuf *this,undefined4 *param_1,int param_3)

{
  undefined4 uVar1;
  char cVar2;
  undefined8 uVar3;
  undefined4 in_stack_00000018;
  
  *param_1 = 0xffffffff;
  param_1[1] = 0xffffffff;
  param_1[2] = 0;
  cVar2 = _M_terminate_output(this);
  if (cVar2 == '\0') {
    return param_1;
  }
  uVar3 = __basic_file<char>::seekoff();
  *param_1 = (int)uVar3;
  *(undefined1 *)(param_3 + 0x49) = 0;
  *(undefined1 *)(param_3 + 0x4a) = 0;
  param_1[1] = (int)((ulonglong)uVar3 >> 0x20);
  *(undefined4 *)(param_3 + 0x38) = in_stack_00000018;
  *(undefined4 *)(param_3 + 0x14) = 0;
  *(undefined4 *)(param_3 + 0x68) = *(undefined4 *)(param_3 + 0x5c);
  *(undefined4 *)(param_3 + 100) = *(undefined4 *)(param_3 + 0x5c);
  uVar1 = *(undefined4 *)(param_3 + 0x40);
  *(undefined4 *)(param_3 + 0x10) = 0;
  *(undefined4 *)(param_3 + 0x18) = 0;
  *(undefined4 *)(param_3 + 4) = uVar1;
  *(undefined4 *)(param_3 + 8) = uVar1;
  *(undefined4 *)(param_3 + 0xc) = uVar1;
  param_1[2] = in_stack_00000018;
  return param_1;
}

