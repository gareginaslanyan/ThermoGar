// rea decompile_all
// name: strToken
// address: 0x4076ce
// body: available
// range: 0x4076ce-0x4077a5 inclusive
// range: 0x4077c9-0x407859 inclusive
// range: 0x40787d-0x4078eb inclusive
// range: 0x40790f-0x40796c inclusive
// range: 0x4079d5-0x4079e8 inclusive
// range: 0x407a1f-0x407a36 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* strToken(std::string, std::string) */

string * strToken(string *param_1,string *param_2,uint param_3)

{
  int iVar1;
  vector<std::string,std::allocator<std::string>> *this;
  string *extraout_ECX;
  string *this_00;
  string *this_01;
  string *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  string *this_06;
  string *this_07;
  vector<std::string,std::allocator<std::string>> *this_08;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  string *extraout_ECX_00;
  vector<std::string,std::allocator<std::string>> *this_14;
  string *this_15;
  undefined1 local_3c [24];
  undefined4 local_24;
  undefined4 local_20;
  
  __Unwind_SjLj_Register();
  std::vector<std::string,std::allocator<std::string>>::vector(this,(uint)param_1);
  this_00 = extraout_ECX;
  do {
    iVar1 = std::string::find_first_not_of(this_00,param_2,param_3);
    if (iVar1 == -1) {
LAB_00407a1f:
      __Unwind_SjLj_Unregister();
      return param_1;
    }
    local_20 = std::string::find_first_not_of(this_01,param_2,param_3);
    std::string::substr(this_02,(uint)local_3c,(uint)param_2);
    std::string::operator=(this_03,param_2);
    std::string::~string(this_04);
    iVar1 = std::string::find_first_of(this_05,param_2,param_3);
    if (iVar1 == -1) {
      std::string::substr(this_06,(uint)local_3c,(uint)param_2);
      std::vector<std::string,std::allocator<std::string>>::push_back(this_14,param_1);
      std::string::~string(this_15);
      goto LAB_00407a1f;
    }
    local_24 = std::string::find_first_of(this_06,param_2,param_3);
    std::string::substr(this_07,(uint)local_3c,(uint)param_2);
    std::vector<std::string,std::allocator<std::string>>::push_back(this_08,param_1);
    std::string::~string(this_09);
    std::string::find_first_of(this_10,param_2,param_3);
    std::string::substr(this_11,(uint)local_3c,(uint)param_2);
    std::string::operator=(this_12,param_2);
    std::string::~string(this_13);
    this_00 = extraout_ECX_00;
  } while( true );
}

