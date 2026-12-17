// rea decompile_all
// name: std::string::append
// address: 0x49a8c4
// body: available
// range: 0x49a8c4-0x49a920 inclusive
// range: 0x49a924-0x49a99d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::string::append(std::string const&) */

string * __thiscall std::string::append(string *this,string *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  string *this_00;
  uint uVar3;
  string *this_01;
  undefined4 *in_stack_00000008;
  int iVar4;
  
  puVar1 = (undefined1 *)*in_stack_00000008;
  iVar2 = *(int *)param_1;
  this_00 = *(string **)(puVar1 + -0xc);
  if (*(string **)(iVar2 + -8) < this_00 + *(int *)(iVar2 + -0xc)) {
    reserve(this_00,(uint)param_1);
    puVar1 = (undefined1 *)*in_stack_00000008;
    iVar2 = *(int *)(puVar1 + -0xc);
    uVar3 = *(uint *)(*(int *)param_1 + -0xc);
    iVar4 = iVar2;
    _M_mutate(this_01,(uint)param_1,uVar3,0);
  }
  else {
    uVar3 = *(uint *)(iVar2 + -0xc);
    iVar2 = *(int *)(puVar1 + -0xc);
    iVar4 = iVar2;
    _M_mutate(this_00,(uint)param_1,uVar3,0);
  }
  if (iVar2 == 1) {
    *(undefined1 *)(*(int *)param_1 + uVar3) = *puVar1;
    return param_1;
  }
  if (iVar2 == 0) {
    return param_1;
  }
  memcpy(uVar3 + *(int *)param_1,puVar1,iVar2,iVar4);
  return param_1;
}

