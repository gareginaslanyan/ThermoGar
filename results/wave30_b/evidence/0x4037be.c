// rea decompile_all
// name: diffCalc0
// address: 0x4037be
// body: available
// range: 0x4037be-0x403846 inclusive
// range: 0x403882-0x40393d inclusive
// range: 0x403966-0x4039ba inclusive
// range: 0x4039e6-0x403b27 inclusive
// range: 0x403b5a-0x403b73 inclusive
// range: 0x403ba6-0x403bbf inclusive
// range: 0x403bf2-0x403c0b inclusive
// range: 0x403c41-0x403d6c inclusive
// range: 0x403d9f-0x403db8 inclusive
// range: 0x403deb-0x403e04 inclusive
// range: 0x403e37-0x403e50 inclusive
// range: 0x403e86-0x403ed9 inclusive
// range: 0x403f05-0x403fbd inclusive
// range: 0x4040de-0x4049fa inclusive
// range: 0x404aca-0x404ae5 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* diffCalc0(std::string, std::vector<std::vector<std::vector<double, std::allocator<double> >,
   std::allocator<std::vector<double, std::allocator<double> > > >,
   std::allocator<std::vector<std::vector<double, std::allocator<double> >,
   std::allocator<std::vector<double, std::allocator<double> > > > > >, double, bool) */

undefined4 __cdecl
diffCalc0(map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
          *param_1,uint param_2,double param_3,char param_4)

