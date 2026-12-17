// rea decompile_all
// name: getOnePhaseInfo
// address: 0x41641e
// body: available
// range: 0x41641e-0x416596 inclusive
// range: 0x4165c2-0x416601 inclusive
// range: 0x41662d-0x41666c inclusive
// range: 0x416698-0x416769 inclusive
// range: 0x41679c-0x4167b5 inclusive
// range: 0x4167e1-0x41682a inclusive
// range: 0x416856-0x4168c7 inclusive
// range: 0x4168fa-0x416913 inclusive
// range: 0x41693f-0x41697e inclusive
// range: 0x4169aa-0x416b24 inclusive
// range: 0x416b5a-0x416c5a inclusive
// range: 0x416c90-0x416d22 inclusive
// range: 0x416d58-0x416f2a inclusive
// range: 0x416f60-0x41705c inclusive
// range: 0x417092-0x417158 inclusive
// range: 0x41718e-0x4172e3 inclusive
// range: 0x417319-0x41736f inclusive
// range: 0x4173a5-0x41745f inclusive
// range: 0x417495-0x4175a0 inclusive
// range: 0x4175d6-0x41762c inclusive
// range: 0x417662-0x417722 inclusive
// range: 0x417758-0x4177e4 inclusive
// range: 0x41781a-0x417870 inclusive
// range: 0x4178a6-0x417949 inclusive
// range: 0x41797f-0x417a10 inclusive
// range: 0x417a46-0x417c0f inclusive
// range: 0x417c45-0x417c9b inclusive
// range: 0x417cd1-0x417d91 inclusive
// range: 0x417dc7-0x417e53 inclusive
// range: 0x417e89-0x417edf inclusive
// range: 0x417f15-0x417fb8 inclusive
// range: 0x417fee-0x41807f inclusive
// range: 0x4180b5-0x41827e inclusive
// range: 0x4182b4-0x418328 inclusive
// range: 0x41835e-0x418412 inclusive
// range: 0x4186b9-0x418880 inclusive
// range: 0x418ad9-0x418af4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x416542 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getOnePhaseInfo(char*, std::string, std::string, std::vector<std::string,
   std::allocator<std::string > >, strOnePhaseInfo*, double) */

