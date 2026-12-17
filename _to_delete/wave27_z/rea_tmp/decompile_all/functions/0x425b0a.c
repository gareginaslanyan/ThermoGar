// rea decompile_all
// name: iniScheilPhaseInfo
// address: 0x425b0a
// body: available
// range: 0x425b0a-0x425dcb inclusive
// range: 0x425dfb-0x425e11 inclusive
// range: 0x425e50-0x425ffc inclusive
// range: 0x42606d-0x426086 inclusive
// range: 0x4260c2-0x4261a2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* iniScheilPhaseInfo(strScheilPhaseInfo*, int, int, int) */

void __cdecl iniScheilPhaseInfo(strScheilPhaseInfo *param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  vector<double,std::allocator<double>> *this;
  vector<double,std::allocator<double>> *this_00;
  vector<double,std::allocator<double>> *this_01;
  vector<double,std::allocator<double>> *this_02;
  vector<double,std::allocator<double>> *this_03;
  vector<double,std::allocator<double>> *this_04;
  vector<double,std::allocator<double>> *this_05;
  vector<double,std::allocator<double>> *this_06;
  vector<double,std::allocator<double>> *this_07;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_08;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_09;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_10;
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  *this_11;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_12;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_13;
  string *this_14;
  uint extraout_ECX;
  vector<std::string,std::allocator<std::string>> *this_15;
  string *this_16;
  allocator<char> *this_17;
  uint extraout_ECX_00;
  vector<double,std::allocator<double>> *this_18;
  uint extraout_ECX_01;
  vector<double,std::allocator<double>> *this_19;
  uint extraout_ECX_02;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_20;
  uint extraout_ECX_03;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_21;
  uint extraout_ECX_04;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_22;
  string *this_23;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  vector<std::string,std::allocator<std::string>> *this_24;
  string *this_25;
  allocator<char> *this_26;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  vector<double,std::allocator<double>> *this_27;
  uint extraout_ECX_09;
  uint extraout_ECX_10;
  vector<double,std::allocator<double>> *this_28;
  int local_a0;
  char local_8c [16];
  char local_7c [20];
  int local_68;
  undefined8 local_64;
  undefined8 local_5c;
  undefined8 local_54;
  undefined8 local_4c;
  undefined8 local_44;
  undefined8 local_3c;
  undefined8 local_34;
  undefined8 local_2c;
  undefined8 local_24;
  
  __Unwind_SjLj_Register();
  *(int *)param_1 = param_3;
  *(int *)(param_1 + 4) = param_4;
  *(int *)(param_1 + 8) = param_2;
  *(undefined8 *)(param_1 + 0x10) = 0xbff0000000000000;
  *(undefined8 *)(param_1 + 0x18) = 0xbff0000000000000;
  local_24 = 0;
  std::vector<double,std::allocator<double>>::resize(this,(uint)(param_1 + 0x20),(double *)param_3);
  local_2c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_00,(uint)(param_1 + 0x2c),(double *)param_3);
  local_34 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_01,(uint)(param_1 + 0x38),(double *)param_3);
  local_3c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_02,(uint)(param_1 + 0x44),(double *)param_3);
  local_44 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_03,(uint)(param_1 + 0x50),(double *)param_3);
  local_4c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_04,(uint)(param_1 + 0x5c),(double *)param_3);
  local_54 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_05,(uint)(param_1 + 0x68),(double *)param_3);
  local_5c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_06,(uint)(param_1 + 0x74),(double *)param_3);
  local_64 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_07,(uint)(param_1 + 0x80),(double *)param_3);
  std::
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  ::resize(this_08,(uint)(param_1 + 0x8c));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_09,(uint)(param_1 + 0x98));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_10,(uint)(param_1 + 0xa4));
  std::
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  ::resize(this_11,(uint)(param_1 + 0xb0));
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_12,(uint)(param_1 + 0xbc));
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_13,(uint)(param_1 + 200));
  for (local_68 = 0; local_68 < param_3; local_68 = local_68 + 1) {
    std::allocator<char>::allocator();
    std::string::string(this_14,local_7c,(allocator *)&_rdata);
    uVar1 = std::
            vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            ::operator[](extraout_ECX);
    std::vector<std::string,std::allocator<std::string>>::resize(this_15,uVar1,(string *)param_4);
    std::string::~string(this_16);
    std::allocator<char>::~allocator(this_17);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_00);
    std::vector<double,std::allocator<double>>::resize(this_18,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_01);
    std::vector<double,std::allocator<double>>::resize(this_19,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
            ::operator[](extraout_ECX_02);
    std::
    vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
    ::resize(this_20,uVar1);
    uVar1 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_03);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_21,uVar1);
    uVar1 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_04);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_22,uVar1);
    for (local_a0 = 0; local_a0 < param_4; local_a0 = local_a0 + 1) {
      std::allocator<char>::allocator();
      std::string::string(this_23,local_8c,(allocator *)&_rdata);
      std::
      vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
      ::operator[](extraout_ECX_05);
      uVar1 = std::
              vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
              ::operator[](extraout_ECX_06);
      std::vector<std::string,std::allocator<std::string>>::resize(this_24,uVar1,(string *)param_2);
      std::string::~string(this_25);
      std::allocator<char>::~allocator(this_26);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_07);
      uVar1 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_08);
      std::vector<double,std::allocator<double>>::resize(this_27,uVar1,(double *)param_2);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_09);
      uVar1 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_10);
      std::vector<double,std::allocator<double>>::resize(this_28,uVar1,(double *)param_2);
    }
  }
  __Unwind_SjLj_Unregister();
  return;
}

