// rea decompile_all
// name: std::money_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_insert<false>
// address: 0x490fcc
// body: available
// range: 0x490fcc-0x491539 inclusive
// range: 0x49153c-0x49166a inclusive
// range: 0x491702-0x491727 inclusive
// range: 0x491771-0x4919e6 inclusive
// range: 0x4919ec-0x4919fc inclusive
// range: 0x491a12-0x491c49 inclusive
// range: 0x491c4c-0x491cc7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostreambuf_iterator<char, std::char_traits<char> > std::money_put<char,
   std::ostreambuf_iterator<char, std::char_traits<char> >
   >::_M_insert<false>(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&,
   char, std::string const&) const */

undefined8 __cdecl
std::money_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_insert<false>
          (undefined4 param_1,int *param_2,undefined4 param_3,string *param_4,string param_5,
          string *param_6)

{
  uint uVar1;
  undefined4 uVar2;
  string *psVar3;
  string *psVar4;
  id *this;
  string *extraout_ECX;
  string *this_00;
  string *extraout_ECX_00;
  string *extraout_ECX_01;
  string *extraout_ECX_02;
  string *this_01;
  __moneypunct_cache<char,false> *this_02;
  string *extraout_ECX_03;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *extraout_ECX_06;
  string *extraout_ECX_07;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *extraout_ECX_11;
  int extraout_EDX;
  bool bVar5;
  undefined1 auStackY_1cc [128];
  string asStack_130 [4];
  int *local_12c;
  undefined4 local_128;
  uint local_124;
  string *local_120;
  string *local_11c;
  uint local_118;
  uint local_114;
  string *local_110;
  uint local_10c;
  uint local_108;
  string local_101;
  int local_100;
  char local_f9;
  string *local_f8;
  uint local_f4;
  uint local_f0;
  undefined1 local_e9;
  string *local_e8;
  string *local_e4;
  string *local_e0;
  string local_d9;
  string *local_d8;
  string *local_d4;
  int local_d0;
  string *local_cc;
  uint local_c8;
  string *local_c4;
  string *local_c0;
  int local_bc;
  int local_b8;
  locale *local_b4;
  int local_b0;
  locale *local_a8;
  int local_a4;
  int local_a0;
  int local_9c;
  ctype *local_98;
  locale *local_94;
  string *local_90;
  string local_89;
  string *local_88;
  int *local_84;
  undefined4 local_80;
  int *local_7c;
  undefined4 local_78;
  undefined4 local_74 [2];
  undefined4 local_6c;
  code *local_58;
  undefined **local_54;
  undefined1 *local_50;
  undefined *local_4c;
  undefined1 *local_48;
  string *local_3c [4];
  int local_2c [4];
  undefined1 local_1c [12];
  
  local_48 = auStackY_1cc + 0x80;
  local_50 = local_1c;
  local_58 = ___gxx_personality_sj0;
  local_54 = &PTR_DAT_004b9840;
  local_88 = param_4;
  local_90 = param_6;
  local_89 = param_5;
  local_4c = &DAT_0049166c;
  __Unwind_SjLj_Register();
  local_6c = 0xffffffff;
  local_94 = (locale *)(local_88 + 0x6c);
  local_98 = use_facet<std::ctype<char>>(local_94);
  local_a0 = locale::id::_M_id(this);
  local_a4 = *(int *)(*(int *)(local_88 + 0x6c) + 0xc);
  if (*(int *)(local_a4 + local_a0 * 4) == 0) {
    local_a8 = (locale *)0x0;
    local_6c = 6;
    local_a8 = operator_new(0x44);
    local_a8[0x11] = (locale)0x0;
    local_a8[0x12] = (locale)0x0;
    *(undefined4 *)(local_a8 + 0x30) = 0;
    *(undefined4 *)(local_a8 + 0x34) = 0;
    *(undefined4 *)(local_a8 + 4) = 0;
    *(undefined ***)local_a8 = &PTR____moneypunct_cache_004c6608;
    *(undefined4 *)(local_a8 + 8) = 0;
    *(undefined4 *)(local_a8 + 0xc) = 0;
    local_a8[0x10] = (locale)0x0;
    *(undefined4 *)(local_a8 + 0x14) = 0;
    *(undefined4 *)(local_a8 + 0x18) = 0;
    *(undefined4 *)(local_a8 + 0x1c) = 0;
    *(undefined4 *)(local_a8 + 0x20) = 0;
    *(undefined4 *)(local_a8 + 0x24) = 0;
    *(undefined4 *)(local_a8 + 0x28) = 0;
    *(undefined4 *)(local_a8 + 0x2c) = 0;
    local_a8[0x43] = (locale)0x0;
    __moneypunct_cache<char,false>::_M_cache(this_02,local_a8);
    local_b0 = *(int *)local_94;
    local_b4 = local_a8;
    local_b8 = local_a0;
    local_6c = 3;
    __gnu_cxx::__atomic_add((int *)(local_a8 + 4),1);
    *(locale **)(*(int *)(local_b0 + 0xc) + local_b8 * 4) = local_b4;
  }
  local_9c = *(int *)(local_a4 + local_a0 * 4);
  local_c0 = *(string **)local_90;
  local_bc = local_9c + 0x38;
  if (*(string *)(local_9c + 0x38) == *local_c0) {
    local_74[0] = *(undefined4 *)(local_9c + 0x34);
    local_c4 = *(string **)(local_9c + 0x24);
    local_c8 = *(uint *)(local_9c + 0x28);
    local_c0 = local_c0 + (*(int *)(*(int *)local_90 + -0xc) != 0);
  }
  else {
    local_74[0] = *(undefined4 *)(local_9c + 0x30);
    local_c4 = *(string **)(local_9c + 0x1c);
    local_c8 = *(uint *)(local_9c + 0x20);
  }
  psVar4 = local_90;
  local_cc = local_c0;
  if ((local_c0 < local_c0 + *(int *)(*(int *)local_90 + -0xc)) &&
     (psVar4 = *(string **)(local_98 + 0x18), ((byte)psVar4[(uint)(byte)*local_c0 * 2] & 4) != 0)) {
    do {
      local_cc = local_cc + 1;
      if (local_c0 + *(int *)(*(int *)local_90 + -0xc) <= local_cc) break;
    } while ((*(ushort *)(psVar4 + (uint)(byte)*local_cc * 2) & 4) != 0);
  }
  local_cc = local_cc + -(int)local_c0;
  if (local_cc == (string *)0x0) goto LAB_004914fc;
  local_6c = 0xffffffff;
  std::string::string(psVar4);
  local_6c = 2;
  psVar4 = (string *)local_2c;
  local_d0 = (int)local_cc * 2;
  std::string::reserve(psVar4,(uint)psVar4);
  local_d4 = local_cc + -*(int *)(local_9c + 0x2c);
  if (0 < (int)local_d4) {
    if (*(int *)(local_9c + 0x2c) < 0) {
      local_d4 = local_cc;
    }
    if (*(int *)(local_9c + 0xc) == 0) {
      local_6c = 2;
      psVar4 = local_c0;
      psVar3 = local_c0;
    }
    else {
      __alloca((size_t)psVar4);
      local_d8 = asStack_130;
      local_6c = 2;
      __add_grouping<char>
                ((char *)local_d8,*(char *)(extraout_EDX + 0x12),*(char **)(extraout_EDX + 8),
                 *(uint *)(extraout_EDX + 0xc),(char *)local_c0,(char *)(local_c0 + (int)local_d4));
      psVar4 = extraout_ECX;
      psVar3 = local_d8;
    }
    std::string::assign(psVar4,(char *)local_2c,(uint)psVar3);
  }
  if (0 < *(int *)(local_9c + 0x2c)) {
    local_d9 = *(string *)(local_9c + 0x11);
    local_e4 = (string *)0x3ffffffc;
    local_e0 = *(string **)(local_2c[0] + -0xc);
    if (local_e0 == (string *)0x3ffffffc) {
      local_6c = 2;
      __throw_length_error("basic_string::_M_replace_aux");
    }
    local_6c = 2;
    std::string::_M_mutate(local_e0,(uint)local_2c,(uint)local_e0,0);
    local_e0[local_2c[0]] = local_d9;
    if ((int)local_d4 < 0) {
      psVar4 = (string *)-(int)local_d4;
      local_e9 = *(undefined1 *)(local_bc + 1);
      local_f0 = *(uint *)(local_2c[0] + -0xc);
      local_e4 = local_e4 + -local_f0;
      local_e8 = psVar4;
      if (local_e4 < psVar4) {
        local_6c = 2;
        __throw_length_error("basic_string::_M_replace_aux");
        psVar4 = extraout_ECX_08;
      }
      psVar3 = local_e8;
      uVar1 = local_f0;
      local_6c = 2;
      std::string::_M_mutate(psVar4,(uint)local_2c,local_f0,0);
      psVar4 = extraout_ECX_09;
      if (psVar3 == (string *)0x1) {
        *(undefined1 *)(local_2c[0] + uVar1) = local_e9;
      }
      else if (local_e8 != (string *)0x0) {
        local_f0 = local_f0 + local_2c[0];
        memset();
        psVar4 = extraout_ECX_11;
      }
      psVar3 = local_c0;
    }
    else {
      psVar4 = local_d4;
      psVar3 = local_c0 + (int)local_d4;
    }
    local_6c = 2;
    std::string::append(psVar4,(char *)local_2c,(uint)psVar3);
  }
  local_f4 = *(uint *)(local_88 + 0xc) & 0xb0;
  local_cc = (string *)(local_c8 + *(int *)(local_2c[0] + -0xc));
  if ((*(uint *)(local_88 + 0xc) & 0x200) != 0) {
    local_cc = local_cc + *(int *)(local_9c + 0x18);
  }
  local_6c = 2;
  std::string::string((string *)local_3c);
  local_6c = 1;
  std::string::reserve(this_00,(uint)local_3c);
  local_f8 = *(string **)(local_88 + 8);
  local_f9 = local_f4 == 0x10 && local_cc < local_f8;
  local_100 = 0;
  psVar4 = extraout_ECX_00;
  do {
    switch(*(undefined1 *)((int)local_74 + local_100)) {
    case 0:
      if (local_f9 != '\0') {
        local_118 = (int)local_f8 - (int)local_cc;
        local_11c = *(string **)(local_3c[0] + -0xc);
        if (0x3ffffffcU - (int)local_11c < local_118) {
          local_6c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
        }
        local_6c = 1;
        std::string::_M_mutate(local_11c,(uint)local_3c,(uint)local_11c,0);
        if (local_118 == 1) {
          local_3c[0][(int)local_11c] = local_89;
          psVar4 = local_11c;
        }
        else {
          psVar4 = extraout_ECX_05;
          if (local_118 != 0) {
            local_11c = local_11c + (int)local_3c[0];
LAB_00491915:
            memset();
            psVar4 = extraout_ECX_06;
          }
        }
      }
      break;
    case 1:
      if (local_f9 == '\0') {
        local_114 = *(uint *)(local_3c[0] + -0xc);
        if (local_114 == 0x3ffffffc) {
          local_6c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
        }
        local_6c = 1;
        std::string::_M_mutate((string *)local_3c,(uint)local_3c,local_114,0);
        local_3c[0][local_114] = local_89;
        psVar4 = extraout_ECX_10;
      }
      else {
        local_10c = (int)local_f8 - (int)local_cc;
        local_110 = *(string **)(local_3c[0] + -0xc);
        if (0x3ffffffcU - (int)local_110 < local_10c) {
          local_6c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
        }
        local_6c = 1;
        std::string::_M_mutate(local_110,(uint)local_3c,(uint)local_110,0);
        if (local_10c == 1) {
          local_3c[0][(int)local_110] = local_89;
          psVar4 = local_110;
        }
        else {
          psVar4 = extraout_ECX_07;
          if (local_10c != 0) {
            local_110 = local_110 + (int)local_3c[0];
            goto LAB_00491915;
          }
        }
      }
      break;
    case 2:
      psVar4 = local_88;
      if (((byte)local_88[0xd] & 2) != 0) {
        local_6c = 1;
        std::string::append(local_88,(char *)local_3c,*(uint *)(local_9c + 0x14));
        psVar4 = extraout_ECX_04;
      }
      break;
    case 3:
      if (local_c8 != 0) {
        local_101 = *local_c4;
        local_108 = *(uint *)(local_3c[0] + -0xc);
        if (local_108 == 0x3ffffffc) {
          local_6c = 1;
          __throw_length_error("basic_string::_M_replace_aux");
        }
        local_6c = 1;
        std::string::_M_mutate((string *)local_3c,(uint)local_3c,local_108,0);
        local_3c[0][local_108] = local_101;
        psVar4 = extraout_ECX_03;
      }
      break;
    case 4:
      local_6c = 1;
      std::string::append(psVar4,(string *)local_3c);
      psVar4 = extraout_ECX_01;
    }
    local_100 = local_100 + 1;
  } while (local_100 < 4);
  if (1 < local_c8) {
    local_6c = 1;
    std::string::append(psVar4,(char *)local_3c,(uint)(local_c4 + 1));
  }
  local_cc = *(string **)(local_3c[0] + -0xc);
  if (local_cc < local_f8) {
    if (local_f4 == 0x20) {
      local_120 = local_f8 + -(int)local_cc;
      if ((string *)(0x3ffffffc - (int)local_cc) < local_120) {
        local_6c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
      }
      psVar4 = local_cc;
      local_6c = 1;
      std::string::_M_mutate(local_120,(uint)local_3c,(uint)local_cc,0);
      if (local_120 == (string *)0x1) {
        local_3c[0][(int)psVar4] = local_89;
      }
      else if (local_120 != (string *)0x0) {
        local_cc = local_cc + (int)local_3c[0];
        goto LAB_00491c40;
      }
    }
    else {
      local_124 = (int)local_f8 - (int)local_cc;
      if (0x3ffffffcU - (int)local_cc < local_124) {
        local_6c = 1;
        __throw_length_error("basic_string::_M_replace_aux");
      }
      local_6c = 1;
      std::string::_M_mutate((string *)local_3c,(uint)local_3c,0,0);
      if (local_124 == 1) {
        *local_3c[0] = local_89;
      }
      else if (local_124 != 0) {
LAB_00491c40:
        memset();
      }
    }
    local_cc = local_f8;
  }
  psVar4 = local_cc;
  local_78 = param_3;
  uVar2 = local_78;
  local_78._0_1_ = (char)param_3;
  bVar5 = (char)local_78 == '\0';
  local_7c = param_2;
  local_78 = uVar2;
  if (bVar5) {
    local_6c = 1;
    psVar3 = (string *)(**(code **)(*param_2 + 0x30))();
    local_3c[0] = extraout_ECX_02;
    if (psVar3 != psVar4) {
      local_78 = CONCAT31(local_78._1_3_,1);
    }
  }
  local_6c = 2;
  local_84 = local_7c;
  local_80 = local_78;
  uVar2 = local_80;
  param_2 = local_7c;
  local_80._0_1_ = (undefined1)local_78;
  param_3 = CONCAT31(param_3._1_3_,(undefined1)local_80);
  local_80 = uVar2;
  std::string::~string(local_3c[0]);
  local_6c = 0xffffffff;
  std::string::~string(this_01);
LAB_004914fc:
  *(undefined4 *)(local_88 + 8) = 0;
  local_128 = param_3;
  local_12c = param_2;
  __Unwind_SjLj_Unregister();
  return CONCAT44(local_128,local_12c);
}

