// rea decompile_all
// name: __static_initialization_and_destruction_0
// address: 0x42c174
// body: available
// range: 0x42c174-0x42c203 inclusive
// range: 0x42c22d-0x42c26d inclusive
// range: 0x42c297-0x42c2d7 inclusive
// range: 0x42c301-0x42c341 inclusive
// range: 0x42c36b-0x42c3ab inclusive
// range: 0x42c3d5-0x42c415 inclusive
// range: 0x42c43f-0x42c47f inclusive
// range: 0x42c4a9-0x42c4e9 inclusive
// range: 0x42c513-0x42c55e inclusive
// range: 0x42c608-0x42c77c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* __static_initialization_and_destruction_0(int, int) */

void __cdecl __static_initialization_and_destruction_0(int param_1,int param_2)

{
  Init *this;
  Init *extraout_ECX;
  vector<double,std::allocator<double>> *this_00;
  allocator<double> *this_01;
  Init *extraout_ECX_00;
  vector<double,std::allocator<double>> *this_02;
  allocator<double> *this_03;
  Init *extraout_ECX_01;
  vector<double,std::allocator<double>> *this_04;
  allocator<double> *this_05;
  Init *extraout_ECX_02;
  vector<double,std::allocator<double>> *this_06;
  allocator<double> *this_07;
  Init *extraout_ECX_03;
  vector<double,std::allocator<double>> *this_08;
  allocator<double> *this_09;
  Init *extraout_ECX_04;
  vector<double,std::allocator<double>> *this_10;
  allocator<double> *this_11;
  Init *extraout_ECX_05;
  vector<double,std::allocator<double>> *this_12;
  allocator<double> *this_13;
  Init *extraout_ECX_06;
  vector<double,std::allocator<double>> *this_14;
  allocator<double> *this_15;
  Init *extraout_ECX_07;
  vector<double,std::allocator<double>> *this_16;
  allocator<double> *this_17;
  vector<double,std::allocator<double>> *extraout_ECX_08;
  vector<double,std::allocator<double>> *extraout_ECX_09;
  vector<double,std::allocator<double>> *extraout_ECX_10;
  vector<double,std::allocator<double>> *extraout_ECX_11;
  vector<double,std::allocator<double>> *extraout_ECX_12;
  vector<double,std::allocator<double>> *extraout_ECX_13;
  vector<double,std::allocator<double>> *extraout_ECX_14;
  vector<double,std::allocator<double>> *extraout_ECX_15;
  vector<double,std::allocator<double>> *extraout_ECX_16;
  Init *extraout_ECX_17;
  Init *this_18;
  
  __Unwind_SjLj_Register();
  this_18 = this;
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::ios_base::Init::Init(this);
    this_18 = extraout_ECX;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_00,(allocator *)&_dMatCompAT);
    std::allocator<double>::~allocator(this_01);
    this_18 = extraout_ECX_00;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_02,(allocator *)&_dPeaCompAT);
    std::allocator<double>::~allocator(this_03);
    this_18 = extraout_ECX_01;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_04,(allocator *)&_dGPA);
    std::allocator<double>::~allocator(this_05);
    this_18 = extraout_ECX_02;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_06,(allocator *)&_dGFAA);
    std::allocator<double>::~allocator(this_07);
    this_18 = extraout_ECX_03;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_08,(allocator *)&_dGTemp);
    std::allocator<double>::~allocator(this_09);
    this_18 = extraout_ECX_04;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_10,(allocator *)&_dTA0);
    std::allocator<double>::~allocator(this_11);
    this_18 = extraout_ECX_05;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_12,(allocator *)&_dAusMFraEq0);
    std::allocator<double>::~allocator(this_13);
    this_18 = extraout_ECX_06;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_14,(allocator *)&_dFerCompA1WT);
    std::allocator<double>::~allocator(this_15);
    this_18 = extraout_ECX_07;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_16,(allocator *)&_dAusCompA3WT);
    std::allocator<double>::~allocator(this_17);
    this_18 = (Init *)extraout_ECX_08;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_09;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_10;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_11;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_12;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_13;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_14;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_15;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = (Init *)extraout_ECX_16;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_18);
    this_18 = extraout_ECX_17;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::ios_base::Init::~Init(this_18);
  }
  __Unwind_SjLj_Unregister();
  return;
}

