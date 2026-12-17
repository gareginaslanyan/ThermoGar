// rea decompile_all
// name: std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_float
// address: 0x4877fc
// body: available
// range: 0x4877fc-0x487926 inclusive
// range: 0x48792c-0x48835d inclusive
// range: 0x488391-0x4886d1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* std::num_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::_M_extract_float(std::istreambuf_iterator<char, std::char_traits<char> >,
   std::istreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&,
   std::string&) const */

undefined8 __cdecl
std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::_M_extract_float
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          uint *param_7,istreambuf_iterator<char,std::char_traits<char>> *param_8)

{
  int *piVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  uint uVar5;
  uint *puVar6;
  istreambuf_iterator<char,std::char_traits<char>> *this;
  string sVar7;
  string sVar8;
  char cVar9;
  string *psVar10;
  string *psVar11;
  string *psVar12;
  uint uVar13;
  uint uVar14;
  int iVar15;
  int *piVar16;
  __use_cache<std::__numpunct_cache<char>> *this_00;
  string *extraout_ECX;
  string *psVar17;
  string *extraout_ECX_00;
  string *extraout_ECX_01;
  string *extraout_ECX_02;
  string *extraout_ECX_03;
  string *psVar18;
  istreambuf_iterator<char,std::char_traits<char>> *this_01;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *extraout_ECX_06;
  bool bVar19;
  undefined1 auStackY_19c [128];
  string *in_stack_fffffeec;
  int local_9c;
  locale local_61 [5];
  undefined4 local_5c;
  code *local_48;
  undefined *local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  int local_2c [4];
  undefined1 local_1c [12];
  
  this = param_8;
  puVar6 = param_7;
  local_40 = local_1c;
  local_38 = auStackY_19c + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_44 = &DAT_004b97db;
  local_3c = &DAT_0048835e;
  __Unwind_SjLj_Register();
  local_5c = 0xffffffff;
  psVar10 = (string *)(param_6 + 0x6c);
  psVar11 = (string *)__use_cache<std::__numpunct_cache<char>>::operator()(this_00,local_61);
  psVar12 = psVar11 + 0x4a;
  bVar3 = false;
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  uVar14 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar14 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar14 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar14 = (**(code **)(*param_4 + 0x24))();
    }
    if (uVar14 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  bVar2 = false;
  if (uVar13 == 0xffffffff) {
    if (uVar14 != 0xffffffff) goto LAB_004878e0;
  }
  else if (uVar14 == 0xffffffff) goto LAB_004878e0;
  bVar2 = true;
LAB_004878e0:
  if (bVar2) goto LAB_00487a26;
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  sVar7 = SUB41(uVar13,0);
  sVar8 = psVar11[0x4b];
  if ((sVar8 != sVar7) && (sVar7 != *psVar12)) goto LAB_00487a26;
  if ((psVar11[0x10] != (string)0x0) && (sVar7 == psVar11[0x25])) goto LAB_00487a26;
  if (sVar7 == psVar11[0x24]) goto LAB_00487a26;
  psVar17 = *(string **)(*(int *)this + -0xc);
  if (psVar17 == (string *)0x3ffffffc) {
    local_5c = 0xffffffff;
    __throw_length_error("basic_string::_M_replace_aux");
  }
  local_5c = 0xffffffff;
  in_stack_fffffeec = (string *)0x0;
  psVar10 = psVar17;
  std::string::_M_mutate(psVar17,(uint)this,(uint)psVar17,0);
  psVar17[*(int *)this] = (string)((-(sVar8 != sVar7) & 2U) + 0x2b);
LAB_00487a14:
  local_5c = 0xffffffff;
  istreambuf_iterator<char,std::char_traits<char>>::operator++
            ((istreambuf_iterator<char,std::char_traits<char>> *)psVar17);
LAB_00487a26:
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  psVar17 = (string *)&param_4;
  uVar14 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar14 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar14 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar14 = (**(code **)(*param_4 + 0x24))();
      psVar17 = extraout_ECX_05;
    }
    if (uVar14 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  if (uVar13 == 0xffffffff) {
    if (uVar14 == 0xffffffff) goto LAB_00487ad4;
  }
  else if (uVar14 != 0xffffffff) goto LAB_00487ad4;
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 0xffffffff;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  sVar8 = SUB41(uVar13,0);
  psVar17 = psVar11;
  if ((((psVar11[0x10] != (string)0x0) && (psVar11[0x25] == sVar8)) || (psVar11[0x24] == sVar8)) ||
     (psVar17 = psVar12, sVar8 != psVar11[0x4e])) goto LAB_00487ad4;
  if (!bVar3) {
    psVar17 = *(string **)(*(int *)this + -0xc);
    psVar18 = psVar12;
    if (psVar17 == (string *)0x3ffffffc) {
      local_5c = 0xffffffff;
      __throw_length_error("basic_string::_M_replace_aux");
      psVar18 = extraout_ECX_01;
    }
    local_5c = 0xffffffff;
    in_stack_fffffeec = (string *)0x0;
    psVar10 = psVar17;
    std::string::_M_mutate(psVar18,(uint)this,(uint)psVar17,0);
    psVar17[*(int *)this] = (string)0x30;
    bVar3 = true;
    psVar17 = (string *)this;
  }
  goto LAB_00487a14;
LAB_00487ad4:
  bVar2 = false;
  bVar4 = false;
  local_5c = 0xffffffff;
  std::string::string(psVar17);
  if (psVar11[0x10] != (string)0x0) {
    local_5c = 1;
    psVar10 = (string *)0x20;
    std::string::reserve((string *)local_2c,(uint)local_2c);
  }
  local_9c = 0;
LAB_00487b15:
  do {
    uVar13 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar13 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar13 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar13 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    uVar14 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar14 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar14 = (uint)*(byte *)param_4[2];
      }
      else {
        local_5c = 1;
        uVar14 = (**(code **)(*param_4 + 0x24))();
      }
      if (uVar14 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar19 = false;
    if (uVar13 == 0xffffffff) {
      if (uVar14 == 0xffffffff) {
LAB_00487d70:
        bVar19 = true;
      }
    }
    else if (uVar14 != 0xffffffff) goto LAB_00487d70;
    if (bVar19) goto LAB_00488403;
    uVar13 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar13 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar13 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar13 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    sVar8 = SUB41(uVar13,0);
    in_stack_fffffeec = (string *)0xa;
    psVar10 = (string *)(int)(char)sVar8;
    iVar15 = memchr();
    if ((psVar11[0x10] != (string)0x0) &&
       ((string *)(int)(char)sVar8 == (string *)(int)(char)psVar11[0x25])) {
      if ((!bVar2) && (!bVar4)) {
        if (local_9c != 0) {
          psVar17 = *(string **)(local_2c[0] + -0xc);
          psVar18 = extraout_ECX;
          if (psVar17 == (string *)0x3ffffffc) {
            local_5c = 1;
            __throw_length_error("basic_string::_M_replace_aux");
            psVar18 = extraout_ECX_03;
          }
          local_5c = 1;
          in_stack_fffffeec = (string *)0x0;
          psVar10 = psVar17;
          std::string::_M_mutate(psVar18,(uint)local_2c,(uint)psVar17,0);
          psVar17[local_2c[0]] = local_9c._0_1_;
          this_01 = (istreambuf_iterator<char,std::char_traits<char>> *)0x0;
          local_9c = 0;
          goto LAB_00487cef;
        }
        *puVar6 = *puVar6 | 4;
      }
      goto LAB_00488403;
    }
    psVar17 = (string *)(int)(char)sVar8;
    if (psVar11[0x24] == sVar8) {
      if ((!bVar2) && (!bVar4)) {
        uVar13 = *(uint *)(local_2c[0] + -0xc);
        if (uVar13 != 0) {
          if (uVar13 == 0x3ffffffc) {
            local_5c = 1;
            __throw_length_error("basic_string::_M_replace_aux");
            psVar17 = extraout_ECX_02;
          }
          local_5c = 1;
          std::string::_M_mutate(psVar17,(uint)local_2c,uVar13,0);
          *(string *)(local_2c[0] + uVar13) = local_9c._0_1_;
        }
        psVar17 = *(string **)(*(int *)this + -0xc);
        if (psVar17 == (string *)0x3ffffffc) {
          local_5c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
        }
        local_5c = 1;
        in_stack_fffffeec = (string *)0x0;
        psVar10 = psVar17;
        std::string::_M_mutate(psVar17,(uint)this,(uint)psVar17,0);
        psVar17[*(int *)this] = (string)0x2e;
        bVar2 = true;
LAB_00487ce9:
        this_01 = (istreambuf_iterator<char,std::char_traits<char>> *)&param_2;
        goto LAB_00487cef;
      }
      goto LAB_00488403;
    }
    if (iVar15 != 0) {
      sVar8 = *(string *)(__num_base::_S_atoms_in + (iVar15 - (int)psVar12));
      psVar17 = *(string **)(*(int *)this + -0xc);
      psVar18 = psVar12;
      if (psVar17 == (string *)0x3ffffffc) {
        local_5c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
        psVar18 = extraout_ECX_00;
      }
      local_5c = 1;
      in_stack_fffffeec = (string *)0x0;
      psVar10 = psVar17;
      std::string::_M_mutate(psVar18,(uint)this,(uint)psVar17,0);
      psVar17[*(int *)this] = sVar8;
      local_9c = local_9c + 1;
      bVar3 = true;
      goto LAB_00487ce9;
    }
    if ((((psVar17 != (string *)(int)(char)psVar11[0x5c]) &&
         (psVar17 != (string *)(int)(char)psVar11[0x62])) || (!bVar3)) || (bVar4))
    goto LAB_00488403;
    psVar10 = *(string **)(local_2c[0] + -0xc);
    if ((psVar10 != (string *)0x0) && (!bVar2)) {
      if (psVar10 == (string *)0x3ffffffc) {
        local_5c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
      }
      local_5c = 1;
      std::string::_M_mutate((string *)0x0,(uint)local_2c,(uint)psVar10,0);
      psVar10[local_2c[0]] = local_9c._0_1_;
      psVar17 = psVar10;
    }
    psVar18 = *(string **)(*(int *)this + -0xc);
    if (psVar18 == (string *)0x3ffffffc) {
      local_5c = 1;
      __throw_length_error("basic_string::_M_replace_aux");
      psVar17 = extraout_ECX_04;
    }
    local_5c = 1;
    in_stack_fffffeec = (string *)0x0;
    psVar10 = psVar18;
    std::string::_M_mutate(psVar17,(uint)this,(uint)psVar18,0);
    psVar18[*(int *)this] = (string)0x65;
    bVar4 = true;
    local_5c = 1;
    piVar16 = (int *)istreambuf_iterator<char,std::char_traits<char>>::operator++(this);
    uVar13 = 0xffffffff;
    piVar1 = (int *)*piVar16;
    if ((piVar1 != (int *)0x0) && (uVar13 = piVar16[1], uVar13 == 0xffffffff)) {
      if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
        uVar13 = (uint)*(byte *)piVar1[2];
      }
      else {
        local_5c = 1;
        uVar13 = (**(code **)(*piVar1 + 0x24))();
      }
      if (uVar13 == 0xffffffff) {
        *piVar16 = 0;
      }
    }
    uVar14 = 0xffffffff;
    if ((param_4 != (int *)0x0) && (uVar14 = param_5, param_5 == 0xffffffff)) {
      if ((byte *)param_4[2] < (byte *)param_4[3]) {
        uVar14 = (uint)*(byte *)param_4[2];
      }
      else {
        local_5c = 1;
        uVar14 = (**(code **)(*param_4 + 0x24))();
      }
      if (uVar14 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    bVar19 = false;
    if (uVar13 == 0xffffffff) {
      if (uVar14 == 0xffffffff) {
LAB_004883f3:
        bVar19 = true;
      }
    }
    else if (uVar14 != 0xffffffff) goto LAB_004883f3;
  } while (bVar19);
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 1;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  bVar19 = SUB41(uVar13,0) != psVar11[0x4b];
  if (bVar19) {
    uVar13 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar13 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar13 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar13 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    if (SUB41(uVar13,0) != *psVar12) goto LAB_00487b15;
  }
  if (psVar11[0x10] != (string)0x0) {
    uVar13 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar13 = (uint)*(byte *)param_2[2];
      }
      else {
        local_5c = 1;
        uVar13 = (**(code **)(*param_2 + 0x24))();
      }
      if (uVar13 == 0xffffffff) {
        param_2 = (int *)0x0;
      }
    }
    if (SUB41(uVar13,0) == psVar11[0x25]) goto LAB_00487b15;
  }
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 1;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  if (SUB41(uVar13,0) != psVar11[0x24]) {
    this_01 = *(istreambuf_iterator<char,std::char_traits<char>> **)(*(int *)this + -0xc);
    if (this_01 == (istreambuf_iterator<char,std::char_traits<char>> *)0x3ffffffc) {
      local_5c = 1;
      __throw_length_error("basic_string::_M_replace_aux");
    }
    local_5c = 1;
    in_stack_fffffeec = (string *)0x0;
    psVar10 = (string *)this_01;
    std::string::_M_mutate((string *)this_01,(uint)this,(uint)this_01,0);
    *(byte *)(this_01 + *(int *)this) = (-bVar19 & 2U) + 0x2b;
LAB_00487cef:
    local_5c = 1;
    istreambuf_iterator<char,std::char_traits<char>>::operator++(this_01);
  }
  goto LAB_00487b15;
