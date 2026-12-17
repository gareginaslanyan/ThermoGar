// rea decompile_all
// name: std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_int<long_long>
// address: 0x485d8c
// body: available
// range: 0x485d8c-0x486793 inclusive
// range: 0x4867c7-0x486ada inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0048627f) */
/* WARNING: Removing unreachable block (ram,0x00486476) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* std::istreambuf_iterator<char, std::char_traits<char> > std::num_get<char,
   std::istreambuf_iterator<char, std::char_traits<char> > >::_M_extract_int<long
   long>(std::istreambuf_iterator<char, std::char_traits<char> >, std::istreambuf_iterator<char,
   std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, long long&) const */

undefined8 __cdecl
std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_int<long_long>
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          uint *param_7,uint *param_8)

{
  bool bVar1;
  bool bVar2;
  uint *puVar3;
  string sVar4;
  char cVar5;
  string *psVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  string *psVar10;
  int iVar11;
  __use_cache<std::__numpunct_cache<char>> *this;
  istreambuf_iterator<char,std::char_traits<char>> *piVar12;
  string *extraout_ECX;
  string *psVar13;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_00;
  string *extraout_ECX_01;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_02;
  string *extraout_ECX_03;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *extraout_ECX_06;
  bool bVar14;
  longlong lVar15;
  undefined1 auStackY_1ac [128];
  uint local_f8;
  uint local_d4;
  uint local_a4;
  uint local_a0;
  bool local_99;
  string *local_98;
  uint local_7c;
  locale local_61 [5];
  undefined4 local_5c;
  code *local_48;
  undefined *local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  int local_2c [4];
  undefined1 local_1c [12];
  
  puVar3 = param_7;
  iVar11 = param_6;
  local_40 = local_1c;
  local_38 = auStackY_1ac + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_44 = &DAT_004b97bd;
  local_3c = &DAT_00486794;
  __Unwind_SjLj_Register();
  local_5c = 0xffffffff;
  psVar6 = (string *)__use_cache<std::__numpunct_cache<char>>::operator()(this,local_61);
  local_7c = 8;
  uVar7 = *(uint *)(iVar11 + 0xc) & 0x4a;
  if (uVar7 != 0x40) {
    local_7c = ((uVar7 == 8) - 1 & 0xfffffffa) + 0x10;
  }
  bVar2 = false;
  bVar14 = false;
  uVar8 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar8 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar8 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar8 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  uVar9 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar9 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar9 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar9 = (**(code **)(*param_4 + 0x24))();
    }
    if (uVar9 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  bVar1 = false;
  if (uVar8 == 0xffffffff) {
    if (uVar9 != 0xffffffff) goto LAB_00485ea1;
  }
  else if (uVar9 == 0xffffffff) goto LAB_00485ea1;
  bVar1 = true;
LAB_00485ea1:
  if (!bVar1) {
    uVar8 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar8 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar8 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar8 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    sVar4 = SUB41(uVar8,0);
    bVar14 = psVar6[0x4a] == sVar4;
    if ((((bVar14) || (sVar4 == psVar6[0x4b])) &&
        ((psVar6[0x10] == (string)0x0 || (sVar4 != psVar6[0x25])))) &&
       (psVar10 = psVar6, sVar4 != psVar6[0x24])) goto LAB_0048601a;
  }
  do {
    uVar8 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar8 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar8 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar8 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    psVar10 = (string *)&param_4;
    uVar9 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar9 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar9 = (uint)*(byte *)param_4[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar9 = (**(code **)(*param_4 + 0x24))();
        psVar10 = extraout_ECX_04;
      }
      if (uVar9 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar1 = false;
    if (uVar8 == 0xffffffff) {
      if (uVar9 == 0xffffffff) {
LAB_0048604b:
        bVar1 = true;
      }
    }
    else if (uVar9 != 0xffffffff) goto LAB_0048604b;
    if (bVar1) goto LAB_0048609e;
    uVar8 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar8 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar8 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 0xffffffff;
        uVar8 = (**(code **)(*param_2 + 0x24))();
        psVar10 = extraout_ECX_05;
      }
      if (uVar8 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    sVar4 = SUB41(uVar8,0);
    psVar10 = (string *)CONCAT31((int3)((uint)psVar10 >> 8),sVar4);
    if (((psVar6[0x10] != (string)0x0) && (psVar6[0x25] == sVar4)) || (psVar6[0x24] == sVar4))
    goto LAB_0048609e;
    if ((sVar4 != psVar6[0x4e]) || ((bVar2 && (local_7c != 10)))) break;
    bVar2 = true;
LAB_0048601a:
    local_5c = 0xffffffff;
    istreambuf_iterator<char,std::char_traits<char>>::operator++
              ((istreambuf_iterator<char,std::char_traits<char>> *)psVar10);
  } while( true );
  if (bVar2) {
    if ((psVar6[0x4c] == sVar4) || (sVar4 == psVar6[0x4d])) {
      if (uVar7 == 0) {
        local_7c = 0x10;
      }
      if (local_7c == 0x10) {
        bVar2 = false;
        local_5c = 0xffffffff;
        istreambuf_iterator<char,std::char_traits<char>>::operator++
                  ((istreambuf_iterator<char,std::char_traits<char>> *)psVar10);
        psVar10 = extraout_ECX_03;
      }
    }
    else if (uVar7 == 0) {
      local_7c = 8;
    }
  }
LAB_0048609e:
  local_5c = 0xffffffff;
  std::string::string(psVar10);
  if (psVar6[0x10] != (string)0x0) {
    local_5c = 1;
    std::string::reserve(psVar6,(uint)local_2c);
  }
  local_99 = false;
  local_98 = (string *)0x0;
  local_a4 = 0;
  psVar10 = psVar6 + 0x4e;
  local_a0 = 0;
  if (!bVar14) {
    lVar15 = ___divdi3();
    do {
      uVar7 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar7 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar7 = (uint)*(byte *)param_2[2];
        }
        else {
          local_5c = 1;
          uVar7 = (**(code **)(*param_2 + 0x24))();
        }
        if (uVar7 == 0xffffffff) {
          param_2 = (int *)0x0;
        }
      }
      uVar8 = 0xffffffff;
      if ((param_4 != (int *)0x0) && (uVar8 = param_5, param_5 == 0xffffffff)) {
        if ((byte *)param_4[2] < (byte *)param_4[3]) {
          uVar8 = (uint)*(byte *)param_4[2];
        }
        else {
          local_5c = 1;
          uVar8 = (**(code **)(*param_4 + 0x24))();
        }
        if (uVar8 == 0xffffffff) {
          param_4 = (int *)0x0;
        }
      }
      bVar14 = false;
      if (uVar7 == 0xffffffff) {
        if (uVar8 == 0xffffffff) {
LAB_004865ea:
          bVar14 = true;
        }
      }
      else if (uVar8 != 0xffffffff) goto LAB_004865ea;
      if (bVar14) goto LAB_004867cd;
      uVar7 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar7 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar7 = (uint)*(byte *)param_2[2];
        }
        else {
          local_5c = 1;
          uVar7 = (**(code **)(*param_2 + 0x24))();
        }
        if (uVar7 == 0xffffffff) {
          param_2 = (int *)0x0;
        }
      }
      iVar11 = memchr();
      if ((psVar6[0x10] == (string)0x0) || (SUB41(uVar7,0) != psVar6[0x25])) {
        if ((psVar6[0x24] == SUB41(uVar7,0)) || (iVar11 == 0)) goto LAB_004867cd;
        local_f8 = iVar11 - (int)psVar10;
        if (0xf < (int)local_f8) {
          local_f8 = local_f8 - 6;
        }
        if (lVar15 < CONCAT44(local_a0,local_a4)) {
          local_99 = true;
          piVar12 = (istreambuf_iterator<char,std::char_traits<char>> *)psVar10;
        }
        else {
          uVar7 = (uint)((ulonglong)local_a4 * (ulonglong)local_7c);
          uVar8 = local_f8 + uVar7;
          piVar12 = (istreambuf_iterator<char,std::char_traits<char>> *)(uint)local_99;
          uVar7 = ((int)local_f8 >> 0x1f) +
                  (int)((ulonglong)local_a4 * (ulonglong)local_7c >> 0x20) + local_a0 * local_7c +
                  local_a4 * ((int)local_7c >> 0x1f) + (uint)CARRY4(local_f8,uVar7);
          if (((int)local_a0 < (int)uVar7) || (((int)local_a0 <= (int)uVar7 && (local_a4 <= uVar8)))
             ) {
            local_99 = piVar12 != (istreambuf_iterator<char,std::char_traits<char>> *)0x0;
          }
          else {
            local_99 = true;
          }
          local_98 = local_98 + 1;
          bVar2 = true;
          local_a4 = uVar8;
          local_a0 = uVar7;
        }
      }
      else {
        if (local_98 == (string *)0x0) goto LAB_004867c7;
        uVar7 = *(uint *)(local_2c[0] + -0xc);
        psVar13 = local_98;
        if (uVar7 == 0x3ffffffc) {
          local_5c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
          psVar13 = extraout_ECX_01;
        }
        local_5c = 1;
        std::string::_M_mutate(psVar13,(uint)local_2c,uVar7,0);
        *(undefined1 *)(local_2c[0] + uVar7) = local_98._0_1_;
        local_98 = (string *)0x0;
        piVar12 = extraout_ECX_02;
      }
      local_5c = 1;
      istreambuf_iterator<char,std::char_traits<char>>::operator++(piVar12);
    } while( true );
  }
  lVar15 = ___divdi3();
  do {
    uVar7 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar7 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar7 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar7 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar7 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    uVar8 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar8 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar8 = (uint)*(byte *)param_4[2];
      }
      else {
        local_5c = 1;
        uVar8 = (**(code **)(*param_4 + 0x24))();
      }
      if (uVar8 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar14 = false;
    if (uVar7 == 0xffffffff) {
      if (uVar8 == 0xffffffff) {
LAB_004865d8:
        bVar14 = true;
      }
    }
    else if (uVar8 != 0xffffffff) goto LAB_004865d8;
    if (bVar14) goto LAB_004867cd;
    uVar7 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar7 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar7 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar7 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar7 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    iVar11 = memchr();
    if ((psVar6[0x10] == (string)0x0) || (SUB41(uVar7,0) != psVar6[0x25])) {
      if ((psVar6[0x24] == SUB41(uVar7,0)) || (iVar11 == 0)) goto LAB_004867cd;
      local_d4 = iVar11 - (int)psVar10;
      if (0xf < (int)local_d4) {
        local_d4 = local_d4 - 6;
      }
      if (CONCAT44(local_a0,local_a4) < lVar15) {
        local_99 = true;
        piVar12 = (istreambuf_iterator<char,std::char_traits<char>> *)psVar10;
      }
      else {
        uVar7 = (uint)((ulonglong)local_a4 * (ulonglong)local_7c);
        piVar12 = (istreambuf_iterator<char,std::char_traits<char>> *)(uint)local_99;
        uVar8 = uVar7 - local_d4;
        uVar7 = (((int)((ulonglong)local_a4 * (ulonglong)local_7c >> 0x20) + local_a0 * local_7c +
                 local_a4 * ((int)local_7c >> 0x1f)) - ((int)local_d4 >> 0x1f)) -
                (uint)(uVar7 < local_d4);
        if (((int)uVar7 < (int)local_a0) || (((int)uVar7 <= (int)local_a0 && (uVar8 <= local_a4))))
        {
          local_99 = piVar12 != (istreambuf_iterator<char,std::char_traits<char>> *)0x0;
        }
        else {
          local_99 = true;
        }
        local_98 = local_98 + 1;
        bVar2 = true;
        local_a4 = uVar8;
        local_a0 = uVar7;
      }
    }
    else {
      if (local_98 == (string *)0x0) break;
      uVar7 = *(uint *)(local_2c[0] + -0xc);
      psVar13 = local_98;
      if (uVar7 == 0x3ffffffc) {
        local_5c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
        psVar13 = extraout_ECX;
      }
      local_5c = 1;
      std::string::_M_mutate(psVar13,(uint)local_2c,uVar7,0);
      *(undefined1 *)(local_2c[0] + uVar7) = local_98._0_1_;
      local_98 = (string *)0x0;
      piVar12 = extraout_ECX_00;
    }
    local_5c = 1;
    istreambuf_iterator<char,std::char_traits<char>>::operator++(piVar12);
  } while( true );
