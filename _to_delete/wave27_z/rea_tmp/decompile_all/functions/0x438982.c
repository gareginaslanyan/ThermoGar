// rea decompile_all
// name: Rijndael::keyEncToDec
// address: 0x438982
// body: available
// range: 0x438982-0x438af5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Rijndael::keyEncToDec() */

void __thiscall Rijndael::keyEncToDec(Rijndael *this)

{
  int iVar1;
  int in_stack_00000004;
  uint local_8;
  
  for (local_8 = 1; local_8 < *(uint *)(in_stack_00000004 + 0x1c); local_8 = local_8 + 1) {
    iVar1 = local_8 * 0x10 + in_stack_00000004;
    *(uint *)(iVar1 + 0x20) =
         *(uint *)(&_U4 + (uint)*(byte *)(iVar1 + 0x23) * 4) ^
         *(uint *)(&_U1 + (uint)*(byte *)(iVar1 + 0x20) * 4) ^
         *(uint *)(&_U2 + (uint)*(byte *)(iVar1 + 0x21) * 4) ^
         *(uint *)(&_U3 + (uint)*(byte *)(iVar1 + 0x22) * 4);
    iVar1 = local_8 * 0x10 + in_stack_00000004;
    *(uint *)(iVar1 + 0x24) =
         *(uint *)(&_U4 + (uint)*(byte *)(iVar1 + 0x27) * 4) ^
         *(uint *)(&_U1 + (uint)*(byte *)(iVar1 + 0x24) * 4) ^
         *(uint *)(&_U2 + (uint)*(byte *)(iVar1 + 0x25) * 4) ^
         *(uint *)(&_U3 + (uint)*(byte *)(iVar1 + 0x26) * 4);
    iVar1 = local_8 * 0x10 + in_stack_00000004;
    *(uint *)(iVar1 + 0x28) =
         *(uint *)(&_U4 + (uint)*(byte *)(iVar1 + 0x2b) * 4) ^
         *(uint *)(&_U1 + (uint)*(byte *)(iVar1 + 0x28) * 4) ^
         *(uint *)(&_U2 + (uint)*(byte *)(iVar1 + 0x29) * 4) ^
         *(uint *)(&_U3 + (uint)*(byte *)(iVar1 + 0x2a) * 4);
    iVar1 = local_8 * 0x10 + in_stack_00000004;
    *(uint *)(iVar1 + 0x2c) =
         *(uint *)(&_U4 + (uint)*(byte *)(iVar1 + 0x2f) * 4) ^
         *(uint *)(&_U1 + (uint)*(byte *)(iVar1 + 0x2c) * 4) ^
         *(uint *)(&_U2 + (uint)*(byte *)(iVar1 + 0x2d) * 4) ^
         *(uint *)(&_U3 + (uint)*(byte *)(iVar1 + 0x2e) * 4);
  }
  return;
}

