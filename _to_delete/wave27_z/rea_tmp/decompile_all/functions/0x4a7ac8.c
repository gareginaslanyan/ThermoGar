// rea decompile_all
// name: std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>::erase
// address: 0x4a7ac8
// body: available
// range: 0x4a7ac8-0x4a7b52 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::vector<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > >,
   std::allocator<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > > >
   >::erase(__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > >*, std::vector<std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > >, std::allocator<std::vector<std::vector<std::string,
   std::allocator<std::string > >, std::allocator<std::vector<std::string,
   std::allocator<std::string > > > > > > >,
   __gnu_cxx::__normal_iterator<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > >*,
   std::vector<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > >,
   std::allocator<std::vector<std::vector<std::string, std::allocator<std::string > >,
   std::allocator<std::vector<std::string, std::allocator<std::string > > > > > > >) */

undefined4 __thiscall
std::
vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
::erase(vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
        *this,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  *this_00;
  __normal_iterator *extraout_ECX;
  __normal_iterator *extraout_EDX;
  
  uVar1 = end(this);
  uVar1 = copy<__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>,__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>>
                    (param_4,uVar1,param_3);
  uVar2 = end(this_00);
  _Destroy<__gnu_cxx::__normal_iterator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>*,std::vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>>>
            (uVar1,uVar2);
  iVar3 = __gnu_cxx::operator-(extraout_ECX,extraout_EDX);
  *(int *)(param_2 + 4) = *(int *)(param_2 + 4) + iVar3 * -0xc;
  return param_3;
}