LAB_00488403:
  if ((psVar11[0x10] != (string)0x0) &&
     (psVar11 = *(string **)(local_2c[0] + -0xc), psVar11 != (string *)0x0)) {
    if ((!bVar2) && (!bVar4)) {
      if (psVar11 == (string *)0x3ffffffc) {
        local_5c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
      }
      local_5c = 1;
      in_stack_fffffeec = (string *)0x0;
      psVar10 = psVar11;
      std::string::_M_mutate((string *)local_2c,(uint)local_2c,(uint)psVar11,0);
      psVar11[local_2c[0]] = local_9c._0_1_;
    }
    cVar9 = std::__verify_grouping((char *)local_2c,(uint)psVar10,in_stack_fffffeec);
    if (cVar9 == '\0') {
      *puVar6 = *puVar6 | 4;
    }
  }
  uVar13 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar13 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar13 = (uint)*(byte *)param_2[2];
    }
    else {
      local_5c = 1;
      uVar13 = (**(code **)(*param_2 + 0x24))();
    }
    if (uVar13 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  psVar10 = (string *)&param_4;
  uVar14 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar14 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar14 = (uint)*(byte *)param_4[2];
    }
    else {
      local_5c = 1;
      uVar14 = (**(code **)(*param_4 + 0x24))();
      psVar10 = extraout_ECX_06;
    }
    if (uVar14 == 0xffffffff) {
      param_4 = (int *)0x0;
    }
  }
  uVar5 = param_3;
  piVar1 = param_2;
  bVar3 = false;
  if (uVar13 == 0xffffffff) {
    if (uVar14 != 0xffffffff) goto LAB_00488543;
  }
  else if (uVar14 == 0xffffffff) goto LAB_00488543;
  bVar3 = true;
LAB_00488543:
  if (bVar3) {
    *puVar6 = *puVar6 | 2;
  }
  local_5c = 0xffffffff;
  std::string::~string(psVar10);
  __Unwind_SjLj_Unregister();
  return CONCAT44(uVar5,piVar1);
}

