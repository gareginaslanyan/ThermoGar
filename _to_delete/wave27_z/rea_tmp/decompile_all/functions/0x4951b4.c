// rea decompile_all
// name: std::istream::readsome
// address: 0x4951b4
// body: available
// range: 0x4951b4-0x4952cf inclusive
// range: 0x495304-0x495348 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::readsome(char*, int) */

undefined4 __cdecl std::istream::readsome(char *param_1,int param_2)

{
  int *piVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 auStackY_ec [128];
  istream local_45 [5];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = auStackY_ec + 0x80;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b8fc8;
  local_20 = &DAT_004952d4;
  __Unwind_SjLj_Register();
  param_1[4] = '\0';
  param_1[5] = '\0';
  param_1[6] = '\0';
  param_1[7] = '\0';
  local_40 = 0xffffffff;
  sentry::sentry((sentry *)param_1,local_45,SUB41(param_1,0));
  if (local_45[0] == (istream)0x0) goto LAB_0049528b;
  bVar2 = false;
  piVar1 = *(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78);
  iVar3 = piVar1[3] - piVar1[2];
  if (iVar3 == 0) {
    local_40 = 2;
    iVar3 = (**(code **)(*piVar1 + 0x1c))();
    if (iVar3 < 1) goto LAB_004952c4;
LAB_00495244:
    local_40 = 2;
    uVar4 = (**(code **)(**(int **)(param_1 + *(int *)(*(int *)param_1 + -0xc) + 0x78) + 0x20))();
    *(undefined4 *)(param_1 + 4) = uVar4;
  }
  else {
    if (0 < iVar3) goto LAB_00495244;
LAB_004952c4:
    if (iVar3 == -1) {
      bVar2 = true;
    }
  }
  if (bVar2) {
    local_40 = 0xffffffff;
    ios::clear();
    uVar4 = *(undefined4 *)(param_1 + 4);
    __Unwind_SjLj_Unregister();
    return uVar4;
  }
LAB_0049528b:
  uVar4 = *(undefined4 *)(param_1 + 4);
  __Unwind_SjLj_Unregister();
  return uVar4;
}

