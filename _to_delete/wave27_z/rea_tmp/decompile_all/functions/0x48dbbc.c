// rea decompile_all
// name: std::money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract<false>
// address: 0x48dbbc
// body: available
// range: 0x48dbbc-0x48de54 inclusive
// range: 0x48dede-0x48e265 inclusive
// range: 0x48e2dd-0x48eb45 inclusive
// range: 0x48eb5b-0x48f114 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0048eebd) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* std::istreambuf_iterator<char, std::char_traits<char> > std::money_get<char,
   std::istreambuf_iterator<char, std::char_traits<char> >
   >::_M_extract<false>(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&,
   std::string&) const */

undefined8 __cdecl
std::money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract<false>
          (undefined4 param_1,string *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          uint *param_7,string *param_8)

{
  byte bVar1;
  int iVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  int iVar6;
  uint *puVar7;
  char cVar8;
  ctype *this;
  int iVar9;
  locale *plVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  id *this_00;
  string *this_01;
  string *this_02;
  __moneypunct_cache<char,false> *this_03;
  string *extraout_ECX;
  string *extraout_ECX_00;
  istreambuf_iterator<char,std::char_traits<char>> *piVar14;
  string *psVar15;
  string *this_04;
  string *extraout_ECX_01;
  string *extraout_ECX_02;
  string *extraout_ECX_03;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *extraout_ECX_06;
  string *extraout_ECX_07;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *extraout_ECX_11;
  string *extraout_ECX_12;
  string *extraout_ECX_13;
  string *extraout_ECX_14;
  string *extraout_ECX_15;
  string *extraout_ECX_16;
  string *extraout_ECX_17;
  bool bVar16;
  undefined1 auStackY_1fc [128];
  string *psVar17;
  uint local_144;
  string *local_134;
  string *local_130;
  istreambuf_iterator<char,std::char_traits<char>> *local_d0;
  string *local_c8;
  string *local_bc;
  string *local_b8;
  byte local_b1;
  string *local_b0;
  undefined4 local_74;
  undefined4 local_6c;
  code *local_58;
  undefined **local_54;
  undefined1 *local_50;
  undefined *local_4c;
  undefined1 *local_48;
  char *local_3c [4];
  int local_2c [4];
  undefined1 local_1c [12];
  
  puVar7 = param_7;
  iVar6 = param_6;
  local_50 = local_1c;
  local_48 = auStackY_1fc + 0x80;
  local_58 = ___gxx_personality_sj0;
  local_54 = &PTR_DAT_004b97f4;
  local_4c = &DAT_0048de5c;
  __Unwind_SjLj_Register();
  local_6c = 0xffffffff;
  this = use_facet<std::ctype<char>>((locale *)(iVar6 + 0x6c));
  iVar9 = locale::id::_M_id(this_00);
  iVar13 = *(int *)(*(int *)(iVar6 + 0x6c) + 0xc);
  if (*(int *)(iVar13 + iVar9 * 4) == 0) {
    local_6c = 6;
    plVar10 = operator_new(0x44);
    plVar10[0x11] = (locale)0x0;
    plVar10[0x12] = (locale)0x0;
    *(undefined4 *)(plVar10 + 0x30) = 0;
    *(undefined4 *)(plVar10 + 0x34) = 0;
    *(undefined4 *)(plVar10 + 4) = 0;
    *(undefined ***)plVar10 = &PTR____moneypunct_cache_004c6608;
    *(undefined4 *)(plVar10 + 8) = 0;
    *(undefined4 *)(plVar10 + 0xc) = 0;
    plVar10[0x10] = (locale)0x0;
    *(undefined4 *)(plVar10 + 0x14) = 0;
    *(undefined4 *)(plVar10 + 0x18) = 0;
    *(undefined4 *)(plVar10 + 0x1c) = 0;
    *(undefined4 *)(plVar10 + 0x20) = 0;
    *(undefined4 *)(plVar10 + 0x24) = 0;
    *(undefined4 *)(plVar10 + 0x28) = 0;
    *(undefined4 *)(plVar10 + 0x2c) = 0;
    plVar10[0x43] = (locale)0x0;
    __moneypunct_cache<char,false>::_M_cache(this_03,plVar10);
    iVar2 = *(int *)(iVar6 + 0x6c);
    local_6c = 3;
    __gnu_cxx::__atomic_add((int *)(plVar10 + 4),1);
    *(locale **)(*(int *)(iVar2 + 0xc) + iVar9 * 4) = plVar10;
  }
  bVar4 = false;
  local_b0 = (string *)0x0;
  local_b1 = 0;
  psVar15 = *(string **)(iVar13 + iVar9 * 4);
  if ((*(int *)(psVar15 + 0x20) != 0) && (*(int *)(psVar15 + 0x28) != 0)) {
    local_b1 = 1;
  }
  local_6c = 0xffffffff;
  std::string::string(psVar15);
  if (psVar15[0x10] != (string)0x0) {
    local_6c = 2;
    std::string::reserve(this_01,(uint)local_2c);
  }
  bVar16 = true;
  local_bc = (string *)0x0;
  local_b8 = (string *)0x0;
  bVar5 = false;
  local_6c = 2;
  std::string::string((string *)local_3c);
  local_6c = 1;
  std::string::reserve(this_02,(uint)local_3c);
  local_74 = *(undefined4 *)(psVar15 + 0x34);
  local_c8 = (string *)0x0;
LAB_0048dd31:
  psVar17 = local_c8;
  switch(*(string *)((int)&local_74 + (int)local_c8)) {
  case (string)0x1:
    uVar11 = 0xffffffff;
    if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
      if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
        uVar11 = (uint)**(byte **)(param_2 + 8);
      }
      else {
        local_6c = 1;
        uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
      }
      if (uVar11 == 0xffffffff) {
        param_2 = (string *)0x0;
      }
    }
    psVar17 = (string *)&param_4;
    uVar12 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar12 = (uint)*(byte *)param_4[2];
      }
      else {
        local_6c = 1;
        uVar12 = (**(code **)(*param_4 + 0x24))();
        psVar17 = extraout_ECX_11;
      }
      if (uVar12 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar3 = false;
    if (uVar11 == 0xffffffff) {
      if (uVar12 == 0xffffffff) {
LAB_0048eb87:
        bVar3 = true;
      }
    }
    else if (uVar12 != 0xffffffff) goto LAB_0048eb87;
    if (!bVar3) {
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      psVar17 = (string *)this;
      if ((*(ushort *)(*(int *)(this + 0x18) + (uVar11 & 0xff) * 2) & 8) != 0) {
        local_6c = 1;
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)this);
        psVar17 = extraout_ECX_04;
        goto switchD_0048dd45_caseD_0;
      }
    }
    bVar16 = false;
  case (string)0x0:
