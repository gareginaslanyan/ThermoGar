// rea decompile_all
// name: std::locale::_Impl::_Impl
// address: 0x472f80
// body: available
// range: 0x472f80-0x4737a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* std::locale::_Impl::_Impl(unsigned int) */

void __thiscall std::locale::_Impl::_Impl(_Impl *this,uint param_1)

{
  uint uVar1;
  int iVar2;
  codecvt<char,char,int> *this_00;
  _Impl *this_01;
  _Impl *this_02;
  _Impl *this_03;
  _Impl *this_04;
  _Impl *this_05;
  _Impl *this_06;
  id *this_07;
  undefined4 in_stack_00000008;
  undefined1 *local_6c;
  uint local_50;
  
  __Unwind_SjLj_Register();
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)param_1 = in_stack_00000008;
  uVar1 = 0;
  *(undefined4 *)(param_1 + 8) = 0xe;
  *(undefined4 **)(param_1 + 4) = &__gnu_internal::facet_vec;
  *(undefined4 **)(param_1 + 0xc) = &__gnu_internal::cache_vec;
  do {
    (&__gnu_internal::cache_vec)[uVar1] = 0;
    (&__gnu_internal::facet_vec)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0xe);
  local_50 = 0;
  local_6c = &__gnu_internal::name_c;
  *(undefined1 **)(param_1 + 0x10) = &__gnu_internal::name_vec;
  do {
    *(undefined1 **)(*(int *)(param_1 + 0x10) + local_50 * 4) = local_6c;
    facet::_S_get_c_name();
    strcpy();
    local_50 = local_50 + 1;
    local_6c = local_6c + 2;
  } while (local_50 < 6);
  ctype<char>::ctype((ctype<char> *)0x1,(ushort *)&__gnu_internal::ctype_c,false,0);
  _M_install_facet((_Impl *)param_1,(id *)param_1,(facet *)&ctype<char>::id);
  codecvt<char,char,int>::codecvt(this_00,0x1c3e8a4);
  _M_install_facet(this_01,(id *)param_1,(facet *)&codecvt<char,char,int>::id);
  DAT_01c3e7f0 = 0;
  _DAT_01c3e7f8 = 0;
  _DAT_01c3e7fc = 0;
  _DAT_01c3e7f4 = 0;
  _DAT_01c3e800 = 0;
  _DAT_01c3e8c4 = 1;
  _DAT_01c3e7e4 = 1;
  _numpunct_c = &PTR__numpunct_004c6810;
  _numpunct_cache_c = &PTR____numpunct_cache_004c6550;
  _DAT_01c3e7e8 = 0;
  _DAT_01c3e7ec = 0;
  DAT_01c3e804 = 0;
  DAT_01c3e805 = 0;
  DAT_01c3e844 = 0;
  _DAT_01c3e8c8 = &__gnu_internal::numpunct_cache_c;
  numpunct<char>::_M_initialize_numpunct((int *)&__gnu_internal::numpunct_c);
  _M_install_facet((_Impl *)param_1,(id *)param_1,(facet *)&numpunct<char>::id);
  __gnu_internal::num_get_c._4_4_ = 1;
  __gnu_internal::num_get_c._0_4_ = &PTR__num_get_004c6748;
  _M_install_facet((_Impl *)0x1,(id *)param_1,
                   (facet *)&num_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::id
                  );
  __gnu_internal::num_put_c._4_4_ = 1;
  __gnu_internal::num_put_c._0_4_ = &PTR__num_put_004c6788;
  _M_install_facet(this_02,(id *)param_1,
                   (facet *)&num_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::id
                  );
  _DAT_01c3e8d0 = 1;
  _collate_c = &PTR__collate_004c6728;
  _DAT_01c3e8d4 = facet::_S_get_c_locale();
  _M_install_facet((_Impl *)&collate<char>::id,(id *)param_1,(facet *)&collate<char>::id);
  DAT_01c3e730 = 0;
  _moneypunct_cache_cf = &PTR____moneypunct_cache_004c6608;
  _DAT_01c3e728 = 0;
  _DAT_01c3e72c = 0;
  _DAT_01c3e734 = 0;
  _DAT_01c3e738 = 0;
  _DAT_01c3e73c = 0;
  _DAT_01c3e754 = 0;
  _DAT_01c3e724 = 1;
  _DAT_01c3e890 = 1;
  _DAT_01c3e750 = 0;
  _moneypunct_cf = &PTR__moneypunct_004c6150;
  _DAT_01c3e894 = &__gnu_internal::moneypunct_cache_cf;
  DAT_01c3e731 = 0;
  DAT_01c3e732 = 0;
  _DAT_01c3e740 = 0;
  _DAT_01c3e744 = 0;
  _DAT_01c3e748 = 0;
  _DAT_01c3e74c = 0;
  DAT_01c3e763 = 0;
  moneypunct<char,false>::_M_initialize_moneypunct
            ((int *)&__gnu_internal::moneypunct_cf,(char *)0x0);
  _M_install_facet((_Impl *)param_1,(id *)param_1,(facet *)&moneypunct<char,false>::id);
  DAT_01c3e790 = 0;
  _DAT_01c3e78c = 0;
  _DAT_01c3e794 = 0;
  _DAT_01c3e798 = 0;
  _DAT_01c3e79c = 0;
  _DAT_01c3e7a0 = 0;
  _DAT_01c3e7a4 = 0;
  _DAT_01c3e784 = 1;
  _moneypunct_ct = &PTR__moneypunct_004c6190;
  _DAT_01c3e8a0 = &__gnu_internal::moneypunct_cache_ct;
  _moneypunct_cache_ct = &PTR____moneypunct_cache_004c6618;
  _DAT_01c3e788 = 0;
  DAT_01c3e791 = 0;
  DAT_01c3e792 = 0;
  _DAT_01c3e7a8 = 0;
  _DAT_01c3e7ac = 0;
  _DAT_01c3e7b0 = 0;
  _DAT_01c3e7b4 = 0;
  DAT_01c3e7c3 = 0;
  _DAT_01c3e89c = 1;
  moneypunct<char,true>::_M_initialize_moneypunct((int *)&__gnu_internal::moneypunct_ct,(char *)0x0)
  ;
  _M_install_facet(this_03,(id *)param_1,(facet *)&moneypunct<char,true>::id);
  __gnu_internal::money_get_c._4_4_ = 1;
  __gnu_internal::money_get_c._0_4_ = &PTR__money_get_004c68e8;
  _M_install_facet((_Impl *)param_1,(id *)param_1,
                   (facet *)&money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::
                             id);
  __gnu_internal::money_put_c._0_4_ = &PTR__money_put_004c6900;
  __gnu_internal::money_put_c._4_4_ = 1;
  _M_install_facet(this_04,(id *)param_1,
                   (facet *)&money_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::
                             id);
  _DAT_01c3e644 = 1;
  _timepunct_cache_c = &PTR____timepunct_cache_004c6578;
  _DAT_01c3e648 = 0;
  _DAT_01c3e660 = 0;
  _DAT_01c3e664 = 0;
  _DAT_01c3e668 = 0;
  _DAT_01c3e66c = 0;
  _DAT_01c3e670 = 0;
  _DAT_01c3e674 = 0;
  _DAT_01c3e68c = 0;
  _DAT_01c3e690 = 0;
  _DAT_01c3e694 = 0;
  _DAT_01c3e698 = 0;
  _DAT_01c3e69c = 0;
  _DAT_01c3e6a0 = 0;
  _DAT_01c3e6b8 = 0;
  _DAT_01c3e64c = 0;
  _DAT_01c3e650 = 0;
  _DAT_01c3e654 = 0;
  _DAT_01c3e658 = 0;
  _DAT_01c3e65c = 0;
  _DAT_01c3e6bc = 0;
  _DAT_01c3e678 = 0;
  _DAT_01c3e67c = 0;
  _DAT_01c3e680 = 0;
  _DAT_01c3e684 = 0;
  _DAT_01c3e688 = 0;
  _DAT_01c3e6c0 = 0;
  _DAT_01c3e6a4 = 0;
  _DAT_01c3e6a8 = 0;
  _DAT_01c3e6ac = 0;
  _DAT_01c3e6b0 = 0;
  _DAT_01c3e6b4 = 0;
  _DAT_01c3e6c4 = 0;
  _DAT_01c3e6c8 = 0;
  _DAT_01c3e6cc = 0;
  _DAT_01c3e6e4 = 0;
  _DAT_01c3e6e8 = 0;
  _DAT_01c3e6ec = 0;
  _DAT_01c3e6f0 = 0;
  _DAT_01c3e6d0 = 0;
  _DAT_01c3e6d4 = 0;
  _DAT_01c3e6d8 = 0;
  _DAT_01c3e6dc = 0;
  _DAT_01c3e6f4 = 0;
  _DAT_01c3e6e0 = 0;
  _DAT_01c3e6f8 = 0;
  _DAT_01c3e6fc = 0;
  _DAT_01c3e700 = 0;
  DAT_01c3e704 = 0;
  __timepunct<char>::__timepunct
            ((__timepunct<char> *)&__gnu_internal::timepunct_cache_c,
             (__timepunct_cache *)&__gnu_internal::timepunct_c,0x1c3e640);
  _M_install_facet(this_05,(id *)param_1,(facet *)&__timepunct<char>::id);
  __gnu_internal::time_get_c._4_4_ = 1;
  __gnu_internal::time_get_c._0_4_ = &PTR__time_get_004c6850;
  _M_install_facet((_Impl *)param_1,(id *)param_1,
                   (facet *)&time_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::
                             id);
  __gnu_internal::time_put_c._4_4_ = 1;
  __gnu_internal::time_put_c._0_4_ = &PTR__time_put_004c6890;
  _M_install_facet(this_06,(id *)param_1,
                   (facet *)&time_put<char,std::ostreambuf_iterator<char,std::char_traits<char>>>::
                             id);
  messages<char>::messages((messages<char> *)0x1,0x1c3e848);
  _M_install_facet((_Impl *)param_1,(id *)param_1,(facet *)&messages<char>::id);
  iVar2 = locale::id::_M_id(this_07);
  *(undefined1 **)(*(int *)(param_1 + 0xc) + iVar2 * 4) = &__gnu_internal::numpunct_cache_c;
  iVar2 = locale::id::_M_id((id *)param_1);
  *(undefined1 **)(*(int *)(param_1 + 0xc) + iVar2 * 4) = &__gnu_internal::moneypunct_cache_cf;
  iVar2 = locale::id::_M_id((id *)param_1);
  *(undefined1 **)(*(int *)(param_1 + 0xc) + iVar2 * 4) = &__gnu_internal::moneypunct_cache_ct;
  iVar2 = locale::id::_M_id((id *)param_1);
  *(undefined1 **)(*(int *)(param_1 + 0xc) + iVar2 * 4) = &__gnu_internal::timepunct_cache_c;
  __Unwind_SjLj_Unregister();
  return;
}

