// rea decompile_all
// name: ___w32_sharedptr_initialize
// address: 0x47af60
// body: available
// range: 0x47af60-0x47b1c2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47b1be to 0x47c740 abort (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void ___w32_sharedptr_initialize(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  ATOM AVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  CHAR local_bc [32];
  char local_9c [48];
  CHAR local_6c [32];
  char local_4c [60];
  
  if (___w32_sharedptr != (undefined4 *)0x0) {
    return;
  }
  builtin_memcpy(local_6c,"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",0x20);
  builtin_strncpy(local_4c,"-LIBGCCW32-EH-3-SJLJ-GTHR-MINGW32",0x22);
  AVar3 = _FindAtomA_4(local_6c);
  if (AVar3 == 0) {
    puVar4 = (undefined4 *)malloc(0x54);
    if (puVar4 == (undefined4 *)0x0) {
                    /* WARNING: Subroutine does not return */
      abort();
    }
    memset(puVar4,0,0x54);
    puVar4[1] = abort;
    uVar7 = 1;
    puVar4[2] = &___w32_sharedptr_default_unexpected;
    uVar1 = dw2_object_mutex_0;
    *puVar4 = 0x54;
    uVar2 = DAT_01c3ec04;
    puVar4[10] = 0;
    puVar4[5] = uVar1;
    uVar1 = dw2_once_1;
    puVar4[6] = uVar2;
    uVar2 = DAT_004bd3f4;
    puVar4[7] = uVar1;
    uVar1 = sjl_fc_key_2;
    puVar4[0xb] = 0xffffffff;
    puVar4[8] = uVar2;
    puVar4[0xc] = uVar1;
    uVar1 = DAT_004bd3fc;
    puVar4[0xd] = sjl_once_3;
    uVar2 = eh_globals_static_4;
    puVar4[0xe] = uVar1;
    uVar1 = DAT_01c3ec24;
    puVar4[0xf] = uVar2;
    uVar2 = eh_globals_key_5;
    puVar4[0x11] = 0xffffffff;
    puVar4[0x10] = uVar1;
    puVar4[0x12] = uVar2;
    uVar1 = eh_globals_once_6;
    puVar4[0x14] = DAT_004bd404;
    iVar8 = 0x1f;
    puVar4[0x13] = uVar1;
    do {
      uVar5 = (uint)puVar4 & uVar7;
      uVar7 = uVar7 * 2;
      local_bc[iVar8] = (-(uVar5 == 0) & 0x20U) + 0x41;
      iVar8 = iVar8 + -1;
    } while (-1 < iVar8);
    builtin_strncpy(local_9c,"-LIBGCCW32-EH-3-SJLJ-GTHR-MINGW32",0x22);
    AVar3 = _AddAtomA_4(local_bc);
    if ((AVar3 == 0) || (puVar6 = (undefined4 *)___w32_sharedptr_get(), puVar6 != puVar4)) {
      AVar3 = 0;
    }
    if (AVar3 != 0) goto LAB_0047b191;
    free(puVar4);
    _FindAtomA_4(local_6c);
  }
  puVar4 = (undefined4 *)___w32_sharedptr_get();
LAB_0047b191:
  ___w32_sharedptr = puVar4;
  ___w32_sharedptr_terminate = puVar4 + 1;
  ___w32_sharedptr_unexpected = puVar4 + 2;
  return;
}