switchD_0048dd45_caseD_0:
    if (local_c8 != (string *)0x3) {
      do {
        uVar11 = 0xffffffff;
        if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
          if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
            uVar11 = (uint)**(byte **)(param_2 + 8);
          }
          else {
            local_6c = 1;
            uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
          }
          if (uVar11 == 0xffffffff) {
            param_2 = (string *)0x0;
          }
        }
        psVar17 = (string *)&param_4;
        uVar12 = 0xffffffff;
        if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
          if ((byte *)param_4[2] < (byte *)param_4[3]) {
            uVar12 = (uint)*(byte *)param_4[2];
          }
          else {
            local_6c = 1;
            uVar12 = (**(code **)(*param_4 + 0x24))();
            psVar17 = extraout_ECX_07;
          }
          if (uVar12 == 0xffffffff) {
            param_4 = (int *)0x0;
          }
        }
        bVar3 = false;
        if (uVar11 == 0xffffffff) {
          if (uVar12 == 0xffffffff) {
LAB_0048eaff:
            bVar3 = true;
          }
        }
        else if (uVar12 != 0xffffffff) goto LAB_0048eaff;
        if (bVar3) break;
        uVar11 = 0xffffffff;
        if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
          if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
            uVar11 = (uint)**(byte **)(param_2 + 8);
          }
          else {
            local_6c = 1;
            uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
            psVar17 = extraout_ECX_08;
          }
          if (uVar11 == 0xffffffff) {
            param_2 = (string *)0x0;
            psVar17 = (string *)&param_2;
          }
        }
        if ((*(ushort *)(*(int *)(this + 0x18) + (uVar11 & 0xff) * 2) & 8) == 0) break;
        local_6c = 1;
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)psVar17);
      } while( true );
    }
    break;
  case (string)0x2:
    if (((((*(byte *)(iVar6 + 0xd) & 2) != 0) ||
         ((string *)0x1 < local_b0 || local_c8 == (string *)0x0)) ||
        ((local_c8 == (string *)0x1 &&
         (((local_b1 != 0 || ((char)local_74 == '\x03')) || (local_74._2_1_ == '\x01')))))) ||
       ((local_c8 == (string *)0x2 &&
        ((local_74._3_1_ == '\x04' || ((local_b1 != 0 && (local_74._3_1_ == '\x03')))))))) {
      piVar14 = *(istreambuf_iterator<char,std::char_traits<char>> **)(psVar15 + 0x18);
      local_d0 = (istreambuf_iterator<char,std::char_traits<char>> *)0x0;
      do {
        uVar11 = 0xffffffff;
        if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
          if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
            uVar11 = (uint)**(byte **)(param_2 + 8);
          }
          else {
            local_6c = 1;
            uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
          }
          if (uVar11 == 0xffffffff) {
            param_2 = (string *)0x0;
          }
        }
        psVar17 = (string *)&param_4;
        uVar12 = 0xffffffff;
        if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
          if ((byte *)param_4[2] < (byte *)param_4[3]) {
            uVar12 = (uint)*(byte *)param_4[2];
          }
          else {
            local_6c = 1;
            uVar12 = (**(code **)(*param_4 + 0x24))();
            psVar17 = extraout_ECX_14;
          }
          if (uVar12 == 0xffffffff) {
            param_4 = (int *)0x0;
          }
        }
        bVar3 = false;
        if (uVar11 == 0xffffffff) {
          if (uVar12 == 0xffffffff) {
LAB_0048eb11:
            bVar3 = true;
          }
        }
        else if (uVar12 != 0xffffffff) goto LAB_0048eb11;
        if ((bVar3) || (piVar14 <= local_d0)) goto LAB_0048ee51;
        uVar11 = 0xffffffff;
        if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
          if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
            uVar11 = (uint)**(byte **)(param_2 + 8);
          }
          else {
            local_6c = 1;
            uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
          }
          if (uVar11 == 0xffffffff) {
            param_2 = (string *)0x0;
          }
        }
        psVar17 = (string *)local_d0;
        if (SUB41(uVar11,0) != local_d0[*(int *)(psVar15 + 0x14)]) goto LAB_0048ee51;
        local_6c = 1;
        istreambuf_iterator<char,std::char_traits<char>>::operator++(local_d0);
        local_d0 = local_d0 + 1;
      } while( true );
    }
    break;
  case (string)0x3:
    if (*(int *)(psVar15 + 0x20) != 0) {
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      psVar17 = (string *)&param_4;
      uVar12 = 0xffffffff;
      if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
        if ((byte *)param_4[2] < (byte *)param_4[3]) {
          uVar12 = (uint)*(byte *)param_4[2];
        }
        else {
          local_6c = 1;
          uVar12 = (**(code **)(*param_4 + 0x24))();
          psVar17 = extraout_ECX_17;
        }
        if (uVar12 == 0xffffffff) {
          param_4 = (int *)0x0;
        }
      }
      bVar3 = false;
      if (uVar11 == 0xffffffff) {
        if (uVar12 == 0xffffffff) {
LAB_0048ebcb:
          bVar3 = true;
        }
      }
      else if (uVar12 != 0xffffffff) goto LAB_0048ebcb;
      if (bVar3) goto LAB_0048dfc7;
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      psVar17 = psVar15;
      if ((char)uVar11 != **(char **)(psVar15 + 0x1c)) goto LAB_0048dfc7;
      local_b0 = *(string **)(psVar15 + 0x20);
