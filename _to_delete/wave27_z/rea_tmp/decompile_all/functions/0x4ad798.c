// rea decompile_all
// name: std::_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>::_M_insert
// address: 0x4ad798
// body: available
// range: 0x4ad798-0x4ad855 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::_Rb_tree<std::string, std::pair<std::string const, std::string >,
   std::_Select1st<std::pair<std::string const, std::string > >, std::less<std::string >,
   std::allocator<std::pair<std::string const, std::string > >
   >::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, std::pair<std::string const,
   std::string > const&) */

undefined4 __thiscall
std::
_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
::_M_insert(_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
            *this,_Rb_tree_node_base *param_1,_Rb_tree_node_base *param_2,pair *param_3)

{
  char cVar1;
  pair *ppVar2;
  string *psVar3;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_00;
  _Select1st<std::pair<std::string_const,std::string>> *this_01;
  less<std::string> *this_02;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_03;
  bool local_15;
  undefined4 local_14;
  pair local_e;
  bool local_d;
  _Rb_tree_node_base *local_c;
  
  local_c = (_Rb_tree_node_base *)_M_create_node(this,(pair *)param_1);
  local_15 = false;
  if ((param_2 == (_Rb_tree_node_base *)0x0) &&
     (ppVar2 = (pair *)_M_end(this_00), ppVar2 != param_3)) {
    _S_key((_Rb_tree_node_base *)param_3);
    psVar3 = (string *)
             _Select1st<std::pair<std::string_const,std::string>>::operator()(this_01,&local_e);
    cVar1 = less<std::string>::operator()(this_02,(string *)param_1,psVar3);
    if (cVar1 == '\0') goto LAB_004ad80a;
  }
  local_15 = true;
LAB_004ad80a:
  local_d = local_15;
  _Rb_tree_insert_and_rebalance(local_15,local_c,(_Rb_tree_node_base *)param_3,param_1 + 4);
  *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>>::_Rb_tree_iterator
            (this_03,(_Rb_tree_node *)&local_14);
  return local_14;
}

