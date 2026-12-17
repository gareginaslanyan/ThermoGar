// rea decompile_all
// name: std::map<std::string,double,std::less<std::string>,std::allocator<std::pair<std::string_const,double>>>::operator[]
// address: 0x4a6c40
// body: available
// range: 0x4a6c40-0x4a6d54 inclusive
// range: 0x4a6da0-0x4a6de2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::map<std::string, double, std::less<std::string >, std::allocator<std::pair<std::string
   const, double> > >::operator[](std::string const&) */

int __thiscall
std::
map<std::string,double,std::less<std::string>,std::allocator<std::pair<std::string_const,double>>>::
operator[](map<std::string,double,std::less<std::string>,std::allocator<std::pair<std::string_const,double>>>
           *this,string *param_1)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  map<std::string,double,std::less<std::string>,std::allocator<std::pair<std::string_const,double>>>
  *this_00;
  map<std::string,double,std::less<std::string>,std::allocator<std::pair<std::string_const,double>>>
  *this_01;
  _Rb_tree_iterator<std::pair<std::string_const,double>> *this_02;
  _Rb_tree_iterator<std::pair<std::string_const,double>> *this_03;
  less<std::string> *this_04;
  _Rb_tree_iterator<std::pair<std::string_const,double>> *extraout_ECX;
  pair<std::string_const,double> *this_05;
  _Rb_tree_iterator<std::pair<std::string_const,double>> *extraout_ECX_00;
  _Rb_tree_iterator<std::pair<std::string_const,double>> *this_06;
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
  cVar2 = _Rb_tree_iterator<std::pair<std::string_const,double>>::operator==
                    (this_02,(_Rb_tree_iterator *)local_20);
  this_06 = this_03;
  if (cVar2 == '\0') {
    _Rb_tree_iterator<std::pair<std::string_const,double>>::operator*(this_03);
    local_25 = (string)key_comp();
    cVar2 = less<std::string>::operator()(this_04,&local_25,in_stack_00000008);
    this_06 = extraout_ECX;
    if (cVar2 == '\0') goto LAB_004a6cfb;
  }
  bVar1 = true;
LAB_004a6cfb:
  if (bVar1) {
    pair<std::string_const,double>::pair
              ((pair<std::string_const,double> *)this_06,local_3c,(double *)in_stack_00000008);
    local_2c = insert();
    local_20[0] = local_2c;
    pair<std::string_const,double>::~pair(this_05);
    this_06 = extraout_ECX_00;
  }
  iVar3 = _Rb_tree_iterator<std::pair<std::string_const,double>>::operator*(this_06);
  __Unwind_SjLj_Unregister();
  return iVar3 + 8;
}

