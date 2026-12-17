// rea decompile_all
// name: std::_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>::insert_unique
// address: 0x4ad21c
// body: available
// range: 0x4ad21c-0x4ad49a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::_Rb_tree<std::string, std::pair<std::string const, std::string >,
   std::_Select1st<std::pair<std::string const, std::string > >, std::less<std::string >,
   std::allocator<std::pair<std::string const, std::string > >
   >::insert_unique(std::_Rb_tree_iterator<std::pair<std::string const, std::string > >,
   std::pair<std::string const, std::string > const&) */

undefined4 __thiscall
std::
_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
::insert_unique(_Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                *this,string *param_2,_Rb_tree_node_base *param_3)

{
  bool bVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  string *psVar5;
  undefined4 uVar6;
  _Rb_tree_node_base *p_Var7;
  undefined4 *puVar8;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_00;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *extraout_ECX;
  _Select1st<std::pair<std::string_const,std::string>> *this_01;
  less<std::string> *this_02;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_03;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_04;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_05;
  less<std::string> *this_06;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_07;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_08;
  _Select1st<std::pair<std::string_const,std::string>> *this_09;
  less<std::string> *this_10;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *extraout_ECX_00;
  _Select1st<std::pair<std::string_const,std::string>> *this_11;
  less<std::string> *this_12;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *extraout_ECX_01;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *p_Var9;
  _Rb_tree<std::string,std::pair<std::string_const,std::string>,std::_Select1st<std::pair<std::string_const,std::string>>,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_13;
  undefined4 local_48;
  pair local_32;
  pair local_31;
  _Rb_tree_node_base *local_30;
  pair local_1d [16];
  pair local_d [5];
  
  piVar3 = (int *)_M_leftmost(this);
  if (param_3 == (_Rb_tree_node_base *)*piVar3) {
    iVar4 = size(this_00);
    p_Var9 = extraout_ECX;
    if (iVar4 != 0) {
      _S_key(param_3);
      psVar5 = (string *)
               _Select1st<std::pair<std::string_const,std::string>>::operator()(this_01,local_d);
      cVar2 = less<std::string>::operator()(this_02,param_2,psVar5);
      p_Var9 = this_03;
      if (cVar2 != '\0') {
        uVar6 = _M_insert(this_03,(_Rb_tree_node_base *)param_2,param_3,(pair *)param_3);
        return uVar6;
      }
    }
    local_48 = insert_unique(p_Var9,(pair *)param_2);
  }
  else {
    p_Var7 = (_Rb_tree_node_base *)_M_end(this_00);
    if (param_3 == p_Var7) {
      _Select1st<std::pair<std::string_const,std::string>>::operator()
                ((_Select1st<std::pair<std::string_const,std::string>> *)this_04,local_1d);
      puVar8 = (undefined4 *)_M_rightmost(this_05);
      psVar5 = (string *)_S_key((_Rb_tree_node_base *)*puVar8);
      cVar2 = less<std::string>::operator()(this_06,param_2,psVar5);
      if (cVar2 == '\0') {
        local_48 = insert_unique(this_07,(pair *)param_2);
      }
      else {
        puVar8 = (undefined4 *)_M_rightmost(this_07);
        local_48 = _M_insert(this_08,(_Rb_tree_node_base *)param_2,(_Rb_tree_node_base *)0x0,
                             (pair *)*puVar8);
      }
    }
    else {
      local_30 = param_3;
      _Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator--(this_04);
      bVar1 = false;
      _Select1st<std::pair<std::string_const,std::string>>::operator()(this_09,&local_31);
      psVar5 = (string *)_S_key(local_30);
      cVar2 = less<std::string>::operator()(this_10,param_2,psVar5);
      p_Var9 = extraout_ECX_00;
      if (cVar2 != '\0') {
        _S_key(param_3);
        psVar5 = (string *)
                 _Select1st<std::pair<std::string_const,std::string>>::operator()(this_11,&local_32)
        ;
        cVar2 = less<std::string>::operator()(this_12,param_2,psVar5);
        p_Var9 = extraout_ECX_01;
        if (cVar2 != '\0') {
          bVar1 = true;
        }
      }
      if (bVar1) {
        iVar4 = _S_right(local_30);
        if (iVar4 == 0) {
          local_48 = _M_insert(this_13,(_Rb_tree_node_base *)param_2,(_Rb_tree_node_base *)0x0,
                               (pair *)local_30);
        }
        else {
          local_48 = _M_insert(this_13,(_Rb_tree_node_base *)param_2,param_3,(pair *)param_3);
        }
      }
      else {
        local_48 = insert_unique(p_Var9,(pair *)param_2);
      }
    }
  }
  return local_48;
}

