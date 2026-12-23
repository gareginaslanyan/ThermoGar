// rea decompile_all
// name: nucCalc
// address: 0x43862e
// body: available
// range: 0x43862e-0x4386b7 inclusive
// range: 0x4386e7-0x4386fd inclusive
// range: 0x438739-0x4388a5 inclusive
// range: 0x4388d5-0x4388eb inclusive
// range: 0x43891b-0x438931 inclusive
// range: 0x438977-0x438a03 inclusive
// range: 0x438a2c-0x438a77 inclusive
// range: 0x438aa0-0x438aeb inclusive
// range: 0x438b14-0x438b5f inclusive
// range: 0x438b85-0x438b9a inclusive
// range: 0x438c2b-0x43921f inclusive
// range: 0x43924f-0x439265 inclusive
// range: 0x439295-0x4392ab inclusive
// range: 0x4392e1-0x4394ad inclusive
// range: 0x4394dd-0x4394f3 inclusive
// range: 0x439526-0x43953f inclusive
// range: 0x439572-0x43968f inclusive
// range: 0x4396bf-0x4396d5 inclusive
// range: 0x439708-0x439721 inclusive
// range: 0x439754-0x4398c4 inclusive
// range: 0x4398f4-0x43990a inclusive
// range: 0x43993d-0x439956 inclusive
// range: 0x439989-0x439b04 inclusive
// range: 0x439b34-0x439b4a inclusive
// range: 0x439b7d-0x439b96 inclusive
// range: 0x439bc9-0x439e18 inclusive
// range: 0x439e48-0x439e5e inclusive
// range: 0x439e91-0x439eaa inclusive
// range: 0x439edd-0x43a014 inclusive
// range: 0x43a044-0x43a05a inclusive
// range: 0x43a08d-0x43a0a6 inclusive
// range: 0x43a0d9-0x43a1ef inclusive
// range: 0x43a3f4-0x43a40a inclusive
// range: 0x43a43d-0x43a456 inclusive
// range: 0x43a489-0x43a830 inclusive
// range: 0x43a860-0x43a8d7 inclusive
// range: 0x43a94b-0x43a966 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* nucCalc(char*) */

undefined4 __cdecl nucCalc(char *param_1)

