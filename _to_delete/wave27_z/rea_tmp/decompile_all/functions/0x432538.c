// rea decompile_all
// name: __static_initialization_and_destruction_0
// address: 0x432538
// body: available
// range: 0x432538-0x4325c7 inclusive
// range: 0x4325f1-0x432631 inclusive
// range: 0x43265b-0x43269b inclusive
// range: 0x4326c5-0x432705 inclusive
// range: 0x43272f-0x43276f inclusive
// range: 0x432799-0x4327d9 inclusive
// range: 0x432803-0x432843 inclusive
// range: 0x43286d-0x4328ad inclusive
// range: 0x4328d7-0x432917 inclusive
// range: 0x432947-0x432987 inclusive
// range: 0x4329b7-0x4329f7 inclusive
// range: 0x432a27-0x432a67 inclusive
// range: 0x432a97-0x432ae2 inclusive
// range: 0x432bc0-0x432dbc inclusive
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
  Init *extraout_ECX_08;
  vector<double,std::allocator<double>> *this_18;
  allocator<double> *this_19;
  Init *extraout_ECX_09;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_20;
  allocator<std::vector<double,std::allocator<double>>> *this_21;
  Init *extraout_ECX_10;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_22;
  allocator<std::vector<double,std::allocator<double>>> *this_23;
  Init *extraout_ECX_11;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_24;
  allocator<std::vector<double,std::allocator<double>>> *this_25;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_12;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_13;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_14;
  vector<double,std::allocator<double>> *extraout_ECX_15;
  vector<double,std::allocator<double>> *extraout_ECX_16;
  vector<double,std::allocator<double>> *extraout_ECX_17;
  vector<double,std::allocator<double>> *extraout_ECX_18;
  vector<double,std::allocator<double>> *extraout_ECX_19;
  vector<double,std::allocator<double>> *extraout_ECX_20;
  vector<double,std::allocator<double>> *extraout_ECX_21;
  vector<double,std::allocator<double>> *extraout_ECX_22;
  vector<double,std::allocator<double>> *extraout_ECX_23;
  vector<double,std::allocator<double>> *extraout_ECX_24;
  Init *extraout_ECX_25;
  Init *this_26;
  
  __Unwind_SjLj_Register();
  this_26 = this;
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::ios_base::Init::Init(this);
    this_26 = extraout_ECX;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_00,(allocator *)&_dAusFraCHT);
    std::allocator<double>::~allocator(this_01);
    this_26 = extraout_ECX_00;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_02,(allocator *)&_dPeaFraCHT);
    std::allocator<double>::~allocator(this_03);
    this_26 = extraout_ECX_01;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_04,(allocator *)&_dFerFraCHT);
    std::allocator<double>::~allocator(this_05);
    this_26 = extraout_ECX_02;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_06,(allocator *)&_dTempCHT);
    std::allocator<double>::~allocator(this_07);
    this_26 = extraout_ECX_03;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_08,(allocator *)&_dTimeCHT);
    std::allocator<double>::~allocator(this_09);
    this_26 = extraout_ECX_04;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_10,(allocator *)&_dAusFraISO);
    std::allocator<double>::~allocator(this_11);
    this_26 = extraout_ECX_05;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_12,(allocator *)&_dPeaFraISO);
    std::allocator<double>::~allocator(this_13);
    this_26 = extraout_ECX_06;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_14,(allocator *)&_dFerFraISO);
    std::allocator<double>::~allocator(this_15);
    this_26 = extraout_ECX_07;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_16,(allocator *)&_dTempISO);
    std::allocator<double>::~allocator(this_17);
    this_26 = extraout_ECX_08;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_18,(allocator *)&_dTimeISO);
    std::allocator<double>::~allocator(this_19);
    this_26 = extraout_ECX_09;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<std::vector<double,std::allocator<double>>>::allocator();
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::vector(this_20,(allocator *)&_dNewAusFraCHT);
    std::allocator<std::vector<double,std::allocator<double>>>::~allocator(this_21);
    this_26 = extraout_ECX_10;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<std::vector<double,std::allocator<double>>>::allocator();
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::vector(this_22,(allocator *)&_dNewPeaFraCHT);
    std::allocator<std::vector<double,std::allocator<double>>>::~allocator(this_23);
    this_26 = extraout_ECX_11;
  }
  if ((param_2 == 0xffff) && (param_1 == 1)) {
    std::allocator<std::vector<double,std::allocator<double>>>::allocator();
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::vector(this_24,(allocator *)&_dNewFerFraCHT);
    std::allocator<std::vector<double,std::allocator<double>>>::~allocator(this_25);
    this_26 = (Init *)extraout_ECX_12;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::~vector((vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)this_26);
    this_26 = (Init *)extraout_ECX_13;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::~vector((vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)this_26);
    this_26 = (Init *)extraout_ECX_14;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::~vector((vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)this_26);
    this_26 = (Init *)extraout_ECX_15;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_16;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_17;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_18;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_19;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_20;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_21;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_22;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_23;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = (Init *)extraout_ECX_24;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::vector<double,std::allocator<double>>::~vector
              ((vector<double,std::allocator<double>> *)this_26);
    this_26 = extraout_ECX_25;
  }
  if ((param_2 == 0xffff) && (param_1 == 0)) {
    std::ios_base::Init::~Init(this_26);
  }
  __Unwind_SjLj_Unregister();
  return;
}

