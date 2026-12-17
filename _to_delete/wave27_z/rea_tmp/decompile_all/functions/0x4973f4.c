// rea decompile_all
// name: std::ostream::seekp
// address: 0x4973f4
// body: available
// range: 0x4973f4-0x49755d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostream::seekp(std::fpos<int>) */

int * __cdecl
std::ostream::seekp(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *local_ac;
  int *local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_94;
  uint local_88;
  int *local_84;
  int local_80 [6];
  code *local_68;
  undefined **local_64;
  undefined1 *local_60;
  undefined *local_5c;
  undefined1 *local_58;
  int local_4c;
  int local_48;
  undefined4 local_44;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_2c;
  int local_28;
  undefined4 local_24;
  undefined1 local_1c [12];
  
  local_58 = (undefined1 *)&local_ac;
  local_60 = local_1c;
  local_84 = param_1;
  local_ac = local_80;
  local_68 = ___gxx_personality_sj0;
  local_64 = &PTR_DAT_004b8db4;
  local_5c = &DAT_00497564;
  __Unwind_SjLj_Register();
  local_88 = 0;
  if ((*(byte *)((int)local_84 + *(int *)(*local_84 + -0xc) + 0x14) & 5) == 0) {
    local_a8 = *(int **)((int)local_84 + *(int *)(*local_84 + -0xc) + 0x78);
    local_ac = &local_4c;
    local_3c = param_2;
    local_38 = param_3;
    local_34 = param_4;
    local_94 = 0x10;
    local_a4 = param_2;
    local_a0 = param_3;
    local_9c = param_4;
    local_80[1] = 2;
    (**(code **)(*local_a8 + 0x14))();
    local_24 = local_44;
    local_28 = local_48;
    local_2c = local_4c;
    local_4c = -1;
    local_48 = -1;
    local_44 = 0;
    if (local_2c == -1 && local_28 == -1) {
      local_88 = 4;
    }
  }
  if (local_88 == 0) {
    local_ac = local_80;
    __Unwind_SjLj_Unregister();
    return local_84;
  }
  local_ac = (int *)(*(int *)(*local_84 + -0xc) + (int)local_84);
  local_a8 = (int *)(local_88 | local_ac[5]);
  local_80[1] = 0xffffffff;
  local_88 = (uint)local_a8;
  ios::clear();
  local_ac = local_80;
  __Unwind_SjLj_Unregister();
  return local_84;
}

