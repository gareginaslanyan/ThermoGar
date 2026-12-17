// rea decompile_all
// name: std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_via_format
// address: 0x48c39c
// body: available
// range: 0x48c39c-0x48c427 inclusive
// range: 0x48c42c-0x48d229 inclusive
// range: 0x48d22c-0x48d2a8 inclusive
// range: 0x48d2ac-0x48d3a9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::time_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::_M_extract_via_format(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, tm*,
   char const*) const */

ulonglong __cdecl
std::time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_via_format
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          id *param_7,int *param_8,int param_9)

{
  byte bVar1;
  char cVar2;
  ulonglong uVar3;
  int iVar4;
  id *piVar5;
  ctype cVar6;
  ctype cVar7;
  uint uVar8;
  ctype *this;
  uint uVar9;
  uint uVar10;
  ulonglong *puVar11;
  int *piVar12;
  ctype *pcVar13;
  ctype *extraout_ECX;
  ctype *extraout_ECX_00;
  ctype *pcVar14;
  undefined4 *puVar15;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_01;
  ctype *extraout_ECX_02;
  int iVar16;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  locale *plVar17;
  bool bVar18;
  undefined1 uVar19;
  ulonglong uVar20;
  char *pcVar21;
  char *pcVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined1 *puVar26;
  int local_214;
  uint local_208;
  int local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  int local_1d8;
  undefined1 *local_1d4;
  undefined4 local_1d0;
  ctype local_1cc [256];
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_2c [28];
  
  piVar5 = param_7;
  iVar4 = param_6;
  plVar17 = (locale *)(param_6 + 0x6c);
  uVar8 = locale::id::_M_id(param_7);
  iVar16 = *(int *)(*(int *)(iVar4 + 0x6c) + 4);
  if ((*(uint *)(*(int *)(iVar4 + 0x6c) + 8) <= uVar8) ||
     (local_214 = *(int *)(iVar16 + uVar8 * 4), local_214 == 0)) {
    __throw_bad_cast();
    local_214 = *(int *)(iVar16 + uVar8 * 4);
  }
  this = use_facet<std::ctype<char>>(plVar17);
  uVar8 = strlen(param_9);
  uVar20 = CONCAT44(param_3,param_2);
  local_208 = 0;
  do {
    param_3 = (uint)(uVar20 >> 0x20);
    param_2 = (int *)uVar20;
    uVar9 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar9 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
        _param_2 = uVar20;
        uVar20 = _param_2;
      }
      if (uVar9 == 0xffffffff) {
        uVar20 = uVar20 & 0xffffffff00000000;
      }
    }
    uVar10 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar10 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar10 = (uint)*(byte *)param_4[2];
      }
      else {
        _param_2 = uVar20;
        uVar10 = (**(code **)(*param_4 + 0x24))(param_4);
        uVar20 = _param_2;
      }
      if (uVar10 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    if (uVar9 == 0xffffffff) {
      if (uVar10 == 0xffffffff) {
        return uVar20;
      }
    }
    else if (uVar10 != 0xffffffff) {
      return uVar20;
    }
    if (uVar8 <= local_208) {
      return uVar20;
    }
    if (*(int *)piVar5 != 0) {
      return uVar20;
    }
    bVar1 = *(byte *)(param_9 + local_208);
    _param_2 = uVar20;
    if (this[bVar1 + 0x11d] == (ctype)0x0) {
      cVar6 = (ctype)(**(code **)(*(int *)this + 0x20))(this,(int)(char)bVar1,0);
      if (cVar6 != (ctype)0x0) {
        this[bVar1 + 0x11d] = cVar6;
      }
      uVar20 = _param_2;
      if (cVar6 == (ctype)0x25) goto LAB_0048c5ec;
LAB_0048c490:
      param_3 = (uint)(uVar20 >> 0x20);
      param_2 = (int *)uVar20;
      cVar2 = *(char *)(param_9 + local_208);
      uVar9 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar9 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
          _param_2 = uVar20;
          uVar20 = _param_2;
        }
        if (uVar9 == 0xffffffff) {
          uVar20 = uVar20 & 0xffffffff00000000;
        }
      }
      if (cVar2 == (char)uVar9) {
        _param_2 = uVar20;
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)&param_2);
        uVar20 = _param_2;
      }
      else {
        *(uint *)piVar5 = *(uint *)piVar5 | 4;
      }
      goto LAB_0048c4e0;
    }
    if (this[bVar1 + 0x11d] != (ctype)0x25) goto LAB_0048c490;