LAB_0048ee9b:
      local_6c = 1;
      istreambuf_iterator<char,std::char_traits<char>>::operator++
                ((istreambuf_iterator<char,std::char_traits<char>> *)psVar15);
      psVar17 = extraout_ECX_06;
      break;
    }
LAB_0048dfc7:
    if (*(int *)(psVar15 + 0x28) != 0) {
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      psVar17 = (string *)&param_4;
      uVar12 = 0xffffffff;
      if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
        if ((byte *)param_4[2] < (byte *)param_4[3]) {
          uVar12 = (uint)*(byte *)param_4[2];
        }
        else {
          local_6c = 1;
          uVar12 = (**(code **)(*param_4 + 0x24))();
          psVar17 = extraout_ECX_16;
        }
        if (uVar12 == 0xffffffff) {
          param_4 = (int *)0x0;
        }
      }
      bVar3 = false;
      if (uVar11 == 0xffffffff) {
        if (uVar12 == 0xffffffff) {
LAB_0048ebdd:
          bVar3 = true;
        }
      }
      else if (uVar12 != 0xffffffff) goto LAB_0048ebdd;
      if (!bVar3) {
        uVar11 = 0xffffffff;
        if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
          if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
            uVar11 = (uint)**(byte **)(param_2 + 8);
          }
          else {
            local_6c = 1;
            uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
          }
          if (uVar11 == 0xffffffff) {
            param_2 = (string *)0x0;
          }
        }
        psVar17 = psVar15;
        if ((char)uVar11 == **(char **)(psVar15 + 0x24)) {
          bVar4 = true;
          local_b0 = *(string **)(psVar15 + 0x28);
          goto LAB_0048ee9b;
        }
      }
    }
    if ((*(int *)(psVar15 + 0x20) != 0) && (*(int *)(psVar15 + 0x28) == 0)) {
      bVar4 = true;
      break;
    }
    bVar1 = local_b1;
    goto LAB_0048eb34;
  case (string)0x4:
    do {
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      psVar17 = (string *)&param_4;
      uVar12 = 0xffffffff;
      if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
        if ((byte *)param_4[2] < (byte *)param_4[3]) {
          uVar12 = (uint)*(byte *)param_4[2];
        }
        else {
          local_6c = 1;
          uVar12 = (**(code **)(*param_4 + 0x24))();
          psVar17 = extraout_ECX_13;
        }
        if (uVar12 == 0xffffffff) {
          param_4 = (int *)0x0;
        }
      }
      bVar3 = false;
      if (uVar11 == 0xffffffff) {
        if (uVar12 == 0xffffffff) {
LAB_0048eb63:
          bVar3 = true;
        }
      }
      else if (uVar12 != 0xffffffff) goto LAB_0048eb63;
      if (bVar3) goto LAB_0048eedc;
      if ((param_2 != (string *)0x0) && (param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      iVar13 = memchr();
      if (iVar13 == 0) {
        uVar11 = 0xffffffff;
        if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
          if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
            uVar11 = (uint)**(byte **)(param_2 + 8);
          }
          else {
            local_6c = 1;
            uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
          }
          if (uVar11 == 0xffffffff) {
            param_2 = (string *)0x0;
          }
        }
        if ((SUB41(uVar11,0) != psVar15[0x11]) || (bVar5)) {
          psVar17 = psVar15;
          if (psVar15[0x10] == (string)0x0) goto LAB_0048eedc;
          uVar11 = 0xffffffff;
          if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
            if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
              uVar11 = (uint)**(byte **)(param_2 + 8);
            }
            else {
              local_6c = 1;
              uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
              psVar17 = extraout_ECX_15;
            }
            if (uVar11 == 0xffffffff) {
              param_2 = (string *)0x0;
              psVar17 = (string *)&param_2;
            }
          }
          if ((SUB41(uVar11,0) != psVar15[0x12]) || (bVar5)) goto LAB_0048eedc;
          if (local_bc == (string *)0x0) goto LAB_0048eed5;
          piVar14 = *(istreambuf_iterator<char,std::char_traits<char>> **)(local_2c[0] + -0xc);
          psVar17 = local_bc;
          if (piVar14 == (istreambuf_iterator<char,std::char_traits<char>> *)0x3ffffffc) {
            local_6c = 1;
            __throw_length_error("basic_string::_M_replace_aux");
            psVar17 = extraout_ECX_01;
          }
          local_6c = 1;
          std::string::_M_mutate(psVar17,(uint)local_2c,(uint)piVar14,0);
          piVar14[local_2c[0]] = local_bc._0_1_;
          local_bc = (string *)0x0;
        }
        else {
          bVar5 = true;
          local_b8 = local_bc;
          local_bc = (string *)0x0;
          piVar14 = (istreambuf_iterator<char,std::char_traits<char>> *)psVar15;
        }
      }
      else {
        bVar1 = money_base::_S_atoms[iVar13 - (int)(psVar15 + 0x38)];
        uVar11 = *(uint *)(local_3c[0] + -0xc);
        psVar17 = psVar15 + 0x38;
        if (uVar11 == 0x3ffffffc) {
          local_6c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
          psVar17 = extraout_ECX_00;
        }
        local_6c = 1;
        std::string::_M_mutate(psVar17,(uint)local_3c,uVar11,0);
        local_3c[0][uVar11] = bVar1;
        local_bc = local_bc + 1;
        piVar14 = (istreambuf_iterator<char,std::char_traits<char>> *)(uint)bVar1;
      }
      local_6c = 1;
      istreambuf_iterator<char,std::char_traits<char>>::operator++(piVar14);
    } while( true );
  }
  goto switchD_0048dd45_default;