{
  double dVar1;
  double dVar2;
  char cVar3;
  bool bVar4;
  int *piVar5;
  vector<double,std::allocator<double>> *pvVar6;
  uint uVar7;
  vector<int,std::allocator<int>> *this;
  vector<std::string,std::allocator<std::string>> *this_00;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *pvVar8;
  string *psVar9;
  string *psVar10;
  double *pdVar11;
  undefined8 *puVar12;
  double *pdVar13;
  double *pdVar14;
  undefined8 *puVar15;
  string *this_01;
  string *this_02;
  allocator<char> *this_03;
  vector<int,std::allocator<int>> *this_04;
  uint extraout_ECX;
  string *this_05;
  string *this_06;
  string *this_07;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  allocator<char> *this_08;
  allocator<char> *this_09;
  allocator<char> *this_10;
  allocator<char> *this_11;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_12;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_13;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_14;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_15;
  vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
  *this_16;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_17;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_18;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_19;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_20;
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  *this_21;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_22;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_23;
  string *extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  uint extraout_ECX_09;
  uint extraout_ECX_10;
  uint extraout_ECX_11;
  uint extraout_ECX_12;
  uint extraout_ECX_13;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  uint extraout_ECX_16;
  uint extraout_ECX_17;
  uint extraout_ECX_18;
  uint extraout_ECX_19;
  uint extraout_ECX_20;
  uint extraout_ECX_21;
  uint extraout_ECX_22;
  uint extraout_ECX_23;
  uint extraout_ECX_24;
  uint extraout_ECX_25;
  uint extraout_ECX_26;
  string *extraout_ECX_27;
  uint extraout_ECX_28;
  uint extraout_ECX_29;
  uint extraout_ECX_30;
  uint extraout_ECX_31;
  uint extraout_ECX_32;
  string *this_24;
  string *this_25;
  string *this_26;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_27;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_28;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_29;
  uint extraout_ECX_33;
  uint extraout_ECX_34;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *extraout_ECX_35;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *pmVar16;
  uint extraout_ECX_36;
  uint extraout_ECX_37;
  uint extraout_ECX_38;
  string *this_30;
  string *this_31;
  string *this_32;
  uint extraout_ECX_39;
  uint extraout_ECX_40;
  uint extraout_ECX_41;
  uint extraout_ECX_42;
  string *this_33;
  string *this_34;
  string *this_35;
  uint extraout_ECX_43;
  uint extraout_ECX_44;
  uint extraout_ECX_45;
  uint extraout_ECX_46;
  uint extraout_ECX_47;
  string *this_36;
  string *this_37;
  string *this_38;
  uint extraout_ECX_48;
  uint extraout_ECX_49;
  uint extraout_ECX_50;
  uint extraout_ECX_51;
  uint extraout_ECX_52;
  uint extraout_ECX_53;
  uint extraout_ECX_54;
  string *this_39;
  string *this_40;
  string *this_41;
  uint extraout_ECX_55;
  uint extraout_ECX_56;
  uint extraout_ECX_57;
  uint extraout_ECX_58;
  uint extraout_ECX_59;
  uint extraout_ECX_60;
  uint extraout_ECX_61;
  uint extraout_ECX_62;
  uint extraout_ECX_63;
  uint extraout_ECX_64;
  uint extraout_ECX_65;
  uint extraout_ECX_66;
  uint extraout_ECX_67;
  string *this_42;
  string *this_43;
  string *this_44;
  uint extraout_ECX_68;
  uint extraout_ECX_69;
  uint extraout_ECX_70;
  uint extraout_ECX_71;
  string *this_45;
  string *this_46;
  uint extraout_ECX_72;
  uint extraout_ECX_73;
  uint extraout_ECX_74;
  uint extraout_ECX_75;
  string *this_47;
  string *this_48;
  string *this_49;
  uint extraout_ECX_76;
  string *this_50;
  uint extraout_ECX_77;
  uint extraout_ECX_78;
  uint extraout_ECX_79;
  uint extraout_ECX_80;
  uint extraout_ECX_81;
  uint extraout_ECX_82;
  uint extraout_ECX_83;
  uint extraout_ECX_84;
  uint extraout_ECX_85;
  uint extraout_ECX_86;
  uint extraout_ECX_87;
  uint extraout_ECX_88;
  uint extraout_ECX_89;
  uint extraout_ECX_90;
  uint extraout_ECX_91;
  uint extraout_ECX_92;
  uint extraout_ECX_93;
  uint extraout_ECX_94;
  uint extraout_ECX_95;
  uint extraout_ECX_96;
  uint extraout_ECX_97;
  uint extraout_ECX_98;
  uint extraout_ECX_99;
  uint extraout_ECX_x00100;
  uint extraout_ECX_x00101;
  uint extraout_ECX_x00102;
  uint extraout_ECX_x00103;
  uint extraout_ECX_x00104;
  uint extraout_ECX_x00105;
  uint extraout_ECX_x00106;
  uint extraout_ECX_x00107;
  uint extraout_ECX_x00108;
  uint extraout_ECX_x00109;
  string *extraout_ECX_x00110;
  float10 fVar17;
  float10 fVar18;
  undefined1 uStack00000000;
  string *local_2c0;
  undefined4 local_94;
  undefined4 local_90;
  string local_8c [16];
  string local_7c [16];
  string local_6c [4];
  string asStack_68 [4];
  string asStack_64 [4];
  string asStack_60 [4];
  undefined4 local_5c;
  int local_58;
  int local_54;
  int local_50;
  undefined8 local_4c;
  string local_3c [16];
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<char>::allocator();
  std::string::string(this_01,(char *)local_2c,(allocator *)"configs/ttpconfig.def");
  readConfigFile();
  std::string::~string(this_02);
  std::allocator<char>::~allocator(this_03);
  local_4c = 0x3ff0000000000000;
  local_50 = 0;
  local_54 = 0;
  local_58 = 0;
  local_5c = 0;
  std::vector<int,std::allocator<int>>::resize(this_04,0x5152b4,_numPhasePre);
  uVar7 = extraout_ECX;
  for (local_50 = 0; local_50 < (int)_numPhasePre; local_50 = local_50 + 1) {
    piVar5 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7);
    std::vector<std::string,std::allocator<std::string>>::operator[]((uint)local_2c);
    std::operator+(local_6c,&_type);
    std::operator+(local_2c,local_6c);
    std::operator+(local_3c,(char *)local_2c);
    fVar17 = (float10)extractValue();
    *piVar5 = (int)ROUND(fVar17);
    std::string::~string(this_05);
    std::string::~string(this_06);
    std::string::~string(this_07);
    piVar5 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_00);
    _totalCases = _totalCases + *piVar5;
    uVar7 = extraout_ECX_01;
  }
  std::allocator<char>::allocator();
  std::string::string(local_6c,(char *)local_6c,(allocator *)&DAT_0050d65f);
  std::allocator<char>::~allocator(this_08);
  std::allocator<char>::allocator();
  std::string::string(asStack_68,(char *)asStack_68,(allocator *)&DAT_0050d661);
  std::allocator<char>::~allocator(this_09);
  std::allocator<char>::allocator();
  std::string::string(asStack_64,(char *)asStack_64,(allocator *)&DAT_0050d663);
  std::allocator<char>::~allocator(this_10);
  std::allocator<char>::allocator();
  std::string::string(asStack_60,(char *)asStack_60,(allocator *)&DAT_0050d665);
  std::allocator<char>::~allocator(this_11);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_12,0x515320);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_13,0x51532c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_14,0x515344);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_15,0x515338);
  std::
  vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
  ::resize(this_16,0x5152d8);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_17,0x5152e4);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_18,0x515308);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_19,0x5152f0);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_20,0x5152fc);
  std::
  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
  ::resize(this_21,0x515314);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_22,0x5152cc);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_23,0x5152c0);
  psVar9 = extraout_ECX_02;
  for (local_58 = 0; local_58 < (int)_numPhasePre; local_58 = local_58 + 1) {
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[]((uint)psVar9);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_03);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_04);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_05);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_06);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_07);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_08);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_09);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    this = (vector<int,std::allocator<int>> *)
           std::vector<int,std::allocator<int>>::operator[](extraout_ECX_10);
    uVar7 = std::
            vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
            ::operator[](extraout_ECX_11);
    std::vector<int,std::allocator<int>>::resize(this,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_12);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_13);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_14);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_15);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_16);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_17);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    pvVar6 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_18);
    uVar7 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_19);
    std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
    this_00 = (vector<std::string,std::allocator<std::string>> *)
              std::vector<int,std::allocator<int>>::operator[](extraout_ECX_20);
    uVar7 = std::
            vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            ::operator[](extraout_ECX_21);
    std::vector<std::string,std::allocator<std::string>>::resize(this_00,uVar7);
    pvVar8 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_22);
    uVar7 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_23);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar8,uVar7);
    pvVar8 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_24);
    uVar7 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_25);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar8,uVar7);
    local_54 = 0;
    uVar7 = extraout_ECX_26;
    while (piVar5 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7),
          local_54 < *piVar5) {
      pvVar6 = (vector<double,std::allocator<double>> *)
               std::vector<int,std::allocator<int>>::operator[]((uint)extraout_ECX_27);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_28);
      uVar7 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_29);
      std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
      pvVar6 = (vector<double,std::allocator<double>> *)
               std::vector<int,std::allocator<int>>::operator[](extraout_ECX_30);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_31);
      uVar7 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_32);
      std::vector<double,std::allocator<double>>::resize(pvVar6,uVar7);
      std::vector<std::string,std::allocator<std::string>>::operator[]((uint)local_7c);
      std::operator+(local_8c,&_type);
      std::operator+(local_7c,local_8c);
      std::operator+(local_2c,(char *)local_7c);
      std::operator+(local_3c,local_2c);
      std::string::~string(this_24);
      std::string::~string(this_25);
      std::string::~string(this_26);
      local_90 = std::
                 map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                 ::end(this_27);
      local_94 = std::
                 map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                 ::find((map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                         *)&local_90,(string *)&_configMap);
      cVar3 = std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator!=
                        (this_28,(_Rb_tree_iterator *)&local_94);
      pmVar16 = this_29;
      if (cVar3 != '\0') {
        psVar9 = (string *)
                 std::
                 map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                 ::operator[](this_29,(string *)&_configMap);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_33);
        psVar10 = (string *)
                  std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_34);
        std::string::operator=(psVar9,psVar10);
        pmVar16 = extraout_ECX_35;
      }
      std::
      vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::operator[]((uint)pmVar16);
      std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_36);
      std::operator+(local_7c,&_type);
      std::operator+(local_8c,local_7c);
      std::operator+(local_2c,(char *)local_8c);
      fVar17 = (float10)extractValue();
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_37);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_38);
      *pdVar11 = (double)fVar17;
      std::string::~string(this_30);
      std::string::~string(this_31);
      std::string::~string(this_32);
      if (local_54 == 0) {
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_39);
        std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_40);
        std::operator+(local_7c,&_type);
        std::operator+(local_8c,local_7c);
        std::operator+(local_2c,(char *)local_8c);
        fVar17 = (float10)extractValue();
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_41);
        pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_42);
        *pdVar11 = (double)fVar17;
        std::string::~string(this_33);
        std::string::~string(this_34);
        std::string::~string(this_35);
      }
      else {
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_39);
        puVar15 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_43);
        puVar12 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_44);
        *puVar15 = *puVar12;
      }
      std::
      vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::operator[]((uint)local_8c);
      std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_45);
      std::operator+(local_7c,&_type);
      std::operator+(local_8c,local_7c);
      std::operator+(local_2c,(char *)local_8c);
      fVar17 = (float10)extractValue();
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_46);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_47);
      *pdVar11 = (double)fVar17;
      std::string::~string(this_36);
      std::string::~string(this_37);
      std::string::~string(this_38);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_48);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_49);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_50);
      pdVar13 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_51);
      *pdVar11 = (*pdVar13 * 3.1415926) / 180.0;
      std::
      vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::operator[]((uint)local_8c);
      std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_52);
      std::operator+(local_7c,&_type);
      std::operator+(local_8c,local_7c);
      std::operator+(local_2c,(char *)local_8c);
      fVar17 = (float10)extractValue();
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_53);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_54);
      *pdVar11 = (double)fVar17;
      std::string::~string(this_39);
      std::string::~string(this_40);
      std::string::~string(this_41);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_55);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_56);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_57);
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_58);
      fVar17 = (float10)cos();
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_59);
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_60);
      fVar18 = (float10)cos();
      fVar18 = (float10)std::pow((double)fVar18,3);
      *pdVar11 = (double)(((float10)(double)((float10)2.0 - (float10)3.0 * fVar17) + fVar18) /
                         (float10)4.0);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_61);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_62);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_63);
      pdVar13 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_64);
      fVar17 = (float10)std::pow(*pdVar13,3);
      *pdVar11 = (double)(((float10)50.26544 * fVar17) / (float10)3.0);
      std::
      vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::operator[]((uint)local_2c);
      std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_65);
      std::operator+(local_7c,&_type);
      std::operator+(local_8c,local_7c);
      std::operator+(local_2c,(char *)local_8c);
      fVar17 = (float10)extractValue();
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_66);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_67);
      *pdVar11 = (double)fVar17;
      std::string::~string(this_42);
      std::string::~string(this_43);
      std::string::~string(this_44);
      std::
      vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
      ::operator[](extraout_ECX_68);
      psVar9 = (string *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_69);
      std::
      vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::operator[](extraout_ECX_70);
      std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_71);
      std::operator+(local_7c,&_type);
      std::operator+(local_8c,local_7c);
      std::operator+(local_2c,(char *)local_8c);
      fVar17 = (float10)extractValue();
      *(int *)psVar9 = (int)ROUND(fVar17);
      std::string::~string(psVar9);
      std::string::~string(this_45);
      std::string::~string(this_46);
      std::
      vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
      ::operator[](extraout_ECX_72);
      std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_73);
      std::operator+(local_7c,&_type);
      std::operator+(local_8c,local_7c);
      std::operator+(local_2c,(char *)local_8c);
      fVar17 = (float10)extractValue();
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_74);
      pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_75);
      *pdVar11 = (double)fVar17;
      std::string::~string(this_47);
      std::string::~string(this_48);
      std::string::~string(this_49);
      local_50 = 0;
      uVar7 = extraout_ECX_76;
      while (piVar5 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7),
            local_50 < *piVar5) {
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[]((uint)this_50);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_77);
        pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_78);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_79);
        pdVar13 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_80);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_81);
        pdVar14 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_82);
        dVar1 = *pdVar13;
        dVar2 = *pdVar14;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[]((uint)pdVar13);
        pdVar13 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_83);
        fVar17 = (float10)std::pow(*pdVar13,3);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_84);
        pdVar13 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_85);
        fVar18 = (float10)std::pow(*pdVar13,2);
        *pdVar11 = (double)((float10)(double)((float10)(dVar1 * dVar2) * fVar17) / fVar18);
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[](extraout_ECX_86);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_87);
        pdVar11 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_88);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_89);
        pdVar13 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_90);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_91);
        pdVar14 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_92);
        dVar1 = *pdVar13;
        dVar2 = *pdVar14;
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[](extraout_ECX_93);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_94);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_95);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_96);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_97);
        fVar17 = (float10)exp();
        fVar18 = (float10)std::pow(3.515e-10,2);
        *pdVar11 = (double)((float10)(double)((float10)(dVar1 * dVar2) * fVar17) / fVar18);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_98);
        psVar9 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_99);
        bVar4 = std::operator==(psVar9,"M(C,N) Matrix");
        uVar7 = extraout_ECX_x00100;
        if (bVar4) {
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00100);
          pdVar11 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00101);
          uVar7 = extraout_ECX_x00102;
          if (*pdVar11 <= 0.0) {
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00102);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00103);
            puVar15 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00104);
            *puVar15 = 0;
            uVar7 = extraout_ECX_x00105;
          }
        }
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[](uVar7);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_x00106);
        pdVar11 = (double *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00107);
        *pdVar11 = *pdVar11 * __dNrRatio;
        local_50 = local_50 + 1;
        uVar7 = extraout_ECX_x00108;
      }
      std::string::~string(this_50);
      local_54 = local_54 + 1;
      uVar7 = extraout_ECX_x00109;
    }
    psVar9 = extraout_ECX_27;
  }
  if (&uStack00000000 != (undefined1 *)0x6c) {
    local_2c0 = (string *)&local_5c;
    while (local_6c != local_2c0) {
      local_2c0 = local_2c0 + -4;
      std::string::~string(psVar9);
      psVar9 = extraout_ECX_x00110;
    }
  }
  __Unwind_SjLj_Unregister();
  return 0;
}

