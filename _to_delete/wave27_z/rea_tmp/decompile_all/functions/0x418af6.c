// rea decompile_all
// name: getAllPhaseInfo
// address: 0x418af6
// body: available
// range: 0x418af6-0x418c6b inclusive
// range: 0x418c97-0x418cd6 inclusive
// range: 0x418d02-0x418d41 inclusive
// range: 0x418d6d-0x418e3e inclusive
// range: 0x418e71-0x418e8a inclusive
// range: 0x418eb6-0x419008 inclusive
// range: 0x41903e-0x41913e inclusive
// range: 0x419174-0x419206 inclusive
// range: 0x41923c-0x41943e inclusive
// range: 0x419474-0x41958e inclusive
// range: 0x4195c4-0x41969e inclusive
// range: 0x4196d4-0x4197ae inclusive
// range: 0x4197e4-0x4198cb inclusive
// range: 0x419901-0x4199db inclusive
// range: 0x419a11-0x419aeb inclusive
// range: 0x419b21-0x419bfb inclusive
// range: 0x419c31-0x419d18 inclusive
// range: 0x419d4e-0x419e66 inclusive
// range: 0x419e9c-0x419ef2 inclusive
// range: 0x419f28-0x419fb9 inclusive
// range: 0x419fef-0x41a1ae inclusive
// range: 0x41a1e4-0x41a23a inclusive
// range: 0x41a270-0x41a301 inclusive
// range: 0x41a337-0x41a529 inclusive
// range: 0x41a55f-0x41a61d inclusive
// range: 0x41a653-0x41a71a inclusive
// range: 0x41a750-0x41a85b inclusive
// range: 0x41a891-0x41a8e7 inclusive
// range: 0x41a91d-0x41aa53 inclusive
// range: 0x41aa89-0x41ab9c inclusive
// range: 0x41abd2-0x41ac28 inclusive
// range: 0x41ac5e-0x41ad94 inclusive
// range: 0x41adca-0x41aeea inclusive
// range: 0x41af20-0x41af76 inclusive
// range: 0x41afac-0x41b0e2 inclusive
// range: 0x41b118-0x41b22b inclusive
// range: 0x41b261-0x41b2b7 inclusive
// range: 0x41b2ed-0x41b423 inclusive
// range: 0x41b459-0x41b579 inclusive
// range: 0x41b5af-0x41b605 inclusive
// range: 0x41b63b-0x41b771 inclusive
// range: 0x41b7a7-0x41b8ba inclusive
// range: 0x41b8f0-0x41b946 inclusive
// range: 0x41b97c-0x41bab2 inclusive
// range: 0x41bae8-0x41bc08 inclusive
// range: 0x41bc3e-0x41bc94 inclusive
// range: 0x41bcca-0x41be00 inclusive
// range: 0x41be36-0x41bf49 inclusive
// range: 0x41bf7f-0x41bfd5 inclusive
// range: 0x41c00b-0x41c11d inclusive
// range: 0x41c153-0x41c1df inclusive
// range: 0x41c215-0x41c26b inclusive
// range: 0x41c2a1-0x41c344 inclusive
// range: 0x41c37a-0x41c40b inclusive
// range: 0x41c441-0x41c66f inclusive
// range: 0x41c6a5-0x41c6fb inclusive
// range: 0x41c731-0x41c843 inclusive
// range: 0x41c879-0x41c905 inclusive
// range: 0x41c93b-0x41c991 inclusive
// range: 0x41c9c7-0x41ca6a inclusive
// range: 0x41caa0-0x41cb34 inclusive
// range: 0x41cf13-0x41d1eb inclusive
// range: 0x41d3e4-0x41d3ff inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x418c1a to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getAllPhaseInfo(char*, std::string, std::string, std::vector<std::string,
   std::allocator<std::string > >, strAllPhaseInfo*) */

