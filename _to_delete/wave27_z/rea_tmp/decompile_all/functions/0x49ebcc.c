// rea decompile_all
// name: std::filebuf::_M_set_buffer
// address: 0x49ebcc
// body: available
// range: 0x49ebcc-0x49ec24 inclusive
// range: 0x49ec2c-0x49ec58 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::_M_set_buffer(int) */

void __thiscall std::filebuf::_M_set_buffer(filebuf *this,int param_1)

{
  int iVar1;
  int in_stack_00000008;
  
  if (((*(uint *)(param_1 + 0x30) & 8) == 0) || (in_stack_00000008 < 1)) {
    iVar1 = *(int *)(param_1 + 0x40);
    *(int *)(param_1 + 4) = iVar1;
    *(int *)(param_1 + 8) = iVar1;
    *(int *)(param_1 + 0xc) = iVar1;
  }
  else {
    iVar1 = *(int *)(param_1 + 0x40);
    *(int *)(param_1 + 4) = iVar1;
    *(int *)(param_1 + 8) = iVar1;
    *(int *)(param_1 + 0xc) = iVar1 + in_stack_00000008;
  }
  if ((((*(uint *)(param_1 + 0x30) & 0x10) == 0) || (in_stack_00000008 != 0)) ||
     (*(uint *)(param_1 + 0x44) < 2)) {
    *(undefined4 *)(param_1 + 0x14) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0;
    *(undefined4 *)(param_1 + 0x18) = 0;
    return;
  }
  *(int *)(param_1 + 0x14) = iVar1;
  *(int *)(param_1 + 0x10) = iVar1;
  *(uint *)(param_1 + 0x18) = iVar1 + -1 + *(uint *)(param_1 + 0x44);
  return;
}