LAB_0048c5ec:
    bVar1 = *(byte *)(local_208 + 1 + param_9);
    pcVar13 = (ctype *)(uint)bVar1;
    cVar6 = (pcVar13 + 0x11d)[(int)this];
    pcVar14 = pcVar13;
    if (cVar6 == (ctype)0x0) {
      cVar6 = (ctype)(**(code **)(*(int *)this + 0x20))(this,(int)(char)bVar1,0);
      pcVar14 = extraout_ECX_00;
      if (cVar6 != (ctype)0x0) {
        (pcVar13 + 0x11d)[(int)this] = cVar6;
        pcVar14 = this;
      }
    }
    uVar24 = CONCAT31((int3)((uint)pcVar14 >> 8),cVar6);
    local_1d8 = 0;
    uVar9 = local_208 + 1;
    uVar20 = _param_2;
    if (cVar6 == (ctype)0x45 || cVar6 == (ctype)0x4f) {
      bVar1 = *(byte *)(local_208 + 2 + param_9);
      pcVar13 = (ctype *)(uint)bVar1;
      cVar6 = (pcVar13 + 0x11d)[(int)this];
      pcVar14 = pcVar13;
      if (cVar6 == (ctype)0x0) {
        cVar6 = (ctype)(**(code **)(*(int *)this + 0x20))(this,(int)(char)bVar1,0);
        pcVar14 = extraout_ECX;
        if (cVar6 != (ctype)0x0) {
          (pcVar13 + 0x11d)[(int)this] = cVar6;
          pcVar14 = this;
        }
        uVar20 = _param_2;
      }
      uVar24 = CONCAT31((int3)((uint)pcVar14 >> 8),cVar6);
      uVar9 = local_208 + 2;
    }
    local_208 = uVar9;
    param_3 = (uint)(uVar20 >> 0x20);
    param_2 = (int *)uVar20;
    _param_2 = uVar20;
    switch((char)uVar24) {
    case 'A':
      puVar15 = &local_6c;
      iVar16 = *(int *)(local_214 + 8);
      local_6c = *(undefined4 *)(iVar16 + 0x2c);
      local_68 = *(undefined4 *)(iVar16 + 0x30);
      local_64 = *(undefined4 *)(iVar16 + 0x34);
      local_60 = *(undefined4 *)(iVar16 + 0x38);
      local_5c = *(undefined4 *)(iVar16 + 0x3c);
      local_58 = *(undefined4 *)(iVar16 + 0x40);
      local_54 = *(undefined4 *)(iVar16 + 0x44);
      goto LAB_0048cba1;
    case 'B':
      puVar15 = &local_cc;
      iVar16 = *(int *)(local_214 + 8);
      local_cc = *(undefined4 *)(iVar16 + 100);
      local_c8 = *(undefined4 *)(iVar16 + 0x68);
      local_c4 = *(undefined4 *)(iVar16 + 0x6c);
      local_c0 = *(undefined4 *)(iVar16 + 0x70);
      local_bc = *(undefined4 *)(iVar16 + 0x74);
      local_b8 = *(undefined4 *)(iVar16 + 0x78);
      local_b4 = *(undefined4 *)(iVar16 + 0x7c);
      local_b0 = *(undefined4 *)(iVar16 + 0x80);
      local_ac = *(undefined4 *)(iVar16 + 0x84);
      local_a8 = *(undefined4 *)(iVar16 + 0x88);
      local_a4 = *(undefined4 *)(iVar16 + 0x8c);
      local_a0 = *(undefined4 *)(iVar16 + 0x90);
      goto LAB_0048c99c;
    case 'C':
    case 'y':
      uVar23 = 99;
      piVar12 = param_8 + 5;
      goto LAB_0048c72d;
    case 'D':
      pcVar21 = "%m/%d/%y";
      pcVar22 = (char *)&switchD_0048c66d::switchdataD_004c4a80;
      goto LAB_0048cce5;
    default:
      *(uint *)piVar5 = *(uint *)piVar5 | 4;
      break;
    case 'H':
      uVar23 = 0x17;
      uVar24 = 0;
      goto LAB_0048cddd;
    case 'I':
      uVar23 = 0xc;
      uVar24 = 1;
LAB_0048cddd:
      piVar12 = param_8 + 2;
LAB_0048caec:
      uVar25 = 2;
      uVar3 = uVar20;
      goto LAB_0048c756;
    case 'M':
      uVar23 = 0x3b;
      piVar12 = param_8 + 1;
LAB_0048c72d:
      uVar25 = 2;
      uVar24 = 0;
      uVar3 = uVar20;
LAB_0048c756:
      _param_2 = uVar20;
      uVar20 = _M_extract_num(param_1,uVar3,param_4,param_5,piVar12,uVar24,uVar23,uVar25,iVar4,
                              piVar5);
      goto LAB_0048c75b;
    case 'R':
      pcVar22 = "%m/%d/%y";
      pcVar21 = "%H:%M";
      goto LAB_0048cce5;
    case 'S':
      uVar23 = 0x3c;
      uVar24 = 0;
      piVar12 = param_8;
LAB_0048cd2b:
      uVar25 = 2;
      uVar3 = uVar20;
      goto LAB_0048cd4b;
    case 'T':
      pcVar22 = "%H:%M";
      pcVar21 = "%H:%M:%S";
LAB_0048cce5:
      puVar26 = local_2c;
      ctype<char>::widen((ctype<char> *)this,(char *)this,pcVar21,pcVar22);
LAB_0048cb21:
      uVar20 = _M_extract_via_format(param_1,_param_2,param_4,param_5,iVar4,piVar5,param_8,puVar26);
LAB_0048c75b:
      break;
    case 'X':
      uVar24 = *(undefined4 *)(*(int *)(local_214 + 8) + 0x10);
      local_1e8 = *(undefined4 *)(*(int *)(local_214 + 8) + 0x14);
      local_1ec = uVar24;
      goto LAB_0048c781;
    case 'Y':
      uVar20 = _M_extract_num(param_1,uVar20,param_4,param_5,&local_1d8,0,9999,4,iVar4,piVar5);
      if (*(int *)piVar5 == 0) {
        param_8[5] = local_1d8 + -0x76c;
      }
      break;
    case 'Z':
      uVar9 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar9 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
          _param_2 = uVar20;
          uVar20 = _param_2;
        }
        if (uVar9 == 0xffffffff) {
          uVar20 = uVar20 & 0xffffffff00000000;
        }
      }
      if ((*(byte *)(*(int *)(this + 0x18) + (uVar9 & 0xff) * 2) & 1) != 0) {
        _param_2 = uVar20;
        uVar20 = _M_extract_name(param_1,uVar20,param_4,param_5,&local_1f0,
                                 &__timepunct_cache<char>::_S_timezones,0xe,iVar4,piVar5);
        uVar10 = (uint)(uVar20 >> 0x20);
        piVar12 = (int *)uVar20;
        uVar9 = 0xffffffff;
        if ((piVar12 != (int *)0x0) && (uVar9 = uVar10, uVar10 == 0xffffffff)) {
          if ((byte *)piVar12[2] < (byte *)piVar12[3]) {
            uVar9 = (uint)*(byte *)piVar12[2];
          }
          else {
            _param_2 = uVar20;
            uVar9 = (**(code **)(*piVar12 + 0x24))(piVar12);
            uVar20 = _param_2;
          }
          if (uVar9 == 0xffffffff) {
            uVar20 = uVar20 & 0xffffffff00000000;
          }
        }
        uVar10 = 0xffffffff;
        if ((param_4 != (int *)0x0) && (uVar10 = param_5, param_5 == 0xffffffff)) {
          if ((byte *)param_4[2] < (byte *)param_4[3]) {
            uVar10 = (uint)*(byte *)param_4[2];
          }
          else {
            _param_2 = uVar20;
            uVar10 = (**(code **)(*param_4 + 0x24))(param_4);
            uVar20 = _param_2;
          }
          if (uVar10 == 0xffffffff) {
            param_4 = (int *)0x0;
          }
        }
        param_3 = (uint)(uVar20 >> 0x20);
        param_2 = (int *)uVar20;
        bVar18 = false;
        if (uVar9 == 0xffffffff) {
          if (uVar10 == 0xffffffff) goto LAB_0048d338;
        }
        else if (uVar10 != 0xffffffff) {
LAB_0048d338:
          bVar18 = true;
        }
        if (((!bVar18) && (*(int *)piVar5 == 0)) && (local_1f0 == 0)) {
          uVar9 = 0xffffffff;
          if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
            if ((byte *)param_2[2] < (byte *)param_2[3]) {
              uVar9 = (uint)*(byte *)param_2[2];
            }
            else {
              uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
              _param_2 = uVar20;
              uVar20 = _param_2;
            }
            if (uVar9 == 0xffffffff) {
              uVar20 = uVar20 & 0xffffffff00000000;
            }
          }
          uVar10 = 0;
          if (this[0x1c] == (ctype)0x0) {
            do {
              local_1cc[uVar10] = SUB41(uVar10,0);
              uVar10 = uVar10 + 1;
            } while (uVar10 < 0x100);
            pcVar13 = this + 0x1d;
            uVar19 = pcVar13 == (ctype *)0x0;
            _param_2 = uVar20;
            (**(code **)(*(int *)this + 0x1c))(this,local_1cc,&local_cc,pcVar13);
            iVar16 = 0x100;
            this[0x1c] = (ctype)0x1;
            pcVar14 = local_1cc;
            do {
              if (iVar16 == 0) break;
              iVar16 = iVar16 + -1;
              uVar19 = *pcVar14 == *pcVar13;
              pcVar14 = pcVar14 + 1;
              pcVar13 = pcVar13 + 1;
            } while ((bool)uVar19);
            if (!(bool)uVar19) {
              this[0x1c] = (ctype)0x2;
            }
            cVar6 = (ctype)(**(code **)(*(int *)this + 0x18))(this,0x2d);
            uVar20 = _param_2;
          }
          else {
            cVar6 = this[0x4a];
          }
          param_3 = (uint)(uVar20 >> 0x20);
          param_2 = (int *)uVar20;
          if (SUB41(uVar9,0) != cVar6) {
            uVar9 = 0xffffffff;
            if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
              if ((byte *)param_2[2] < (byte *)param_2[3]) {
                uVar9 = (uint)*(byte *)param_2[2];
              }
              else {
                uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
                _param_2 = uVar20;
                uVar20 = _param_2;
              }
              if (uVar9 == 0xffffffff) {
                uVar20 = uVar20 & 0xffffffff00000000;
              }
            }
            uVar10 = 0;
            if (this[0x1c] == (ctype)0x0) {
              do {
                local_1cc[uVar10] = SUB41(uVar10,0);
                uVar10 = uVar10 + 1;
              } while (uVar10 < 0x100);
              pcVar13 = this + 0x1d;
              uVar19 = pcVar13 == (ctype *)0x0;
              _param_2 = uVar20;
              (**(code **)(*(int *)this + 0x1c))(this,local_1cc,&local_cc,pcVar13);
              iVar16 = 0x100;
              this[0x1c] = (ctype)0x1;
              pcVar14 = local_1cc;
              do {
                if (iVar16 == 0) break;
                iVar16 = iVar16 + -1;
                uVar19 = *pcVar14 == *pcVar13;
                pcVar14 = pcVar14 + 1;
                pcVar13 = pcVar13 + 1;
              } while ((bool)uVar19);
              if (!(bool)uVar19) {
                this[0x1c] = (ctype)0x2;
              }
              cVar6 = (ctype)(**(code **)(*(int *)this + 0x18))(this,0x2b);
              uVar20 = _param_2;
            }
            else {
              cVar6 = this[0x48];
            }
            if (SUB41(uVar9,0) != cVar6) break;
          }
          _param_2 = uVar20;
          uVar20 = _M_extract_num(param_1,uVar20,param_4,param_5,&local_1f0,0,0x17,2,iVar4,piVar5);
          uVar23 = 0x3b;
          uVar24 = 0;
          piVar12 = &local_1f0;
          goto LAB_0048caec;
        }
        break;
      }
      goto LAB_0048cc12;
    case 'a':
      puVar15 = &local_4c;
      iVar16 = *(int *)(local_214 + 8);
      local_4c = *(undefined4 *)(iVar16 + 0x48);
      local_48 = *(undefined4 *)(iVar16 + 0x4c);
      local_44 = *(undefined4 *)(iVar16 + 0x50);
      local_40 = *(undefined4 *)(iVar16 + 0x54);
      local_3c = *(undefined4 *)(iVar16 + 0x58);
      local_38 = *(undefined4 *)(iVar16 + 0x5c);
      local_34 = *(undefined4 *)(iVar16 + 0x60);