undefined4
getAllPhaseInfo(undefined4 param_1,undefined4 param_2,string *param_3,undefined4 param_4,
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
  _func_ostream_ptr_ostream_ptr *p_Var9;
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
  istream *piVar10;
  ios *this_36;
  ifstream *this_37;
  istream *this_38;
  string *this_39;
  string *this_40;
  string *this_41;
  istream *this_42;
  uint extraout_ECX_05;
  string *extraout_ECX_06;
  string *this_43;
  string *this_44;
  uint extraout_ECX_07;
  string *this_45;
  string *extraout_ECX_08;
  string *this_46;
  string *this_47;
  uint extraout_ECX_09;
  string *this_48;
  string *extraout_ECX_10;
  string *this_49;
  string *this_50;
  uint extraout_ECX_11;
  string *this_51;
  string *extraout_ECX_12;
  string *this_52;
  string *this_53;
  uint extraout_ECX_13;
  string *this_54;
  string *extraout_ECX_14;
  string *this_55;
  string *this_56;
  uint extraout_ECX_15;
  string *this_57;
  string *extraout_ECX_16;
  string *this_58;
  string *this_59;
  uint extraout_ECX_17;
  string *this_60;
  string *extraout_ECX_18;
  string *this_61;
  string *this_62;
  uint extraout_ECX_19;
  string *this_63;
  string *extraout_ECX_20;
  string *this_64;
  string *this_65;
  uint extraout_ECX_21;
  string *this_66;
  string *extraout_ECX_22;
  string *this_67;
  string *this_68;
  string *this_69;
  string *this_70;
  string *this_71;
  string *this_72;
  string *this_73;
  string *this_74;
  string *this_75;
  string *this_76;
  string *this_77;
  string *extraout_ECX_23;
  string *extraout_ECX_24;
  uint extraout_ECX_25;
  string *extraout_ECX_26;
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
  string *extraout_ECX_27;
  string *extraout_ECX_28;
  uint extraout_ECX_29;
  string *extraout_ECX_30;
  string *this_89;
  string *this_90;
  string *this_91;
  uint extraout_ECX_31;
  uint extraout_ECX_32;
  string *this_92;
  string *this_93;
  uint extraout_ECX_33;
  uint extraout_ECX_34;
  uint extraout_ECX_35;
  uint extraout_ECX_36;
  string *this_94;
  string *this_95;
  string *this_96;
  string *this_97;
  string *this_98;
  uint extraout_ECX_37;
  uint extraout_ECX_38;
  string *this_99;
  string *extraout_ECX_39;
  string *this_x00100;
  string *this_x00101;
  string *this_x00102;
  string *this_x00103;
  string *this_x00104;
  string *this_x00105;
  string *this_x00106;
  string *extraout_ECX_40;
  uint extraout_ECX_41;
  string *this_x00107;
  string *this_x00108;
  string *this_x00109;
  uint extraout_ECX_42;
  uint extraout_ECX_43;
  string *this_x00110;
  string *extraout_ECX_44;
  string *this_x00111;
  string *this_x00112;
  string *this_x00113;
  string *this_x00114;
  string *this_x00115;
  string *this_x00116;
  string *this_x00117;
  string *extraout_ECX_45;
  uint extraout_ECX_46;
  string *this_x00118;
  string *this_x00119;
  string *this_x00120;
  uint extraout_ECX_47;
  uint extraout_ECX_48;
  string *this_x00121;
  string *extraout_ECX_49;
  string *this_x00122;
  string *this_x00123;
  string *this_x00124;
  string *this_x00125;
  string *this_x00126;
  string *this_x00127;
  string *this_x00128;
  string *extraout_ECX_50;
  uint extraout_ECX_51;
  string *this_x00129;
  string *this_x00130;
  string *this_x00131;
  uint extraout_ECX_52;
  uint extraout_ECX_53;
  string *this_x00132;
  string *extraout_ECX_54;
  string *this_x00133;
  string *this_x00134;
  string *this_x00135;
  string *this_x00136;
  string *this_x00137;
  string *this_x00138;
  string *this_x00139;
  string *extraout_ECX_55;
  uint extraout_ECX_56;
  string *this_x00140;
  string *this_x00141;
  string *this_x00142;
  uint extraout_ECX_57;
  uint extraout_ECX_58;
  string *this_x00143;
  string *extraout_ECX_59;
  string *this_x00144;
  string *this_x00145;
  string *this_x00146;
  string *this_x00147;
  string *this_x00148;
  string *this_x00149;
  string *this_x00150;
  string *extraout_ECX_60;
  uint extraout_ECX_61;
  string *this_x00151;
  string *this_x00152;
  string *this_x00153;
  uint extraout_ECX_62;
  uint extraout_ECX_63;
  string *this_x00154;
  string *extraout_ECX_64;
  string *this_x00155;
  string *this_x00156;
  string *this_x00157;
  string *this_x00158;
  string *this_x00159;
  string *this_x00160;
  string *this_x00161;
  string *extraout_ECX_65;
  uint extraout_ECX_66;
  string *this_x00162;
  string *this_x00163;
  string *this_x00164;
  uint extraout_ECX_67;
  uint extraout_ECX_68;
  string *this_x00165;
  string *extraout_ECX_69;
  string *this_x00166;
  string *this_x00167;
  string *this_x00168;
  string *this_x00169;
  string *this_x00170;
  string *this_x00171;
  string *this_x00172;
  string *extraout_ECX_70;
  uint extraout_ECX_71;
  string *this_x00173;
  string *this_x00174;
  string *this_x00175;
  uint extraout_ECX_72;
  uint extraout_ECX_73;
  string *this_x00176;
  string *extraout_ECX_74;
  string *this_x00177;
  string *this_x00178;
  string *this_x00179;
  string *this_x00180;
  string *this_x00181;
  string *this_x00182;
  string *this_x00183;
  string *extraout_ECX_75;
  uint extraout_ECX_76;
  string *this_x00184;
  string *this_x00185;
  string *this_x00186;
  string *this_x00187;
  string *this_x00188;
  string *this_x00189;
  string *this_x00190;
  string *this_x00191;
  string *this_x00192;
  string *this_x00193;
  string *this_x00194;
  string *this_x00195;
  string *this_x00196;
  string *this_x00197;
  string *this_x00198;
  string *this_x00199;
  string *this_x00200;
  string *this_x00201;
  string *this_x00202;
  string *this_x00203;
  string *extraout_ECX_77;
  string *extraout_ECX_78;
  uint extraout_ECX_79;
  uint extraout_ECX_80;
  uint extraout_ECX_81;
  string *this_x00204;
  uint extraout_ECX_82;
  uint extraout_ECX_83;
  uint extraout_ECX_84;
  string *extraout_ECX_85;
  string *this_x00205;
  string *this_x00206;
  string *this_x00207;
  string *this_x00208;
  string *this_x00209;
  string *this_x00210;
  string *this_x00211;
  string *extraout_ECX_86;
  uint extraout_ECX_87;
  string *this_x00212;
  string *this_x00213;
  string *this_x00214;
  string *this_x00215;
  string *this_x00216;
  string *this_x00217;
  string *this_x00218;
  string *this_x00219;
  string *this_x00220;
  string *this_x00221;
  string *this_x00222;
  string *this_x00223;
  string *this_x00224;
  string *this_x00225;
  string *this_x00226;
  string *this_x00227;
  string *this_x00228;
  string *this_x00229;
  string *this_x00230;
  string *this_x00231;
  string *extraout_ECX_88;
  string *extraout_ECX_89;
  uint extraout_ECX_90;
  uint extraout_ECX_91;
  uint extraout_ECX_92;
  string *this_x00232;
  uint extraout_ECX_93;
  uint extraout_ECX_94;
  uint extraout_ECX_95;
  string *extraout_ECX_96;
  istream *extraout_ECX_97;
  ostream *this_x00233;
  ostream *this_x00234;
  string *this_x00235;
  string *this_x00236;
  string *this_x00237;
  string *this_x00238;
  string *this_x00239;
  vector<std::string,std::allocator<std::string>> *this_x00240;
  vector<double,std::allocator<double>> *this_x00241;
  vector<double,std::allocator<double>> *this_x00242;
  ifstream *this_x00243;
  string *this_x00244;
  float10 fVar11;
  int local_7f4;
  int local_7f0;
  string local_7ec [16];
  int local_7dc;
  int local_7d8;
  double local_7d4;
  string local_7bc [16];
  string local_7ac [16];
  undefined8 local_79c;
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
  char local_404;
  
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
  while( true ) {
    iVar4 = strcmp();
    if (iVar4 == 0) break;
    std::istream::getline(this_18,(char *)local_71c,(int)&local_40c);
    std::string::operator=(this_19,(char *)local_61c);
  }
  piVar10 = this_18;
  for (local_790 = 0; local_790 < (int)local_720; local_790 = local_790 + 1) {
    std::istream::getline(piVar10,(char *)local_71c,(int)&local_40c,-0x18);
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
    piVar10 = (istream *)extraout_ECX_03;
  }
  local_791 = '\0';
  std::string::string((string *)piVar10);
  std::string::string(this_32);
  std::string::string(this_33);
  std::string::string(this_34);
  std::string::string(this_35);
  local_7d4 = 0.0;
  local_790 = -1;
  local_7d8 = -1;
  local_7dc = -1;
  piVar10 = extraout_ECX_04;
  while( true ) {
    std::istream::getline(piVar10,(char *)local_71c,(int)&local_40c);
    pvVar6 = std::ios::operator_cast_to_void_(this_36);
    if (pvVar6 == (void *)0x0) break;
    std::string::operator=((string *)this_37,(char *)local_61c);
    iVar4 = strcmp();
    psVar5 = (string *)this_38;
    if (iVar4 == 0) {
      local_791 = '\x01';
      local_790 = local_790 + 1;
      local_7d8 = -1;
      std::istream::getline(this_38,(char *)local_71c,(int)&local_40c,-0x18);
      std::string::operator=(this_39,(char *)local_61c);
      trim(local_7ec);
      std::string::operator=(this_40,local_78c);
      std::string::~string(this_41);
      std::istream::operator>>(this_42,local_71c);
      puVar7 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_05)
      ;
      *puVar7 = local_79c;
      psVar5 = extraout_ECX_06;
    }
    if (local_791 != '\0') {
      if ((local_40c == 'G') && (local_40b == 'M')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_43,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_44);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_07);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_45);
        psVar5 = extraout_ECX_08;
      }
      else if ((local_40c == 'H') && (local_40b == 'M')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_46,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_47);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_09);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_48);
        psVar5 = extraout_ECX_10;
      }
      else if ((local_40c == 'S') && (local_40b == 'M')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_49,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_50);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_51);
        psVar5 = extraout_ECX_12;
      }
      else if ((local_40c == 'C') && ((local_40b == 'p' && (local_40a == 'M')))) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_52,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_53);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_54);
        psVar5 = extraout_ECX_14;
      }
      else if ((local_40c == 'G') && (local_40b == 'W')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_55,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_56);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_15);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_57);
        psVar5 = extraout_ECX_16;
      }
      else if ((local_40c == 'H') && (local_40b == 'W')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_58,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_59);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_17);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_60);
        psVar5 = extraout_ECX_18;
      }
      else if ((local_40c == 'S') && (local_40b == 'W')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_61,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_62);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_19);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_63);
        psVar5 = extraout_ECX_20;
      }
      else if (((local_40c == 'C') && (local_40b == 'p')) && (local_40a == 'W')) {
        std::string::find(psVar5,(char *)local_61c,0x4c0cea);
        std::string::substr(this_64,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_65);
        fVar11 = (float10)atof();
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_21);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_66);
        psVar5 = extraout_ECX_22;
      }
      else if (((local_40c == 'm') && (local_40b == 'u')) && (local_40a == '[')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_67,(char)local_61c,0x5b);
        std::string::find(this_68,(char)local_61c,0x5b);
        std::string::substr(this_69,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_70,local_7bc);
        std::string::~string(this_71);
        trim(local_7ec);
        std::string::operator=(this_72,local_7bc);
        std::string::~string(this_73);
        std::string::find(this_74,(char)local_61c,0x3d);
        std::string::substr(this_75,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_76);
        fVar11 = (float10)atof();
        local_7d4 = (double)fVar11;
        std::string::~string(this_77);
        psVar5 = extraout_ECX_23;
        for (local_7f0 = 0; local_7f0 < (int)local_720; local_7f0 = local_7f0 + 1) {
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar5);
          bVar2 = std::operator==(local_7bc,psVar5);
          psVar5 = extraout_ECX_24;
          if (bVar2) {
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)extraout_ECX_24);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_25);
            *pdVar8 = local_7d4;
            psVar5 = extraout_ECX_26;
          }
        }
      }
      else if (((local_40c == 'p') && (local_40b == 'a')) &&
              ((local_40a == 'r' && ((local_409 == 't' && (local_404 == 'h')))))) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_78,(char)local_61c,0x5b);
        std::string::find(this_79,(char)local_61c,0x5b);
        std::string::substr(this_80,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_81,local_7bc);
        std::string::~string(this_82);
        trim(local_7ec);
        std::string::operator=(this_83,local_7bc);
        std::string::~string(this_84);
        std::string::find(this_85,(char)local_61c,0x3d);
        std::string::substr(this_86,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_87);
        fVar11 = (float10)atof();
        local_7d4 = (double)fVar11;
        std::string::~string(this_88);
        psVar5 = extraout_ECX_27;
        for (local_7f0 = 0; local_7f0 < (int)local_720; local_7f0 = local_7f0 + 1) {
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar5);
          bVar2 = std::operator==(local_7bc,psVar5);
          psVar5 = extraout_ECX_28;
          if (bVar2) {
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)extraout_ECX_28);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_29);
            *pdVar8 = local_7d4;
            psVar5 = extraout_ECX_30;
          }
        }
      }
      else if ((local_40c == 'M') && (local_40b == 'P')) {
        if (local_7dc + -1 < local_7d8 + 1) {
          local_7dc = local_7d8 + 2;
        }
        local_7d8 = local_7d8 + 1;
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_89,(char)local_61c,0x5b);
        std::string::find(this_90,(char)local_61c,0x5b);
        std::string::substr(this_91,(uint)local_7ec,(uint)local_61c);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_31);
        psVar5 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_32);
        std::string::operator=(this_92,psVar5);
        std::string::~string(this_93);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_33);
        std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_34);
        trim(local_7ec);
        std::
        vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
        ::operator[](extraout_ECX_35);
        psVar5 = (string *)
                 std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_36);
        std::string::operator=(this_94,psVar5);
        std::string::~string(this_95);
        std::string::find(this_96,(char *)local_61c,0x4c0cea);
        std::string::substr(this_97,(uint)local_7ec,(uint)local_61c);
        std::string::c_str(this_98);
        fVar11 = (float10)atof();
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_37);
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_38);
        *pdVar8 = (double)fVar11;
        std::string::~string(this_99);
        psVar5 = extraout_ECX_39;
      }
      else if ((local_40c == 'W') && (local_40b == 'P')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00100,(char)local_61c,0x5b);
        std::string::find(this_x00101,(char)local_61c,0x5b);
        std::string::substr(this_x00102,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00103,local_7ac);
        std::string::~string(this_x00104);
        trim(local_7ec);
        std::string::operator=(this_x00105,local_7ac);
        std::string::~string(this_x00106);
        psVar5 = extraout_ECX_40;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_41)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00107;
          if (bVar2) {
            std::string::find(this_x00107,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00108,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00109);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_42);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_43);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00110);
            psVar5 = extraout_ECX_44;
          }
        }
      }
      else if ((local_40c == 'G') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00111,(char)local_61c,0x5b);
        std::string::find(this_x00112,(char)local_61c,0x5b);
        std::string::substr(this_x00113,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00114,local_7ac);
        std::string::~string(this_x00115);
        trim(local_7ec);
        std::string::operator=(this_x00116,local_7ac);
        std::string::~string(this_x00117);
        psVar5 = extraout_ECX_45;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_46)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00118;
          if (bVar2) {
            std::string::find(this_x00118,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00119,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00120);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_47);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_48);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00121);
            psVar5 = extraout_ECX_49;
          }
        }
      }
      else if (((local_40c == 'G') && (local_40b == '_')) && (local_40a == 'W')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00122,(char)local_61c,0x5b);
        std::string::find(this_x00123,(char)local_61c,0x5b);
        std::string::substr(this_x00124,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00125,local_7ac);
        std::string::~string(this_x00126);
        trim(local_7ec);
        std::string::operator=(this_x00127,local_7ac);
        std::string::~string(this_x00128);
        psVar5 = extraout_ECX_50;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_51)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00129;
          if (bVar2) {
            std::string::find(this_x00129,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00130,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00131);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_52);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_53);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00132);
            psVar5 = extraout_ECX_54;
          }
        }
      }
      else if ((local_40c == 'H') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00133,(char)local_61c,0x5b);
        std::string::find(this_x00134,(char)local_61c,0x5b);
        std::string::substr(this_x00135,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00136,local_7ac);
        std::string::~string(this_x00137);
        trim(local_7ec);
        std::string::operator=(this_x00138,local_7ac);
        std::string::~string(this_x00139);
        psVar5 = extraout_ECX_55;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_56)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00140;
          if (bVar2) {
            std::string::find(this_x00140,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00141,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00142);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_57);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_58);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00143);
            psVar5 = extraout_ECX_59;
          }
        }
      }
      else if ((local_40c == 'H') && ((local_40b == '_' && (local_40a == 'W')))) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00144,(char)local_61c,0x5b);
        std::string::find(this_x00145,(char)local_61c,0x5b);
        std::string::substr(this_x00146,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00147,local_7ac);
        std::string::~string(this_x00148);
        trim(local_7ec);
        std::string::operator=(this_x00149,local_7ac);
        std::string::~string(this_x00150);
        psVar5 = extraout_ECX_60;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_61)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00151;
          if (bVar2) {
            std::string::find(this_x00151,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00152,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00153);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_62);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_63);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00154);
            psVar5 = extraout_ECX_64;
          }
        }
      }
      else if ((local_40c == 'S') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00155,(char)local_61c,0x5b);
        std::string::find(this_x00156,(char)local_61c,0x5b);
        std::string::substr(this_x00157,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00158,local_7ac);
        std::string::~string(this_x00159);
        trim(local_7ec);
        std::string::operator=(this_x00160,local_7ac);
        std::string::~string(this_x00161);
        psVar5 = extraout_ECX_65;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_66)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00162;
          if (bVar2) {
            std::string::find(this_x00162,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00163,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00164);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_67);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_68);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00165);
            psVar5 = extraout_ECX_69;
          }
        }
      }
      else if (((local_40c == 'S') && (local_40b == '_')) && (local_40a == 'W')) {
        std::string::find(psVar5,(char)local_61c,0x5d);
        std::string::find(this_x00166,(char)local_61c,0x5b);
        std::string::find(this_x00167,(char)local_61c,0x5b);
        std::string::substr(this_x00168,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00169,local_7ac);
        std::string::~string(this_x00170);
        trim(local_7ec);
        std::string::operator=(this_x00171,local_7ac);
        std::string::~string(this_x00172);
        psVar5 = extraout_ECX_70;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_71)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00173;
          if (bVar2) {
            std::string::find(this_x00173,(char *)local_61c,0x4c0cea);
            std::string::substr(this_x00174,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00175);
            fVar11 = (float10)atof();
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_72);
            pdVar8 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_73);
            *pdVar8 = (double)fVar11;
            std::string::~string(this_x00176);
            psVar5 = extraout_ECX_74;
          }
        }
      }
      if ((local_40c == 'X') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x3a);
        std::string::find(this_x00177,(char)local_61c,0x5b);
        std::string::find(this_x00178,(char)local_61c,0x5b);
        std::string::substr(this_x00179,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00180,local_7ac);
        std::string::~string(this_x00181);
        trim(local_7ec);
        std::string::operator=(this_x00182,local_7ac);
        std::string::~string(this_x00183);
        psVar5 = extraout_ECX_75;
        for (local_7f0 = 0; local_7f0 < local_7d8 + 1; local_7f0 = local_7f0 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_76)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00184;
          if (bVar2) {
            std::string::size(this_x00184);
            std::string::find(this_x00185,(char)local_61c,0x3a);
            std::string::substr(this_x00186,(uint)local_7ec,(uint)local_61c);
            std::string::operator=(this_x00187,local_61c);
            std::string::~string(this_x00188);
            std::string::find(this_x00189,(char)local_61c,0x5d);
            std::string::substr(this_x00190,(uint)local_7ec,(uint)local_61c);
            std::string::operator=(this_x00191,local_7bc);
            std::string::~string(this_x00192);
            trim(local_7ec);
            std::string::operator=(this_x00193,local_7bc);
            std::string::~string(this_x00194);
            std::string::size(this_x00195);
            std::string::find(this_x00196,(char)local_61c,0x5d);
            std::string::substr(this_x00197,(uint)local_7ec,(uint)local_61c);
            std::string::operator=(this_x00198,local_61c);
            std::string::~string(this_x00199);
            std::string::find(this_x00200,(char)local_61c,0x3d);
            std::string::substr(this_x00201,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00202);
            fVar11 = (float10)atof();
            local_7d4 = (double)fVar11;
            std::string::~string(this_x00203);
            psVar5 = extraout_ECX_77;
            for (local_7f4 = 0; local_7f4 < (int)local_720; local_7f4 = local_7f4 + 1) {
              psVar5 = (string *)
                       std::vector<std::string,std::allocator<std::string>>::operator[]
                                 ((uint)psVar5);
              bVar2 = std::operator==(local_7bc,psVar5);
              psVar5 = extraout_ECX_78;
              if (bVar2) {
                std::vector<std::string,std::allocator<std::string>>::operator[]
                          ((uint)extraout_ECX_78);
                std::
                vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                ::operator[](extraout_ECX_79);
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[](extraout_ECX_80);
                psVar5 = (string *)
                         std::vector<std::string,std::allocator<std::string>>::operator[]
                                   (extraout_ECX_81);
                std::string::operator=(this_x00204,psVar5);
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[](extraout_ECX_82);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_83);
                pdVar8 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_84);
                *pdVar8 = local_7d4;
                psVar5 = extraout_ECX_85;
              }
            }
          }
        }
      }
      else if ((local_40c == 'W') && (local_40b == '[')) {
        std::string::find(psVar5,(char)local_61c,0x3a);
        std::string::find(this_x00205,(char)local_61c,0x5b);
        std::string::find(this_x00206,(char)local_61c,0x5b);
        std::string::substr(this_x00207,(uint)local_7ec,(uint)local_61c);
        std::string::operator=(this_x00208,local_7ac);
        std::string::~string(this_x00209);
        trim(local_7ec);
        std::string::operator=(this_x00210,local_7ac);
        std::string::~string(this_x00211);
        psVar5 = extraout_ECX_86;
        for (local_7f4 = 0; local_7f4 < local_7d8 + 1; local_7f4 = local_7f4 + 1) {
          std::
          vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
          ::operator[]((uint)psVar5);
          psVar5 = (string *)
                   std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_87)
          ;
          bVar2 = std::operator==(local_7ac,psVar5);
          psVar5 = this_x00212;
          if (bVar2) {
            std::string::size(this_x00212);
            std::string::find(this_x00213,(char)local_61c,0x3a);
            std::string::substr(this_x00214,(uint)local_7ec,(uint)local_61c);
            std::string::operator=(this_x00215,local_61c);
            std::string::~string(this_x00216);
            std::string::find(this_x00217,(char)local_61c,0x5d);
            std::string::substr(this_x00218,(uint)local_7ec,(uint)local_61c);
            std::string::operator=(this_x00219,local_7bc);
            std::string::~string(this_x00220);
            trim(local_7ec);
            std::string::operator=(this_x00221,local_7bc);
            std::string::~string(this_x00222);
            std::string::size(this_x00223);
            std::string::find(this_x00224,(char)local_61c,0x5d);
            std::string::substr(this_x00225,(uint)local_7ec,(uint)local_61c);
            std::string::operator=(this_x00226,local_61c);
            std::string::~string(this_x00227);
            std::string::find(this_x00228,(char)local_61c,0x3d);
            std::string::substr(this_x00229,(uint)local_7ec,(uint)local_61c);
            std::string::c_str(this_x00230);
            fVar11 = (float10)atof();
            local_7d4 = (double)fVar11;
            std::string::~string(this_x00231);
            psVar5 = extraout_ECX_88;
            for (local_7f0 = 0; local_7f0 < (int)local_720; local_7f0 = local_7f0 + 1) {
              psVar5 = (string *)
                       std::vector<std::string,std::allocator<std::string>>::operator[]
                                 ((uint)psVar5);
              bVar2 = std::operator==(local_7bc,psVar5);
              psVar5 = extraout_ECX_89;
              if (bVar2) {
                std::vector<std::string,std::allocator<std::string>>::operator[]
                          ((uint)extraout_ECX_89);
                std::
                vector<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>,std::allocator<std::vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>>>
                ::operator[](extraout_ECX_90);
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[](extraout_ECX_91);
                psVar5 = (string *)
                         std::vector<std::string,std::allocator<std::string>>::operator[]
                                   (extraout_ECX_92);
                std::string::operator=(this_x00232,psVar5);
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[](extraout_ECX_93);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_94);
                pdVar8 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_95);
                *pdVar8 = local_7d4;
                psVar5 = extraout_ECX_96;
              }
            }
          }
        }
      }
    }
    iVar4 = strcmp();
    piVar10 = extraout_ECX_97;
    if (iVar4 == 0) {
      local_791 = '\0';
    }
  }
  std::ifstream::close(this_37);
  *param_5 = local_790 + 1;
  param_5[1] = local_7dc;
  param_5[2] = (int)local_720;
  poVar3 = std::operator<<((ostream *)&std::cout,"getAllPhaseInfo completed!");
  p_Var9 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_x00233,(_func_ostream_ptr_ostream_ptr *)poVar3);
  std::ostream::operator<<(this_x00234,p_Var9);
  std::string::~string(this_x00235);
  std::string::~string(this_x00236);
  std::string::~string(this_x00237);
  std::string::~string(this_x00238);
  std::string::~string(this_x00239);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_x00240);
  std::vector<double,std::allocator<double>>::~vector(this_x00241);
  std::vector<double,std::allocator<double>>::~vector(this_x00242);
  std::ifstream::~ifstream(this_x00243);
  std::string::~string(this_x00244);
  __Unwind_SjLj_Unregister();
  return 0;
}

