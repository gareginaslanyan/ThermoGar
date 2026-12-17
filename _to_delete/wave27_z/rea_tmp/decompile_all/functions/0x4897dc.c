// rea decompile_all
// name: std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_insert_int<long_long>
// address: 0x4897dc
// body: available
// range: 0x4897dc-0x489977 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ostreambuf_iterator<char, std::char_traits<char> > std::num_put<char,
   std::ostreambuf_iterator<char, std::char_traits<char> > >::_M_insert_int<long
   long>(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, long long)
   const */

undefined8 __thiscall
std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::_M_insert_int<long_long>
          (num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this,int *param_2,
          int *param_3,undefined4 param_4,char *param_5,char param_6,int param_7,int param_8)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this_00;
  num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this_01;
  ios_base *extraout_EDX;
  int *piVar4;
  int *piVar5;
  bool bVar6;
  bool bVar7;
  int *_Size;
  int iStack_60;
  int local_40 [2];
  int *local_38;
  int local_34;
  char local_2d;
  char *local_2c;
  int *local_28;
  int *local_24;
  undefined4 local_20;
  int local_1c;
  locale local_15 [5];
  
  local_28 = param_2;
  local_2c = param_5;
  local_2d = param_6;
  iStack_60 = 0x48980c;
  iVar2 = __use_cache<std::__numpunct_cache<char>>::operator()
                    ((__use_cache<std::__numpunct_cache<char>> *)this,local_15);
  local_34 = iVar2 + 0x26;
  _Size = local_40;
  bVar7 = param_8 < 0;
  if (bVar7) {
    bVar6 = param_7 != 0;
    param_7 = -param_7;
    param_8 = -(param_8 + (uint)bVar6);
  }
  local_38 = _Size;
  local_1c = __int_to_char<char,unsigned_long_long>
                       (_Size,param_7,param_8,local_34,*(undefined4 *)(local_2c + 0xc),bVar7);
  piVar5 = (int *)((int)local_40 - local_1c);
  piVar4 = piVar5;
  if (*(char *)(iVar2 + 0x10) != '\0') {
    __alloca((size_t)_Size);
    piVar4 = &iStack_60;
    _Size = local_28;
    _M_group_int(this_01,(char *)local_28,*(uint *)(iVar2 + 8),(char)*(undefined4 *)(iVar2 + 0xc),
                 (ios_base *)(int)*(char *)(iVar2 + 0x25),local_2c,(char *)piVar4,piVar5);
  }
  piVar5 = piVar4;
  if (local_1c < *(int *)(local_2c + 8)) {
    __alloca((size_t)_Size);
    piVar5 = &iStack_60;
    _M_pad(this_00,(char)local_28,(int)local_2d,extraout_EDX,local_2c,(char *)piVar5,piVar4);
  }
  iVar2 = local_1c;
  local_20 = param_4;
  uVar1 = local_20;
  local_20._0_1_ = (char)param_4;
  local_2c[8] = '\0';
  local_2c[9] = '\0';
  local_2c[10] = '\0';
  local_2c[0xb] = '\0';
  local_24 = param_3;
  if ((char)local_20 == '\0') {
    local_20 = uVar1;
    iVar3 = (**(code **)(*param_3 + 0x30))(param_3,piVar5,local_1c);
    if (iVar3 != iVar2) {
      local_20 = CONCAT31(local_20._1_3_,1);
    }
    param_3 = local_24;
    param_4 = local_20;
  }
  return CONCAT44(param_4,param_3);
}

