// rea decompile_all
// name: std::__timepunct<char>::_M_months
// address: 0x481ce0
// body: available
// range: 0x481ce0-0x481d43 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::__timepunct<char>::_M_months(char const**) const */

void __thiscall std::__timepunct<char>::_M_months(__timepunct<char> *this,char **param_1)

{
  char *pcVar1;
  undefined4 *in_stack_00000008;
  
  pcVar1 = param_1[2];
  *in_stack_00000008 = *(undefined4 *)(pcVar1 + 100);
  in_stack_00000008[1] = *(undefined4 *)(pcVar1 + 0x68);
  in_stack_00000008[2] = *(undefined4 *)(pcVar1 + 0x6c);
  in_stack_00000008[3] = *(undefined4 *)(pcVar1 + 0x70);
  in_stack_00000008[4] = *(undefined4 *)(pcVar1 + 0x74);
  in_stack_00000008[5] = *(undefined4 *)(pcVar1 + 0x78);
  in_stack_00000008[6] = *(undefined4 *)(pcVar1 + 0x7c);
  in_stack_00000008[7] = *(undefined4 *)(pcVar1 + 0x80);
  in_stack_00000008[8] = *(undefined4 *)(pcVar1 + 0x84);
  in_stack_00000008[9] = *(undefined4 *)(pcVar1 + 0x88);
  in_stack_00000008[10] = *(undefined4 *)(pcVar1 + 0x8c);
  in_stack_00000008[0xb] = *(undefined4 *)(pcVar1 + 0x90);
  return;
}

