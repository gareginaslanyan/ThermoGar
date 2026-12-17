// rea decompile_all
// name: std::filebuf::open
// address: 0x49f0bc
// body: available
// range: 0x49f0bc-0x49f186 inclusive
// range: 0x49f1bb-0x49f291 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::open(char const*, std::_Ios_Openmode) */

filebuf * __thiscall
std::filebuf::open(undefined4 param_1_00,filebuf *param_1,filebuf *param_3,uint param_4)

{
  int iVar1;
  char cVar2;
  __basic_file<char> *this;
  __basic_file<char> *this_00;
  filebuf *local_9c;
  filebuf *local_98;
  uint local_94;
  undefined4 local_90;
  undefined4 local_8c;
  uint local_88;
  filebuf *local_7c;
  filebuf *local_78;
  filebuf *local_74;
  filebuf local_70 [4];
  undefined4 local_6c;
  code *local_58;
  undefined **local_54;
  undefined1 *local_50;
  undefined *local_4c;
  undefined1 *local_48;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_2c;
  int local_28;
  undefined1 local_1c [12];
  
  local_48 = (undefined1 *)&local_9c;
  local_50 = local_1c;
  local_74 = param_1;
  local_9c = local_70;
  local_58 = ___gxx_personality_sj0;
  local_54 = &PTR_DAT_004b8c74;
  local_4c = &DAT_0049f18c;
  __Unwind_SjLj_Register();
  local_78 = (filebuf *)0x0;
  local_6c = 2;
  local_9c = local_74 + 0x28;
  cVar2 = __basic_file<char>::is_open(this);
  if (cVar2 == '\0') {
    local_6c = 0xffffffff;
    local_90 = 0x1b4;
    local_98 = param_3;
    local_94 = param_4;
    local_9c = local_74 + 0x28;
    local_7c = local_9c;
    __basic_file<char>::open();
    local_6c = 1;
    local_9c = local_7c;
    cVar2 = __basic_file<char>::is_open(this_00);
    if (cVar2 != '\0') {
      local_6c = 0xffffffff;
      local_9c = local_74;
      _M_allocate_internal_buffer(local_74);
      local_74[0x49] = (filebuf)0x0;
      *(uint *)(local_74 + 0x30) = param_4;
      iVar1 = *(int *)(local_74 + 0x40);
      local_74[0x4a] = (filebuf)0x0;
      *(int *)(local_74 + 0x14) = 0;
      *(int *)(local_74 + 4) = iVar1;
      *(int *)(local_74 + 8) = iVar1;
      *(int *)(local_74 + 0xc) = iVar1;
      *(int *)(local_74 + 0x10) = 0;
      *(int *)(local_74 + 0x18) = 0;
      *(int *)(local_74 + 0x38) = *(int *)(local_74 + 0x34);
      *(int *)(local_74 + 0x3c) = *(int *)(local_74 + 0x34);
      if ((param_4 & 2) != 0) {
        local_9c = (filebuf *)&local_2c;
        local_94 = 0;
        local_90 = 0;
        local_88 = param_4;
        local_8c = 2;
        local_98 = local_74;
        local_6c = 0xffffffff;
        (**(code **)(*(int *)local_74 + 0x10))();
        local_3c = 0xffffffff;
        local_38 = 0xffffffff;
        local_34 = 0;
        if (local_2c == -1 && local_28 == -1) {
          local_9c = local_74;
          close((filebuf *)0xffffffff);
          goto LAB_0049f16c;
        }
      }
      local_78 = local_74;
    }
  }
LAB_0049f16c:
  local_9c = local_70;
  __Unwind_SjLj_Unregister();
  return local_78;
}

