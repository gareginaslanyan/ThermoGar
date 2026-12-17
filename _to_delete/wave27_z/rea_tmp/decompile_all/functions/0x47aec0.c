// rea decompile_all
// name: ___w32_sharedptr_get
// address: 0x47aec0
// body: available
// range: 0x47aec0-0x47af5f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * ___w32_sharedptr_get(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  ATOM in_AX;
  ATOM AVar3;
  UINT UVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined4 *puVar7;
  uint uVar8;
  int iVar9;
  int *piVar10;
  CHAR aCStack_128 [32];
  char acStack_108 [48];
  CHAR aCStack_d8 [32];
  char acStack_b8 [60];
  undefined4 uStack_7c;
  CHAR local_5c [84];
  
  piVar10 = (int *)0x0;
  UVar4 = _GetAtomNameA_12(in_AX,local_5c,0x42);
  iVar9 = 0x1f;
  uVar8 = 1;
  if (UVar4 != 0) {
    do {
      while (local_5c[iVar9] != 'A') {
        uVar8 = uVar8 * 2;
        iVar9 = iVar9 + -1;
        if (iVar9 < 0) goto LAB_0047af0a;
      }
      piVar10 = (int *)((uint)piVar10 | uVar8);
      uVar8 = uVar8 * 2;
      iVar9 = iVar9 + -1;
    } while (-1 < iVar9);
LAB_0047af0a:
    if (*piVar10 == 0x54) {
      return piVar10;
    }
    __assert();
  }
  piVar10 = (int *)__assert();
  uStack_7c = 0xf1;
  if (___w32_sharedptr != (undefined4 *)0x0) {
    return piVar10;
  }
  builtin_memcpy(aCStack_d8,"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",0x20);
  builtin_strncpy(acStack_b8,"-LIBGCCW32-EH-3-SJLJ-GTHR-MINGW32",0x22);
  AVar3 = _FindAtomA_4(aCStack_d8);
  if (AVar3 == 0) {
    puVar5 = (undefined4 *)malloc(0x54);
    if (puVar5 == (undefined4 *)0x0) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    memset(puVar5,0,0x54);
    puVar5[1] = abort;
    uVar8 = 1;
    puVar5[2] = &___w32_sharedptr_default_unexpected;
    uVar1 = dw2_object_mutex_0;
    *puVar5 = 0x54;
    uVar2 = DAT_01c3ec04;
    puVar5[10] = 0;
    puVar5[5] = uVar1;
    uVar1 = dw2_once_1;
    puVar5[6] = uVar2;
    uVar2 = DAT_004bd3f4;
    puVar5[7] = uVar1;
    uVar1 = sjl_fc_key_2;
    puVar5[0xb] = 0xffffffff;
    puVar5[8] = uVar2;
    puVar5[0xc] = uVar1;
    uVar1 = DAT_004bd3fc;
    puVar5[0xd] = sjl_once_3;
    uVar2 = eh_globals_static_4;
    puVar5[0xe] = uVar1;
    uVar1 = DAT_01c3ec24;
    puVar5[0xf] = uVar2;
    uVar2 = eh_globals_key_5;
    puVar5[0x11] = 0xffffffff;
    puVar5[0x10] = uVar1;
    puVar5[0x12] = uVar2;
    uVar1 = eh_globals_once_6;
    puVar5[0x14] = DAT_004bd404;
    iVar9 = 0x1f;
    puVar5[0x13] = uVar1;
    do {
      uVar6 = (uint)puVar5 & uVar8;
      uVar8 = uVar8 * 2;
      aCStack_128[iVar9] = (-(uVar6 == 0) & 0x20U) + 0x41;
      iVar9 = iVar9 + -1;
    } while (-1 < iVar9);
    builtin_strncpy(acStack_108,"-LIBGCCW32-EH-3-SJLJ-GTHR-MINGW32",0x22);
    AVar3 = _AddAtomA_4(aCStack_128);
    if ((AVar3 == 0) || (puVar7 = (undefined4 *)___w32_sharedptr_get(), puVar7 != puVar5)) {
      AVar3 = 0;
    }
    if (AVar3 != 0) goto LAB_0047b191;
    free(puVar5);
    _FindAtomA_4(aCStack_d8);
  }
  puVar5 = (undefined4 *)___w32_sharedptr_get();
LAB_0047b191:
  ___w32_sharedptr = puVar5;
  ___w32_sharedptr_terminate = puVar5 + 1;
  ___w32_sharedptr_unexpected = puVar5 + 2;
  return puVar5 + 2;
}

