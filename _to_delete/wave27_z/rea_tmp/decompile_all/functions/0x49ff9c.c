// rea decompile_all
// name: std::filebuf::seekpos
// address: 0x49ff9c
// body: available
// range: 0x49ff9c-0x4a00a4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::seekpos(std::fpos<int>, std::_Ios_Openmode) */

__basic_file<char> *
std::filebuf::seekpos
          (__basic_file<char> *param_1,int param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5)

{
  char cVar1;
  int iVar2;
  undefined4 *local_8c;
  int local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  int local_64;
  undefined4 local_60;
  undefined4 local_5c;
  code *local_48;
  undefined **local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined1 local_1c [12];
  
  local_38 = (undefined1 *)&local_8c;
  local_40 = local_1c;
  local_64 = param_2;
  local_8c = &local_60;
  local_48 = ___gxx_personality_sj0;
  local_44 = &PTR_DAT_004b8c38;
  local_3c = &DAT_004a00ac;
  __Unwind_SjLj_Register();
  *(undefined4 *)param_1 = 0xffffffff;
  local_8c = (undefined4 *)(local_64 + 0x28);
  *(undefined4 *)(param_1 + 4) = 0xffffffff;
  *(undefined4 *)(param_1 + 8) = 0;
  local_5c = 1;
  cVar1 = __basic_file<char>::is_open(param_1);
  if (cVar1 != '\0') {
    if (*(char *)(local_64 + 0x54) != '\0') {
      *(undefined1 *)(local_64 + 0x54) = 0;
      *(undefined4 *)(local_64 + 0xc) = *(undefined4 *)(local_64 + 0x50);
      iVar2 = (uint)(*(int *)(local_64 + 8) != *(int *)(local_64 + 4)) + *(int *)(local_64 + 0x4c);
      *(int *)(local_64 + 0x4c) = iVar2;
      *(int *)(local_64 + 8) = iVar2;
      *(undefined4 *)(local_64 + 4) = *(undefined4 *)(local_64 + 0x40);
    }
    local_5c = 0xffffffff;
    local_8c = &local_2c;
    local_78 = param_5;
    local_7c = 0;
    local_80 = param_4;
    local_84 = param_3;
    local_88 = local_64;
    _M_seek();
    *(undefined4 *)param_1 = local_2c;
    *(undefined4 *)(param_1 + 4) = local_28;
    *(undefined4 *)(param_1 + 8) = local_24;
  }
  local_8c = &local_60;
  __Unwind_SjLj_Unregister();
  return param_1;
}