LAB_0048cba1:
      uVar24 = 7;
      piVar12 = param_8 + 6;
LAB_0048c9c3:
      uVar20 = _M_extract_name(param_1,uVar20,param_4,param_5,piVar12,puVar15,uVar24,iVar4,piVar5);
      goto LAB_0048c75b;
    case 'b':
    case 'h':
      puVar15 = &local_9c;
      iVar16 = *(int *)(local_214 + 8);
      local_9c = *(undefined4 *)(iVar16 + 0x94);
      local_98 = *(undefined4 *)(iVar16 + 0x98);
      local_94 = *(undefined4 *)(iVar16 + 0x9c);
      local_90 = *(undefined4 *)(iVar16 + 0xa0);
      local_8c = *(undefined4 *)(iVar16 + 0xa4);
      local_88 = *(undefined4 *)(iVar16 + 0xa8);
      local_84 = *(undefined4 *)(iVar16 + 0xac);
      local_80 = *(undefined4 *)(iVar16 + 0xb0);
      local_7c = *(undefined4 *)(iVar16 + 0xb4);
      local_78 = *(undefined4 *)(iVar16 + 0xb8);
      local_74 = *(undefined4 *)(iVar16 + 0xbc);
      local_70 = *(undefined4 *)(iVar16 + 0xc0);
