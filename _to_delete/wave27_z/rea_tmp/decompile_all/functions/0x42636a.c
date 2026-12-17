// rea decompile_all
// name: iniKineticParams
// address: 0x42636a
// body: available
// range: 0x42636a-0x42642a inclusive
// range: 0x42645a-0x426470 inclusive
// range: 0x4264ac-0x42659f inclusive
// range: 0x4265cf-0x4265e5 inclusive
// range: 0x426621-0x426816 inclusive
// range: 0x426846-0x42685c inclusive
// range: 0x426898-0x426aa0 inclusive
// range: 0x426b46-0x426b5c inclusive
// range: 0x426b98-0x426c09 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* iniKineticParams(strKineticParams*, int, int, int) */

void __cdecl iniKineticParams(strKineticParams *param_1,int param_2,int param_3,int param_4)

{
  char *pcVar1;
  undefined8 *puVar2;
  uint uVar3;
  string *this;
  string *this_00;
  vector<std::string,std::allocator<std::string>> *this_01;
  string *this_02;
  allocator<char> *this_03;
  vector<double,std::allocator<double>> *this_04;
  uint extraout_ECX;
  string *this_05;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  string *this_06;
  vector<std::string,std::allocator<std::string>> *this_07;
  string *this_08;
  allocator<char> *this_09;
  vector<double,std::allocator<double>> *extraout_ECX_02;
  string *this_10;
  vector<double,std::allocator<double>> *extraout_ECX_03;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_11;
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  *this_12;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_13;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_04;
  vector<double,std::allocator<double>> *this_14;
  uint extraout_ECX_05;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_15;
  uint extraout_ECX_06;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_16;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_07;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_17;
  string *this_18;
  uint extraout_ECX_08;
  uint extraout_ECX_09;
  vector<std::string,std::allocator<std::string>> *this_19;
  string *this_20;
  allocator<char> *this_21;
  uint extraout_ECX_10;
  uint extraout_ECX_11;
  vector<double,std::allocator<double>> *this_22;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_12;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_23;
  vector<double,std::allocator<double>> *extraout_ECX_13;
  vector<double,std::allocator<double>> *pvVar4;
  vector<double,std::allocator<double>> *this_24;
  uint extraout_ECX_14;
  vector<double,std::allocator<double>> *this_25;
  vector<double,std::allocator<double>> *extraout_ECX_15;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_26;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_27;
  string *this_28;
  uint extraout_ECX_16;
  vector<std::string,std::allocator<std::string>> *this_29;
  string *this_30;
  allocator<char> *this_31;
  uint extraout_ECX_17;
  vector<double,std::allocator<double>> *this_32;
  int local_60;
  int local_48;
  char local_3c [16];
  char local_2c [28];
  
  __Unwind_SjLj_Register();
  std::string::operator=(this,(char *)param_1);
  *(int *)(param_1 + 0x2c) = param_2;
  std::allocator<char>::allocator();
  std::string::string(this_00,local_2c,(allocator *)&DAT_004c0e80);
  std::vector<std::string,std::allocator<std::string>>::resize
            (this_01,(uint)(param_1 + 4),(string *)param_2);
  std::string::~string(this_02);
  std::allocator<char>::~allocator(this_03);
  std::vector<double,std::allocator<double>>::resize
            (this_04,(uint)(param_1 + 0x10),(double *)param_2);
  uVar3 = extraout_ECX;
  for (local_48 = 0; local_48 < param_2; local_48 = local_48 + 1) {
    pcVar1 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[](uVar3);
    std::string::operator=(this_05,pcVar1);
    puVar2 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_00);
    *puVar2 = 0;
    uVar3 = extraout_ECX_01;
  }
  *(int *)(param_1 + 0x30) = param_4;
  std::allocator<char>::allocator();
  std::string::string(this_06,local_3c,(allocator *)&DAT_004c0e80);
  std::vector<std::string,std::allocator<std::string>>::resize
            (this_07,(uint)(param_1 + 0x1c),(string *)param_4);
  std::string::~string(this_08);
  std::allocator<char>::~allocator(this_09);
  pvVar4 = extraout_ECX_02;
  for (local_48 = 0; local_48 < param_4; local_48 = local_48 + 1) {
    pcVar1 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]((uint)pvVar4);
    std::string::operator=(this_10,pcVar1);
    pvVar4 = extraout_ECX_03;
  }
  *(int *)(param_1 + 0x28) = param_3;
  std::vector<double,std::allocator<double>>::resize
            (pvVar4,(uint)(param_1 + 0x34),(double *)param_3);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_11,(uint)(param_1 + 0x40));
  std::
  vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
  ::resize(this_12,(uint)(param_1 + 0x4c));
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_13,(uint)(param_1 + 0x58));
  this_17 = extraout_ECX_04;
  for (local_48 = 0; local_48 < param_3; local_48 = local_48 + 1) {
    uVar3 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)this_17);
    std::vector<double,std::allocator<double>>::resize(this_14,uVar3,(double *)param_4);
    uVar3 = std::
            vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
            ::operator[](extraout_ECX_05);
    std::
    vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
    ::resize(this_15,uVar3);
    uVar3 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_06);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_16,uVar3);
    this_17 = extraout_ECX_07;
    for (local_60 = 0; local_60 < param_4; local_60 = local_60 + 1) {
      std::allocator<char>::allocator();
      std::string::string(this_18,local_3c,(allocator *)&DAT_004c0e80);
      std::
      vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
      ::operator[](extraout_ECX_08);
      uVar3 = std::
              vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
              ::operator[](extraout_ECX_09);
      std::vector<std::string,std::allocator<std::string>>::resize(this_19,uVar3,(string *)param_2);
      std::string::~string(this_20);
      std::allocator<char>::~allocator(this_21);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_10);
      uVar3 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_11);
      std::vector<double,std::allocator<double>>::resize(this_22,uVar3,(double *)param_2);
      this_17 = extraout_ECX_12;
    }
  }
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_17,(uint)(param_1 + 100));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_23,(uint)(param_1 + 0x70));
  pvVar4 = extraout_ECX_13;
  for (local_60 = 0; local_60 < param_4; local_60 = local_60 + 1) {
    uVar3 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)pvVar4);
    std::vector<double,std::allocator<double>>::resize(this_24,uVar3,(double *)param_3);
    uVar3 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_14);
    std::vector<double,std::allocator<double>>::resize(this_25,uVar3,(double *)param_3);
    pvVar4 = extraout_ECX_15;
  }
  std::vector<double,std::allocator<double>>::resize
            (pvVar4,(uint)(param_1 + 0x7c),(double *)param_3);
  std::
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  ::resize(this_26,(uint)(param_1 + 0x88));
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_27,(uint)(param_1 + 0x94));
  for (local_60 = 0; local_60 < param_3; local_60 = local_60 + 1) {
    std::allocator<char>::allocator();
    std::string::string(this_28,local_3c,(allocator *)&DAT_004c0e80);
    uVar3 = std::
            vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            ::operator[](extraout_ECX_16);
    std::vector<std::string,std::allocator<std::string>>::resize(this_29,uVar3,(string *)param_2);
    std::string::~string(this_30);
    std::allocator<char>::~allocator(this_31);
    uVar3 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_17);
    std::vector<double,std::allocator<double>>::resize(this_32,uVar3,(double *)param_2);
  }
  __Unwind_SjLj_Unregister();
  return;
}

