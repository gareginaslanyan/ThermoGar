// rea decompile_all
// name: createIN
// address: 0x44038e
// body: available
// range: 0x44038e-0x440417 inclusive
// range: 0x440447-0x44045d inclusive
// range: 0x440499-0x4404e9 inclusive
// range: 0x440519-0x44052f inclusive
// range: 0x44056b-0x4409c0 inclusive
// range: 0x4409f3-0x440a0c inclusive
// range: 0x440a3c-0x440a52 inclusive
// range: 0x440a85-0x440b5a inclusive
// range: 0x440b8a-0x440ba0 inclusive
// range: 0x440bc9-0x440bd8 inclusive
// range: 0x440c0b-0x440c24 inclusive
// range: 0x440c4d-0x440d24 inclusive
// range: 0x440d54-0x440d6a inclusive
// range: 0x440d9d-0x440db6 inclusive
// range: 0x440ddc-0x440de8 inclusive
// range: 0x440e1e-0x440ee8 inclusive
// range: 0x440f1b-0x440f34 inclusive
// range: 0x440f60-0x44105c inclusive
// range: 0x44108c-0x4410a2 inclusive
// range: 0x4410c8-0x4410d4 inclusive
// range: 0x441107-0x441120 inclusive
// range: 0x44114c-0x441226 inclusive
// range: 0x441256-0x44126c inclusive
// range: 0x44129f-0x4412b8 inclusive
// range: 0x4412de-0x4412ea inclusive
// range: 0x441320-0x4413ec inclusive
// range: 0x44141f-0x441438 inclusive
// range: 0x441464-0x4416f4 inclusive
// range: 0x441724-0x44173a inclusive
// range: 0x44176d-0x441786 inclusive
// range: 0x4417bc-0x4419b5 inclusive
// range: 0x4419e8-0x441a01 inclusive
// range: 0x441a2a-0x441a39 inclusive
// range: 0x441a62-0x441bf1 inclusive
// range: 0x441c24-0x441c3d inclusive
// range: 0x441c70-0x441c89 inclusive
// range: 0x441cbc-0x441cd5 inclusive
// range: 0x441d08-0x441d7d inclusive
// range: 0x441db0-0x441dc9 inclusive
// range: 0x441df2-0x441e5d inclusive
// range: 0x441e90-0x441ea9 inclusive
// range: 0x441ed2-0x441ffd inclusive
// range: 0x442030-0x442049 inclusive
// range: 0x442072-0x442141 inclusive
// range: 0x442174-0x44218d inclusive
// range: 0x4421b6-0x442377 inclusive
// range: 0x4423aa-0x4423c3 inclusive
// range: 0x4423ec-0x4423fb inclusive
// range: 0x442424-0x44248d inclusive
// range: 0x4424b9-0x442527 inclusive
// range: 0x44255a-0x442573 inclusive
// range: 0x44259f-0x44260b inclusive
// range: 0x442637-0x4426a8 inclusive
// range: 0x4426db-0x4426f4 inclusive
// range: 0x442720-0x442969 inclusive
// range: 0x442cd0-0x442ce9 inclusive
// range: 0x442d1c-0x442d35 inclusive
// range: 0x442d68-0x442d81 inclusive
// range: 0x442db4-0x442dcd inclusive
// range: 0x442e00-0x442e19 inclusive
// range: 0x442e4f-0x443687 inclusive
// range: 0x44381a-0x443838 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x440612 to 0x4be780 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x440f8d to 0x4be780 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x441491 to 0x4be780 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x44209c to 0x4be780 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4421e0 to 0x4be780 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004431cf) */
/* WARNING: Removing unreachable block (ram,0x00442ecb) */
/* WARNING: Removing unreachable block (ram,0x00442f24) */
/* WARNING: Removing unreachable block (ram,0x004433fa) */
/* WARNING: Removing unreachable block (ram,0x00442fb9) */
/* WARNING: Removing unreachable block (ram,0x00442fc7) */
/* WARNING: Removing unreachable block (ram,0x004434f3) */
/* WARNING: Removing unreachable block (ram,0x00443501) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* createIN(char*) */

