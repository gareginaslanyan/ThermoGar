// rea decompile_all
// name: std::vector<double,std::allocator<double>>::_M_fill_insert
// address: 0x4ab624
// body: available
// range: 0x4ab624-0x4ab905 inclusive
// range: 0x4ab9b0-0x4aba75 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::vector<double, std::allocator<double>
   >::_M_fill_insert(__gnu_cxx::__normal_iterator<double*, std::vector<double,
   std::allocator<double> > >, unsigned int, double const&) */

void __thiscall
std::vector<double,std::allocator<double>>::_M_fill_insert
          (undefined4 param_1,vector<double,std::allocator<double>> *param_2,int param_3,
          uint param_4,double *param_5)

{
  uint *puVar1;
  undefined4 *puVar2;
  int *piVar3;
  __normal_iterator *extraout_ECX;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_00;
  _Vector_base<double,std::allocator<double>> *this_01;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_02;
  vector<double,std::allocator<double>> *this_03;
  vector<double,std::allocator<double>> *this_04;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_05;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_06;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_07;
  double *local_3c;
  uint local_38;
  undefined4 local_34;
  uint local_30;
  undefined4 local_2c;
  double *local_28;
  undefined4 local_24;
  uint local_20;
  double local_1c;
  
  __Unwind_SjLj_Register();
  if (param_4 != 0) {
    if ((uint)(*(int *)(param_2 + 8) - *(int *)(param_2 + 4) >> 3) < param_4) {
      local_28 = (double *)size(param_2);
      puVar1 = max<unsigned_int>((uint *)&local_28,&param_4);
      local_20 = (int)local_28 + *puVar1;
      _Vector_base<double,std::allocator<double>>::_M_allocate(this_01,(uint)param_2);
      __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
      __normal_iterator(this_02,&local_3c);
      begin(this_03);
      uninitialized_copy<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                ();
      uninitialized_fill_n<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,unsigned_int,double>
                ();
      end(this_04);
      uninitialized_copy<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                ();
      _Destroy<double*>(*(double **)param_2,*(double **)(param_2 + 4));
      _Vector_base<double,std::allocator<double>>::_M_deallocate((double *)param_2,*(uint *)param_2)
      ;
      puVar2 = (undefined4 *)
               __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
               base(this_05);
      *(undefined4 *)param_2 = *puVar2;
      puVar2 = (undefined4 *)
               __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
               base(this_06);
      *(undefined4 *)(param_2 + 4) = *puVar2;
      piVar3 = (int *)__gnu_cxx::
                      __normal_iterator<double*,std::vector<double,std::allocator<double>>>::base
                                (this_07);
      *(uint *)(param_2 + 8) = local_20 * 8 + *piVar3;
    }
    else {
      local_1c = *param_5;
      local_24 = end(param_2);
      local_20 = __gnu_cxx::operator-(extraout_ECX,(__normal_iterator *)&local_24);
      __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>::
      __normal_iterator(this,&local_28);
      if (param_4 < local_20) {
        uninitialized_copy<double*,double*>
                  ((double *)(*(int *)(param_2 + 4) + param_4 * -8),*(double **)(param_2 + 4),
                   *(double **)(param_2 + 4));
        *(uint *)(param_2 + 4) = param_4 * 8 + *(int *)(param_2 + 4);
        local_30 = param_4;
        local_2c = __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>
                   ::operator-((__normal_iterator<double*,std::vector<double,std::allocator<double>>>
                                *)param_2,(int *)&local_28);
        copy_backward<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                  ();
        local_38 = param_4;
        local_34 = __gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>
                   ::operator+(this_00,&param_3);
        fill<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,double>
                  ();
      }
      else {
        uninitialized_fill_n<double*,unsigned_int,double>
                  (*(double **)(param_2 + 4),param_4 - local_20,&local_1c);
        *(uint *)(param_2 + 4) = (param_4 - local_20) * 8 + *(int *)(param_2 + 4);
        uninitialized_copy<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,double*>
                  ();
        *(uint *)(param_2 + 4) = local_20 * 8 + *(int *)(param_2 + 4);
        fill<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>,double>
                  ();
      }
    }
  }
  __Unwind_SjLj_Unregister();
  return;
}

