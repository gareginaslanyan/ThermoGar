// rea decompile_all
// name: __static_initialization_and_destruction_0
// address: 0x43387c
// body: available
// range: 0x43387c-0x43396e inclusive
// range: 0x433998-0x4339d8 inclusive
// range: 0x433a02-0x433a42 inclusive
// range: 0x433a6c-0x433ab4 inclusive
// range: 0x433b0b-0x433c38 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __static_initialization_and_destruction_0(int, int) */

void __cdecl __static_initialization_and_destruction_0(int param_1,int param_2)

{
  Init *this;
  string *extraout_ECX;
  string *extraout_ECX_00;
  string *extraout_ECX_01;
  string *extraout_ECX_02;
  vector<std::string,std::allocator<std::string>> *this_00;
  allocator<std::string> *this_01;
  string *extraout_ECX_03;
  vector<double,std::allocator<double>> *this_02;
  allocator<double> *this_03;
  string *extraout_ECX_04;
  vector<double,std::allocator<double>> *this_04;
  allocator<double> *this_05;
  string *extraout_ECX_05;
  vector<double,std::allocator<double>> *this_06;
  allocator<double> *this_07;
  vector<double,std::allocator<double>> *extraout_ECX_06;
  vector<double,std::allocator<double>> *extraout_ECX_07;
  vector<double,std::allocator<double>> *extraout_ECX_08;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_09;
  string *extraout_ECX_10;
  string *extraout_ECX_11;
  string *extraout_ECX_12;
  Init *extraout_ECX_13;
  Init *this_08;
  
  __Unwind_SjLj_Register();
  this_08 = this;
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::ios_base::Init::Init(this);
    this_08 = (Init *)extraout_ECX;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::string::string((string *)this_08);
    this_08 = (Init *)extraout_ECX_00;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::string::string((string *)this_08);
    this_08 = (Init *)extraout_ECX_01;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::string::string((string *)this_08);
    this_08 = (Init *)extraout_ECX_02;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<std::string>::allocator();
    std::vector<std::string,std::allocator<std::string>>::vector(this_00,(allocator *)&_sEleInMat);
    std::allocator<std::string>::~allocator(this_01);
    this_08 = (Init *)extraout_ECX_03;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_02,(allocator *)&_dAlloyCompAT);
    std::allocator<double>::~allocator(this_03);
    this_08 = (Init *)extraout_ECX_04;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_04,(allocator *)&_dAlloyCompWT);
    std::allocator<double>::~allocator(this_05);
    this_08 = (Init *)extraout_ECX_05;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_06,(allocator *)&_HeatingRate);
    std::allocator<double>::~allocator(this_07);
    this_08 = (Init *)extraout_ECX_06;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_08);
    this_08 = (Init *)extraout_ECX_07;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_08);
    this_08 = (Init *)extraout_ECX_08;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_08);
    this_08 = (Init *)extraout_ECX_09;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<std::string,std::allocator<std::string>>::~vector
              ((vector<std::string,std::allocator<std::string>> *)this_08);
    this_08 = (Init *)extraout_ECX_10;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::string::~string((string *)this_08);
    this_08 = (Init *)extraout_ECX_11;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::string::~string((string *)this_08);
    this_08 = (Init *)extraout_ECX_12;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::string::~string((string *)this_08);
    this_08 = extraout_ECX_13;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::ios_base::Init::~Init(this_08);
  }
  __Unwind_SjLj_Unregister();
  return;
}

