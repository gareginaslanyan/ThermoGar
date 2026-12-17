// rea decompile_all
// name: std::map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>::operator[]
// address: 0x4a68f0
// body: available
// range: 0x4a68f0-0x4a6a20 inclusive
// range: 0x4a6a61-0x4a6a74 inclusive
// range: 0x4a6ab4-0x4a6af6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::map<std::string, std::string, std::less<std::string >, std::allocator<std::pair<std::string
   const, std::string > > >::operator[](std::string const&) */

int __thiscall
std::
map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
::operator[](map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
             *this,string *param_1)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_00;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_01;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_02;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_03;
  less<std::string> *this_04;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX;
  pair<std::string_const,std::string> *this_05;
  string *this_06;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX_00;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_07;
  string *in_stack_00000008;
  string local_3c [16];
  undefined4 local_2c;
  string local_25;
  undefined4 local_24;
  undefined4 local_20 [4];
  
  __Unwind_SjLj_Register();
  local_20[0] = lower_bound(this_00,param_1);
  bVar1 = false;
  local_24 = end(this_01);
  cVar2 = _Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator==
                    (this_02,(_Rb_tree_iterator *)local_20);
  this_07 = this_03;
  if (cVar2 == '\0') {
    _Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator*(this_03);
    local_25 = (string)key_comp();
    cVar2 = less<std::string>::operator()(this_04,&local_25,in_stack_00000008);
    this_07 = extraout_ECX;
    if (cVar2 == '\0') goto LAB_004a69b7;
  }
  bVar1 = true;
LAB_004a69b7:
  if (bVar1) {
    std::string::string((string *)this_07);
    pair<std::string_const,std::string>::pair(local_3c,in_stack_00000008);
    local_2c = insert();
    local_20[0] = local_2c;
    pair<std::string_const,std::string>::~pair(this_05);
    std::string::~string(this_06);
    this_07 = extraout_ECX_00;
  }
  iVar3 = _Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator*(this_07);
  __Unwind_SjLj_Unregister();
  return iVar3 + 4;
}

