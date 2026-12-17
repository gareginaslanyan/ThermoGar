// rea decompile_all
// name: iniPropInfo
// address: 0x4261a4
// body: available
// range: 0x4261a4-0x42622f inclusive
// range: 0x426270-0x426283 inclusive
// range: 0x4262bc-0x426368 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* iniPropInfo(strPropInfo*, int, int) */

void __cdecl iniPropInfo(strPropInfo *param_1,int param_2,int param_3)

{
  uint uVar1;
  string *this;
  vector<std::string,std::allocator<std::string>> *this_00;
  string *this_01;
  allocator<char> *this_02;
  vector<double,std::allocator<double>> *this_03;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_04;
  uint extraout_ECX;
  vector<double,std::allocator<double>> *this_05;
  uint extraout_ECX_00;
  int local_48;
  char local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<char>::allocator();
  std::string::string(this,local_2c,(allocator *)&_rdata);
  std::vector<std::string,std::allocator<std::string>>::resize
            (this_00,(uint)(param_1 + 0xc),(string *)param_3);
  std::string::~string(this_01);
  std::allocator<char>::~allocator(this_02);
  std::vector<double,std::allocator<double>>::resize(this_03,(uint)param_1,(double *)param_2);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_04,(uint)(param_1 + 0x18));
  uVar1 = extraout_ECX;
  for (local_48 = 0; local_48 < param_2; local_48 = local_48 + 1) {
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](uVar1);
    std::vector<double,std::allocator<double>>::resize(this_05,uVar1,(double *)param_3);
    uVar1 = extraout_ECX_00;
  }
  __Unwind_SjLj_Unregister();
  return;
}

