// rea decompile_all
// name: std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get_weekday
// address: 0x48b51c
// body: available
// range: 0x48b51c-0x48b7f9 inclusive
// range: 0x48b7fc-0x48b817 inclusive
// range: 0x48b81c-0x48b996 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::do_get_weekday(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, tm*)
   const */

undefined8 __thiscall
std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get_weekday
          (time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>> *this,
          undefined4 param_2,int *param_3,undefined4 param_4,int *param_5,uint param_6,int param_7,
          uint *param_8,int param_9)

{
  char cVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  undefined8 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX;
  istreambuf_iterator<char,std::char_traits<char>> *this_00;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_00;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_01;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_02;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_03;
  uint uVar10;
  undefined8 uVar11;
  int local_54;
  int local_40;
  int local_3c [4];
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  uVar6 = locale::id::_M_id((id *)this);
  iVar2 = *(int *)(*(int *)(param_7 + 0x6c) + 4);
  if ((*(uint *)(*(int *)(param_7 + 0x6c) + 8) <= uVar6) ||
     (local_54 = *(int *)(iVar2 + uVar6 * 4), local_54 == 0)) {
    __throw_bad_cast();
    local_54 = *(int *)(iVar2 + uVar6 * 4);
  }
  use_facet<std::ctype<char>>((locale *)(param_7 + 0x6c));
  iVar2 = *(int *)(local_54 + 8);
  local_3c[0] = *(int *)(iVar2 + 0x48);
  local_3c[1] = *(undefined4 *)(iVar2 + 0x4c);
  local_3c[2] = *(undefined4 *)(iVar2 + 0x50);
  local_3c[3] = *(undefined4 *)(iVar2 + 0x54);
  local_2c = *(undefined4 *)(iVar2 + 0x58);
  local_28 = *(undefined4 *)(iVar2 + 0x5c);
  local_24 = *(undefined4 *)(iVar2 + 0x60);
  uVar11 = _M_extract_name(param_2,param_3,param_4,param_5,param_6,&local_40,local_3c,7,param_7,
                           param_8);
  uVar10 = (uint)((ulonglong)uVar11 >> 0x20);
  param_3 = (int *)uVar11;
  uVar6 = *param_8;
  if (uVar6 == 0) {
    uVar5 = CONCAT44(0xffffffff,param_3);
    if ((param_3 != (int *)0x0) && (uVar5 = uVar11, uVar10 == 0xffffffff)) {
      if ((byte *)param_3[2] < (byte *)param_3[3]) {
        uVar6 = (uint)*(byte *)param_3[2];
      }
      else {
        uVar6 = (**(code **)(*param_3 + 0x24))(param_3);
      }
      uVar5 = CONCAT44(uVar6,param_3);
      if (uVar6 == 0xffffffff) {
        uVar5 = 0xffffffff00000000;
      }
    }
    param_3 = (int *)uVar5;
    uVar6 = 0xffffffff;
    if ((param_5 != (int *)0x0) && (uVar6 = param_6, param_6 == 0xffffffff)) {
      if ((byte *)param_5[2] < (byte *)param_5[3]) {
        uVar6 = (uint)*(byte *)param_5[2];
      }
      else {
        uVar6 = (**(code **)(*param_5 + 0x24))(param_5);
      }
      if (uVar6 == 0xffffffff) {
        param_5 = (int *)0x0;
      }
    }
    iVar2 = local_40;
    bVar4 = false;
    if ((int)((ulonglong)uVar5 >> 0x20) == -1) {
      if (uVar6 == 0xffffffff) goto LAB_0048b7e7;
    }
    else if (uVar6 != 0xffffffff) {
LAB_0048b7e7:
      bVar4 = true;
    }
    if (bVar4) {
      uVar6 = *param_8;
    }
    else {
      uVar7 = strlen(local_3c[local_40]);
      iVar3 = *(int *)(local_54 + 8);
      local_3c[0] = *(int *)(iVar3 + 0x2c);
      local_3c[1] = *(undefined4 *)(iVar3 + 0x30);
      local_3c[2] = *(undefined4 *)(iVar3 + 0x34);
      local_3c[3] = *(undefined4 *)(iVar3 + 0x38);
      local_2c = *(undefined4 *)(iVar3 + 0x3c);
      local_28 = *(undefined4 *)(iVar3 + 0x40);
      local_24 = *(undefined4 *)(iVar3 + 0x44);
      iVar2 = local_3c[iVar2];
      cVar1 = *(char *)(iVar2 + uVar7);
      uVar6 = 0xffffffff;
      if ((param_3 != (int *)0x0) && (uVar6 = uVar10, uVar10 == 0xffffffff)) {
        if ((byte *)param_3[2] < (byte *)param_3[3]) {
          uVar6 = (uint)*(byte *)param_3[2];
        }
        else {
          uVar6 = (**(code **)(*param_3 + 0x24))(param_3);
        }
        if (uVar6 == 0xffffffff) {
          param_3 = (int *)0x0;
        }
      }
      if (cVar1 == (char)uVar6) {
        uVar6 = strlen(iVar2);
        this_00 = extraout_ECX;
        for (; uVar7 < uVar6; uVar7 = uVar7 + 1) {
          uVar8 = 0xffffffff;
          if ((param_3 != (int *)0x0) && (uVar8 = uVar10, uVar10 == 0xffffffff)) {
            if ((byte *)param_3[2] < (byte *)param_3[3]) {
              uVar8 = (uint)*(byte *)param_3[2];
            }
            else {
              uVar8 = (**(code **)(*param_3 + 0x24))(param_3);
              this_00 = extraout_ECX_01;
            }
            if (uVar8 == 0xffffffff) {
              param_3 = (int *)0x0;
            }
          }
          uVar9 = 0xffffffff;
          if ((param_5 != (int *)0x0) && (uVar9 = param_6, param_6 == 0xffffffff)) {
            if ((byte *)param_5[2] < (byte *)param_5[3]) {
              uVar9 = (uint)*(byte *)param_5[2];
            }
            else {
              uVar9 = (**(code **)(*param_5 + 0x24))(param_5);
              this_00 = extraout_ECX_02;
            }
            if (uVar9 == 0xffffffff) {
              param_5 = (int *)0x0;
            }
          }
          bVar4 = false;
          if (uVar8 == 0xffffffff) {
            if (uVar9 == 0xffffffff) goto LAB_0048b902;
          }
          else if (uVar9 != 0xffffffff) {
LAB_0048b902:
            bVar4 = true;
          }
          if (bVar4) break;
          cVar1 = *(char *)(iVar2 + uVar7);
          uVar8 = 0xffffffff;
          if ((param_3 != (int *)0x0) && (uVar8 = uVar10, uVar10 == 0xffffffff)) {
            if ((byte *)param_3[2] < (byte *)param_3[3]) {
              uVar8 = (uint)*(byte *)param_3[2];
            }
            else {
              uVar8 = (**(code **)(*param_3 + 0x24))(param_3);
              this_00 = extraout_ECX_03;
            }
            if (uVar8 == 0xffffffff) {
              param_3 = (int *)0x0;
            }
          }
          if (cVar1 != (char)uVar8) break;
          istreambuf_iterator<char,std::char_traits<char>>::operator++(this_00);
          this_00 = extraout_ECX_00;
        }
        if (uVar6 != uVar7) {
          uVar6 = *param_8 | 4;
          *param_8 = uVar6;
          goto LAB_0048b746;
        }
      }
      uVar6 = *param_8;
    }
  }
LAB_0048b746:
  if (uVar6 == 0) {
    *(int *)(param_9 + 0x18) = local_40;
  }
  uVar6 = 0xffffffff;
  if ((param_3 != (int *)0x0) && (uVar6 = uVar10, uVar10 == 0xffffffff)) {
    if ((byte *)param_3[2] < (byte *)param_3[3]) {
      uVar6 = (uint)*(byte *)param_3[2];
    }
    else {
      uVar6 = (**(code **)(*param_3 + 0x24))(param_3);
    }
    if (uVar6 == 0xffffffff) {
      param_3 = (int *)0x0;
    }
  }
  uVar7 = 0xffffffff;
  if ((param_5 != (int *)0x0) && (uVar7 = param_6, param_6 == 0xffffffff)) {
    if ((byte *)param_5[2] < (byte *)param_5[3]) {
      uVar7 = (uint)*(byte *)param_5[2];
    }
    else {
      uVar7 = (**(code **)(*param_5 + 0x24))(param_5);
    }
  }
  bVar4 = false;
  if (uVar6 == 0xffffffff) {
    if (uVar7 != 0xffffffff) goto LAB_0048b7bc;
  }
  else if (uVar7 == 0xffffffff) goto LAB_0048b7bc;
  bVar4 = true;
LAB_0048b7bc:
  if (bVar4) {
    *param_8 = *param_8 | 2;
  }
  return CONCAT44(uVar10,param_3);
}

