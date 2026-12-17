// rea decompile_all
// name: std::vector<double,std::allocator<double>>::_M_insert_aux
// address: 0x4ab298
// body: available
// range: 0x4ab298-0x4ab49a inclusive
// range: 0x4ab545-0x4ab621 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::vector<double, std::allocator<double> >::_M_insert_aux(__gnu_cxx::__normal_iterator<double*,
   std::vector<double, std::allocator<double> > >, double const&) */

void __thiscall
std::vector<double,std::allocator<double>>::_M_insert_aux
          (undefined4 param_1,double *param_2,undefined4 param_3,double *param_4)

{
  double *pdVar1;
  undefined4 *puVar2;
  int *piVar3;
  vector<double,std::allocator<double>> *this;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_00;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_01;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_02;
  _Vector_base<double,std::allocator<double>> *this_03;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_04;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_05;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_06;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_07;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_08;
  vector<double,std::allocator<double>> *this_09;
  vector<double,std::allocator<double>> *this_10;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_11;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_12;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_13;
  int local_90;
  double *local_50;
  undefined4 local_4c;
  double *local_48;
  undefined4 local_44;
  double *local_40;
  undefined4 local_3c;
  double *local_38;
  int local_34;
  int local_30;
  int local_2c;
  double *local_28;
  int local_24;
  double *local_20;
  double local_1c;
  
  __Unwind_SjLj_Register();
  if (*(int *)((int)param_2 + 4) == *(int *)(param_2 + 1)) {
    local_30 = size(this);
    if (local_30 == 0) {
      local_90 = 1;
    }
    else {
      local_90 = local_30 * 2;
    }
    local_34 = local_90;
    local_3c = _Vector_base<double,std::allocator<double>>::_M_allocate(this_03,(uint)param_2);
    __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
    __normal_iterator(this_04,&local_38);
    local_40 = local_38;
    __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
    __normal_iterator(this_05,&local_48);
    local_44 = uninitialized_copy<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                         ();
    local_40 = (double *)local_44;
    puVar2 = (undefined4 *)
             __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::base
                       (this_06);
    _Construct<double,double>((double *)*puVar2,param_4);
    __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::operator++
              (this_07);
    __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
    __normal_iterator(this_08,&local_50);
    local_4c = uninitialized_copy<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                         ();
    local_40 = (double *)local_4c;
    end(this_09);
    begin(this_10);
    _Destroy<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>();
    _Vector_base<double,std::allocator<double>>::_M_deallocate(param_2,*(uint *)param_2);
    puVar2 = (undefined4 *)
             __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::base
                       (this_11);
    *(undefined4 *)param_2 = *puVar2;
    puVar2 = (undefined4 *)
             __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::base
                       (this_12);
    *(undefined4 *)((int)param_2 + 4) = *puVar2;
    piVar3 = (int *)__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>
                    ::base(this_13);
    *(int *)(param_2 + 1) = local_34 * 8 + *piVar3;
  }
  else {
    _Construct<double,double>
              (*(double **)((int)param_2 + 4),(double *)(*(int *)((int)param_2 + 4) + -8));
    *(int *)((int)param_2 + 4) = *(int *)((int)param_2 + 4) + 8;
    local_1c = *param_4;
    local_24 = *(int *)((int)param_2 + 4) + -8;
    __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
    __normal_iterator(this_00,&local_20);
    local_2c = *(int *)((int)param_2 + 4) + -0x10;
    __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
    __normal_iterator(this_01,&local_28);
    copy_backward<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
              ();
    pdVar1 = (double *)
             __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
             operator*(this_02);
    *pdVar1 = local_1c;
  }
  __Unwind_SjLj_Unregister();
  return;
}