{
  double dVar1;
  char cVar2;
  double *pdVar3;
  vector<double,std::allocator<double>> *pvVar4;
  uint uVar5;
  int *piVar6;
  undefined8 *puVar7;
  double *pdVar8;
  double *pdVar9;
  string *this;
  allocator<char> *this_00;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_01;
  _Rb_tree_iterator<std::pair<std::string_const,std::string>> *this_02;
  string *this_03;
  allocator<double> *this_04;
  allocator<double> *this_05;
  uint extraout_ECX;
  string *this_06;
  string *this_07;
  string *this_08;
  string *this_09;
  uint extraout_ECX_00;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_14;
  allocator<std::vector<double,std::allocator<double>>> *this_15;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_16;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_17;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_18;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_19;
  string *this_20;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_01;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_21;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  double *extraout_ECX_09;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_10;
  uint extraout_ECX_11;
  uint extraout_ECX_12;
  uint extraout_ECX_13;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  uint extraout_ECX_16;
  uint extraout_ECX_17;
  double *extraout_ECX_18;
  double *extraout_ECX_19;
  double *extraout_ECX_20;
  uint extraout_ECX_21;
  uint extraout_ECX_22;
  uint extraout_ECX_23;
  uint extraout_ECX_24;
  uint extraout_ECX_25;
  uint extraout_ECX_26;
  uint extraout_ECX_27;
  uint extraout_ECX_28;
  uint extraout_ECX_29;
  uint extraout_ECX_30;
  uint extraout_ECX_31;
  uint extraout_ECX_32;
  uint extraout_ECX_33;
  uint extraout_ECX_34;
  uint extraout_ECX_35;
  uint extraout_ECX_36;
  uint extraout_ECX_37;
  uint extraout_ECX_38;
  uint extraout_ECX_39;
  uint extraout_ECX_40;
  uint extraout_ECX_41;
  uint extraout_ECX_42;
  uint extraout_ECX_43;
  uint extraout_ECX_44;
  uint extraout_ECX_45;
  uint extraout_ECX_46;
  uint extraout_ECX_47;
  uint extraout_ECX_48;
  uint extraout_ECX_49;
  uint extraout_ECX_50;
  uint extraout_ECX_51;
  uint extraout_ECX_52;
  uint extraout_ECX_53;
  uint extraout_ECX_54;
  uint extraout_ECX_55;
  uint extraout_ECX_56;
  uint extraout_ECX_57;
  uint extraout_ECX_58;
  uint extraout_ECX_59;
  uint extraout_ECX_60;
  uint extraout_ECX_61;
  double *extraout_ECX_62;
  uint extraout_ECX_63;
  uint extraout_ECX_64;
  uint extraout_ECX_65;
  uint extraout_ECX_66;
  uint extraout_ECX_67;
  uint extraout_ECX_68;
  uint extraout_ECX_69;
  double *extraout_ECX_70;
  vector<double,std::allocator<double>> *this_22;
  vector<double,std::allocator<double>> *this_23;
  string *this_24;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  int local_e0;
  string local_cc [16];
  string local_bc [16];
  string local_ac [24];
  undefined8 local_94;
  string local_8c [24];
  undefined8 local_74;
  undefined1 local_6c [24];
  undefined4 local_54;
  undefined4 local_50;
  undefined1 local_4c [16];
  string local_3c [20];
  int local_28;
  int local_24;
  char local_1d;
  
  local_1d = param_4;
  __Unwind_SjLj_Register();
  local_24 = 0;
  local_28 = 0;
  std::allocator<char>::allocator();
  std::string::string(this,(char *)local_3c,(allocator *)&DAT_0050a196);
  std::allocator<char>::~allocator(this_00);
  local_50 = std::
             map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
             ::end(this_01);
  local_54 = std::
             map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
             ::find((map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                     *)&local_50,(string *)&_configMap);
  cVar2 = std::_Rb_tree_iterator<std::pair<std::string_const,std::string>>::operator!=
                    (this_02,(_Rb_tree_iterator *)&local_54);
  if (cVar2 != '\0') {
    std::
    map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
    ::operator[](param_1,(string *)&_configMap);
    std::string::operator=(this_03,local_3c);
  }
  std::allocator<double>::allocator();
  local_74 = 0;
  std::vector<double,std::allocator<double>>::vector((uint)local_4c,_eleNum,(allocator *)&local_74);
  std::allocator<double>::~allocator(this_04);
  std::allocator<double>::allocator();
  local_94 = 0;
  std::vector<double,std::allocator<double>>::vector((uint)local_6c,_eleNum,(allocator *)&local_94);
  std::allocator<double>::~allocator(this_05);
  for (local_24 = 0; local_24 < (int)_eleNum; local_24 = local_24 + 1) {
    std::operator+((char *)local_cc,(string *)"Diff-");
    std::operator+(local_bc,(char *)local_cc);
    std::operator+(local_ac,local_bc);
    std::operator+(local_8c,(char *)local_ac);
    fVar10 = (float10)extractValue();
    pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX);
    *pdVar3 = (double)fVar10;
    std::string::~string(this_06);
    std::string::~string(this_07);
    std::string::~string(this_08);
    std::string::~string(this_09);
    std::operator+((char *)local_ac,(string *)"Diff-");
    std::operator+(local_bc,(char *)local_ac);
    std::operator+(local_cc,local_bc);
    std::operator+(local_8c,(char *)local_cc);
    fVar10 = (float10)extractValue();
    pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_00);
    *pdVar3 = (double)fVar10;
    std::string::~string(this_10);
    std::string::~string(this_11);
    std::string::~string(this_12);
    std::string::~string(this_13);
  }
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(this_14,(allocator *)local_8c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator(this_15);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_16,(uint)local_8c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_17,0x515080);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_18,0x51508c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_19,0x515098);
  std::operator+(local_cc,(char *)local_3c);
  fVar10 = (float10)extractValue();
  std::string::~string(this_20);
  this_21 = extraout_ECX_01;
  for (local_28 = 0; local_28 < _numPhasePre; local_28 = local_28 + 1) {
    pvVar4 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[]((uint)this_21);
    uVar5 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_02);
    std::vector<double,std::allocator<double>>::resize(pvVar4,uVar5);
    pvVar4 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_03);
    uVar5 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_04);
    std::vector<double,std::allocator<double>>::resize(pvVar4,uVar5);
    pvVar4 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_05);
    uVar5 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_06);
    std::vector<double,std::allocator<double>>::resize(pvVar4,uVar5);
    pvVar4 = (vector<double,std::allocator<double>> *)
             std::vector<int,std::allocator<int>>::operator[](extraout_ECX_07);
    uVar5 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_08);
    std::vector<double,std::allocator<double>>::resize(pvVar4,uVar5);
    local_24 = 0;
    pdVar3 = extraout_ECX_09;
    while (piVar6 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pdVar3),
          local_24 < *piVar6) {
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[]((uint)extraout_ECX_10);
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11)
      ;
      *puVar7 = 0;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_12);
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13)
      ;
      *puVar7 = 0;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_14);
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_15)
      ;
      *puVar7 = 0;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_16);
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_17)
      ;
      *puVar7 = 0;
      pdVar3 = extraout_ECX_18;
      for (local_e0 = 0; local_e0 < (int)_eleNum; local_e0 = local_e0 + 1) {
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
        pdVar3 = extraout_ECX_19;
        if ((0.0 < *pdVar8) &&
           (pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_19),
           pdVar3 = extraout_ECX_20, 0.0 < *pdVar8)) {
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[]((uint)extraout_ECX_20);
          pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_21)
          ;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_22);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_23);
          pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_24)
          ;
          *pdVar3 = *pdVar3 + *pdVar8;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[]((uint)pdVar3);
          pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_25)
          ;
          pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_26)
          ;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_27);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_28);
          pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_29)
          ;
          *pdVar3 = *pdVar3 + *pdVar8 * *pdVar9;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[]((uint)pdVar8);
          pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_30)
          ;
          pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_31)
          ;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](param_2);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_32);
          pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_33)
          ;
          *pdVar3 = *pdVar3 + *pdVar8 * *pdVar9;
        }
      }
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[]((uint)pdVar3);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_34);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_35);
      pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_36);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_37);
      pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_38);
      *pdVar3 = *pdVar8 / *pdVar9;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[]((uint)pdVar3);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_39);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_40);
      pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_41);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_42);
      pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_43);
      *pdVar3 = *pdVar8 / *pdVar9;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[]((uint)pdVar3);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_44);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_45);
      pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_46);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_47);
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_48);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_49);
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_50);
      fVar11 = (float10)exp();
      *pdVar3 = (double)((float10)*pdVar8 * fVar11);
      if ((param_3 != 0.0) || (NAN(param_3))) {
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[]((uint)pdVar3);
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_51);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_52);
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_53);
        *pdVar3 = *pdVar8 - 63000.0;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_54);
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_55);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_56);
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_57);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_58);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_59);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_60);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_61);
        fVar11 = (float10)exp();
        dVar1 = *pdVar8;
        fVar12 = (float10)exp();
        *pdVar3 = (double)(fVar12 * (float10)(double)(fVar11 * (float10)dVar1));
        pdVar3 = extraout_ECX_62;
      }
      if (local_1d != '\0') {
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[]((uint)pdVar3);
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_63);
        dVar1 = *pdVar3;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_64);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_65);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_66);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_67);
        fVar11 = (float10)exp();
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_68);
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_69);
        *pdVar3 = *pdVar3 + (double)(fVar11 * (float10)(dVar1 / (double)fVar10));
        pdVar3 = extraout_ECX_70;
      }
      local_24 = local_24 + 1;
    }
    this_21 = extraout_ECX_10;
  }
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_21);
  std::vector<double,std::allocator<double>>::~vector(this_22);
  std::vector<double,std::allocator<double>>::~vector(this_23);
  std::string::~string(this_24);
  __Unwind_SjLj_Unregister();
  return 0;
}

