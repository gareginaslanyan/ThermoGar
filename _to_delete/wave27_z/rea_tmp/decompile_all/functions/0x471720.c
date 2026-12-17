// rea decompile_all
// name: __cxxabiv1::__vmi_class_type_info::__do_dyncast
// address: 0x471720
// body: available
// range: 0x471720-0x4718bd inclusive
// range: 0x4718c0-0x47191e inclusive
// range: 0x471920-0x471a1c inclusive
// range: 0x471a20-0x471a82 inclusive
// range: 0x471a90-0x471abe inclusive
// range: 0x471ac0-0x471c0a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __cxxabiv1::__vmi_class_type_info::__do_dyncast(int, __cxxabiv1::__class_type_info::__sub_kind,
   __cxxabiv1::__class_type_info const*, void const*, __cxxabiv1::__class_type_info const*, void
   const*, __cxxabiv1::__class_type_info::__dyncast_result&) const */

byte __thiscall
__cxxabiv1::__vmi_class_type_info::__do_dyncast
          (undefined4 param_1_00,type_info *param_1,int param_3,uint param_4,int *param_5,
          type_info *param_6,undefined4 param_7,type_info *param_8,int *param_9)

{
  uint uVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  type_info *local_60;
  uint local_5c;
  uint local_58;
  uint local_54;
  int local_4c;
  byte local_45;
  int local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  
  uVar5 = param_9[4];
  if ((uVar5 & 0x10) != 0) {
    uVar5 = *(uint *)(param_1 + 8);
    param_9[4] = uVar5;
  }
  if ((param_6 == param_8) && (cVar2 = std::type_info::operator==(param_8,param_1), cVar2 != '\0'))
  {
    param_9[2] = param_4;
  }
  else {
    cVar2 = std::type_info::operator==(param_1,param_1);
    if (cVar2 == '\0') {
      local_45 = 0;
      local_4c = *(int *)(param_1 + 0xc) + -1;
      local_60 = param_1 + local_4c * 8 + 0x10;
      if (*(int *)(param_1 + 0xc) == 0) {
        return 0;
      }
      do {
        local_3c = 0;
        local_38 = 0;
        uVar1 = *(uint *)(local_60 + 4);
        local_34 = 0;
        local_30 = 0;
        iVar4 = (int)uVar1 >> 8;
        uVar6 = param_4;
        if ((uVar1 & 1) != 0) {
          uVar6 = param_4 | 1;
        }
        if ((uVar1 & 1) != 0) {
          iVar4 = *(int *)(iVar4 + *(int *)param_6);
        }
        if ((uVar1 & 2) == 0) {
          if ((param_3 != -2) || ((uVar5 & 3) != 0)) {
            uVar6 = uVar6 & 0xfffffffd;
            goto LAB_004717eb;
          }
        }
        else {
LAB_004717eb:
          local_2c = uVar5;
          bVar3 = (**(code **)(**(int **)local_60 + 0x1c))
                            (*(undefined4 *)local_60,param_3,uVar6,param_5,param_6 + iVar4,param_7,
                             param_8,&local_3c);
          uVar5 = local_30;
          local_5c = local_34 | param_9[2];
          param_9[2] = local_5c;
          if (local_30 == 6 || local_30 == 2) {
            param_9[3] = local_30;
            *param_9 = local_3c;
            param_9[1] = local_38;
            return bVar3;
          }
          if (local_45 == 0) {
            iVar4 = *param_9;
            if (iVar4 != 0) goto LAB_00471920;
            param_9[1] = local_38;
            *param_9 = local_3c;
            local_45 = bVar3;
            if (((local_3c != 0) && (local_5c != 0)) && (((byte)param_1[8] & 1) == 0)) {
              return bVar3;
            }
          }
          else {
            iVar4 = *param_9;
            if (iVar4 != 0) {
LAB_00471920:
              if (iVar4 == local_3c) {
                param_9[1] = param_9[1] | local_38;
                goto LAB_004718a0;
              }
            }
            if (((local_3c != 0 && iVar4 != 0) || ((iVar4 != 0 && ((bVar3 & 1) != 0)))) ||
               ((local_3c != 0 && ((local_45 & 1) != 0)))) {
              local_54 = local_30;
              local_58 = param_9[3];
              if (((int)local_5c < 4) ||
                 (((local_5c & 1) != 0 && ((*(byte *)(param_9 + 4) & 2) != 0)))) {
                if ((int)local_58 < 1) {
                  if (((int)local_30 < 4) ||
                     (((local_30 & 1) != 0 && (((byte)param_1[8] & 2) != 0)))) {
                    if (param_3 < 0) {
                      local_58 = 1;
                      if (param_3 != -2) {
                        local_58 = (**(code **)(*param_5 + 0x20))
                                             (param_5,param_3,iVar4,param_7,param_8);
                      }
                    }
                    else {
                      local_58 = (uint)((type_info *)(iVar4 + param_3) == param_8) * 5 + 1;
                    }
                  }
                  else {
                    local_58 = 1;
                  }
                }
                if (0 < (int)uVar5) goto LAB_004719b0;
                if ((3 < (int)local_58) && (((local_58 & 1) == 0 || (((byte)param_1[8] & 2) == 0))))
                goto LAB_0047199c;
                if (param_3 < 0) {
                  local_54 = 1;
                  if (param_3 != -2) {
                    local_54 = (**(code **)(*param_5 + 0x20))
                                         (param_5,param_3,local_3c,param_7,param_8);
                  }
                }
                else {
                  local_54 = (uint)((type_info *)(local_3c + param_3) == param_8) * 5 + 1;
                }
                uVar5 = local_54 ^ local_58;
              }
              else {
                if (local_58 == 0) {
                  local_58 = 1;
                }
                if (local_30 == 0) {
LAB_0047199c:
                  local_54 = 1;
                }
LAB_004719b0:
                uVar5 = local_54 ^ local_58;
              }
              if ((int)uVar5 < 4) {
                if (3 < (int)(local_54 & local_58)) {
                  *param_9 = 0;
                  param_9[3] = 2;
                  return 1;
                }
                local_45 = 1;
                local_5c = param_9[2];
                *param_9 = 0;
                param_9[3] = 1;
              }
              else {
                if (3 < (int)local_54) {
                  local_45 = 0;
                  *param_9 = local_3c;
                  param_9[1] = local_38;
                  local_58 = local_54;
                }
                param_9[3] = local_58;
                if ((local_58 & 2) != 0) {
                  return 0;
                }
                if ((local_58 & 1) == 0) {
                  return 0;
                }
                local_5c = param_9[2];
              }
            }
          }
LAB_004718a0:
          if (local_5c == 4) {
            return local_45;
          }
        }
        if (local_4c == 0) {
          return local_45;
        }
        local_4c = local_4c + -1;
        local_60 = local_60 + -8;
        uVar5 = param_9[4];
      } while( true );
    }
    param_9[1] = param_4;
    *param_9 = (int)param_6;
    if (param_3 < 0) {
      if (param_3 == -2) {
        param_9[3] = 1;
      }
    }
    else {
      param_9[3] = (uint)(param_6 + param_3 == param_8) * 5 + 1;
    }
  }
  return 0;
}

