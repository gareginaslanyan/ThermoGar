// rea decompile_all
// name: getScheilPhaseInfo
// address: 0x41d400
// body: available
// range: 0x41d400-0x41d575 inclusive
// range: 0x41d5a1-0x41d5e0 inclusive
// range: 0x41d60c-0x41d64b inclusive
// range: 0x41d677-0x41d748 inclusive
// range: 0x41d77b-0x41d794 inclusive
// range: 0x41d7c0-0x41d912 inclusive
// range: 0x41d948-0x41da48 inclusive
// range: 0x41da7e-0x41db10 inclusive
// range: 0x41db46-0x41dd64 inclusive
// range: 0x41dd9a-0x41dfa1 inclusive
// range: 0x41dfd7-0x41e1e9 inclusive
// range: 0x41e21f-0x41e313 inclusive
// range: 0x41e349-0x41e430 inclusive
// range: 0x41e466-0x41e55a inclusive
// range: 0x41e590-0x41e6f3 inclusive
// range: 0x41e729-0x41e7e7 inclusive
// range: 0x41e81d-0x41e8e4 inclusive
// range: 0x41e91a-0x41ea25 inclusive
// range: 0x41ea5b-0x41eab1 inclusive
// range: 0x41eae7-0x41ec1d inclusive
// range: 0x41ec53-0x41ed66 inclusive
// range: 0x41ed9c-0x41edf2 inclusive
// range: 0x41ee28-0x41ef3a inclusive
// range: 0x41ef70-0x41effc inclusive
// range: 0x41f032-0x41f088 inclusive
// range: 0x41f0be-0x41f161 inclusive
// range: 0x41f197-0x41f228 inclusive
// range: 0x41f25e-0x41f48c inclusive
// range: 0x41f4c2-0x41f518 inclusive
// range: 0x41f54e-0x41f660 inclusive
// range: 0x41f696-0x41f722 inclusive
// range: 0x41f758-0x41f7ae inclusive
// range: 0x41f7e4-0x41f887 inclusive
// range: 0x41f8bd-0x41f951 inclusive
// range: 0x41fbd1-0x4203bd inclusive
// range: 0x4205b6-0x4205d1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x41d524 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getScheilPhaseInfo(char*, std::string, std::string, std::vector<std::string,
   std::allocator<std::string > >, strScheilPhaseInfo*) */

