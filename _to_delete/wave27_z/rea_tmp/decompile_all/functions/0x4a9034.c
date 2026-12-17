// rea decompile_all
// name: std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>::operator=
// address: 0x4a9034
// body: available
// range: 0x4a9034-0x4a9260 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > >
   >::TEMPNAMEPLACEHOLDERVALUE(std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > > const&) */

vector * __thiscall
std::
vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
::operator=(vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            *this,vector *param_1)

{
  uint uVar1;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_00;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_01;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_02;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_03;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_04;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_05;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_06;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_07;
  __normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>
  *this_08;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_09;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_10;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_11;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_12;
  __normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>
  *this_13;
  vector *in_stack_00000008;
  int local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  vector *local_10;
  uint local_c;
  
  if (in_stack_00000008 != param_1) {
    local_c = size(this);
    uVar1 = capacity(this_00);
    if (uVar1 < local_c) {
      local_14 = end(this_01);
      local_18 = begin(this_02);
      local_10 = _M_allocate_and_copy<__gnu_cxx::__normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                           (param_1,local_c,local_18,local_14);
      _Destroy<std::vector<std::string,std::allocator<std::string>>*>
                (*(vector **)param_1,*(vector **)(param_1 + 4));
      _Vector_base<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::_M_deallocate(param_1,*(uint *)param_1);
      *(vector **)param_1 = local_10;
      *(uint *)(param_1 + 8) = local_c * 0xc + *(int *)param_1;
    }
    else {
      uVar1 = size(this_01);
      if (uVar1 < local_c) {
        local_30 = size(this_03);
        local_34 = begin(this_07);
        local_2c = __gnu_cxx::
                   __normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>
                   ::operator+(this_08,&local_34);
        local_38 = begin(this_09);
        copy<__gnu_cxx::__normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>,std::vector<std::string,std::allocator<std::string>>*>
                  (local_38,local_2c,*(undefined4 *)param_1);
        local_3c = end(this_10);
        local_44 = size(this_11);
        local_48 = begin(this_12);
        local_40 = __gnu_cxx::
                   __normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>
                   ::operator+(this_13,&local_48);
        uninitialized_copy<__gnu_cxx::__normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>,std::vector<std::string,std::allocator<std::string>>*>
                  (local_40,local_3c,*(undefined4 *)(param_1 + 4));
      }
      else {
        local_1c = begin(this_03);
        local_20 = end(this_04);
        local_24 = begin(this_05);
        local_10 = (vector *)
                   copy<__gnu_cxx::__normal_iterator<std::vector<std::string,std::allocator<std::string>>const*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>,__gnu_cxx::__normal_iterator<std::vector<std::string,std::allocator<std::string>>*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                             (local_24,local_20,local_1c);
        local_28 = end(this_06);
        _Destroy<__gnu_cxx::__normal_iterator<std::vector<std::string,std::allocator<std::string>>*,std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                  (local_10,local_28);
      }
    }
    *(uint *)(param_1 + 4) = local_c * 0xc + *(int *)param_1;
  }
  return param_1;
}