LAB_0048eed5:
  bVar16 = false;
  psVar17 = (string *)0x0;
LAB_0048eedc:
  if (*(int *)(local_3c[0] + -0xc) != 0) goto switchD_0048dd45_default;
LAB_0048eb3a:
  bVar16 = false;
switchD_0048dd45_default:
  local_c8 = local_c8 + 1;
  if ((3 < (int)local_c8) || (!bVar16)) goto LAB_0048e0f8;
  goto LAB_0048dd31;
LAB_0048ee51:
  if (local_d0 == piVar14) goto switchD_0048dd45_default;
  if (local_d0 == (istreambuf_iterator<char,std::char_traits<char>> *)0x0) {
    bVar1 = *(byte *)(iVar6 + 0xd) & 2;
LAB_0048eb34:
    if (bVar1 == 0) goto switchD_0048dd45_default;
  }
  goto LAB_0048eb3a;
LAB_0048e0f8:
  if (local_b0 < (string *)0x2) goto LAB_0048e850;
  if (bVar16) {
    if (bVar4) {
      local_130 = *(string **)(psVar15 + 0x24);
    }
    else {
      local_130 = *(string **)(psVar15 + 0x1c);
    }
    local_134 = (string *)0x1;
    do {
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
          psVar17 = extraout_ECX_12;
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      uVar12 = 0xffffffff;
      if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
        if ((byte *)param_4[2] < (byte *)param_4[3]) {
          uVar12 = (uint)*(byte *)param_4[2];
        }
        else {
          local_6c = 1;
          uVar12 = (**(code **)(*param_4 + 0x24))();
          psVar17 = extraout_ECX_10;
        }
        if (uVar12 == 0xffffffff) {
          param_4 = (int *)0x0;
        }
      }
      bVar16 = false;
      if (uVar11 == 0xffffffff) {
        if (uVar12 == 0xffffffff) {
LAB_0048eb75:
          bVar16 = true;
        }
      }
      else if (uVar12 != 0xffffffff) goto LAB_0048eb75;
      if ((bVar16) || (psVar17 = local_b0, local_b0 <= local_134)) goto LAB_0048e839;
      uVar11 = 0xffffffff;
      if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
        if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
          uVar11 = (uint)**(byte **)(param_2 + 8);
        }
        else {
          local_6c = 1;
          uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
        }
        if (uVar11 == 0xffffffff) {
          param_2 = (string *)0x0;
        }
      }
      psVar17 = local_130;
      if (SUB41(uVar11,0) != local_130[(int)local_134]) goto LAB_0048e839;
      local_6c = 1;
      istreambuf_iterator<char,std::char_traits<char>>::operator++
                ((istreambuf_iterator<char,std::char_traits<char>> *)&param_2);
      local_134 = local_134 + 1;
      psVar17 = extraout_ECX;
    } while( true );
  }
  goto LAB_0048e9ee;