undefined4 __cdecl
getOnePhaseInfo(undefined4 param_1,undefined4 param_2,string *param_3,undefined4 param_4,
               string *param_5,double param_6)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  ostream *poVar4;
  int iVar5;
  string *psVar6;
  void *pvVar7;
  char *pcVar8;
  double *pdVar9;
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
  vector<std::string,std::allocator<std::string>> *this_16;
  allocator<std::string> *this_17;
  string *this_18;
  vector<std::string,std::allocator<std::string>> *this_19;
  string *this_20;
  allocator<char> *this_21;
  vector<double,std::allocator<double>> *this_22;
  allocator<double> *this_23;
  vector<double,std::allocator<double>> *this_24;
  istream *this_25;
  string *this_26;
  istream *this_27;
  string *this_28;
  string *this_29;
  string *this_30;
  string *this_31;
  string *this_32;
  string *this_33;
  string *this_34;
  string *this_35;
  uint extraout_ECX;
  string *this_36;
  string *this_37;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  string *this_38;
  string *this_39;
  uint extraout_ECX_02;
  istream *this_40;
  string *extraout_ECX_03;
  string *this_41;
  string *this_42;
  string *this_43;
  string *this_44;
  istream *extraout_ECX_04;
  istream *piVar10;
  ios *this_45;
  string *this_46;
  istream *this_47;
  string *this_48;
  string *this_49;
  string *this_50;
  istream *this_51;
  string *this_52;
  string *this_53;
  string *this_54;
  string *this_55;
  string *extraout_ECX_05;
  string *this_56;
  string *this_57;
  string *this_58;
  string *extraout_ECX_06;
  string *this_59;
  string *this_60;
  string *this_61;
  string *this_62;
  string *this_63;
  string *this_64;
  string *this_65;
  string *this_66;
  string *this_67;
  string *this_68;
  string *this_69;
  string *this_70;
  string *this_71;
  string *extraout_ECX_07;
  string *this_72;
  string *this_73;
  string *this_74;
  string *this_75;
  string *this_76;
  string *this_77;
  string *this_78;
  string *this_79;
  string *this_80;
  string *this_81;
  string *this_82;
  string *this_83;
  string *this_84;
  string *this_85;
  string *this_86;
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
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  uint extraout_ECX_10;
  string *this_99;
  uint extraout_ECX_11;
  string *extraout_ECX_12;
  string *this_x00100;
  string *this_x00101;
  string *this_x00102;
  string *this_x00103;
  string *this_x00104;
  string *this_x00105;
  string *this_x00106;
  string *this_x00107;
  string *this_x00108;
  string *this_x00109;
  string *this_x00110;
  string *this_x00111;
  string *this_x00112;
  string *this_x00113;
  string *this_x00114;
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
  string *extraout_ECX_13;
  string *extraout_ECX_14;
  uint extraout_ECX_15;
  string *this_x00127;
  uint extraout_ECX_16;
  string *extraout_ECX_17;
  string *this_x00128;
  string *this_x00129;
  string *this_x00130;
  string *this_x00131;
  string *this_x00132;
  uint extraout_ECX_18;
  string *this_x00133;
  string *this_x00134;
  string *this_x00135;
  string *this_x00136;
  string *this_x00137;
  uint extraout_ECX_19;
  string *this_x00138;
  istream *extraout_ECX_20;
  vector<std::string,std::allocator<std::string>> *this_x00139;
  vector<double,std::allocator<double>> *this_x00140;
  string *this_x00141;
  string *this_x00142;
  string *this_x00143;
  string *this_x00144;
  string *this_x00145;
  vector<double,std::allocator<double>> *this_x00146;
  vector<std::string,std::allocator<std::string>> *this_x00147;
  vector<std::string,std::allocator<std::string>> *this_x00148;
  vector<double,std::allocator<double>> *this_x00149;
  vector<double,std::allocator<double>> *this_x00150;
  ifstream *this_x00151;
  string *this_x00152;
  float10 fVar11;
  string local_82c [24];
  double local_814;
  string local_7fc [16];
  string local_7ec [24];
  double local_7d4;
  string local_7cc [19];
  undefined1 local_7b9;
  int local_7b8;
  undefined8 local_7b4;
  string local_7ac [28];
  int local_790;
  allocator local_78c [16];
  undefined8 local_77c;
  undefined8 local_774;
  allocator local_76c [16];
  allocator local_75c [16];
  allocator local_74c [16];
  allocator local_73c [28];
  string *local_720;
  double local_71c [32];
  string local_61c [528];
  char local_40c;
  char local_40b;
  
  __Unwind_SjLj_Register();
  std::string::string(this);
  strcpy();
  strcat();
  std::string::c_str(this_00);
  strcat();
  std::ifstream::ifstream();
  cVar2 = std::ifstream::is_open(this_01);
  if (cVar2 == '\0') {
    poVar4 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    poVar4 = std::operator<<(poVar4,param_3);
    std::ostream::operator<<(this_03,(_func_ostream_ptr_ostream_ptr *)poVar4);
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
  std::string::string(this_12,(char *)local_76c,(allocator *)&DAT_004c0cc5);
  std::vector<std::string,std::allocator<std::string>>::resize(this_13,(uint)local_75c,local_720);
  std::string::~string(this_14);
  std::allocator<char>::~allocator(this_15);
  local_790 = 0;
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector(this_16,local_78c);
  std::allocator<std::string>::~allocator(this_17);
  std::allocator<char>::allocator();
  std::string::string(this_18,(char *)local_76c,(allocator *)&DAT_004c0cc5);
  std::vector<std::string,std::allocator<std::string>>::resize
            (this_19,(uint)local_78c,(string *)0x64);
  std::string::~string(this_20);
  std::allocator<char>::~allocator(this_21);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_22,local_76c);
  std::allocator<double>::~allocator(this_23);
  local_7b4 = 0;
  std::vector<double,std::allocator<double>>::resize(this_24,(uint)local_76c,(double *)0x64);
  std::istream::getline(this_25,(char *)local_71c,(int)&local_40c);
  std::string::operator=(this_26,(char *)local_61c);
  while (iVar5 = strcmp(), iVar5 != 0) {
    std::istream::getline(this_27,(char *)local_71c,(int)&local_40c);
    std::string::operator=(this_28,(char *)local_61c);
  }
  piVar10 = this_27;
  for (local_7b8 = 0; local_7b8 < (int)local_720; local_7b8 = local_7b8 + 1) {
    std::istream::getline(piVar10,(char *)local_71c,(int)&local_40c,-0x18);
    std::string::operator=(this_29,(char *)local_61c);
    trim(local_7ac);
    std::string::operator=(this_30,local_61c);
    std::string::~string(this_31);
    std::string::find(this_32,(char)local_61c,0x5d);
    std::string::find(this_33,(char)local_61c,0x5b);
    std::string::find(this_34,(char)local_61c,0x5b);
    std::string::substr(this_35,(uint)local_7ac,(uint)local_61c);
    psVar6 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX);
    std::string::operator=(this_36,psVar6);
    std::string::~string(this_37);
    std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_00);
    trim(local_7ac);
    psVar6 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_01);
    std::string::operator=(this_38,psVar6);
    std::string::~string(this_39);
    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
    std::istream::operator>>(this_40,local_71c);
    piVar10 = (istream *)extraout_ECX_03;
  }
  local_7b9 = 0;
  std::string::string((string *)piVar10);
  std::string::string(this_41);
  std::string::string(this_42);
  std::string::string(this_43);
  std::string::string(this_44);
  local_814 = 0.0;
  piVar10 = extraout_ECX_04;
  do {
    do {
      std::istream::getline(piVar10,(char *)local_71c,(int)&local_40c);
      pvVar7 = std::ios::operator_cast_to_void_(this_45);
      psVar6 = this_46;
      if (pvVar7 == (void *)0x0) goto LAB_004186fe;
      std::string::operator=(this_46,(char *)local_61c);
      iVar5 = strcmp();
      if (iVar5 == 0) {
        local_7b9 = 1;
        std::istream::getline(this_47,(char *)local_71c,(int)&local_40c,-0x18);
        std::string::operator=(this_48,(char *)local_61c);
        trim(local_82c);
        std::string::operator=(this_49,local_7ac);
        std::string::~string(this_50);
        std::istream::operator>>(this_51,local_71c);
      }
      fVar11 = (float10)std::abs(local_7d4 - param_6);
      cVar2 = local_40c;
      piVar10 = (istream *)this_52;
    } while ((float10)1e-06 <= fVar11);
    if ((local_40c == 'G') && (local_40b == 'M')) {
      std::string::find(this_52,(char *)local_61c,0x4c0cea);
      std::string::substr(this_53,(uint)local_82c,(uint)local_61c);
      std::string::c_str(this_54);
      fVar11 = (float10)atof();
      *(double *)(param_5 + 0x38) = (double)fVar11;
      std::string::~string(this_55);
      psVar6 = extraout_ECX_05;
    }
    else if ((local_40c == 'H') && (local_40b == 'M')) {
      std::string::find(this_52,(char *)local_61c,0x4c0cea);
      std::string::substr(this_56,(uint)local_82c,(uint)local_61c);
      std::string::c_str(this_57);
      fVar11 = (float10)atof();
      *(double *)(param_5 + 0x40) = (double)fVar11;
      std::string::~string(this_58);
      psVar6 = extraout_ECX_06;
    }
    else {
      pcVar8 = (char *)std::string::operator[](this_52,(uint)(param_5 + 4));
      cVar1 = local_40b;
      psVar6 = this_59;
      if ((cVar2 == *pcVar8) &&
         (pcVar8 = (char *)std::string::operator[](this_59,(uint)(param_5 + 4)), psVar6 = this_60,
         cVar1 == *pcVar8)) {
        std::string::find(this_60,(char)local_61c,0x5d);
        std::string::find(this_61,(char)local_61c,0x5b);
        std::string::find(this_62,(char)local_61c,0x5b);
        std::string::substr(this_63,(uint)local_82c,(uint)local_61c);
        std::string::operator=(this_64,local_7cc);
        std::string::~string(this_65);
        trim(local_82c);
        std::string::operator=(this_66,local_7cc);
        std::string::~string(this_67);
        bVar3 = std::operator==(local_7cc,param_5);
        psVar6 = this_68;
        if (bVar3) {
          std::string::find(this_68,(char *)local_61c,0x4c0cea);
          std::string::substr(this_69,(uint)local_82c,(uint)local_61c);
          std::string::c_str(this_70);
          fVar11 = (float10)atof();
          *(double *)(param_5 + 8) = (double)fVar11;
          std::string::~string(this_71);
          psVar6 = extraout_ECX_07;
        }
      }
      else if ((local_40c == 'X') && (local_40b == '[')) {
        std::string::find(psVar6,(char)local_61c,0x3a);
        std::string::find(this_72,(char)local_61c,0x5b);
        std::string::find(this_73,(char)local_61c,0x5b);
        std::string::substr(this_74,(uint)local_82c,(uint)local_61c);
        std::string::operator=(this_75,local_7ec);
        std::string::~string(this_76);
        trim(local_82c);
        std::string::operator=(this_77,local_7ec);
        std::string::~string(this_78);
        bVar3 = std::operator==(local_7ec,param_5);
        psVar6 = this_79;
        if (bVar3) {
          std::string::size(this_79);
          std::string::find(this_80,(char)local_61c,0x3a);
          std::string::substr(this_81,(uint)local_82c,(uint)local_61c);
          std::string::operator=(this_82,local_61c);
          std::string::~string(this_83);
          std::string::find(this_84,(char)local_61c,0x5d);
          std::string::substr(this_85,(uint)local_82c,(uint)local_61c);
          std::string::operator=(this_86,local_7fc);
          std::string::~string(this_87);
          trim(local_82c);
          std::string::operator=(this_88,local_7fc);
          std::string::~string(this_89);
          std::string::size(this_90);
          std::string::find(this_91,(char)local_61c,0x5d);
          std::string::substr(this_92,(uint)local_82c,(uint)local_61c);
          std::string::operator=(this_93,local_61c);
          std::string::~string(this_94);
          std::string::find(this_95,(char)local_61c,0x3d);
          std::string::substr(this_96,(uint)local_82c,(uint)local_61c);
          std::string::c_str(this_97);
          fVar11 = (float10)atof();
          local_814 = (double)fVar11;
          std::string::~string(this_98);
          psVar6 = extraout_ECX_08;
          for (local_7b8 = 0; local_7b8 < (int)local_720; local_7b8 = local_7b8 + 1) {
            psVar6 = (string *)
                     std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar6);
            bVar3 = std::operator==(local_7fc,psVar6);
            psVar6 = extraout_ECX_09;
            if (bVar3) {
              std::vector<std::string,std::allocator<std::string>>::operator[]
                        ((uint)extraout_ECX_09);
              psVar6 = (string *)
                       std::vector<std::string,std::allocator<std::string>>::operator[]
                                 (extraout_ECX_10);
              std::string::operator=(this_99,psVar6);
              pdVar9 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11);
              *pdVar9 = local_814;
              psVar6 = extraout_ECX_12;
            }
          }
        }
      }
      else if ((local_40c == 'W') && (local_40b == '[')) {
        std::string::find(psVar6,(char)local_61c,0x3a);
        std::string::find(this_x00100,(char)local_61c,0x5b);
        std::string::find(this_x00101,(char)local_61c,0x5b);
        std::string::substr(this_x00102,(uint)local_82c,(uint)local_61c);
        std::string::operator=(this_x00103,local_7ec);
        std::string::~string(this_x00104);
        trim(local_82c);
        std::string::operator=(this_x00105,local_7ec);
        std::string::~string(this_x00106);
        bVar3 = std::operator==(local_7ec,param_5);
        psVar6 = this_x00107;
        if (bVar3) {
          std::string::size(this_x00107);
          std::string::find(this_x00108,(char)local_61c,0x3a);
          std::string::substr(this_x00109,(uint)local_82c,(uint)local_61c);
          std::string::operator=(this_x00110,local_61c);
          std::string::~string(this_x00111);
          std::string::find(this_x00112,(char)local_61c,0x5d);
          std::string::substr(this_x00113,(uint)local_82c,(uint)local_61c);
          std::string::operator=(this_x00114,local_7fc);
          std::string::~string(this_x00115);
          trim(local_82c);
          std::string::operator=(this_x00116,local_7fc);
          std::string::~string(this_x00117);
          std::string::size(this_x00118);
          std::string::find(this_x00119,(char)local_61c,0x5d);
          std::string::substr(this_x00120,(uint)local_82c,(uint)local_61c);
          std::string::operator=(this_x00121,local_61c);
          std::string::~string(this_x00122);
          std::string::find(this_x00123,(char)local_61c,0x3d);
          std::string::substr(this_x00124,(uint)local_82c,(uint)local_61c);
          std::string::c_str(this_x00125);
          fVar11 = (float10)atof();
          local_814 = (double)fVar11;
          std::string::~string(this_x00126);
          psVar6 = extraout_ECX_13;
          for (local_7b8 = 0; local_7b8 < (int)local_720; local_7b8 = local_7b8 + 1) {
            psVar6 = (string *)
                     std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar6);
            bVar3 = std::operator==(local_7fc,psVar6);
            psVar6 = extraout_ECX_14;
            if (bVar3) {
              std::vector<std::string,std::allocator<std::string>>::operator[]
                        ((uint)extraout_ECX_14);
              psVar6 = (string *)
                       std::vector<std::string,std::allocator<std::string>>::operator[]
                                 (extraout_ECX_15);
              std::string::operator=(this_x00127,psVar6);
              pdVar9 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_16);
              *pdVar9 = local_814;
              psVar6 = extraout_ECX_17;
            }
          }
        }
      }
    }
    if ((local_40c == 'M') && (local_40b == 'P')) {
      std::string::find(psVar6,(char)local_61c,0x5d);
      std::string::find(this_x00128,(char)local_61c,0x5b);
      std::string::find(this_x00129,(char)local_61c,0x5b);
      std::string::substr(this_x00130,(uint)local_82c,(uint)local_61c);
      std::string::operator=(this_x00131,local_7ec);
      std::string::~string(this_x00132);
      trim(local_82c);
      psVar6 = (string *)
               std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_18);
      std::string::operator=(this_x00133,psVar6);
      std::string::~string(this_x00134);
      std::string::find(this_x00135,(char *)local_61c,0x4c0cea);
      std::string::substr(this_x00136,(uint)local_82c,(uint)local_61c);
      std::string::c_str(this_x00137);
      fVar11 = (float10)atof();
      pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_19);
      *pdVar9 = (double)fVar11;
      std::string::~string(this_x00138);
      local_790 = local_790 + 1;
    }
    iVar5 = strcmp();
    piVar10 = extraout_ECX_20;
  } while (iVar5 != 0);
  local_7b9 = 0;
  psVar6 = (string *)extraout_ECX_20;
LAB_004186fe:
  std::ifstream::close((ifstream *)psVar6);
  *(int *)(param_5 + 0x48) = local_790;
  std::vector<std::string,std::allocator<std::string>>::operator=(this_x00139,param_5 + 0x4c);
  std::vector<double,std::allocator<double>>::operator=(this_x00140,param_5 + 0x58);
  std::string::~string(this_x00141);
  std::string::~string(this_x00142);
  std::string::~string(this_x00143);
  std::string::~string(this_x00144);
  std::string::~string(this_x00145);
  std::vector<double,std::allocator<double>>::~vector(this_x00146);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_x00147);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_x00148);
  std::vector<double,std::allocator<double>>::~vector(this_x00149);
  std::vector<double,std::allocator<double>>::~vector(this_x00150);
  std::ifstream::~ifstream(this_x00151);
  std::string::~string(this_x00152);
  __Unwind_SjLj_Unregister();
  return 0;
}

