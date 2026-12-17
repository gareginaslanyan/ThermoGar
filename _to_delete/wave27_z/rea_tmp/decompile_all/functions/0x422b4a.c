// rea decompile_all
// name: getSummaryOut
// address: 0x422b4a
// body: available
// range: 0x422b4a-0x422bfa inclusive
// range: 0x422c2a-0x422c40 inclusive
// range: 0x422c66-0x422c72 inclusive
// range: 0x422cae-0x422e28 inclusive
// range: 0x422f87-0x422fa5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getSummaryOut(char*, std::string, std::vector<std::string, std::allocator<std::string > >,
   std::vector<double, std::allocator<double> >, int, int, double, double, double) */

undefined4 __cdecl getSummaryOut(void)

{
  undefined4 uVar1;
  string *this;
  string *this_00;
  allocator<char> *this_01;
  allocator<std::string> *this_02;
  string *this_03;
  string *this_04;
  vector<std::string,std::allocator<std::string>> *this_05;
  vector<double,std::allocator<double>> *this_06;
  vector<std::string,std::allocator<std::string>> *this_07;
  vector<std::string,std::allocator<std::string>> *this_08;
  string local_6c [16];
  vector local_5c [16];
  allocator local_4c [16];
  vector local_3c [16];
  undefined1 local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<std::string>::allocator();
  std::allocator<char>::allocator();
  std::string::string(this,(char *)local_4c,(allocator *)&DAT_004c0de0);
  std::vector<std::string,std::allocator<std::string>>::vector
            ((uint)local_2c,(string *)0x0,local_4c);
  std::string::~string(this_00);
  std::allocator<char>::~allocator(this_01);
  std::allocator<std::string>::~allocator(this_02);
  std::vector<std::string,std::allocator<std::string>>::vector(local_5c);
  std::vector<double,std::allocator<double>>::vector(local_4c);
  std::vector<std::string,std::allocator<std::string>>::vector(local_3c);
  std::string::string(this_03,local_6c);
  uVar1 = getSummaryOut();
  std::string::~string(this_04);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_05);
  std::vector<double,std::allocator<double>>::~vector(this_06);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_07);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_08);
  __Unwind_SjLj_Unregister();
  return uVar1;
}

