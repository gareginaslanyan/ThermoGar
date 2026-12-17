// rea decompile_all
// name: std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get
// address: 0x488aec
// body: available
// range: 0x488aec-0x488cd8 inclusive
// range: 0x488cdc-0x488e2d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::num_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::do_get(std::istreambuf_iterator<char, std::char_traits<char> >, std::istreambuf_iterator<char,
   std::char_traits<char> >, std::ios_base&, std::_Ios_Iostate&, bool&) const */

int * __cdecl
std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get
          (undefined4 param_1,int *param_2,uint param_3,int *param_4,uint param_5,int param_6,
          uint *param_7,__use_cache<std::__numpunct_cache<char>> *param_8)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX;
  istreambuf_iterator<char,std::char_traits<char>> *this;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_00;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_01;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_02;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_03;
  istreambuf_iterator<char,std::char_traits<char>> *extraout_ECX_04;
  uint uVar5;
  bool bVar6;
  bool bVar7;
  locale local_15;
  uint local_14;
  
  if ((*(byte *)(param_6 + 0xc) & 1) == 0) {
    local_14 = 0xffffffff;
    piVar1 = (int *)_M_extract_int<long>
                              (param_1,param_2,param_3,param_4,param_5,param_6,param_7,&local_14);
    if (local_14 < 2) {
      *param_8 = (__use_cache<std::__numpunct_cache<char>>)(local_14 != 0);
      return piVar1;
    }
    *param_7 = *param_7 | 4;
    return piVar1;
  }
  param_6 = param_6 + 0x6c;
  iVar2 = __use_cache<std::__numpunct_cache<char>>::operator()(param_8,&local_15);
  bVar6 = true;
  bVar7 = true;
  uVar5 = 0;
  this = extraout_ECX;
  while( true ) {
    uVar3 = 0xffffffff;
    if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
      if ((byte *)param_2[2] < (byte *)param_2[3]) {
        uVar3 = (uint)*(byte *)param_2[2];
      }
      else {
        uVar3 = (**(code **)(*param_2 + 0x24))(param_2,param_6);
        this = extraout_ECX_02;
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
        this = extraout_ECX_01;
      }
      if (uVar4 == 0xffffffff) {
        param_4 = (int *)0x0;
      }
    }
    if (uVar3 != 0xffffffff) break;
    if (uVar4 == 0xffffffff) goto LAB_00488cf1;
LAB_00488c1a:
    if (bVar6) {
      if (*(uint *)(iVar2 + 0x20) <= uVar5) goto LAB_00488cf1;
      uVar3 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar3 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
          this = extraout_ECX_04;
        }
        if (uVar3 == 0xffffffff) {
          param_2 = (int *)0x0;
        }
      }
      bVar6 = (char)uVar3 == *(char *)(*(int *)(iVar2 + 0x1c) + uVar5);
    }
    if (bVar7) {
      if (*(uint *)(iVar2 + 0x18) <= uVar5) goto LAB_00488cf1;
      uVar3 = 0xffffffff;
      if ((param_2 != (int *)0x0) && (uVar3 = param_3, param_3 == 0xffffffff)) {
        if ((byte *)param_2[2] < (byte *)param_2[3]) {
          uVar3 = (uint)*(byte *)param_2[2];
        }
        else {
          uVar3 = (**(code **)(*param_2 + 0x24))(param_2);
          this = extraout_ECX_03;
        }
        if (uVar3 == 0xffffffff) {
          param_2 = (int *)0x0;
        }
      }
      bVar7 = (char)uVar3 == *(char *)(*(int *)(iVar2 + 0x14) + uVar5);
    }
    if ((!bVar6) && (!bVar7)) goto LAB_00488d33;
    uVar5 = uVar5 + 1;
    istreambuf_iterator<char,std::char_traits<char>>::operator++(this);
    this = extraout_ECX_00;
  }
  if (uVar4 == 0xffffffff) goto LAB_00488c1a;
LAB_00488cf1:
  if ((bVar6) && (*(uint *)(iVar2 + 0x20) == uVar5)) {
    *param_8 = (__use_cache<std::__numpunct_cache<char>>)0x0;
    goto LAB_00488d39;
  }
  if ((bVar7) && (*(uint *)(iVar2 + 0x18) == uVar5)) {
    *param_8 = (__use_cache<std::__numpunct_cache<char>>)0x1;
    goto LAB_00488d39;
  }
LAB_00488d33:
  *param_7 = *param_7 | 4;
LAB_00488d39:
  uVar5 = 0xffffffff;
  if ((param_2 != (int *)0x0) && (uVar5 = param_3, param_3 == 0xffffffff)) {
    if ((byte *)param_2[2] < (byte *)param_2[3]) {
      uVar5 = (uint)*(byte *)param_2[2];
    }
    else {
      uVar5 = (**(code **)(*param_2 + 0x24))(param_2);
    }
    if (uVar5 == 0xffffffff) {
      param_2 = (int *)0x0;
    }
  }
  uVar3 = 0xffffffff;
  if ((param_4 != (int *)0x0) && (uVar3 = param_5, param_5 == 0xffffffff)) {
    if ((byte *)param_4[2] < (byte *)param_4[3]) {
      uVar3 = (uint)*(byte *)param_4[2];
    }
    else {
      uVar3 = (**(code **)(*param_4 + 0x24))(param_4);
    }
  }
  bVar6 = false;
  if (uVar5 == 0xffffffff) {
    if (uVar3 != 0xffffffff) goto LAB_00488da9;
  }
  else if (uVar3 == 0xffffffff) goto LAB_00488da9;
  bVar6 = true;
LAB_00488da9:
  if (bVar6) {
    *param_7 = *param_7 | 2;
  }
  return param_2;
}

