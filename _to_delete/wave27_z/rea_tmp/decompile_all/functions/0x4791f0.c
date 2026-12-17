// rea decompile_all
// name: std::numpunct<char>::_M_initialize_numpunct
// address: 0x4791f0
// body: available
// range: 0x4791f0-0x4792f4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::numpunct<char>::_M_initialize_numpunct(int*) */

char * __cdecl std::numpunct<char>::_M_initialize_numpunct(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  uint uVar4;
  char *pcVar5;
  
  puVar3 = (undefined4 *)param_1[2];
  if (puVar3 == (undefined4 *)0x0) {
    puVar3 = operator_new(0x68);
    *(undefined1 *)(puVar3 + 9) = 0;
    *(undefined1 *)((int)puVar3 + 0x25) = 0;
    puVar3[1] = 0;
    *puVar3 = &PTR____numpunct_cache_004c6550;
    puVar3[2] = 0;
    puVar3[3] = 0;
    *(undefined1 *)(puVar3 + 4) = 0;
    puVar3[5] = 0;
    puVar3[6] = 0;
    puVar3[7] = 0;
    puVar3[8] = 0;
    *(undefined1 *)(puVar3 + 0x19) = 0;
    param_1[2] = (int)puVar3;
  }
  *(undefined1 *)(puVar3 + 9) = 0x2e;
  uVar4 = 0;
  puVar3[2] = &::_rdata;
  puVar3[3] = 0;
  *(undefined1 *)(puVar3 + 4) = 0;
  *(undefined1 *)(param_1[2] + 0x25) = 0x2c;
  do {
    *(undefined *)(uVar4 + 0x26 + param_1[2]) = __num_base::_S_atoms_out[uVar4];
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x24);
  uVar4 = 0;
  do {
    *(undefined *)(uVar4 + 0x4a + param_1[2]) = __num_base::_S_atoms_in[uVar4];
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x1a);
  iVar1 = param_1[2];
  *(undefined **)(iVar1 + 0x14) = &DAT_004c4c31;
  uVar2 = strlen(&DAT_004c4c31);
  *(undefined4 *)(iVar1 + 0x18) = uVar2;
  *(char **)(iVar1 + 0x1c) = "false";
  pcVar5 = "false";
  uVar2 = strlen();
  *(undefined4 *)(iVar1 + 0x20) = uVar2;
  return pcVar5;
}

