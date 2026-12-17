// rea decompile_all
// name: std::_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>::insert_unique
// address: 0x4ad030
// body: available
// range: 0x4ad030-0x4ad218 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::_Rb_tree<std::string, std::pair<std::string const, std::string >,
   std::_Select1st<std::pair<std::string const, std::string > >, std::less<std::string >,
   std::allocator<std::pair<std::string const, std::string > >
   >::insert_unique(std::pair<std::string const, std::string > const&) */

undefined8 __thiscall
std::
_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
::insert_unique(_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                *this,pair *param_1)

{
  char cVar1;
  string *psVar2;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_00;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX;
  _Select1st<std::pair<std::string_const,std::string>> *this_01;
  less<std::string> *this_02;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX_00;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *extraout_ECX_01;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_03;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_04;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_05;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_06;
  pair<std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>,bool> *this_07;
  _Select1st<std::pair<std::string_const,std::string>> *extraout_ECX_02;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_08;
  less<std::string> *this_09;
  pair<std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>,bool> *this_10;
  pair<std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>,bool> *this_11;
  _Rb_tree_node *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_4c;
  undefined4 local_48;
  undefined1 local_41;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  pair local_32;
  undefined1 local_31;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_20;
  _Rb_tree_node_base *local_1c;
  pair local_16;
  char local_15;
  pair *local_14;
  _Rb_tree_node *local_10;
  
  local_10 = (_Rb_tree_node *)_M_begin(this);
  local_14 = (pair *)_M_end(this_00);
  local_15 = '\x01';
  this_03 = extraout_ECX;
  while (local_10 != (_Rb_tree_node *)0x0) {
    local_14 = (pair *)local_10;
    _S_key(local_10);
    psVar2 = (string *)
             _Select1st<std::pair<std::string_const,std::string>>::operator()(this_01,&local_16);
    local_15 = less<std::string>::operator()(this_02,(string *)param_1,psVar2);
    if (local_15 == '\0') {
      local_60 = (_Rb_tree_node *)_S_right((_Rb_tree_node_base *)local_10);
      this_03 = extraout_ECX_01;
    }
    else {
      local_60 = (_Rb_tree_node *)_S_left((_Rb_tree_node_base *)local_10);
      this_03 = extraout_ECX_00;
    }
    local_10 = local_60;
  }
  _Rb_tree_iterator<std::pair<std::string_const,std::string>>::_Rb_tree_iterator
            (this_03,(_Rb_tree_node *)&local_1c);
  this_08 = this_04;
  if (local_15 != '\0') {
    local_20 = begin(this_04);
    cVar1 = _Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator==
                      (this_05,(_Rb_tree_iterator *)&local_1c);
    if (cVar1 != '\0') {
      local_30 = _M_insert((_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                            *)this_06,(_Rb_tree_node_base *)param_1,(_Rb_tree_node_base *)local_10,
                           local_14);
      local_31 = 1;
      pair<std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>,bool>::pair
                (this_07,(_Rb_tree_iterator *)&local_2c,(bool *)&local_30);
      local_5c = local_2c;
      local_58 = local_28;
      goto LAB_004ad20d;
    }
    _Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator--(this_06);
    this_08 = (_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
               *)extraout_ECX_02;
  }
  _Select1st<std::pair<std::string_const,std::string>>::operator()
            ((_Select1st<std::pair<std::string_const,std::string>> *)this_08,&local_32);
  psVar2 = (string *)_S_key(local_1c);
  cVar1 = less<std::string>::operator()(this_09,(string *)param_1,psVar2);
  if (cVar1 == '\0') {
    pair<std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>,bool>::pair
              (this_10,(_Rb_tree_iterator *)&local_4c,(bool *)&local_1c);
    local_5c = local_4c;
    local_58 = local_48;
  }
  else {
    local_40 = _M_insert((_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                          *)this_10,(_Rb_tree_node_base *)param_1,(_Rb_tree_node_base *)local_10,
                         local_14);
    local_41 = 1;
    pair<std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>,bool>::pair
              (this_11,(_Rb_tree_iterator *)&local_3c,(bool *)&local_40);
    local_5c = local_3c;
    local_58 = local_38;
  }
LAB_004ad20d:
  return CONCAT44(local_58,local_5c);
}