LAB_0048c99c:
      uVar24 = 0xc;
      piVar12 = param_8 + 4;
      goto LAB_0048c9c3;
    case 'c':
      puVar26 = *(undefined1 **)(*(int *)(local_214 + 8) + 0x18);
      local_1d0 = *(undefined4 *)(*(int *)(local_214 + 8) + 0x1c);
      local_1d4 = puVar26;
      goto LAB_0048cb21;
    case 'd':
      uVar23 = 0x1f;
      uVar24 = 1;
      piVar12 = param_8 + 3;
      goto LAB_0048caec;
    case 'e':
      uVar9 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar9 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
          _param_2 = uVar20;
          uVar20 = _param_2;
        }
        if (uVar9 == 0xffffffff) {
          uVar20 = uVar20 & 0xffffffff00000000;
        }
      }
      if ((*(byte *)(*(int *)(this + 0x18) + (uVar9 & 0xff) * 2) & 8) == 0) {
        uVar23 = 0x1f;
        uVar24 = 10;
        piVar12 = param_8 + 3;
        goto LAB_0048cd2b;
      }
      _param_2 = uVar20;
      puVar11 = (ulonglong *)
                istreambuf_iterator<char,std::char_traits<char>>::operator++
                          ((istreambuf_iterator<char,std::char_traits<char>> *)this);
      uVar25 = 1;
      uVar23 = 9;
      piVar12 = param_8 + 3;
      uVar24 = 1;
      uVar20 = _param_2;
      uVar3 = *puVar11;