LAB_004867c7:
  *puVar3 = *puVar3 | 4;
LAB_004867cd:
  if ((psVar6[0x10] != (string)0x0) && (uVar7 = *(uint *)(local_2c[0] + -0xc), uVar7 != 0)) {
    if (uVar7 == 0x3ffffffc) {
      local_5c = 1;
      __throw_length_error("basic_string::_M_replace_aux");
    }
    local_5c = 1;
    psVar6 = (string *)0x0;
    uVar8 = uVar7;
    std::string::_M_mutate((string *)local_2c,(uint)local_2c,uVar7,0);
    *(undefined1 *)(local_2c[0] + uVar7) = local_98._0_1_;
    cVar5 = std::__verify_grouping((char *)local_2c,uVar8,psVar6);
    if (cVar5 == '\0') {
      *puVar3 = *puVar3 | 4;
    }
  }
  if ((((*puVar3 & 4) == 0) && (local_99 == false)) && (bVar2)) {
    *param_8 = local_a4;
    param_8[1] = local_a0;
  }
  else {
    *puVar3 = *puVar3 | 4;
  }
  uVar7 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar7 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar7 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 1;
      uVar7 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar7 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  psVar6 = (string *)&param_4;
  uVar8 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar8 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar8 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 1;
      uVar8 = (**(code **)(*param_4 + 0x24))();
      psVar6 = extraout_ECX_06;
    }
    if (uVar8 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  bVar2 = false;
  if (uVar7 == 0xffffffff) {
    if (uVar8 != 0xffffffff) goto LAB_0048693a;
  }
  else if (uVar8 == 0xffffffff) goto LAB_0048693a;
  bVar2 = true;
LAB_0048693a:
  if (bVar2) {
    *puVar3 = *puVar3 | 2;
  }
  local_5c = 0xffffffff;
  std::string::~string(psVar6);
  __Unwind_SjLj_Unregister();
  return CONCAT44(param_3,param_2);
}

