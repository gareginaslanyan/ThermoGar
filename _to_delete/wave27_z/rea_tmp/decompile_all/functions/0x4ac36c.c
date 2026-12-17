// rea decompile_all
// name: std::vector<int,std::allocator<int>>::_M_insert_aux
// address: 0x4ac36c
// body: available
// range: 0x4ac36c-0x4ac558 inclusive
// range: 0x4ac5f7-0x4ac6cd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::vector<int, std::allocator<int> >::_M_insert_aux(__gnu_cxx::__normal_iterator<int*,
   std::vector<int, std::allocator<int> > >, int const&) */

void __thiscall
std::vector<int,std::allocator<int>>::_M_insert_aux
          (undefined4 param_1,uint *param_2,undefined4 param_3,int *param_4)

{
  int *piVar1;
  undefined4 *puVar2;
  uint *puVar3;
  vector<int,std::allocator<int>> *this;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_00;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_01;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_02;
  _Vector_base<int,std::allocator<int>> *this_03;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_04;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_05;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_06;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_07;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_08;
  vector<int,std::allocator<int>> *this_09;
  vector<int,std::allocator<int>> *this_10;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_11;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_12;
  __normal_iterator<int*,std::vector<int,std::allocator<int>>> *this_13;
  int local_84;
  int *local_44;
  undefined4 local_40;
  int *local_3c;
  undefined4 local_38;
  int *local_34;
  undefined4 local_30;
  int *local_2c;
  int local_28;
  int local_24;
  int *local_20;
  int local_1c;
  int *local_18;
  int local_14;
  
  __Unwind_SjLj_Register();
  if (param_2[1] == param_2[2]) {
    local_14 = size(this);
    if (local_14 == 0) {
      local_84 = 1;
    }
    else {
      local_84 = local_14 * 2;
    }
    local_28 = local_84;
    local_30 = _Vector_base<int,std::allocator<int>>::_M_allocate(this_03,(uint)param_2);
    __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::__normal_iterator
              (this_04,&local_2c);
    local_34 = local_2c;
    __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::__normal_iterator
              (this_05,&local_3c);
    local_38 = uninitialized_copy<__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>,__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>>
                         ();
    local_34 = (int *)local_38;
    puVar2 = (undefined4 *)
             __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::base(this_06);
    _Construct<int,int>((int *)*puVar2,param_4);
    __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::operator++(this_07);
    __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::__normal_iterator
              (this_08,&local_44);
    local_40 = uninitialized_copy<__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>,__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>>
                         ();
    local_34 = (int *)local_40;
    end(this_09);
    begin(this_10);
    _Destroy<__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>>();
    _Vector_base<int,std::allocator<int>>::_M_deallocate((int *)param_2,*param_2);
    puVar3 = (uint *)__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::base
                               (this_11);
    *param_2 = *puVar3;
    puVar3 = (uint *)__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::base
                               (this_12);
    param_2[1] = *puVar3;
    piVar1 = (int *)__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::base
                              (this_13);
    param_2[2] = local_28 * 4 + *piVar1;
  }
  else {
    _Construct<int,int>((int *)param_2[1],(int *)(param_2[1] - 4));
    param_2[1] = param_2[1] + 4;
    local_14 = *param_4;
    local_1c = param_2[1] - 4;
    __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::__normal_iterator
              (this_00,&local_18);
    local_24 = param_2[1] - 8;
    __gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::__normal_iterator
              (this_01,&local_20);
    copy_backward<__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>,__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>>
              ();
    piVar1 = (int *)__gnu_cxx::__normal_iterator<int*,std::vector<int,std::allocator<int>>>::
                    operator*(this_02);
    *piVar1 = local_14;
  }
  __Unwind_SjLj_Unregister();
  return;
}

