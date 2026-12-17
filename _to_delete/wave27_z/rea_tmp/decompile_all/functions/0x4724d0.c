// rea decompile_all
// name: ___cxa_get_globals
// address: 0x4724d0
// body: available
// range: 0x4724d0-0x4725b0 inclusive
// range: 0x4725cc-0x4725d9 inclusive
// range: 0x4725e9-0x472654 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x47263b to 0x4726c0 std::terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


code * ___cxa_get_globals(void)

{
  int iVar1;
  undefined1 *local_5c;
  code *local_58;
  code *local_4c;
  code *local_48;
  undefined1 local_44 [4];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = (undefined1 *)&local_5c;
  local_5c = local_44;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b91ac;
  local_20 = &DAT_004725b1;
  __Unwind_SjLj_Register();
  if (*(int *)(___w32_sharedptr + 0x44) == 0) {
LAB_00472590:
    local_48 = (code *)(___w32_sharedptr + 0x3c);
    local_5c = local_44;
    __Unwind_SjLj_Unregister();
    return local_48;
  }
  if (*(int *)(___w32_sharedptr + 0x44) < 0) {
    local_5c = (undefined1 *)(___w32_sharedptr + 0x4c);
    iVar1 = -1;
    if (__CRT_MT != 0) {
      local_58 = get_globals_init;
      local_40 = 1;
      iVar1 = ___gthr_win32_once();
    }
    if ((iVar1 != 0) || (*(int *)(___w32_sharedptr + 0x44) < 0)) {
      *(undefined4 *)(___w32_sharedptr + 0x44) = 0;
    }
    if (*(int *)(___w32_sharedptr + 0x44) == 0) goto LAB_00472590;
  }
  local_5c = *(undefined1 **)(___w32_sharedptr + 0x48);
  local_40 = 1;
  local_4c = (code *)___gthr_win32_getspecific();
  if (local_4c != (code *)0x0) {
LAB_00472537:
    local_5c = local_44;
    local_48 = local_4c;
    __Unwind_SjLj_Unregister();
    return local_48;
  }
  local_5c = (undefined1 *)0x8;
  local_4c = (code *)malloc();
  if (local_4c != (code *)0x0) {
    local_5c = *(undefined1 **)(___w32_sharedptr + 0x48);
    local_58 = local_4c;
    iVar1 = ___gthr_win32_setspecific();
    if (iVar1 == 0) {
      *(undefined4 *)local_4c = 0;
      *(undefined4 *)(local_4c + 4) = 0;
      goto LAB_00472537;
    }
  }
  local_40 = 1;
                    /* WARNING: Subroutine does not return */
  std::terminate();
}

