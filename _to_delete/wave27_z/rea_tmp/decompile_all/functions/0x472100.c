// rea decompile_all
// name: ___cxa_allocate_exception
// address: 0x472100
// body: available
// range: 0x472100-0x47218b inclusive
// range: 0x472190-0x4721d8 inclusive
// range: 0x4721e0-0x4721fa inclusive
// range: 0x472200-0x472259 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4721d4 to 0x4726c0 std::terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined * ___cxa_allocate_exception(int param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 *local_5c;
  code *local_58;
  undefined4 local_54;
  undefined *local_4c;
  undefined *local_48;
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
  local_28 = &_gcc_except_table;
  local_20 = &DAT_00472260;
  __Unwind_SjLj_Register();
  local_5c = (undefined1 *)(param_1 + 0x50);
  local_48 = (undefined *)malloc();
  if (local_48 == (undefined *)0x0) {
    if (__CRT_MT != 0) {
      local_5c = &__cxa_allocate_exception::once;
      local_58 = emergency_mutex_init;
      local_40 = 1;
      ___gthr_win32_once();
      if (__CRT_MT != 0) {
        local_5c = &_emergency_mutex;
        local_40 = 1;
        ___gthr_win32_mutex_lock();
      }
    }
    uVar2 = 0;
    uVar1 = _emergency_used;
    if ((undefined1 *)(param_1 + 0x50) < (undefined1 *)0x201) {
      do {
        if ((uVar1 & 1) == 0) {
          _emergency_used = _emergency_used | 1 << ((byte)uVar2 & 0x1f);
          local_48 = &_emergency_buffer + uVar2 * 0x200;
          break;
        }
        uVar2 = uVar2 + 1;
        uVar1 = uVar1 >> 1;
      } while (uVar2 < 0x20);
    }
    if (__CRT_MT != 0) {
      local_5c = &_emergency_mutex;
      local_40 = 1;
      ___gthr_win32_mutex_unlock();
    }
    if (local_48 == (undefined *)0x0) {
      local_40 = 1;
                    /* WARNING: Subroutine does not return */
      std::terminate();
    }
  }
  local_58 = (code *)0x0;
  local_54 = 0x50;
  local_5c = local_48;
  memset();
  local_4c = local_48 + 0x50;
  local_5c = local_44;
  __Unwind_SjLj_Unregister();
  return local_4c;
}

