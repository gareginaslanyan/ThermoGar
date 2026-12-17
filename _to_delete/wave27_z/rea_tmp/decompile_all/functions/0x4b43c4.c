// rea decompile_all
// name: std::find<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,std::string>
// address: 0x4b43c4
// body: available
// range: 0x4b43c4-0x4b459a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __gnu_cxx::__normal_iterator<std::string*, std::vector<std::string, std::allocator<std::string >
   > > std::find<__gnu_cxx::__normal_iterator<std::string*, std::vector<std::string,
   std::allocator<std::string > > >, std::string >(__gnu_cxx::__normal_iterator<std::string*,
   std::vector<std::string, std::allocator<std::string > > >,
   __gnu_cxx::__normal_iterator<std::string*, std::vector<std::string, std::allocator<std::string >
   > >, std::string const&, std::random_access_iterator_tag) */

undefined4
std::
find<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,std::string>
          (undefined4 param_1,undefined4 param_2,string *param_3)

{
  bool bVar1;
  string *psVar2;
  int iVar3;
  __normal_iterator *in_ECX;
  __normal_iterator *extraout_ECX;
  __normal_iterator *this;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_00;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_01;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_02;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_03;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_04;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_05;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_06;
  __normal_iterator *extraout_ECX_00;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_07;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_08;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
  *extraout_ECX_01;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *p_Var4;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_09;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
  *extraout_ECX_02;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_10;
  __normal_iterator *in_EDX;
  __normal_iterator *p_Var5;
  __normal_iterator *extraout_EDX;
  undefined8 uVar6;
  int local_8;
  
  uVar6 = __gnu_cxx::operator-(in_ECX,in_EDX);
  p_Var5 = (__normal_iterator *)((ulonglong)uVar6 >> 0x20);
  this = extraout_ECX;
  for (local_8 = (int)uVar6 >> 2; 0 < local_8; local_8 = local_8 + -1) {
    psVar2 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*((__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
                        *)this);
    bVar1 = operator==(psVar2,param_3);
    if (bVar1) {
      return param_1;
    }
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_00);
    psVar2 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_01);
    bVar1 = operator==(psVar2,param_3);
    if (bVar1) {
      return param_1;
    }
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_02);
    psVar2 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_03);
    bVar1 = operator==(psVar2,param_3);
    if (bVar1) {
      return param_1;
    }
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_04);
    psVar2 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_05);
    bVar1 = operator==(psVar2,param_3);
    if (bVar1) {
      return param_1;
    }
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_06);
    this = extraout_ECX_00;
    p_Var5 = extraout_EDX;
  }
  iVar3 = __gnu_cxx::operator-(this,p_Var5);
  p_Var4 = this_07;
  if (iVar3 != 2) {
    if (iVar3 < 3) {
      if (iVar3 != 1) {
        return param_2;
      }
      goto LAB_004b455f;
    }
    if (iVar3 != 3) {
      return param_2;
    }
    psVar2 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_07);
    bVar1 = operator==(psVar2,param_3);
    if (bVar1) {
      return param_1;
    }
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_08);
    p_Var4 = extraout_ECX_01;
  }
  psVar2 = (string *)
           __gnu_cxx::
           __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
           operator*(p_Var4);
  bVar1 = operator==(psVar2,param_3);
  if (bVar1) {
    return param_1;
  }
  __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
  operator++(this_09);
  p_Var4 = extraout_ECX_02;
LAB_004b455f:
  psVar2 = (string *)
           __gnu_cxx::
           __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
           operator*(p_Var4);
  bVar1 = operator==(psVar2,param_3);
  if (bVar1) {
    return param_1;
  }
  __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
  operator++(this_10);
  return param_2;
}

