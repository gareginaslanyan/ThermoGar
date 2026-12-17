// rea decompile_all
// name: std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_name
// address: 0x48b99c
// body: available
// range: 0x48b99c-0x48bb07 inclusive
// range: 0x48bb0c-0x48be82 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::_M_extract_name(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, int&, char const**, unsigned int,
   std::ios_base&, std::_Ios_Iostate&) const */

undefined8 __cdecl
std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_name
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,uint *param_6,
          int param_7,uint param_8,int param_9,uint *param_10)

{
  bool bVar1;
  char cVar2;
  locale *_Size;
  uint uVar3;
  uint uVar4;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_00;
  istreambuf_iterator<char,std::char_traits<char>> *this;
  int iVar5;
  uint *puVar6;
  uint local_30 [4];
  ctype *local_20;
  uint *local_1c;
  uint local_18;
  uint local_14;
  
  local_1c = param_10;
  _Size = (locale *)(param_9 + 0x6c);
  local_20 = use_facet<std::ctype<char>>(_Size);
  __alloca((size_t)_Size);
  local_30[3] = 0;
  local_30[2] = 0;
  uVar3 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar3 = (uint)*(byte *)param_2[2];
    }
    else {
      uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
    }
    if (uVar3 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  uVar4 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar4 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar4 = (uint)*(byte *)param_4[2];
    }
    else {
      uVar4 = (**(code **)(*param_4 + 0x24))(param_4);
    }
    if (uVar4 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  bVar1 = false;
  if (uVar3 == 0xffffffff) {
    if (uVar4 == 0xffffffff) goto LAB_0048bc88;
  }
  else if (uVar4 != 0xffffffff) {
LAB_0048bc88:
    bVar1 = true;
  }
  if (!bVar1) {
    uVar3 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar3 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
      }
      if (uVar3 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    uVar4 = 0;
    if (param_8 != 0) {
      do {
        while ((iVar5 = (int)**(char **)(param_7 + uVar4 * 4), (char)uVar3 == iVar5 ||
               (cVar2 = (**(code **)(*(int *)local_20 + 8))(local_20,iVar5),
               (int)(char)uVar3 == (int)cVar2))) {
          local_30[local_30[3]] = uVar4;
          uVar4 = uVar4 + 1;
          local_30[3] = local_30[3] + 1;
          if (param_8 <= uVar4) goto joined_r0x0048bae0;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < param_8);
joined_r0x0048bae0:
      if (1 < local_30[3]) {
        uVar3 = strlen(*(undefined4 *)(param_7 + local_30[0] * 4));
        local_14 = uVar3;
        this = extraout_ECX;
        for (uVar4 = 1; local_14 = uVar3, uVar4 < local_30[3]; uVar4 = uVar4 + 1) {
          local_18 = strlen(*(undefined4 *)(param_7 + local_30[uVar4] * 4));
          puVar6 = &local_18;
          if (uVar3 <= local_18) {
            puVar6 = &local_14;
          }
          uVar3 = *puVar6;
          local_14 = uVar3;
          this = extraout_ECX_00;
        }
        istreambuf_iterator<char,std::char_traits<char>>::operator++(this);
        local_30[2] = local_30[2] + 1;
        if (local_14 <= local_30[2]) goto LAB_0048bc62;
        uVar3 = 0xffffffff;
        if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
          if ((byte *)param_2[2] < (byte *)param_2[3]) {
            uVar3 = (uint)*(byte *)param_2[2];
          }
          else {
            uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
          }
          if (uVar3 == 0xffffffff) {
            param_2 = (int *)0x0;
          }
        }
        uVar4 = 0xffffffff;
        if ((param_4 != (int *)0x0) && (uVar4 = param_5, param_5 == 0xffffffff)) {
          if ((byte *)param_4[2] < (byte *)param_4[3]) {
            uVar4 = (uint)*(byte *)param_4[2];
          }
          else {
            uVar4 = (**(code **)(*param_4 + 0x24))(param_4);
          }
          if (uVar4 == 0xffffffff) {
            param_4 = (int *)0x0;
          }
        }
        bVar1 = false;
        if (uVar3 == 0xffffffff) {
          if (uVar4 == 0xffffffff) goto LAB_0048bcdc;
        }
        else if (uVar4 != 0xffffffff) {
LAB_0048bcdc:
          bVar1 = true;
        }
        if (bVar1) goto LAB_0048bc62;
        for (uVar3 = 0; uVar3 < local_30[3]; uVar3 = uVar3 + 1) {
          while( true ) {
            cVar2 = *(char *)(*(int *)(param_7 + local_30[uVar3] * 4) + local_30[2]);
            uVar4 = 0xffffffff;
            if ((param_2 != (int *)0x0) && (uVar4 = param_3, param_3 == 0xffffffff)) {
              if ((byte *)param_2[2] < (byte *)param_2[3]) {
                uVar4 = (uint)*(byte *)param_2[2];
              }
              else {
                uVar4 = (**(code **)(*param_2 + 0x24))(param_2);
              }
              if (uVar4 == 0xffffffff) {
                param_2 = (int *)0x0;
              }
            }
            if (cVar2 == (char)uVar4) break;
            uVar4 = local_30[3] - 1;
            local_30[3] = uVar4;
            local_30[uVar3] = local_30[uVar4];
            if (uVar4 <= uVar3) goto joined_r0x0048bae0;
          }
        }
        goto joined_r0x0048bae0;
      }
LAB_0048bc62:
      if (local_30[3] == 1) {
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)&param_2);
        local_30[2] = local_30[2] + 1;
        iVar5 = *(int *)(param_7 + local_30[0] * 4);
        local_30[1] = strlen(iVar5);
        for (; local_30[2] < local_30[1]; local_30[2] = local_30[2] + 1) {
          uVar3 = 0xffffffff;
          if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
            if ((byte *)param_2[2] < (byte *)param_2[3]) {
              uVar3 = (uint)*(byte *)param_2[2];
            }
            else {
              uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
            }
            if (uVar3 == 0xffffffff) {
              param_2 = (int *)0x0;
            }
          }
          uVar4 = 0xffffffff;
          if ((param_4 != (int *)0x0) && (uVar4 = param_5, param_5 == 0xffffffff)) {
            if ((byte *)param_4[2] < (byte *)param_4[3]) {
              uVar4 = (uint)*(byte *)param_4[2];
            }
            else {
              uVar4 = (**(code **)(*param_4 + 0x24))(param_4);
            }
            if (uVar4 == 0xffffffff) {
              param_4 = (int *)0x0;
            }
          }
          bVar1 = false;
          if (uVar3 == 0xffffffff) {
            if (uVar4 == 0xffffffff) goto LAB_0048bdec;
          }
          else if (uVar4 != 0xffffffff) {
LAB_0048bdec:
            bVar1 = true;
          }
          if (bVar1) break;
          cVar2 = *(char *)(iVar5 + local_30[2]);
          uVar3 = 0xffffffff;
          if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
            if ((byte *)param_2[2] < (byte *)param_2[3]) {
              uVar3 = (uint)*(byte *)param_2[2];
            }
            else {
              uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
            }
            if (uVar3 == 0xffffffff) {
              param_2 = (int *)0x0;
            }
          }
          if (cVar2 != (char)uVar3) break;
          istreambuf_iterator<char,std::char_traits<char>>::operator++
                    ((istreambuf_iterator<char,std::char_traits<char>> *)&param_2);
        }
        if (local_30[1] == local_30[2]) {
          *param_6 = local_30[0];
          goto LAB_0048bc72;
        }
      }
    }
  }
  *local_1c = *local_1c | 4;
LAB_0048bc72:
  return CONCAT44(param_3,param_2);
}

