// rea decompile_all
// name: std::_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>::lower_bound
// address: 0x4acf0c
// body: available
// range: 0x4acf0c-0x4acf97 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::_Rb_tree<std::string, std::pair<std::string const, std::string >,
   std::_Select1st<std::pair<std::string const, std::string > >, std::less<std::string >,
   std::allocator<std::pair<std::string const, std::string > > >::lower_bound(std::string const&) */

undefined4 __thiscall
std::
_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
::lower_bound(_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
              *this,string *param_1)

{
  char cVar1;
  string *psVar2;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_00;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_01;
  less<std::string> *this_02;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX_00;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX_01;
  undefined4 local_10;
  _Rb_tree_node_base *local_c;
  _Rb_tree_node *local_8;
  
  local_8 = (_Rb_tree_node *)_M_begin(this);
  local_c = (_Rb_tree_node_base *)_M_end(this_00);
  this_01 = extraout_ECX;
  while (local_8 != (_Rb_tree_node *)0x0) {
    psVar2 = (string *)_S_key(local_8);
    cVar1 = less<std::string>::operator()(this_02,param_1,psVar2);
    if (cVar1 == '\0') {
      local_c = (_Rb_tree_node_base *)local_8;
      local_8 = (_Rb_tree_node *)_S_left((_Rb_tree_node_base *)local_8);
      this_01 = extraout_ECX_00;
    }
    else {
      local_8 = (_Rb_tree_node *)_S_right((_Rb_tree_node_base *)local_8);
      this_01 = extraout_ECX_01;
    }
  }
  _Rb_tree_iterator<std::pair<std::string_const,std::string>>::_Rb_tree_iterator
            (this_01,(_Rb_tree_node *)&local_10);
  return local_10;
}