LAB_0048cd4b:
      goto LAB_0048c756;
    case 'm':
      uVar20 = _M_extract_num(param_1,uVar20,param_4,param_5,&local_1d8,1,0xc,2,iVar4,piVar5);
      if (*(int *)piVar5 == 0) {
        param_8[4] = local_1d8 + -1;
      }
      break;
    case 'n':
      uVar9 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar9 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
          _param_2 = uVar20;
          uVar24 = extraout_ECX_04;
          uVar20 = _param_2;
        }
        if (uVar9 == 0xffffffff) {
          uVar20 = uVar20 & 0xffffffff00000000;
        }
      }
      cVar6 = this[(uVar9 & 0xff) + 0x11d];
      pcVar14 = (ctype *)CONCAT31((int3)((uint)uVar24 >> 8),(char)uVar9);
      _param_2 = uVar20;
      if (cVar6 == (ctype)0x0) {
        cVar6 = (ctype)(**(code **)(*(int *)this + 0x20))(this,(int)(char)uVar9,0);
        pcVar14 = extraout_ECX_02;
        if (cVar6 != (ctype)0x0) {
          this[(uVar9 & 0xff) + 0x11d] = cVar6;
          pcVar14 = this;
        }
      }
      bVar18 = cVar6 == (ctype)0xa;
      goto LAB_0048c86e;
    case 't':
      uVar9 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar9 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar9 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar9 = (**(code **)(*param_2 + 0x24))(param_2);
          _param_2 = uVar20;
          uVar24 = extraout_ECX_03;
          uVar20 = _param_2;
        }
        if (uVar9 == 0xffffffff) {
          uVar20 = uVar20 & 0xffffffff00000000;
        }
      }
      pcVar14 = (ctype *)CONCAT31((int3)((uint)uVar24 >> 8),(char)uVar9);
      cVar6 = this[(uVar9 & 0xff) + 0x11d];
      _param_2 = uVar20;
      if (cVar6 == (ctype)0x0) {
        cVar7 = (ctype)(**(code **)(*(int *)this + 0x20))(this,(int)(char)uVar9,0);
        cVar6 = (ctype)0x0;
        pcVar14 = (ctype *)extraout_ECX_01;
        if (cVar7 != (ctype)0x0) {
          bVar18 = cVar7 == (ctype)0x9;
          this[(uVar9 & 0xff) + 0x11d] = cVar7;
          pcVar14 = this;
          goto LAB_0048c86e;
        }
      }
      bVar18 = cVar6 == (ctype)0x9;
LAB_0048c86e:
      uVar20 = _param_2;
      if (bVar18) {
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)pcVar14);
        uVar20 = _param_2;
      }
      else {
LAB_0048cc12:
        *(uint *)piVar5 = *(uint *)piVar5 | 4;
      }
      break;
    case 'x':
      uVar24 = *(undefined4 *)(*(int *)(local_214 + 8) + 8);
      local_1e0 = *(undefined4 *)(*(int *)(local_214 + 8) + 0xc);
      local_1e4 = uVar24;
LAB_0048c781:
      uVar20 = _M_extract_via_format(param_1,uVar20,param_4,param_5,iVar4,piVar5,param_8,uVar24);
      goto LAB_0048c75b;
    }
LAB_0048c4e0:
    local_208 = local_208 + 1;
  } while( true );
}

