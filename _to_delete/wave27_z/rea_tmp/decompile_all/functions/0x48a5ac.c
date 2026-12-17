// rea decompile_all
// name: std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::do_put
// address: 0x48a5ac
// body: available
// range: 0x48a5ac-0x48a6aa inclusive
// range: 0x48a6ac-0x48a709 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::num_put<char, std::ostreambuf_iterator<char, std::char_traits<char> >
   >::do_put(std::ostreambuf_iterator<char, std::char_traits<char> >, std::ios_base&, char, bool)
   const */

undefined8 __thiscall
std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::do_put
          (num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this,
          undefined4 param_2,int *param_3,undefined4 param_4,char *param_5,char param_6,char param_7
          )

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>> *this_00;
  undefined1 extraout_DL;
  ios_base *extraout_EDX;
  locale *_Size;
  char acStack_40 [11];
  char local_35;
  undefined1 local_30;
  int *local_2c;
  undefined4 local_28;
  int local_24;
  locale local_1d [13];
  
  local_35 = param_6;
  if ((param_5[0xc] & 1U) == 0) {
    uVar1 = _M_insert_int<long>(this,param_2,param_3,param_4,param_5,(int)param_6,param_7);
    param_4 = CONCAT31(param_4._1_3_,extraout_DL);
    return CONCAT44(param_4,uVar1);
  }
  _Size = local_1d;
  iVar2 = __use_cache<std::__numpunct_cache<char>>::operator()
                    ((__use_cache<std::__numpunct_cache<char>> *)this,_Size);
  if (param_7 == '\0') {
    pcVar4 = *(char **)(iVar2 + 0x1c);
    local_24 = *(int *)(iVar2 + 0x20);
    if (*(int *)(param_5 + 8) <= local_24) goto LAB_0048a649;
  }
  else {
    pcVar4 = *(char **)(iVar2 + 0x14);
    local_24 = *(int *)(iVar2 + 0x18);
    if (*(int *)(param_5 + 8) <= local_24) goto LAB_0048a649;
  }
  __alloca((size_t)_Size);
  pcVar4 = acStack_40;
  _M_pad(this_00,(char)param_2,(int)local_35,extraout_EDX,param_5,pcVar4,(int *)this_00);
LAB_0048a649:
  iVar2 = local_24;
  param_5[8] = '\0';
  param_5[9] = '\0';
  param_5[10] = '\0';
  param_5[0xb] = '\0';
  local_28 = param_4;
  uVar1 = local_28;
  local_28._0_1_ = (char)param_4;
  local_2c = param_3;
  if ((char)local_28 == '\0') {
    local_28 = uVar1;
    iVar3 = (**(code **)(*param_3 + 0x30))(param_3,pcVar4,local_24);
    if (iVar3 != iVar2) {
      local_28 = 1;
    }
    param_3 = local_2c;
    uVar1 = local_28;
  }
  local_30 = (undefined1)uVar1;
  param_4 = CONCAT31(param_4._1_3_,local_30);
  return CONCAT44(param_4,param_3);
}

