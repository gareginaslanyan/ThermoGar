// rea decompile_all
// name: std::moneypunct<char,false>::_M_initialize_moneypunct
// address: 0x478b10
// body: available
// range: 0x478b10-0x478c28 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::moneypunct<char, false>::_M_initialize_moneypunct(int*, char const*) */

undefined4 __cdecl std::moneypunct<char,false>::_M_initialize_moneypunct(int *param_1,char *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 in_stack_fffffff4;
  
  puVar2 = (undefined4 *)param_1[2];
  if (puVar2 == (undefined4 *)0x0) {
    in_stack_fffffff4 = 0x44;
    puVar2 = operator_new(0x44);
    *(undefined1 *)((int)puVar2 + 0x11) = 0;
    *(undefined1 *)((int)puVar2 + 0x12) = 0;
    puVar2[0xc] = 0;
    puVar2[0xd] = 0;
    puVar2[1] = 0;
    *puVar2 = &PTR____moneypunct_cache_004c6608;
    puVar2[2] = 0;
    puVar2[3] = 0;
    *(undefined1 *)(puVar2 + 4) = 0;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2[7] = 0;
    puVar2[8] = 0;
    puVar2[9] = 0;
    puVar2[10] = 0;
    puVar2[0xb] = 0;
    *(undefined1 *)((int)puVar2 + 0x43) = 0;
    param_1[2] = (int)puVar2;
  }
  *(undefined1 *)((int)puVar2 + 0x11) = 0x2e;
  uVar3 = 0;
  *(undefined1 *)(param_1[2] + 0x12) = 0x2c;
  iVar1 = param_1[2];
  *(undefined **)(iVar1 + 8) = &::_rdata;
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined **)(iVar1 + 0x14) = &::_rdata;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined **)(iVar1 + 0x1c) = &::_rdata;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  *(undefined **)(iVar1 + 0x24) = &::_rdata;
  *(undefined4 *)(iVar1 + 0x28) = 0;
  *(undefined4 *)(iVar1 + 0x2c) = 0;
  *(undefined4 *)(iVar1 + 0x30) = 0x4000302;
  *(undefined4 *)(param_1[2] + 0x34) = 0x4000302;
  do {
    *(undefined *)(uVar3 + 0x38 + param_1[2]) = money_base::_S_atoms[uVar3];
    uVar3 = uVar3 + 1;
  } while (uVar3 < 0xb);
  return in_stack_fffffff4;
}

