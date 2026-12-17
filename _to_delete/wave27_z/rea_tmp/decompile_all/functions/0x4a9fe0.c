// rea decompile_all
// name: std::vector<std::string,std::allocator<std::string>>::_M_insert_aux
// address: 0x4a9fe0
// body: available
// range: 0x4a9fe0-0x4aa0e7 inclusive
// range: 0x4aa12d-0x4aa25e inclusive
// range: 0x4aa323-0x4aa3ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::vector<std::string, std::allocator<std::string >
   >::_M_insert_aux(__gnu_cxx::__normal_iterator<std::string*, std::vector<std::string,
   std::allocator<std::string > > >, std::string const&) */

void __thiscall
std::vector<std::string,std::allocator<std::string>>::_M_insert_aux
          (undefined4 param_1,string *param_2,undefined4 param_3,string *param_4)

{
  string *psVar1;
  undefined4 *puVar2;
  int *piVar3;
  vector<std::string,std::allocator<std::string>> *this;
  string *this_00;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_01;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_02;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_03;
  string *this_04;
  string *this_05;
  _Vector_base<std::string,std::allocator<std::string>> *this_06;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_07;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_08;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_09;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_10;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_11;
  vector<std::string,std::allocator<std::string>> *this_12;
  vector<std::string,std::allocator<std::string>> *this_13;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_14;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_15;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_16;
  int local_a8;
  string *local_60;
  undefined4 local_5c;
  string *local_58;
  undefined4 local_54;
  string *local_50;
  undefined4 local_4c;
  string *local_48;
  int local_44;
  int local_40;
  int local_3c;
  string *local_38;
  int local_34;
  string *local_30;
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  if (*(int *)(param_2 + 4) == *(int *)(param_2 + 8)) {
    local_40 = size(this);
    if (local_40 == 0) {
      local_a8 = 1;
    }
    else {
      local_a8 = local_40 * 2;
    }
    local_44 = local_a8;
    local_4c = _Vector_base<std::string,std::allocator<std::string>>::_M_allocate
                         (this_06,(uint)param_2);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::__normal_iterator(this_07,&local_48);
    local_50 = local_48;
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::__normal_iterator(this_08,&local_58);
    local_54 = uninitialized_copy<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>>
                         ();
    local_50 = (string *)local_54;
    puVar2 = (undefined4 *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             base(this_09);
    _Construct<std::string,std::string>((string *)*puVar2,param_4);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_10);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::__normal_iterator(this_11,&local_60);
    local_5c = uninitialized_copy<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>>
                         ();
    local_50 = (string *)local_5c;
    end(this_12);
    begin(this_13);
    _Destroy<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>>
              ();
    _Vector_base<std::string,std::allocator<std::string>>::_M_deallocate(param_2,*(uint *)param_2);
    puVar2 = (undefined4 *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             base(this_14);
    *(undefined4 *)param_2 = *puVar2;
    puVar2 = (undefined4 *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             base(this_15);
    *(undefined4 *)(param_2 + 4) = *puVar2;
    piVar3 = (int *)__gnu_cxx::
                    __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
                    ::base(this_16);
    *(int *)(param_2 + 8) = local_44 * 4 + *piVar3;
  }
  else {
    _Construct<std::string,std::string>
              (*(string **)(param_2 + 4),(string *)(*(int *)(param_2 + 4) + -4));
    *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + 4;
    std::string::string(this_00,local_2c);
    local_34 = *(int *)(param_2 + 4) + -4;
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::__normal_iterator(this_01,&local_30);
    local_3c = *(int *)(param_2 + 4) + -8;
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::__normal_iterator(this_02,&local_38);
    copy_backward<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>>
              ();
    psVar1 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_03);
    std::string::operator=(this_04,psVar1);
    std::string::~string(this_05);
  }
  __Unwind_SjLj_Unregister();
  return;
}

