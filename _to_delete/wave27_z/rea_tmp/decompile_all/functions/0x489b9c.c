// rea decompile_all
// name: std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_insert_float<double>
// address: 0x489b9c
// body: available
// range: 0x489b9c-0x489f1b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostreambuf_iterator<char, std::char_traits<char> > std::num_put<char,
   std::ostreambuf_iterator<char, std::char_traits<char> >
   >::_M_insert_float<double>(std::ostreambuf_iterator<char, std::char_traits<char> >,
   std::ios_base&, char, char, double) const */

undefined8 __cdecl
std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_insert_float<double>
          (ctype<char> *param_1,int *param_2,undefined4 param_3,ios_base *param_4,byte param_5,
          char param_6,undefined8 param_7)

{
  ctype cVar1;
  ctype *pcVar2;
  uint uVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this;
  num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this_00;
  int extraout_EDX;
  ios_base *extraout_EDX_00;
  char *extraout_EDX_01;
  ctype *pcVar7;
  ctype *pcVar8;
  undefined1 uVar9;
  locale *plVar10;
  ctype<char> **_Size;
  ctype<char> *_Size_00;
  ctype<char> *pcVar11;
  undefined4 uVar12;
  int in_stack_fffffe90;
  ctype<char> *local_160;
  int **local_15c;
  int local_158;
  locale *local_154;
  byte local_14d;
  ios_base *local_14c;
  ctype<char> *local_148;
  int *local_144;
  undefined4 local_140;
  int local_13c;
  undefined4 local_138;
  undefined4 local_134;
  locale local_12d;
  ctype local_12c [256];
  char local_2c [28];
  
  local_148 = param_1;
  plVar10 = &local_12d;
  local_14c = param_4;
  local_154 = (locale *)(param_4 + 0x6c);
  local_14d = param_5;
  local_158 = __use_cache<std::__numpunct_cache<char>>::operator()
                        ((__use_cache<std::__numpunct_cache<char>> *)(uint)param_5,plVar10);
  local_15c = *(int ***)(local_14c + 4);
  if ((int)local_15c < 0) {
    local_15c = (int **)0x6;
  }
  __alloca((size_t)plVar10);
  _Size = &local_160;
  __num_base::_S_format_float(local_14c,local_2c,param_6);
  local_134 = locale::facet::_S_get_c_locale();
  uVar12 = (undefined4)((ulonglong)param_7 >> 0x20);
  local_13c = __convert_from_v<double>
                        ((char *)_Size,0x2d,local_2c,(double)CONCAT44(&local_134,uVar12),local_15c,
                         in_stack_fffffe90);
  if (0x2c < local_13c) {
    iVar6 = local_13c + 1;
    __alloca((size_t)_Size);
    local_138 = locale::facet::_S_get_c_locale();
    local_13c = __convert_from_v<double>
                          ((char *)&local_160,iVar6,local_2c,(double)CONCAT44(&local_138,uVar12),
                           local_15c,in_stack_fffffe90);
  }
  plVar10 = local_154;
  pcVar2 = use_facet<std::ctype<char>>(local_154);
  __alloca((size_t)plVar10);
  pcVar11 = (ctype<char> *)&local_160;
  local_160 = (ctype<char> *)&local_160;
  ctype<char>::widen((ctype<char> *)&local_160,(char *)pcVar2,(char *)&local_160,
                     (char *)((int)&local_160 + extraout_EDX));
  uVar3 = 0;
  if (pcVar2[0x1c] == (ctype)0x0) {
    do {
      local_12c[uVar3] = SUB41(uVar3,0);
      uVar3 = uVar3 + 1;
      uVar9 = uVar3 == 0xff;
    } while (uVar3 < 0x100);
    pcVar8 = pcVar2 + 0x1d;
    pcVar11 = (ctype<char> *)pcVar8;
    (**(code **)(*(int *)pcVar2 + 0x1c))(pcVar2,local_12c,local_2c,pcVar8);
    pcVar2[0x1c] = (ctype)0x1;
    iVar6 = 0x100;
    pcVar7 = local_12c;
    do {
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      uVar9 = *pcVar7 == *pcVar8;
      pcVar7 = pcVar7 + 1;
      pcVar8 = pcVar8 + 1;
    } while ((bool)uVar9);
    if (!(bool)uVar9) {
      pcVar2[0x1c] = (ctype)0x2;
    }
    cVar1 = (ctype)(**(code **)(*(int *)pcVar2 + 0x18))(pcVar2,0x2e);
  }
  else {
    cVar1 = pcVar2[0x4b];
  }
  iVar6 = local_13c;
  uVar9 = *(undefined1 *)(local_158 + 0x24);
  _Size_00 = (ctype<char> *)&local_160;
  puVar4 = (undefined1 *)memchr((ctype<char> *)&local_160,(int)(char)cVar1,local_13c,pcVar11);
  if (puVar4 != (undefined1 *)0x0) {
    *puVar4 = uVar9;
    iVar6 = local_13c;
  }
  if (*(char *)(local_158 + 0x10) != '\0') {
    __alloca((size_t)_Size_00);
    _Size_00 = local_148;
    _M_group_float(this_00,(char *)local_148,*(uint *)(this_00 + 8),
                   (char)*(undefined4 *)(this_00 + 0xc),(char *)(int)(char)this_00[0x25],
                   extraout_EDX_01,(char *)&local_160,(int *)&local_160);
    iVar6 = local_13c;
    local_160 = (ctype<char> *)&local_160;
  }
  if (iVar6 < *(int *)(local_14c + 8)) {
    __alloca((size_t)_Size_00);
    _M_pad(this,(char)local_148,(int)(char)local_14d,extraout_EDX_00,(char *)this,(char *)&local_160
           ,(int *)local_160);
    iVar6 = local_13c;
    local_160 = (ctype<char> *)&local_160;
  }
  local_140 = param_3;
  uVar12 = local_140;
  local_140._0_1_ = (char)param_3;
  *(undefined4 *)(local_14c + 8) = 0;
  local_144 = param_2;
  if ((char)local_140 == '\0') {
    local_140 = uVar12;
    iVar5 = (**(code **)(*param_2 + 0x30))(param_2,local_160,iVar6);
    if (iVar5 != iVar6) {
      local_140 = CONCAT31(local_140._1_3_,1);
    }
    param_2 = local_144;
    param_3 = local_140;
  }
  return CONCAT44(param_3,param_2);
}

