// rea decompile_all
// name: iniCoarsenParams
// address: 0x426c0a
// body: available
// range: 0x426c0a-0x426caf inclusive
// range: 0x426cf0-0x426d03 inclusive
// range: 0x426d3c-0x426e1d inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* iniCoarsenParams(strCoarsenParams*, int) */

void __cdecl iniCoarsenParams(strCoarsenParams *param_1,int param_2)

{
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  string *this_02;
  allocator<char> *this_03;
  vector<double,std::allocator<double>> *this_04;
  string *this_05;
  vector<double,std::allocator<double>> *this_06;
  string *this_07;
  vector<double,std::allocator<double>> *this_08;
  char local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::operator=(this,(char *)param_1);
  std::allocator<char>::allocator();
  std::string::string(this_00,local_2c,(allocator *)&DAT_004c0e80);
  std::vector<std::string,std::allocator<std::string>>::resize
            (this_01,(uint)(param_1 + 4),(string *)param_2);
  std::string::~string(this_02);
  std::allocator<char>::~allocator(this_03);
  std::vector<double,std::allocator<double>>::resize
            (this_04,(uint)(param_1 + 0x10),(double *)param_2);
  std::string::operator=(this_05,(char *)(param_1 + 0x1c));
  *(undefined8 *)(param_1 + 0x20) = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_06,(uint)(param_1 + 0x28),(double *)param_2);
  std::string::operator=(this_07,(char *)(param_1 + 0x34));
  *(undefined8 *)(param_1 + 0x38) = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_08,(uint)(param_1 + 0x40),(double *)param_2);
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0;
  __Unwind_SjLj_Unregister();
  return;
}

