// rea decompile_all
// name: std::filebuf::imbue
// address: 0x49f48c
// body: available
// range: 0x49f48c-0x49f692 inclusive
// range: 0x49f6bd-0x49f80b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::imbue(std::locale const&) */

void __thiscall std::filebuf::imbue(filebuf *this,locale *param_1)

{
  bool bVar1;
  locale *plVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  id *this_00;
  id *this_01;
  filebuf *extraout_ECX;
  filebuf *extraout_ECX_00;
  filebuf *this_02;
  __basic_file<char> *extraout_ECX_01;
  int *in_stack_00000008;
  locale *local_bc;
  locale *plStack_b8;
  int iStack_b4;
  int iStack_b0;
  int iStack_ac;
  int iStack_a8;
  int local_94;
  locale *local_90;
  locale *local_8c;
  __basic_file<char> *local_88;
  uint local_84;
  locale *local_80;
  char local_79;
  int *local_78;
  locale *local_74;
  locale local_70 [4];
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
  
  local_50 = local_1c;
  local_48 = (undefined1 *)&local_bc;
  local_58 = ___gxx_personality_sj0;
  local_54 = &PTR_DAT_004b8ca4;
  local_74 = param_1;
  local_bc = local_70;
  local_4c = &DAT_0049f693;
  local_78 = in_stack_00000008;
  __Unwind_SjLj_Register();
  local_79 = '\x01';
  local_80 = (locale *)0x0;
  local_bc = (locale *)&codecvt<char,char,int>::id;
  local_6c = 2;
  uVar4 = locale::id::_M_id(this_00);
  bVar1 = false;
  this_01 = *(id **)(*local_78 + 4);
  if ((uVar4 < *(uint *)(*local_78 + 8)) && (*(int *)(this_01 + uVar4 * 4) != 0)) {
    bVar1 = true;
  }
  if (bVar1) {
    local_bc = (locale *)&codecvt<char,char,int>::id;
    local_6c = 0xffffffff;
    local_84 = locale::id::_M_id(this_01);
    this_01 = *(id **)(*local_78 + 4);
    local_88 = (__basic_file<char> *)this_01;
    if ((*(uint *)(*local_78 + 8) <= local_84) || (*(int *)(this_01 + local_84 * 4) == 0)) {
      local_6c = 0xffffffff;
      __throw_bad_cast();
      this_01 = (id *)extraout_ECX_01;
    }
    local_80 = *(locale **)(local_88 + local_84 * 4);
  }
  local_bc = local_74 + 0x28;
  local_6c = 1;
  cVar3 = __basic_file<char>::is_open((__basic_file<char> *)this_01);
  if (cVar3 != '\0') {
    if ((local_74[0x49] != (locale)0x0) || (this_02 = extraout_ECX, local_74[0x4a] != (locale)0x0))
    {
      local_8c = *(locale **)(local_74 + 0x58);
      if (local_8c == (locale *)0x0) {
        local_6c = 0xffffffff;
        __throw_bad_cast();
      }
      local_bc = local_8c;
      iVar5 = (**(code **)(*(int *)local_8c + 0x14))();
      this_02 = extraout_ECX_00;
      if (iVar5 == -1) {
        local_79 = '\0';
        goto LAB_0049f65c;
      }
    }
    plVar2 = local_74;
    if (local_74[0x49] == (locale)0x0) {
      if (local_74[0x4a] != (locale)0x0) {
        local_bc = local_74;
        local_6c = 0xffffffff;
        local_79 = _M_terminate_output(this_02);
        if (local_79 == '\0') goto LAB_0049f6ce;
        *(int *)(plVar2 + 0x14) = 0;
        iVar5 = *(int *)(plVar2 + 0x40);
        *(int *)(plVar2 + 0x10) = 0;
        *(int *)(plVar2 + 0x18) = 0;
        *(int *)(plVar2 + 4) = iVar5;
        *(int *)(plVar2 + 8) = iVar5;
        *(int *)(plVar2 + 0xc) = iVar5;
      }
    }
    else {
      local_90 = *(locale **)(local_74 + 0x58);
      if (local_90 == (locale *)0x0) {
        local_6c = 0xffffffff;
        __throw_bad_cast();
      }
      local_bc = local_90;
      cVar3 = (**(code **)(*(int *)local_90 + 0x18))();
      if (cVar3 == '\0') {
        local_bc = *(locale **)(local_74 + 0x58);
        iStack_b4 = *(int *)(local_74 + 0x5c);
        iStack_b0 = *(int *)(local_74 + 100);
        plStack_b8 = local_74 + 0x3c;
        iStack_ac = *(int *)(local_74 + 8) - *(int *)(local_74 + 4);
        local_6c = 0xffffffff;
        iVar5 = (**(code **)(*(int *)local_bc + 0x1c))();
        local_94 = *(int *)(local_74 + 0x68) - (iVar5 + *(int *)(local_74 + 0x5c));
        *(int *)(local_74 + 100) = iVar5 + *(int *)(local_74 + 0x5c);
        if (local_94 != 0) {
          plStack_b8 = *(locale **)(local_74 + 100);
          local_bc = *(locale **)(local_74 + 0x5c);
          iStack_b4 = local_94;
          memmove();
        }
        *(int *)(local_74 + 0x14) = 0;
        *(int *)(local_74 + 0x10) = 0;
        *(int *)(local_74 + 100) = *(int *)(local_74 + 0x5c);
        *(int *)(local_74 + 0x68) = *(int *)(local_74 + 0x5c) + local_94;
        iVar5 = *(int *)(local_74 + 0x40);
        *(int *)(local_74 + 0x18) = 0;
        *(int *)(local_74 + 4) = iVar5;
        *(int *)(local_74 + 8) = iVar5;
        *(int *)(local_74 + 0xc) = iVar5;
        *(int *)(local_74 + 0x38) = *(int *)(local_74 + 0x34);
        *(int *)(local_74 + 0x3c) = *(int *)(local_74 + 0x34);
      }
      else if (local_80 != (locale *)0x0) {
        local_bc = local_80;
        cVar3 = (**(code **)(*(int *)local_80 + 0x18))();
        if (cVar3 == '\0') {
          local_bc = (locale *)&local_2c;
          iStack_a8 = *(int *)(local_74 + 0x30);
          plStack_b8 = local_74;
          iStack_ac = 1;
          iStack_b4 = 0;
          iStack_b0 = 0;
          local_6c = 0xffffffff;
          (**(code **)(*(int *)local_74 + 0x10))();
          local_3c = 0xffffffff;
          local_38 = 0xffffffff;
          local_34 = 0;
          local_79 = local_2c != -1 || local_28 != -1;
        }
      }
    }
  }
LAB_0049f65c:
  if (local_79 != '\0') {
    *(locale **)(local_74 + 0x58) = local_80;
    local_bc = local_70;
    __Unwind_SjLj_Unregister();
    return;
  }
LAB_0049f6ce:
  local_bc = local_70;
  *(int *)(local_74 + 0x58) = 0;
  __Unwind_SjLj_Unregister();
  return;
}

