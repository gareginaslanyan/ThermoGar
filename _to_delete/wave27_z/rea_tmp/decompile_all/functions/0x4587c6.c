// rea decompile_all
// name: getToken
// address: 0x4587c6
// body: available
// range: 0x4587c6-0x458853 inclusive
// range: 0x458874-0x458887 inclusive
// range: 0x4588b8-0x45893f inclusive
// range: 0x45896f-0x4589d8 inclusive
// range: 0x458a0f-0x458a75 inclusive
// range: 0x458a9c-0x458aaf inclusive
// range: 0x458ae6-0x458b6b inclusive
// range: 0x458ba2-0x458c0b inclusive
// range: 0x458cac-0x458cbf inclusive
// range: 0x458cf6-0x458d31 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getToken(std::string, int) */

string * getToken(string *param_1,string *param_2,int param_3)

{
  int iVar1;
  string *this;
  string *this_00;
  string *this_01;
  string *this_02;
  string *extraout_ECX;
  string *this_03;
  string *this_04;
  string *this_05;
  allocator<char> *this_06;
  string *this_07;
  string *this_08;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  string *extraout_ECX_00;
  string *this_14;
  string *this_15;
  string *this_16;
  string *this_17;
  string *this_18;
  string *this_19;
  string *this_20;
  string *this_21;
  int local_40;
  string local_3c [16];
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::string(this,local_3c);
  trim();
  std::string::operator=(this_00,param_2);
  std::string::~string(this_01);
  std::string::~string(this_02);
  local_40 = 1;
  this_03 = extraout_ECX;
  do {
    if (param_3 <= local_40) {
      std::string::find(this_03,(char *)param_2,0x4c328e);
      std::string::substr(this_14,(uint)local_3c,(uint)param_2);
      std::string::operator=(this_15,param_2);
      std::string::~string(this_16);
      std::string::string(this_17,local_2c);
      trim();
      std::string::operator=(this_18,param_2);
      std::string::~string(this_19);
      std::string::~string(this_20);
      std::string::string(this_21,param_1);
LAB_00458d1a:
      __Unwind_SjLj_Unregister();
      return param_1;
    }
    iVar1 = std::string::find(this_03,(char *)param_2,0x4c328e);
    if (iVar1 == -1) {
      std::allocator<char>::allocator();
      std::string::string(this_05,(char *)param_1,(allocator *)&DAT_004c3288);
      std::allocator<char>::~allocator(this_06);
      goto LAB_00458d1a;
    }
    std::string::find(this_04,(char *)param_2,0x4c328e);
    std::string::substr(this_07,(uint)local_3c,(uint)param_2);
    std::string::operator=(this_08,param_2);
    std::string::~string(this_09);
    std::string::string(this_10,local_2c);
    trimLeft();
    std::string::operator=(this_11,param_2);
    std::string::~string(this_12);
    std::string::~string(this_13);
    local_40 = local_40 + 1;
    this_03 = extraout_ECX_00;
  } while( true );
}