undefined4 __cdecl
getScheilPhaseInfo(undefined4 param_1,undefined4 param_2,string *param_3,undefined4 param_4,
                  int *param_5)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  int iVar4;
  string *psVar5;
  void *pvVar6;
  undefined8 *puVar7;
  double *pdVar8;
  double *pdVar9;
  undefined8 *puVar10;
  _func_ostream_ptr_ostream_ptr *p_Var11;
  string *this;
  string *this_00;
  ifstream *this_01;
  vector<std::string,std::allocator<std::string>> *this_02;
  ostream *this_03;
  vector<double,std::allocator<double>> *this_04;
  allocator<double> *this_05;
  vector<double,std::allocator<double>> *this_06;
  allocator<double> *this_07;
  vector<std::string,std::allocator<std::string>> *this_08;
  allocator<std::string> *this_09;
  vector<double,std::allocator<double>> *this_10;
  vector<double,std::allocator<double>> *this_11;
  string *this_12;
  vector<std::string,std::allocator<std::string>> *this_13;
  string *this_14;
  allocator<char> *this_15;
  istream *this_16;
  string *this_17;
  istream *this_18;
  string *this_19;
  string *this_20;
  string *this_21;
  string *this_22;
  string *this_23;
  string *this_24;
  string *this_25;
  string *this_26;
  uint extraout_ECX;
  string *this_27;
  string *this_28;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  string *this_29;
  string *this_30;
  uint extraout_ECX_02;
  istream *this_31;
  string *extraout_ECX_03;
  string *this_32;
  string *this_33;
  string *this_34;
  string *this_35;
  istream *extraout_ECX_04;
  istream *piVar12;
  ios *this_36;
  string *this_37;
  istream *this_38;
  string *this_39;
  string *this_40;
  string *this_41;
  istream *this_42;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  uint extraout_ECX_07;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *this_43;
  string *this_44;
  uint extraout_ECX_11;
  string *this_45;
  uint extraout_ECX_12;
  uint extraout_ECX_13;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  uint uVar13;
  string *extraout_ECX_16;
  string *extraout_ECX_17;
  string *this_46;
  string *this_47;
  uint extraout_ECX_18;
  string *this_48;
  string *extraout_ECX_19;
  string *this_49;
  string *this_50;
  uint extraout_ECX_20;
  string *this_51;
  string *extraout_ECX_21;
  string *this_52;
  string *this_53;
  uint extraout_ECX_22;
  string *this_54;
  string *extraout_ECX_23;
  string *this_55;
  string *this_56;
  uint extraout_ECX_24;
  string *this_57;
  string *extraout_ECX_25;
  string *this_58;
  string *this_59;
  string *this_60;
  uint extraout_ECX_26;
  uint extraout_ECX_27;
  string *this_61;
  string *this_62;
  uint extraout_ECX_28;
  uint extraout_ECX_29;
  uint extraout_ECX_30;
  uint extraout_ECX_31;
  string *this_63;
  string *this_64;
  string *this_65;
  string *this_66;
  string *this_67;
  uint extraout_ECX_32;
  uint extraout_ECX_33;
  string *this_68;
  string *extraout_ECX_34;
  string *this_69;
  string *this_70;
  string *this_71;
  string *this_72;
  string *this_73;
  string *this_74;
  string *this_75;
  string *extraout_ECX_35;
  uint extraout_ECX_36;
  string *this_76;
  string *this_77;
  string *this_78;
  uint extraout_ECX_37;
  uint extraout_ECX_38;
  string *this_79;
  string *extraout_ECX_39;
  string *this_80;
  string *this_81;
  string *this_82;
  string *this_83;
  string *this_84;
  string *this_85;
  string *this_86;
  string *extraout_ECX_40;
  uint extraout_ECX_41;
  string *this_87;
  string *this_88;
  string *this_89;
  string *this_90;
  string *this_91;
  string *this_92;
  string *this_93;
  string *this_94;
  string *this_95;
  string *this_96;
  string *this_97;
  string *this_98;
  string *this_99;
  string *this_x00100;
  string *this_x00101;
  string *this_x00102;
  string *this_x00103;
  string *this_x00104;
  string *this_x00105;
  string *this_x00106;
  string *extraout_ECX_42;
  string *extraout_ECX_43;
  uint extraout_ECX_44;
  uint extraout_ECX_45;
  uint extraout_ECX_46;
  string *this_x00107;
  uint extraout_ECX_47;
  uint extraout_ECX_48;
  uint extraout_ECX_49;
  string *extraout_ECX_50;
  string *this_x00108;
  string *this_x00109;
  string *this_x00110;
  string *this_x00111;
  string *this_x00112;
  string *this_x00113;
  string *this_x00114;
  string *extraout_ECX_51;
  uint extraout_ECX_52;
  string *this_x00115;
  string *this_x00116;
  string *this_x00117;
  string *this_x00118;
  string *this_x00119;
  string *this_x00120;
  string *this_x00121;
  string *this_x00122;
  string *this_x00123;
  string *this_x00124;
  string *this_x00125;
  string *this_x00126;
  string *this_x00127;
  string *this_x00128;
  string *this_x00129;
  string *this_x00130;
  string *this_x00131;
  string *this_x00132;
  string *this_x00133;
  string *this_x00134;
  string *extraout_ECX_53;
  string *extraout_ECX_54;
  uint extraout_ECX_55;
  uint extraout_ECX_56;
  uint extraout_ECX_57;
  string *this_x00135;
  uint extraout_ECX_58;
  uint extraout_ECX_59;
  uint extraout_ECX_60;
  string *extraout_ECX_61;
  istream *extraout_ECX_62;
  ostream *this_x00136;
  ostream *this_x00137;
  ostream *this_x00138;
  ifstream *extraout_ECX_63;
  ifstream *extraout_ECX_64;
  ifstream *extraout_ECX_65;
  uint extraout_ECX_66;
  uint extraout_ECX_67;
  uint extraout_ECX_68;
  ifstream *extraout_ECX_69;
  uint extraout_ECX_70;
  uint extraout_ECX_71;
  uint extraout_ECX_72;
  string *this_x00139;
  uint extraout_ECX_73;
  uint extraout_ECX_74;
  uint extraout_ECX_75;
  uint extraout_ECX_76;
  uint extraout_ECX_77;
  uint extraout_ECX_78;
  uint extraout_ECX_79;
  uint extraout_ECX_80;
  ifstream *extraout_ECX_81;
  ifstream *piVar14;
  uint extraout_ECX_82;
  uint extraout_ECX_83;
  uint extraout_ECX_84;
  uint extraout_ECX_85;
  uint extraout_ECX_86;
  string *this_x00140;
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
  ifstream *extraout_ECX_99;
  ostream *this_x00141;
  ostream *this_x00142;
  string *this_x00143;
  string *this_x00144;
  string *this_x00145;
  string *this_x00146;
  string *this_x00147;
  vector<std::string,std::allocator<std::string>> *this_x00148;
  vector<double,std::allocator<double>> *this_x00149;
  vector<double,std::allocator<double>> *this_x00150;
  ifstream *this_x00151;
  string *this_x00152;
  float10 fVar15;
  int local_808;
  int local_804;
  int local_800;
  string local_7fc [30];
  char local_7de;
  char local_7dd;
  int local_7dc;
  int local_7d8;
  double local_7d4;
  string local_7bc [16];
  string local_7ac [16];
  undefined8 local_79c;
  char local_793;
  char local_792;
  char local_791;
  int local_790;
  string local_78c [16];
  undefined8 local_77c;
  undefined8 local_774;
  char local_76c [16];
  allocator local_75c [16];
  allocator local_74c [16];
  allocator local_73c [28];
  string *local_720;
  double local_71c [32];
  string local_61c [528];
  char local_40c;
  char local_40b;
  char local_40a;
  char local_409;
  
  __Unwind_SjLj_Register();
  std::string::string(this);
  strcpy();
  strcat();
  std::string::c_str(this_00);
  strcat();
  std::ifstream::ifstream();
  cVar1 = std::ifstream::is_open(this_01);
  if (cVar1 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    poVar3 = std::operator<<(poVar3,param_3);
    std::ostream::operator<<(this_03,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  local_720 = (string *)std::vector<std::string,std::allocator<std::string>>::size(this_02);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_04,local_73c);
  std::allocator<double>::~allocator(this_05);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_06,local_74c);
  std::allocator<double>::~allocator(this_07);
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector(this_08,local_75c);
  std::allocator<std::string>::~allocator(this_09);
  local_774 = 0;
  std::vector<double,std::allocator<double>>::resize(this_10,(uint)local_73c,(double *)local_720);
  local_77c = 0;
  std::vector<double,std::allocator<double>>::resize(this_11,(uint)local_74c,(double *)local_720);
  std::allocator<char>::allocator();
  std::string::string(this_12,local_76c,(allocator *)&DAT_004c0cc5);
  std::vector<std::string,std::allocator<std::string>>::resize(this_13,(uint)local_75c,local_720);
  std::string::~string(this_14);
  std::allocator<char>::~allocator(this_15);
  std::istream::getline(this_16,(char *)local_71c,(int)&local_40c);
  std::string::operator=(this_17,(char *)local_61c);
  while (iVar4 = strcmp(), iVar4 != 0) {
    std::istream::getline(this_18,(char *)local_71c,(int)&local_40c);
    std::string::operator=(this_19,(char *)local_61c);
  }
  piVar12 = this_18;
  for (local_790 = 0; local_790 < (int)local_720; local_790 = local_790 + 1) {
    std::istream::getline(piVar12,(char *)local_71c,(int)&local_40c,-0x18);
    std::string::operator=(this_20,(char *)local_61c);
    trim(local_78c);
    std::string::operator=(this_21,local_61c);
    std::string::~string(this_22);
    std::string::find(this_23,(char)local_61c,0x5d);
    std::string::find(this_24,(char)local_61c,0x5b);
    std::string::find(this_25,(char)local_61c,0x5b);
    std::string::substr(this_26,(uint)local_78c,(uint)local_61c);
    psVar5 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX);
    std::string::operator=(this_27,psVar5);
    std::string::~string(this_28);
    std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_00);
    trim(local_78c);
    psVar5 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_01);
    std::string::operator=(this_29,psVar5);
    std::string::~string(this_30);
    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
    std::istream::operator>>(this_31,local_71c);
    piVar12 = (istream *)extraout_ECX_03;
  }
  local_791 = '\0';
  local_792 = '\0';
  local_793 = '\0';
  std::string::string((string *)piVar12);
  std::string::string(this_32);
  std::string::string(this_33);
  std::string::string(this_34);
  std::string::string(this_35);
  local_7d4 = 0.0;
  local_790 = -1;
  local_7d8 = -1;
  local_7dc = -1;
  local_7dd = '\0';
  local_7de = '\0';
  piVar12 = extraout_ECX_04;
  while( true ) {
    std::istream::getline(piVar12,(char *)local_71c,(int)&local_40c);
    pvVar6 = std::ios::operator_cast_to_void_(this_36);
    if (pvVar6 == (void *)0x0) break;
    std::string::operator=(this_37,(char *)local_61c);
    iVar4 = strcmp();
    psVar5 = (string *)this_38;
    if (iVar4 == 0) {
      local_793 = '\x01';
      local_790 = local_790 + 1;
      local_7d8 = -1;
      std::istream::getline(this_38,(char *)local_71c,(int)&local_40c,-0x18);
      std::string::operator=(this_39,(char *)local_61c);
      trim(local_7fc);
      std::string::operator=(this_40,local_78c);
      std::string::~string(this_41);
      std::istream::operator>>(this_42,local_71c);
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_05)
      ;
      *puVar7 = local_79c;
      bVar2 = std::operator==(local_78c,"T*");
      if (bVar2) {
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_06);
        pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_07);
        psVar5 = extraout_ECX_08;
        if (*pdVar8 == *pdVar9) {
          local_793 = '\0';
          local_790 = local_790 + -1;
        }
      }
      else {
        bVar2 = std::operator==(local_78c,"T$");
        psVar5 = extraout_ECX_09;
        if ((bVar2) && (local_792 == '\0')) {
          puVar7 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_09);
          *(undefined8 *)(param_5 + 6) = *puVar7;
          local_792 = '\x01';
          local_7dd = '\x01';
          psVar5 = extraout_ECX_10;
        }
      }
    }
    if (local_793 != '\0') {
      if (((local_40c == 'M') && (local_40b == 'F')) && (local_40a == 'S')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_43,(uint)local_7fc,(uint)local_61c);
        std::string::c_str(this_44);
        fVar15 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11);
        *pdVar8 = (double)fVar15;
        std::string::~string(this_45);
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_12);
        uVar13 = extraout_ECX_13;
        if ((0.0 < *pdVar8) && (local_791 == '\0')) {
          local_791 = '\x01';
          if (local_790 < 2) {
            puVar7 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
            *(undefined8 *)(param_5 + 4) = *puVar7;
            uVar13 = extraout_ECX_15;
          }
          else {
            puVar7 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
            *(undefined8 *)(param_5 + 4) = *puVar7;
            uVar13 = extraout_ECX_14;
          }
        }
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar13);
        psVar5 = extraout_ECX_16;
        if ((*pdVar8 == 1.0) && (local_792 == '\0')) {
          puVar7 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_16);
          *(undefined8 *)(param_5 + 6) = *puVar7;
          local_792 = '\x01';
          local_7de = '\x01';
          psVar5 = extraout_ECX_17;
        }
      }
      if (((local_40c == 'H') && (local_40b == 'M')) && (local_40a != '[')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_46,(uint)local_7fc,(uint)local_61c);
        std::string::c_str(this_47);
        fVar15 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_18);
        *pdVar8 = (double)fVar15;
        std::string::~string(this_48);
        psVar5 = extraout_ECX_19;
      }
      else if (((local_40c == 'C') && (local_40b == 'p')) &&
              ((local_40a == 'M' && (local_409 != '[')))) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_49,(uint)local_7fc,(uint)local_61c);
        std::string::c_str(this_50);
        fVar15 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_20);
        *pdVar8 = (double)fVar15;
        std::string::~string(this_51);
        psVar5 = extraout_ECX_21;
      }
      else if (((local_40c == 'H') && (local_40b == 'W')) && (local_40a != '[')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_52,(uint)local_7fc,(uint)local_61c);
        std::string::c_str(this_53);
        fVar15 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_22);
        *pdVar8 = (double)fVar15;
        std::string::~string(this_54);
        psVar5 = extraout_ECX_23;
      }
      else if ((((local_40c == 'C') && (local_40b == 'p')) && (local_40a == 'W')) &&
              (local_409 != '[')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_55,(uint)local_7fc,(uint)local_61c);
        std::string::c_str(this_56);
        fVar15 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_24);
        *pdVar8 = (double)fVar15;
        std::string::~string(this_57);
        psVar5 = extraout_ECX_25;
      }
      else if ((local_40c == 'M') && (local_40b == 'P')) {
        if (local_7dc + -1 < local_7d8 + 1) {
          local_7dc = local_7d8 + 2;
        }
        local_7d8 = local_7d8 + 1;
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_58,(char)local_61c,0x5b);
        std::string::find(this_59,(char)local_61c,0x5b);
        std::string::substr(this_60,(uint)local_7fc,(uint)local_61c);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_26);
        psVar5 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_27);
        std::string::operator=(this_61,psVar5);
        std::string::~string(this_62);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_28);
        std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_29);
        trim(local_7fc);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_30);
        psVar5 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_31);
        std::string::operator=(this_63,psVar5);
        std::string::~string(this_64);
        std::string::find(this_65,(char *)local_61c,0x4c0cea);
        std::string::substr(this_66,(uint)local_7fc,(uint)local_61c);
        std::string::c_str(this_67);
        fVar15 = (float10)atof();
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_32);
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_33);
        *pdVar8 = (double)fVar15;
        std::string::~string(this_68);
        psVar5 = extraout_ECX_34;
      }
      else if ((local_40c == 'W') && (local_40b == 'P')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_69,(char)local_61c,0x5b);
        std::string::find(this_70,(char)local_61c,0x5b);
        std::string::substr(this_71,(uint)local_7fc,(uint)local_61c);
        std::string::operator=(this_72,local_7ac);
        std::string::~string(this_73);
        trim(local_7fc);
        std::string::operator=(this_74,local_7ac);
        std::string::~string(this_75);
        psVar5 = extraout_ECX_35;
        for (local_800 = 0; local_800 < local_7d8 + 1; local_800 = local_800 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_36)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_76;
          if (bVar2) {
            std::string::find(this_76,(char *)local_61c,0x4c0cea);
            std::string::substr(this_77,(uint)local_7fc,(uint)local_61c);
            std::string::c_str(this_78);
            fVar15 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_37);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_38);
            *pdVar8 = (double)fVar15;
            std::string::~string(this_79);
            psVar5 = extraout_ECX_39;
          }
        }
      }
      if ((local_40c == 'X') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x3a);
        std::string::find(this_80,(char)local_61c,0x5b);
        std::string::find(this_81,(char)local_61c,0x5b);
        std::string::substr(this_82,(uint)local_7fc,(uint)local_61c);
        std::string::operator=(this_83,local_7ac);
        std::string::~string(this_84);
        trim(local_7fc);
        std::string::operator=(this_85,local_7ac);
        std::string::~string(this_86);
        psVar5 = extraout_ECX_40;
        for (local_800 = 0; local_800 < local_7d8 + 1; local_800 = local_800 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_41)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_87;
          if (bVar2) {
            std::string::size(this_87);
            std::string::find(this_88,(char)local_61c,0x3a);
            std::string::substr(this_89,(uint)local_7fc,(uint)local_61c);
            std::string::operator=(this_90,local_61c);
            std::string::~string(this_91);
            std::string::find(this_92,(char)local_61c,0x5d);
            std::string::substr(this_93,(uint)local_7fc,(uint)local_61c);
            std::string::operator=(this_94,local_7bc);
            std::string::~string(this_95);
            trim(local_7fc);
            std::string::operator=(this_96,local_7bc);
            std::string::~string(this_97);
            std::string::size(this_98);
            std::string::find(this_99,(char)local_61c,0x5d);
            std::string::substr(this_x00100,(uint)local_7fc,(uint)local_61c);
            std::string::operator=(this_x00101,local_61c);
            std::string::~string(this_x00102);
            std::string::find(this_x00103,(char)local_61c,0x3d);
            std::string::substr(this_x00104,(uint)local_7fc,(uint)local_61c);
            std::string::c_str(this_x00105);
            fVar15 = (float10)atof();
            local_7d4 = (double)fVar15;
            std::string::~string(this_x00106);
            psVar5 = extraout_ECX_42;
            for (local_804 = 0; local_804 < (int)local_720; local_804 = local_804 + 1) {
              psVar5 = (string *)
                       std::vector<std::string,std::allocator<std::string>>::operator[]
                                 ((uint)psVar5);
              bVar2 = std::operator==(local_7bc,psVar5);
              psVar5 = extraout_ECX_43;
              if (bVar2) {
                std::vector<std::string,std::allocator<std::string>>::operator[]
                          ((uint)extraout_ECX_43);
                std::
                vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                ::operator[](extraout_ECX_44);
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[](extraout_ECX_45);
                psVar5 = (string *)
                         std::vector<std::string,std::allocator<std::string>>::operator[]
                                   (extraout_ECX_46);
                std::string::operator=(this_x00107,psVar5);
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[](extraout_ECX_47);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_48);
                pdVar8 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_49);
                *pdVar8 = local_7d4;
                psVar5 = extraout_ECX_50;
              }
            }
          }
        }
      }
      else if ((local_40c == 'W') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x3a);
        std::string::find(this_x00108,(char)local_61c,0x5b);
        std::string::find(this_x00109,(char)local_61c,0x5b);
        std::string::substr(this_x00110,(uint)local_7fc,(uint)local_61c);
        std::string::operator=(this_x00111,local_7ac);
        std::string::~string(this_x00112);
        trim(local_7fc);
        std::string::operator=(this_x00113,local_7ac);
        std::string::~string(this_x00114);
        psVar5 = extraout_ECX_51;
        for (local_804 = 0; local_804 < local_7d8 + 1; local_804 = local_804 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_52)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00115;
          if (bVar2) {
            std::string::size(this_x00115);
            std::string::find(this_x00116,(char)local_61c,0x3a);
            std::string::substr(this_x00117,(uint)local_7fc,(uint)local_61c);
            std::string::operator=(this_x00118,local_61c);
            std::string::~string(this_x00119);
            std::string::find(this_x00120,(char)local_61c,0x5d);
            std::string::substr(this_x00121,(uint)local_7fc,(uint)local_61c);
            std::string::operator=(this_x00122,local_7bc);
            std::string::~string(this_x00123);
            trim(local_7fc);
            std::string::operator=(this_x00124,local_7bc);
            std::string::~string(this_x00125);
            std::string::size(this_x00126);
            std::string::find(this_x00127,(char)local_61c,0x5d);
            std::string::substr(this_x00128,(uint)local_7fc,(uint)local_61c);
            std::string::operator=(this_x00129,local_61c);
            std::string::~string(this_x00130);
            std::string::find(this_x00131,(char)local_61c,0x3d);
            std::string::substr(this_x00132,(uint)local_7fc,(uint)local_61c);
            std::string::c_str(this_x00133);
            fVar15 = (float10)atof();
            local_7d4 = (double)fVar15;
            std::string::~string(this_x00134);
            psVar5 = extraout_ECX_53;
            for (local_800 = 0; local_800 < (int)local_720; local_800 = local_800 + 1) {
              psVar5 = (string *)
                       std::vector<std::string,std::allocator<std::string>>::operator[]
                                 ((uint)psVar5);
              bVar2 = std::operator==(local_7bc,psVar5);
              psVar5 = extraout_ECX_54;
              if (bVar2) {
                std::vector<std::string,std::allocator<std::string>>::operator[]
                          ((uint)extraout_ECX_54);
                std::
                vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                ::operator[](extraout_ECX_55);
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[](extraout_ECX_56);
                psVar5 = (string *)
                         std::vector<std::string,std::allocator<std::string>>::operator[]
                                   (extraout_ECX_57);
                std::string::operator=(this_x00135,psVar5);
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[](extraout_ECX_58);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_59);
                pdVar8 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_60);
                *pdVar8 = local_7d4;
                psVar5 = extraout_ECX_61;
              }
            }
          }
        }
      }
    }
    iVar4 = strcmp();
    piVar12 = extraout_ECX_62;
    if (iVar4 == 0) {
      local_793 = '\0';
    }
  }
  poVar3 = std::operator<<((ostream *)&std::cout,"There are ");
  poVar3 = (ostream *)std::ostream::operator<<(this_x00136,(int)poVar3);
  poVar3 = std::operator<<(poVar3," temperature points and ");
  poVar3 = (ostream *)std::ostream::operator<<(this_x00137,(int)poVar3);
  poVar3 = std::operator<<(poVar3," phases in Scheil.out.");
  std::ostream::operator<<(this_x00138,(_func_ostream_ptr_ostream_ptr *)poVar3);
  piVar14 = extraout_ECX_63;
  for (local_804 = 0; local_804 < local_790 + 1; local_804 = local_804 + 1) {
    if (((local_7de != '\0') &&
        (pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)piVar14),
        piVar14 = extraout_ECX_64, *pdVar8 < *(double *)(param_5 + 6))) ||
       ((local_7dd != '\0' &&
        (pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)piVar14),
        piVar14 = extraout_ECX_65, *pdVar8 <= *(double *)(param_5 + 6))))) {
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)piVar14);
      *puVar7 = 0x3ff0000000000000;
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_66)
      ;
      *puVar7 = 0;
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_67)
      ;
      *puVar7 = 0x3ff0000000000000;
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_68)
      ;
      *puVar7 = 0;
      piVar14 = extraout_ECX_69;
      for (local_800 = 0; local_800 < local_7dc; local_800 = local_800 + 1) {
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[]((uint)piVar14);
        std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_70);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_71);
        psVar5 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_72);
        std::string::operator=(this_x00139,psVar5);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_73);
        puVar7 = (undefined8 *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX_74);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_75);
        puVar10 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_76);
        *puVar7 = *puVar10;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_77);
        puVar7 = (undefined8 *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX_78);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_79);
        puVar10 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_80);
        *puVar7 = *puVar10;
        piVar14 = extraout_ECX_81;
        for (local_808 = 0; local_808 < (int)local_720; local_808 = local_808 + 1) {
          std::
          vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
          ::operator[]((uint)piVar14);
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[](extraout_ECX_82);
          std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_83);
          std::
          vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
          ::operator[](extraout_ECX_84);
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[](extraout_ECX_85);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_86)
          ;
          std::string::operator=(this_x00140,psVar5);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_87);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_88);
          puVar7 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_89);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_90);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_91);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_92);
          *puVar7 = *puVar10;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_93);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_94);
          puVar7 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_95);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_96);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_97);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_98);
          *puVar7 = *puVar10;
          piVar14 = extraout_ECX_99;
        }
      }
    }
  }
  std::ifstream::close(piVar14);
  *param_5 = local_790 + 1;
  param_5[1] = local_7dc;
  param_5[2] = (int)local_720;
  poVar3 = std::operator<<((ostream *)&std::cout,"getScheilPhaseInfo completed!");
  p_Var11 = (_func_ostream_ptr_ostream_ptr *)
            std::ostream::operator<<(this_x00141,(_func_ostream_ptr_ostream_ptr *)poVar3);
  std::ostream::operator<<(this_x00142,p_Var11);
  std::string::~string(this_x00143);
  std::string::~string(this_x00144);
  std::string::~string(this_x00145);
  std::string::~string(this_x00146);
  std::string::~string(this_x00147);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_x00148);
  std::vector<double,std::allocator<double>>::~vector(this_x00149);
  std::vector<double,std::allocator<double>>::~vector(this_x00150);
  std::ifstream::~ifstream(this_x00151);
  std::string::~string(this_x00152);
  __Unwind_SjLj_Unregister();
  return 0;
}