undefined4 __cdecl createIN(char *param_1)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  _func_ostream_ptr_ostream_ptr *p_Var4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  string *psVar7;
  double *pdVar8;
  undefined4 uVar9;
  char *pcVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  string *this;
  string *this_00;
  allocator<char> *this_01;
  string *this_02;
  string *this_03;
  allocator<char> *this_04;
  ofstream *this_05;
  ostream *this_06;
  ostream *this_07;
  ostream *this_08;
  ostream *this_09;
  ostream *this_10;
  ostream *this_11;
  ostream *this_12;
  ostream *this_13;
  ostream *this_14;
  ostream *this_15;
  ostream *this_16;
  ostream *this_17;
  ostream *this_18;
  ostream *this_19;
  ostream *this_20;
  ostream *this_21;
  ostream *this_22;
  ostream *this_23;
  ostream *this_24;
  ostream *this_25;
  ostream *this_26;
  ostream *this_27;
  ostream *this_28;
  vector<double,std::allocator<double>> *this_29;
  string *this_30;
  string *this_31;
  vector<std::string,std::allocator<std::string>> *this_32;
  vector<double,std::allocator<double>> *this_33;
  strOnePhaseInfo *this_34;
  string *this_35;
  string *this_36;
  string *this_37;
  allocator<char> *this_38;
  string *this_39;
  allocator<char> *this_40;
  string *this_41;
  string *this_42;
  string *this_43;
  string *this_44;
  allocator<char> *this_45;
  vector<std::string,std::allocator<std::string>> *this_46;
  strOnePhaseInfo *this_47;
  ostream *this_48;
  string *this_49;
  string *this_50;
  allocator<char> *this_51;
  ofstream *this_52;
  string *this_53;
  string *this_54;
  string *this_55;
  allocator<char> *this_56;
  string *this_57;
  allocator<char> *this_58;
  string *this_59;
  string *this_60;
  string *this_61;
  string *this_62;
  allocator<char> *this_63;
  vector<std::string,std::allocator<std::string>> *this_64;
  uint extraout_ECX;
  ostream *this_65;
  string *this_66;
  string *this_67;
  allocator<char> *this_68;
  ofstream *this_69;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  uint uVar13;
  uint extraout_ECX_05;
  string *this_70;
  string *this_71;
  vector<std::string,std::allocator<std::string>> *this_72;
  vector<double,std::allocator<double>> *this_73;
  ostream *this_74;
  ostream *this_75;
  ostream *this_76;
  ostream *this_77;
  ostream *this_78;
  ostream *this_79;
  ostream *this_80;
  ostream *this_81;
  string *this_82;
  string *this_83;
  allocator<char> *this_84;
  allocator<std::string> *this_85;
  uint extraout_ECX_06;
  string *this_86;
  uint extraout_ECX_07;
  string *this_87;
  uint extraout_ECX_08;
  string *this_88;
  string *this_89;
  string *this_90;
  vector<std::string,std::allocator<std::string>> *this_91;
  vector<double,std::allocator<double>> *this_92;
  vector<std::string,std::allocator<std::string>> *this_93;
  string *this_94;
  string *this_95;
  allocator<char> *this_96;
  string *this_97;
  string *this_98;
  allocator<char> *this_99;
  ostream *this_x00100;
  ostream *this_x00101;
  ostream *this_x00102;
  ostream *this_x00103;
  ostream *this_x00104;
  string *this_x00105;
  string *this_x00106;
  allocator<char> *this_x00107;
  ofstream *this_x00108;
  ostream *this_x00109;
  string *this_x00110;
  string *this_x00111;
  allocator<char> *this_x00112;
  ofstream *this_x00113;
  string *this_x00114;
  string *this_x00115;
  allocator<char> *this_x00116;
  allocator<std::string> *this_x00117;
  uint extraout_ECX_09;
  string *this_x00118;
  vector<std::string,std::allocator<std::string>> *this_x00119;
  allocator<std::string> *this_x00120;
  string *this_x00121;
  vector<std::string,std::allocator<std::string>> *this_x00122;
  string *this_x00123;
  allocator<char> *this_x00124;
  uint extraout_ECX_10;
  string *this_x00125;
  vector<std::string,std::allocator<std::string>> *this_x00126;
  allocator<std::string> *this_x00127;
  string *this_x00128;
  vector<std::string,std::allocator<std::string>> *this_x00129;
  string *this_x00130;
  allocator<char> *this_x00131;
  uint extraout_ECX_11;
  string *this_x00132;
  uint extraout_ECX_12;
  string *this_x00133;
  strKineticParams *this_x00134;
  string *this_x00135;
  string *this_x00136;
  vector<std::string,std::allocator<std::string>> *this_x00137;
  vector<double,std::allocator<double>> *this_x00138;
  vector<std::string,std::allocator<std::string>> *this_x00139;
  vector<std::string,std::allocator<std::string>> *this_x00140;
  vector<std::string,std::allocator<std::string>> *this_x00141;
  ostream *this_x00142;
  ostream *this_x00143;
  vector<double,std::allocator<double>> *extraout_ECX_13;
  vector<double,std::allocator<double>> *extraout_ECX_14;
  ostream *this_x00144;
  vector<double,std::allocator<double>> *extraout_ECX_15;
  vector<double,std::allocator<double>> *this_x00145;
  vector<double,std::allocator<double>> *this_x00146;
  vector<double,std::allocator<double>> *this_x00147;
  ostream *extraout_ECX_16;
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
  uint extraout_ECX_27;
  uint extraout_ECX_28;
  ostream *this_x00148;
  ostream *this_x00149;
  ostream *this_x00150;
  ostream *this_x00151;
  ostream *extraout_ECX_29;
  uint extraout_ECX_30;
  uint extraout_ECX_31;
  ostream *this_x00152;
  ostream *this_x00153;
  ostream *extraout_ECX_32;
  ostream *this_x00154;
  ofstream *this_x00155;
  ostream *this_x00156;
  strKineticParams *this_x00157;
  vector<std::string,std::allocator<std::string>> *this_x00158;
  vector<std::string,std::allocator<std::string>> *this_x00159;
  vector<std::string,std::allocator<std::string>> *this_x00160;
  vector<std::string,std::allocator<std::string>> *this_x00161;
  strOnePhaseInfo *this_x00162;
  strOnePhaseInfo *this_x00163;
  ofstream *this_x00164;
  float10 fVar14;
  int local_5e0;
  int local_5c4;
  string local_5bc [16];
  vector local_5ac [16];
  vector local_59c [16];
  vector local_58c [16];
  strKineticParams local_57c [168];
  double local_4d4;
  vector local_4cc [30];
  undefined1 local_4ae;
  char local_4ad;
  string local_4ac [16];
  undefined8 local_49c;
  undefined8 local_494;
  undefined8 local_48c;
  double local_484;
  double local_47c;
  undefined1 local_471;
  strKineticParams *local_470;
  double local_46c;
  undefined1 *local_460;
  undefined1 local_45c [8];
  double local_454;
  char local_3ec [28];
  undefined1 *local_3d0;
  undefined1 local_3cc [8];
  double local_3c4;
  string local_35c [24];
  undefined8 local_344;
  ostream local_33c [768];
  string local_3c [16];
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<char>::allocator();
  std::string::string(this,(char *)local_2c,(allocator *)"configs/str_comp.def");
  readConfigFile();
  std::string::~string(this_00);
  std::allocator<char>::~allocator(this_01);
  std::allocator<char>::allocator();
  std::string::string(this_02,(char *)local_3c,(allocator *)"configs/srs.def");
  readConfigFile();
  std::string::~string(this_03);
  std::allocator<char>::~allocator(this_04);
  strcpy();
  strcat();
  std::ofstream::ofstream();
  cVar1 = std::ofstream::is_open(this_05);
  if (cVar1 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cerr,"Could not open file ttp_mcn.in.");
    std::ostream::operator<<(this_06,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  poVar3 = std::operator<<((ostream *)&std::cout,"material type = Austenitic Stainless Steel");
  std::ostream::operator<<(this_07,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_33c,"material type = Austenitic Stainless Steel");
  std::ostream::operator<<(this_08,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<((ostream *)&std::cout,"Calculate TTT = 1");
  std::ostream::operator<<(this_09,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_33c,"Calculate TTT = 1");
  std::ostream::operator<<(this_10,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<((ostream *)&std::cout,"Calculate CCT = 0");
  std::ostream::operator<<(this_11,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_33c,"Calculate CCT = 0");
  std::ostream::operator<<(this_12,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<((ostream *)&std::cout,"Quenching temp(K) = ");
  p_Var4 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_13,(double)CONCAT44((int)__dTst,poVar3));
  std::ostream::operator<<(this_14,p_Var4);
  poVar3 = std::operator<<(local_33c,"Quenching temp(K) = ");
  p_Var4 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_15,(double)CONCAT44((int)__dTst,poVar3));
  std::ostream::operator<<(this_16,p_Var4);
  poVar3 = std::operator<<((ostream *)&std::cout,"number_phases = 1");
  std::ostream::operator<<(this_17,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_33c,"number_phases = 1");
  std::ostream::operator<<(this_18,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<((ostream *)&std::cout,"temperature step = 10.0");
  std::ostream::operator<<(this_19,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_33c,"temperature step = 10.0");
  std::ostream::operator<<(this_20,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<((ostream *)&std::cout,"Grain size (m) = ");
  p_Var4 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_21,(double)CONCAT44((int)__dGrainSize,poVar3));
  std::ostream::operator<<(this_22,p_Var4);
  poVar3 = std::operator<<(local_33c,"Grain size (m) = ");
  p_Var4 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_23,(double)CONCAT44((int)__dGrainSize,poVar3));
  std::ostream::operator<<(this_24,p_Var4);
  poVar3 = std::operator<<((ostream *)&std::cout,"Fraction (NOT%) = ");
  p_Var4 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_25,(double)CONCAT44((int)__percentage,poVar3));
  std::ostream::operator<<(this_26,p_Var4);
  poVar3 = std::operator<<(local_33c,"Fraction (NOT%) = ");
  p_Var4 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_27,(double)CONCAT44((int)__percentage,poVar3));
  std::ostream::operator<<(this_28,p_Var4);
  __dAusMFraTst = -1.0;
  local_344 = 0;
  std::vector<double,std::allocator<double>>::resize(this_29,0x515778,_nEleNumMat);
  std::vector<double,std::allocator<double>>::vector(local_3c);
  std::vector<std::string,std::allocator<std::string>>::vector(local_2c);
  std::string::string(this_30,local_35c);
  getSummaryOut();
  std::string::~string(this_31);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_32);
  std::vector<double,std::allocator<double>>::~vector(this_33);
  strOnePhaseInfo::strOnePhaseInfo(this_34);
  local_3d0 = local_3cc;
  std::allocator<char>::allocator();
  std::string::string(this_35,(char *)local_35c,(allocator *)&DAT_0050d9cb);
  std::allocator<char>::allocator();
  std::string::string(this_36,(char *)local_2c,(allocator *)"AUSTENITE");
  iniOnePhaseInfo();
  std::string::~string(this_37);
  std::allocator<char>::~allocator(this_38);
  std::string::~string(this_39);
  std::allocator<char>::~allocator(this_40);
  std::vector<std::string,std::allocator<std::string>>::vector(local_35c);
  std::allocator<char>::allocator();
  std::string::string(this_41,local_3ec,(allocator *)"summary.out");
  std::string::string(this_42,local_2c);
  getOnePhaseInfo();
  std::string::~string(this_43);
  std::string::~string(this_44);
  std::allocator<char>::~allocator(this_45);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_46);
  __dAusMFraTst = local_3c4;
  if (local_3c4 < 0.01) {
    poVar3 = std::operator<<((ostream *)&std::cout,
                             "There is less than 1% austenite at solution treatment temperature.  Calculation stops!"
                            );
    std::ostream::operator<<(this_48,(_func_ostream_ptr_ostream_ptr *)poVar3);
    std::allocator<char>::allocator();
    std::string::string(this_49,(char *)local_35c,
                        (allocator *)
                        "Error: There is no Austenite at the solution treatment temperature.");
    outErrMsg();
    std::string::~string(this_50);
    std::allocator<char>::~allocator(this_51);
    std::ofstream::close(this_52);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  strOnePhaseInfo::strOnePhaseInfo(this_47);
  local_460 = local_45c;
  std::allocator<char>::allocator();
  std::string::string(this_53,(char *)local_35c,(allocator *)&DAT_0050d9cb);
  std::allocator<char>::allocator();
  std::string::string(this_54,(char *)local_3c,(allocator *)"FERRITE");
  iniOnePhaseInfo();
  std::string::~string(this_55);
  std::allocator<char>::~allocator(this_56);
  std::string::~string(this_57);
  std::allocator<char>::~allocator(this_58);
  std::vector<std::string,std::allocator<std::string>>::vector(local_35c);
  std::allocator<char>::allocator();
  std::string::string(this_59,local_3ec,(allocator *)"summary.out");
  std::string::string(this_60,local_2c);
  getOnePhaseInfo();
  std::string::~string(this_61);
  std::string::~string(this_62);
  std::allocator<char>::~allocator(this_63);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_64);
  local_46c = local_454;
  if (0.01 < local_454) {
    poVar3 = std::operator<<((ostream *)&std::cout,
                             "There is more than 1% ferrite at solution treatment temperature.  Calculation stops!"
                            );
    std::ostream::operator<<(this_65,(_func_ostream_ptr_ostream_ptr *)poVar3);
    std::allocator<char>::allocator();
    std::string::string(this_66,(char *)local_35c,
                        (allocator *)
                        "Error: There is some Ferrite at the solution treatment temperature.");
    outErrMsg();
    std::string::~string(this_67);
    std::allocator<char>::~allocator(this_68);
    std::ofstream::close(this_69);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  uVar13 = extraout_ECX;
  for (local_470 = (strKineticParams *)0x0; (int)local_470 < (int)_nEleNumMat;
      local_470 = (strKineticParams *)((int)local_470 + 1)) {
    puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar13);
    puVar6 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_00);
    *puVar5 = *puVar6;
    uVar13 = extraout_ECX_01;
  }
  __dNrRatio = 0.0;
  local_470 = (strKineticParams *)0x0;
  do {
    if ((int)_nEleNumMat <= (int)local_470) {
      __dNrRatio = __dNrRatio * __dNrRatioConstant;
      if (__dNrRatio < 1e-12) {
        __dNrRatio = 1.0;
      }
      std::vector<double,std::allocator<double>>::vector(local_35c);
      std::vector<std::string,std::allocator<std::string>>::vector(local_3ec);
      std::string::string(this_70,local_3c);
      fVar14 = (float10)getDisDensity();
      __dDisDensity0 = (double)fVar14;
      std::string::~string(this_71);
      std::vector<std::string,std::allocator<std::string>>::~vector(this_72);
      std::vector<double,std::allocator<double>>::~vector(this_73);
      fVar14 = (float10)pow();
      __N00 = (double)((float10)0.5 * fVar14);
      __N00 = __N00 * __dNvConstant;
      poVar3 = std::operator<<((ostream *)&std::cout,"Dislocation density/N0: ");
      uVar9 = std::ostream::operator<<(this_74,(_func_ios_base_ptr_ios_base_ptr *)poVar3);
      poVar3 = (ostream *)
               std::ostream::operator<<(this_75,(double)CONCAT44(SUB84(__dDisDensity0,0),uVar9));
      poVar3 = std::operator<<(poVar3," ");
      p_Var4 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_76,(double)CONCAT44(SUB84(__N00,0),poVar3));
      std::ostream::operator<<(this_77,p_Var4);
      poVar3 = std::operator<<(local_33c,"phase name = M(C,N) AUSTENITE");
      poVar3 = std::operator<<(poVar3," ");
      p_Var4 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_78,(double)CONCAT44(SUB84(__dAusMFraTst,0),poVar3));
      std::ostream::operator<<(this_79,p_Var4);
      poVar3 = std::operator<<(local_33c,"Saturation nucleation density = ");
      p_Var4 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_80,(double)CONCAT44(SUB84(__N00,0),poVar3));
      std::ostream::operator<<(this_81,p_Var4);
      local_471 = 0;
      local_47c = -1.0;
      local_484 = -1.0;
      local_48c = __dTst;
      local_494 = 0x4085093333333333;
      local_49c = 0xc034000000000000;
      std::allocator<std::string>::allocator();
      std::allocator<char>::allocator();
      std::string::string(this_82,(char *)local_35c,(allocator *)&DAT_0050db91);
      std::vector<std::string,std::allocator<std::string>>::vector
                ((uint)local_2c,(string *)0x3,(allocator *)local_35c);
      std::string::~string(this_83);
      std::allocator<char>::~allocator(this_84);
      std::allocator<std::string>::~allocator(this_85);
      pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                  (extraout_ECX_06);
      std::string::operator=(this_86,pcVar10);
      pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                  (extraout_ECX_07);
      std::string::operator=(this_87,pcVar10);
      pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                  (extraout_ECX_08);
      std::string::operator=(this_88,pcVar10);
      std::vector<std::string,std::allocator<std::string>>::vector(local_3c);
      std::vector<double,std::allocator<double>>::vector(local_35c);
      std::vector<std::string,std::allocator<std::string>>::vector(local_3ec);
      std::string::string(this_89,local_4ac);
      getSummaryOut();
      std::string::~string(this_90);
      std::vector<std::string,std::allocator<std::string>>::~vector(this_91);
      std::vector<double,std::allocator<double>>::~vector(this_92);
      std::vector<std::string,std::allocator<std::string>>::~vector(this_93);
      std::allocator<char>::allocator();
      std::string::string(this_94,(char *)local_4ac,(allocator *)"M(C,N)");
      fVar14 = (float10)findPhaseBoundary();
      local_47c = (double)fVar14;
      std::string::~string(this_95);
      std::allocator<char>::~allocator(this_96);
      std::allocator<char>::allocator();
      std::string::string(this_97,(char *)local_4ac,(allocator *)"FERRITE");
      fVar14 = (float10)findPhaseBoundary();
      local_484 = (double)fVar14;
      std::string::~string(this_98);
      std::allocator<char>::~allocator(this_99);
      if (0.0 < local_47c) {
        local_471 = 1;
        poVar3 = std::operator<<((ostream *)&std::cout,"Solvus of M(C,N) is: ");
        p_Var4 = (_func_ostream_ptr_ostream_ptr *)
                 std::ostream::operator<<(this_x00100,(double)CONCAT44(SUB84(local_47c,0),poVar3));
        std::ostream::operator<<(this_x00101,p_Var4);
        poVar3 = std::operator<<((ostream *)&std::cout,"Solvus of Ferrite is: ");
        p_Var4 = (_func_ostream_ptr_ostream_ptr *)
                 std::ostream::operator<<(this_x00102,(double)CONCAT44(SUB84(local_484,0),poVar3));
        std::ostream::operator<<(this_x00103,p_Var4);
        if (local_484 <= local_47c) {
          __dTCStep = 0;
          _dTCStep_4 = 0xc0240000;
          __dTCEnd = -1.0;
          local_4ad = '\0';
          local_4ae = 0;
          local_470 = (strKineticParams *)0x0;
          while( true ) {
            if ((local_4ad == '\0') && (local_484 < (double)((int)local_470 * 10) + 273.15)) {
              local_4ad = '\x01';
              __dTCEnd = (double)((int)local_470 * 10) + 273.15;
            }
            if ((local_4ad != '\0') && (local_47c < (double)((int)local_470 * 10) + 273.15)) break;
            local_470 = (strKineticParams *)((int)local_470 + 1);
          }
          __dTCStart = (double)((int)local_470 * 10 + -10) + 273.15;
          std::allocator<std::string>::allocator();
          std::allocator<char>::allocator();
          std::string::string(this_x00114,(char *)local_35c,(allocator *)&DAT_0050db91);
          std::vector<std::string,std::allocator<std::string>>::vector
                    ((uint)local_4ac,(string *)0x1,(allocator *)local_35c);
          std::string::~string(this_x00115);
          std::allocator<char>::~allocator(this_x00116);
          std::allocator<std::string>::~allocator(this_x00117);
          pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                      (extraout_ECX_09);
          std::string::operator=(this_x00118,pcVar10);
          std::allocator<std::string>::allocator();
          std::vector<std::string,std::allocator<std::string>>::vector
                    (this_x00119,(allocator *)local_3c);
          std::allocator<std::string>::~allocator(this_x00120);
          std::allocator<char>::allocator();
          std::string::string(this_x00121,(char *)local_35c,(allocator *)&DAT_0050db91);
          std::vector<std::string,std::allocator<std::string>>::resize
                    (this_x00122,(uint)local_3c,(string *)0x1);
          std::string::~string(this_x00123);
          std::allocator<char>::~allocator(this_x00124);
          pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                      (extraout_ECX_10);
          std::string::operator=(this_x00125,pcVar10);
          std::allocator<std::string>::allocator();
          std::vector<std::string,std::allocator<std::string>>::vector
                    (this_x00126,(allocator *)local_35c);
          std::allocator<std::string>::~allocator(this_x00127);
          std::allocator<char>::allocator();
          std::string::string(this_x00128,local_3ec,(allocator *)&DAT_0050db91);
          std::vector<std::string,std::allocator<std::string>>::resize
                    (this_x00129,(uint)local_35c,(string *)0x2);
          std::string::~string(this_x00130);
          std::allocator<char>::~allocator(this_x00131);
          pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                      (extraout_ECX_11);
          std::string::operator=(this_x00132,pcVar10);
          pcVar10 = (char *)std::vector<std::string,std::allocator<std::string>>::operator[]
                                      (extraout_ECX_12);
          std::string::operator=(this_x00133,pcVar10);
          local_4d4 = __dTCEnd;
          strKineticParams::strKineticParams(this_x00134);
          local_470 = local_57c;
          iniKineticParams(local_470,(int)_nEleNumMat,10000,1);
          std::vector<std::string,std::allocator<std::string>>::vector(local_3ec);
          std::vector<std::string,std::allocator<std::string>>::vector(local_4cc);
          std::vector<std::string,std::allocator<std::string>>::vector(local_58c);
          std::vector<double,std::allocator<double>>::vector(local_59c);
          std::vector<std::string,std::allocator<std::string>>::vector(local_5ac);
          std::string::string(this_x00135,local_5bc);
          getKineticParams();
          std::string::~string(this_x00136);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00137);
          std::vector<double,std::allocator<double>>::~vector(this_x00138);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00139);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00140);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00141);
          _nNT = *(double **)(local_470 + 0x28);
          _nNE = *(int *)(local_470 + 0x2c);
          poVar3 = std::operator<<(local_33c,"Solvus of M(C,N) (K) = ");
          p_Var4 = (_func_ostream_ptr_ostream_ptr *)
                   std::ostream::operator<<(this_x00142,(double)CONCAT44(SUB84(local_47c,0),poVar3))
          ;
          std::ostream::operator<<(this_x00143,p_Var4);
          std::operator<<(local_33c,"T Veq DG HM ");
          this_x00145 = extraout_ECX_13;
          for (local_5c4 = 0; local_5c4 < _nNE; local_5c4 = local_5c4 + 1) {
            psVar7 = (string *)
                     std::vector<std::string,std::allocator<std::string>>::operator[]
                               ((uint)this_x00145);
            poVar3 = std::operator<<(local_33c,psVar7);
            std::operator<<(poVar3," ");
            this_x00145 = extraout_ECX_14;
            if (_nNE + -1 == local_5c4) {
              poVar3 = std::operator<<(local_33c,"= ");
              std::ostream::operator<<(this_x00144,(_func_ostream_ptr_ostream_ptr *)poVar3);
              this_x00145 = extraout_ECX_15;
            }
          }
          std::vector<double,std::allocator<double>>::resize(this_x00145,0x515748,_nNT);
          std::vector<double,std::allocator<double>>::resize(this_x00146,0x515754,_nNT);
          std::vector<double,std::allocator<double>>::resize(this_x00147,0x515760,_nNT);
          poVar3 = extraout_ECX_16;
          for (local_5c4 = 0; local_5c4 < (int)_nNT; local_5c4 = local_5c4 + 1) {
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[]((uint)poVar3);
            puVar6 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_17);
            *puVar5 = *puVar6;
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_18);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_19);
            puVar6 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_20);
            *puVar5 = *puVar6;
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_21);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_22);
            puVar6 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_23);
            *puVar5 = *puVar6;
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_24);
            puVar6 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_25);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_26);
            puVar11 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_27);
            puVar12 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_28);
            poVar3 = (ostream *)
                     std::ostream::operator<<(this_x00148,(double)CONCAT44((int)*puVar12,local_33c))
            ;
            poVar3 = std::operator<<(poVar3," ");
            poVar3 = (ostream *)
                     std::ostream::operator<<(this_x00149,(double)CONCAT44((int)*puVar11,poVar3));
            poVar3 = std::operator<<(poVar3," ");
            poVar3 = (ostream *)
                     std::ostream::operator<<(this_x00150,(double)CONCAT44((int)*puVar6,poVar3));
            poVar3 = std::operator<<(poVar3," ");
            std::ostream::operator<<(this_x00151,(double)CONCAT44((int)*puVar5,poVar3));
            poVar3 = extraout_ECX_29;
            for (local_5e0 = 0; local_5e0 < _nNE; local_5e0 = local_5e0 + 1) {
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[]((uint)poVar3);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_30);
              puVar5 = (undefined8 *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_31);
              poVar3 = std::operator<<(local_33c," ");
              std::ostream::operator<<(this_x00152,(double)CONCAT44((int)*puVar5,poVar3));
              poVar3 = this_x00153;
              if (_nNE + -1 == local_5e0) {
                std::ostream::operator<<(this_x00153,(_func_ostream_ptr_ostream_ptr *)local_33c);
                poVar3 = extraout_ECX_32;
              }
            }
          }
          poVar3 = std::operator<<(local_33c,"-1.0");
          std::ostream::operator<<(this_x00154,(_func_ostream_ptr_ostream_ptr *)poVar3);
          std::ofstream::close(this_x00155);
          poVar3 = std::operator<<((ostream *)&std::cout,"***** createIN completes.");
          std::ostream::operator<<(this_x00156,(_func_ostream_ptr_ostream_ptr *)poVar3);
          strKineticParams::~strKineticParams(this_x00157);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00158);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00159);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00160);
          std::vector<std::string,std::allocator<std::string>>::~vector(this_x00161);
          strOnePhaseInfo::~strOnePhaseInfo(this_x00162);
          strOnePhaseInfo::~strOnePhaseInfo(this_x00163);
          std::ofstream::~ofstream(this_x00164);
          __Unwind_SjLj_Unregister();
          return 0;
        }
        poVar3 = std::operator<<((ostream *)&std::cout,
                                 "Ferrite solvus is higher than M(C,N) solvus.  Calculation stops!")
        ;
        std::ostream::operator<<(this_x00109,(_func_ostream_ptr_ostream_ptr *)poVar3);
        std::allocator<char>::allocator();
        std::string::string(this_x00110,(char *)local_4ac,
                            (allocator *)"Error: Ferrite solvus is higher than M(C,N) solvus.");
        outErrMsg();
        std::string::~string(this_x00111);
        std::allocator<char>::~allocator(this_x00112);
        std::ofstream::close(this_x00113);
                    /* WARNING: Subroutine does not return */
        exit();
      }
      poVar3 = std::operator<<((ostream *)&std::cout,"No M(C,N) found, calculation terminated.");
      std::ostream::operator<<(this_x00104,(_func_ostream_ptr_ostream_ptr *)poVar3);
      std::allocator<char>::allocator();
      std::string::string(this_x00105,(char *)local_4ac,(allocator *)"Error: No M(C,N) found.");
      outErrMsg();
      std::string::~string(this_x00106);
      std::allocator<char>::~allocator(this_x00107);
      std::ofstream::close(this_x00108);
                    /* WARNING: Subroutine does not return */
      exit();
    }
    psVar7 = (string *)std::vector<std::string,std::allocator<std::string>>::operator[](uVar13);
    bVar2 = std::operator==(psVar7,"V");
    uVar13 = extraout_ECX_02;
    if (bVar2) {
LAB_004415b1:
      pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar13);
      __dNrRatio = __dNrRatio + *pdVar8;
      uVar13 = extraout_ECX_05;
    }
    else {
      psVar7 = (string *)
               std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_02);
      bVar2 = std::operator==(psVar7,"Ti");
      uVar13 = extraout_ECX_03;
      if (bVar2) goto LAB_004415b1;
      psVar7 = (string *)
               std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_03);
      bVar2 = std::operator==(psVar7,"Nb");
      uVar13 = extraout_ECX_04;
      if (bVar2) goto LAB_004415b1;
    }
    local_470 = (strKineticParams *)((int)local_470 + 1);
  } while( true );
}

