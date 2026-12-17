// rea decompile_all
// name: ___cxa_free_exception
// address: 0x472290
// body: available
// range: 0x472290-0x47231b inclusive
// range: 0x472320-0x472357 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void ___cxa_free_exception(undefined *param_1)

{
  undefined1 *local_5c [5];
  uint local_48;
  undefined1 local_44 [4];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = (undefined1 *)local_5c;
  local_5c[0] = local_44;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b918c;
  local_20 = &DAT_00472358;
  __Unwind_SjLj_Register();
  if ((param_1 < &_emergency_buffer) || ((undefined *)0x1c3e54f < param_1)) {
    local_5c[0] = param_1 + -0x50;
    free();
  }
  else {
    local_48 = (uint)(param_1 + -0x1c3a550) >> 9;
    if (__CRT_MT != 0) {
      local_5c[0] = &_emergency_mutex;
      local_40 = 1;
      ___gthr_win32_mutex_lock();
    }
    _emergency_used =
         _emergency_used &
         (-2 << ((byte)local_48 & 0x1f) | 0xfffffffeU >> 0x20 - ((byte)local_48 & 0x1f));
    if (__CRT_MT != 0) {
      local_5c[0] = &_emergency_mutex;
      local_40 = 1;
      ___gthr_win32_mutex_unlock();
    }
  }
  local_5c[0] = local_44;
  __Unwind_SjLj_Unregister();
  return;
}

