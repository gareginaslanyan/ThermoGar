// rea decompile_all
// name: std::filebuf::seekoff
// address: 0x49fd4c
// body: available
// range: 0x49fd4c-0x49fed3 inclusive
// range: 0x49feef-0x49fefe inclusive
// range: 0x49ff0e-0x49ff8c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::seekoff(long long, std::_Ios_Seekdir, std::_Ios_Openmode) */

undefined4 *
std::filebuf::seekoff
          (undefined4 *param_1,__basic_file<char> *param_2,uint param_3,int param_4,int param_5)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  __basic_file<char> *this;
  __basic_file<char> *extraout_ECX;
  bool bVar4;
  __basic_file<char> *local_9c;
  __basic_file<char> *local_98;
  uint local_94;
  int local_90;
  int local_8c;
  undefined4 local_88;
  uint local_7c;
  int local_78;
  undefined4 local_70;
  char local_69;
  uint local_68;
  __basic_file<char> *local_64;
  __basic_file<char> local_60 [4];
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
  
  local_40 = local_1c;
  local_38 = (undefined1 *)&local_9c;
  local_48 = ___gxx_personality_sj0;
  local_64 = param_2;
  local_9c = local_60;
  local_44 = &PTR_DAT_004b8c48;
  local_3c = &DAT_0049fed4;
  __Unwind_SjLj_Register();
  local_68 = 0;
  local_9c = *(__basic_file<char> **)(local_64 + 0x58);
  this = local_64;
  if (local_9c != (__basic_file<char> *)0x0) {
    local_68 = (**(code **)(*(int *)local_9c + 0x14))();
    this = extraout_ECX;
  }
  *param_1 = 0xffffffff;
  param_1[1] = 0xffffffff;
  param_1[2] = 0;
  local_68 = local_68 & (int)~local_68 >> 0x1f;
  local_5c = 1;
  local_69 = (param_3 != 0 || param_4 != 0) && (int)local_68 < 1;
  local_9c = local_64 + 0x28;
  cVar1 = __basic_file<char>::is_open(this);
  if ((cVar1 != '\0') && (local_69 == '\0')) {
    if (local_64[0x54] != (__basic_file<char>)0x0) {
      iVar2 = (uint)(*(int *)(local_64 + 8) != *(int *)(local_64 + 4)) + *(int *)(local_64 + 0x4c);
      *(int *)(local_64 + 0x4c) = iVar2;
      local_64[0x54] = (__basic_file<char>)0x0;
      *(undefined4 *)(local_64 + 4) = *(undefined4 *)(local_64 + 0x40);
      *(int *)(local_64 + 8) = iVar2;
      *(undefined4 *)(local_64 + 0xc) = *(undefined4 *)(local_64 + 0x50);
    }
    local_70 = *(undefined4 *)(local_64 + 0x34);
    local_7c = (uint)((ulonglong)param_3 * (ulonglong)local_68);
    local_78 = (int)((ulonglong)param_3 * (ulonglong)local_68 >> 0x20) + param_4 * local_68 +
               param_3 * ((int)local_68 >> 0x1f);
    if ((local_64[0x49] != (__basic_file<char>)0x0) && (param_5 == 1)) {
      local_9c = *(__basic_file<char> **)(local_64 + 0x58);
      cVar1 = (**(code **)(*(int *)local_9c + 0x18))();
      if (cVar1 == '\0') {
        local_9c = *(__basic_file<char> **)(local_64 + 0x58);
        local_90 = *(int *)(local_64 + 100);
        local_94 = *(uint *)(local_64 + 0x5c);
        local_98 = local_64 + 0x3c;
        local_8c = *(int *)(local_64 + 8) - *(int *)(local_64 + 4);
        local_5c = 0xffffffff;
        iVar2 = (**(code **)(*(int *)local_9c + 0x1c))();
        uVar3 = (iVar2 + *(int *)(local_64 + 0x5c)) - *(int *)(local_64 + 0x68);
        bVar4 = CARRY4(local_7c,uVar3);
        local_7c = local_7c + uVar3;
        local_70 = *(undefined4 *)(local_64 + 0x3c);
        local_78 = local_78 + ((int)uVar3 >> 0x1f) + (uint)bVar4;
      }
      else {
        uVar3 = *(int *)(local_64 + 8) - *(int *)(local_64 + 0xc);
        bVar4 = CARRY4(local_7c,uVar3);
        local_7c = local_7c + uVar3;
        local_78 = local_78 + ((int)uVar3 >> 0x1f) + (uint)bVar4;
      }
    }
    local_5c = 0xffffffff;
    local_9c = (__basic_file<char> *)&local_2c;
    local_8c = param_5;
    local_88 = local_70;
    local_90 = local_78;
    local_94 = local_7c;
    local_98 = local_64;
    _M_seek();
    *param_1 = local_2c;
    param_1[1] = local_28;
    param_1[2] = local_24;
  }
  local_9c = local_60;
  __Unwind_SjLj_Unregister();
  return param_1;
}