LAB_0048e839:
  bVar16 = local_134 == local_b0;
LAB_0048e850:
  if (bVar16) {
    if (1 < *(uint *)(local_3c[0] + -0xc)) {
      local_6c = 1;
      local_144 = std::string::find_first_not_of(psVar17,(char)local_3c,0x30);
      psVar17 = extraout_ECX_02;
      if (local_144 != 0) {
        if (local_144 == 0xffffffff) {
          local_144 = *(int *)(local_3c[0] + -0xc) - 1;
        }
        if (*(uint *)(local_3c[0] + -0xc) <= local_144) {
          local_144 = *(uint *)(local_3c[0] + -0xc);
        }
        local_6c = 1;
        std::string::_M_mutate((string *)0x0,(uint)local_3c,0,local_144);
        psVar17 = extraout_ECX_03;
      }
    }
    if (bVar4) {
      if (-1 < *(int *)(local_3c[0] + -4)) {
        local_6c = 1;
        std::string::_M_leak_hard(psVar17);
        psVar17 = extraout_ECX_05;
      }
      if (*local_3c[0] != '0') {
        if (-1 < *(int *)(local_3c[0] + -4)) {
          local_6c = 1;
          std::string::_M_leak_hard(psVar17);
        }
        if (*(int *)(local_3c[0] + -0xc) == 0x3ffffffc) {
          local_6c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
        }
        local_6c = 1;
        std::string::_M_mutate((string *)local_3c,(uint)local_3c,0,0);
        *local_3c[0] = '-';
        local_3c[0][-0xffffffff00000004] = -1;
        local_3c[0][-0xffffffff00000003] = -1;
        local_3c[0][-0xffffffff00000002] = -1;
        local_3c[0][-0xffffffff00000001] = -1;
      }
    }
    if (*(int *)(local_2c[0] + -0xc) != 0) {
      if (!bVar5) {
        local_b8._0_1_ = local_bc._0_1_;
      }
      uVar11 = *(uint *)(local_2c[0] + -0xc);
      if (uVar11 == 0x3ffffffc) {
        local_6c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
      }
      local_6c = 1;
      psVar17 = (string *)0x0;
      uVar12 = uVar11;
      std::string::_M_mutate((string *)local_2c,(uint)local_2c,uVar11,0);
      *(undefined1 *)(local_2c[0] + uVar11) = local_b8._0_1_;
      cVar8 = std::__verify_grouping((char *)local_2c,uVar12,psVar17);
      bVar16 = cVar8 != '\0';
    }
    if ((bVar5) && (0 < (int)*(string **)(psVar15 + 0x2c))) {
      bVar16 = (bool)(bVar16 & *(string **)(psVar15 + 0x2c) == local_bc);
    }
  }
