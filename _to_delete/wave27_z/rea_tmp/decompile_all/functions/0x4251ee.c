// rea decompile_all
// name: iniAllPhaseInfo
// address: 0x4251ee
// body: available
// range: 0x4251ee-0x4255c3 inclusive
// range: 0x4255f6-0x42560f inclusive
// range: 0x42564e-0x42595c inclusive
// range: 0x4259cd-0x4259e6 inclusive
// range: 0x425a25-0x425b08 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* iniAllPhaseInfo(strAllPhaseInfo*, int, int, int) */

void __cdecl iniAllPhaseInfo(strAllPhaseInfo *param_1,int param_2,int param_3,int param_4)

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
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_08;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_09;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_10;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_11;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_12;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_13;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_14;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_15;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_16;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_17;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_18;
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  *this_19;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_20;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_21;
  uint extraout_ECX;
  vector<double,std::allocator<double>> *this_22;
  uint extraout_ECX_00;
  vector<double,std::allocator<double>> *this_23;
  string *this_24;
  uint extraout_ECX_01;
  vector<std::string,std::allocator<std::string>> *this_25;
  string *this_26;
  allocator<char> *this_27;
  uint extraout_ECX_02;
  vector<double,std::allocator<double>> *this_28;
  uint extraout_ECX_03;
  vector<double,std::allocator<double>> *this_29;
  uint extraout_ECX_04;
  vector<double,std::allocator<double>> *this_30;
  uint extraout_ECX_05;
  vector<double,std::allocator<double>> *this_31;
  uint extraout_ECX_06;
  vector<double,std::allocator<double>> *this_32;
  uint extraout_ECX_07;
  vector<double,std::allocator<double>> *this_33;
  uint extraout_ECX_08;
  vector<double,std::allocator<double>> *this_34;
  uint extraout_ECX_09;
  vector<double,std::allocator<double>> *this_35;
  uint extraout_ECX_10;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_36;
  uint extraout_ECX_11;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_37;
  uint extraout_ECX_12;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_38;
  uint extraout_ECX_13;
  string *this_39;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  vector<std::string,std::allocator<std::string>> *this_40;
  string *this_41;
  allocator<char> *this_42;
  uint extraout_ECX_16;
  uint extraout_ECX_17;
  vector<double,std::allocator<double>> *this_43;
  uint extraout_ECX_18;
  uint extraout_ECX_19;
  vector<double,std::allocator<double>> *this_44;
  uint extraout_ECX_20;
  int local_e0;
  char local_9c [16];
  char local_8c [16];
  undefined8 local_7c;
  undefined8 local_74;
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
  local_24 = 0;
  std::vector<double,std::allocator<double>>::resize(this,(uint)(param_1 + 0xc),(double *)param_3);
  local_2c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_00,(uint)(param_1 + 0x18),(double *)param_3);
  local_34 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_01,(uint)(param_1 + 0x24),(double *)param_3);
  local_3c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_02,(uint)(param_1 + 0x30),(double *)param_3);
  local_44 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_03,(uint)(param_1 + 0x3c),(double *)param_3);
  local_4c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_04,(uint)(param_1 + 0x48),(double *)param_3);
  local_54 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_05,(uint)(param_1 + 0x54),(double *)param_3);
  local_5c = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_06,(uint)(param_1 + 0x60),(double *)param_3);
  local_64 = 0;
  std::vector<double,std::allocator<double>>::resize
            (this_07,(uint)(param_1 + 0x6c),(double *)param_3);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_08,(uint)(param_1 + 0x78));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_09,(uint)(param_1 + 0x84));
  std::
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  ::resize(this_10,(uint)(param_1 + 0x90));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_11,(uint)(param_1 + 0x9c));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_12,(uint)(param_1 + 0xa8));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_13,(uint)(param_1 + 0xb4));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_14,(uint)(param_1 + 0xc0));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_15,(uint)(param_1 + 0xcc));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_16,(uint)(param_1 + 0xd8));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_17,(uint)(param_1 + 0xe4));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_18,(uint)(param_1 + 0xf0));
  std::
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  ::resize(this_19,(uint)(param_1 + 0xfc));
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_20,(uint)(param_1 + 0x108));
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_21,(uint)(param_1 + 0x114));
  uVar1 = extraout_ECX;
  for (local_68 = 0; local_68 < param_3; local_68 = local_68 + 1) {
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](uVar1);
    local_74 = 0;
    std::vector<double,std::allocator<double>>::resize(this_22,uVar1,(double *)param_2);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_00);
    local_7c = 0;
    std::vector<double,std::allocator<double>>::resize(this_23,uVar1,(double *)param_2);
    std::allocator<char>::allocator();
    std::string::string(this_24,local_8c,(allocator *)&_rdata);
    uVar1 = std::
            vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            ::operator[](extraout_ECX_01);
    std::vector<std::string,std::allocator<std::string>>::resize(this_25,uVar1,(string *)param_4);
    std::string::~string(this_26);
    std::allocator<char>::~allocator(this_27);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_02);
    std::vector<double,std::allocator<double>>::resize(this_28,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_03);
    std::vector<double,std::allocator<double>>::resize(this_29,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_04);
    std::vector<double,std::allocator<double>>::resize(this_30,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_05);
    std::vector<double,std::allocator<double>>::resize(this_31,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_06);
    std::vector<double,std::allocator<double>>::resize(this_32,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_07);
    std::vector<double,std::allocator<double>>::resize(this_33,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_08);
    std::vector<double,std::allocator<double>>::resize(this_34,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_09);
    std::vector<double,std::allocator<double>>::resize(this_35,uVar1,(double *)param_4);
    uVar1 = std::
            vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
            ::operator[](extraout_ECX_10);
    std::
    vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
    ::resize(this_36,uVar1);
    uVar1 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_11);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_37,uVar1);
    uVar1 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_12);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_38,uVar1);
    uVar1 = extraout_ECX_13;
    for (local_e0 = 0; local_e0 < param_4; local_e0 = local_e0 + 1) {
      std::allocator<char>::allocator();
      std::string::string(this_39,local_9c,(allocator *)&_rdata);
      std::
      vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
      ::operator[](extraout_ECX_14);
      uVar1 = std::
              vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
              ::operator[](extraout_ECX_15);
      std::vector<std::string,std::allocator<std::string>>::resize(this_40,uVar1,(string *)param_2);
      std::string::~string(this_41);
      std::allocator<char>::~allocator(this_42);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_16);
      uVar1 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_17);
      std::vector<double,std::allocator<double>>::resize(this_43,uVar1,(double *)param_2);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_18);
      uVar1 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_19);
      std::vector<double,std::allocator<double>>::resize(this_44,uVar1,(double *)param_2);
      uVar1 = extraout_ECX_20;
    }
  }
  __Unwind_SjLj_Unregister();
  return;
}