LAB_0048e9ee:
  uVar11 = 0xffffffff;
  if ((param_2 != (string *)0x0) && (uVar11 = param_3, param_3 == 0xffffffff)) {
    if (*(byte **)(param_2 + 8) < *(byte **)(param_2 + 0xc)) {
      uVar11 = (uint)**(byte **)(param_2 + 8);
    }
    else {
      local_6c = 1;
      uVar11 = (**(code **)(*(int *)param_2 + 0x24))();
    }
    if (uVar11 == 0xffffffff) {
      param_2 = (string *)0x0;
    }
  }
  psVar15 = (string *)&param_4;
  uVar12 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar12 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar12 = (uint)*(byte *)param_4[2];
    }
    else {
      local_6c = 1;
      uVar12 = (**(code **)(*param_4 + 0x24))();
      psVar15 = extraout_ECX_09;
    }
    if (uVar12 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  bVar4 = false;
  if (uVar11 == 0xffffffff) {
    if (uVar12 != 0xffffffff) goto LAB_0048ea82;
  }
  else if (uVar12 == 0xffffffff) goto LAB_0048ea82;
  bVar4 = true;
LAB_0048ea82:
  if (bVar4) {
    *puVar7 = *puVar7 | 2;
  }
  if (bVar16) {
    local_6c = 1;
    std::string::swap(psVar15,param_8);
  }
  else {
    *puVar7 = *puVar7 | 4;
  }
  uVar11 = param_3;
  psVar15 = param_2;
  local_6c = 2;
  std::string::~string(param_2);
  local_6c = 0xffffffff;
  std::string::~string(this_04);
  __Unwind_SjLj_Unregister();
  return CONCAT44(uVar11,psVar15);
}

