// rea decompile_all
// name: TTTCalc
// address: 0x43448e
// body: available
// range: 0x43448e-0x434564 inclusive
// range: 0x434590-0x4345cf inclusive
// range: 0x4345fb-0x43463a inclusive
// range: 0x434666-0x435eda inclusive
// range: 0x435f06-0x4375a7 inclusive
// range: 0x43766d-0x43770b inclusive
// range: 0x437814-0x437832 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* TTTCalc(char*) */

undefined4 TTTCalc(char *param_1)

{
  double dVar1;
  bool bVar2;
  int *piVar3;
  double *pdVar4;
  double *pdVar5;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *pvVar6;
  uint uVar7;
  vector<double,std::allocator<double>> *pvVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  double *pdVar13;
  int iVar14;
  ostream *poVar15;
  string *psVar16;
  ostream *poVar17;
  _func_ostream_ptr_ostream_ptr *p_Var18;
  string *this;
  allocator<char> *this_00;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_01;
  allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>
  *this_02;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_03;
  allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>
  *this_04;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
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
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *extraout_ECX_13;
  uint extraout_ECX_14;
  uint extraout_ECX_15;
  uint extraout_ECX_16;
  uint extraout_ECX_17;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *extraout_ECX_18;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_05;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_06;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_07;
  vector<double,std::allocator<double>> *extraout_ECX_19;
  uint extraout_ECX_20;
  uint extraout_ECX_21;
  uint extraout_ECX_22;
  uint extraout_ECX_23;
  uint extraout_ECX_24;
  uint extraout_ECX_25;
  vector<double,std::allocator<double>> *extraout_ECX_26;
  uint extraout_ECX_27;
  uint extraout_ECX_28;
  uint extraout_ECX_29;
  uint extraout_ECX_30;
  uint extraout_ECX_31;
  uint extraout_ECX_32;
  uint extraout_ECX_33;
  uint extraout_ECX_34;
  double *extraout_ECX_35;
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
  double *extraout_ECX_46;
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
  uint extraout_ECX_62;
  uint extraout_ECX_63;
  uint extraout_ECX_64;
  double *extraout_ECX_65;
  uint extraout_ECX_66;
  uint extraout_ECX_67;
  uint extraout_ECX_68;
  uint extraout_ECX_69;
  uint extraout_ECX_70;
  uint extraout_ECX_71;
  uint extraout_ECX_72;
  uint extraout_ECX_73;
  uint extraout_ECX_74;
  uint extraout_ECX_75;
  uint extraout_ECX_76;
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
  double *extraout_ECX_x00106;
  vector<double,std::allocator<double>> *extraout_ECX_x00107;
  vector<double,std::allocator<double>> *extraout_ECX_x00108;
  vector<double,std::allocator<double>> *this_08;
  uint extraout_ECX_x00109;
  uint extraout_ECX_x00110;
  vector<double,std::allocator<double>> *extraout_ECX_x00111;
  uint extraout_ECX_x00112;
  uint extraout_ECX_x00113;
  vector<double,std::allocator<double>> *pvVar19;
  uint extraout_ECX_x00114;
  uint extraout_ECX_x00115;
  vector<double,std::allocator<double>> *extraout_ECX_x00116;
  vector<double,std::allocator<double>> *this_09;
  ostream *this_10;
  ostream *this_11;
  ostream *this_12;
  ostream *this_13;
  ofstream *this_14;
  vector<double,std::allocator<double>> *extraout_ECX_x00117;
  vector<double,std::allocator<double>> *this_15;
  __normal_iterator<double*,std::vector<double,std::allocator<double>>> *this_16;
  string *this_17;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_x00118;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_x00119;
  double *extraout_ECX_x00120;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *extraout_ECX_x00121;
  uint extraout_ECX_x00122;
  uint extraout_ECX_x00123;
  double *extraout_ECX_x00124;
  uint extraout_ECX_x00125;
  uint extraout_ECX_x00126;
  uint extraout_ECX_x00127;
  uint extraout_ECX_x00128;
  uint extraout_ECX_x00129;
  uint extraout_ECX_x00130;
  double *extraout_ECX_x00131;
  uint extraout_ECX_x00132;
  uint extraout_ECX_x00133;
  uint extraout_ECX_x00134;
  uint extraout_ECX_x00135;
  uint extraout_ECX_x00136;
  uint extraout_ECX_x00137;
  uint extraout_ECX_x00138;
  uint extraout_ECX_x00139;
  uint extraout_ECX_x00140;
  uint extraout_ECX_x00141;
  vector<double,std::allocator<double>> *this_18;
  uint extraout_ECX_x00142;
  vector<double,std::allocator<double>> *this_19;
  uint extraout_ECX_x00143;
  uint extraout_ECX_x00144;
  uint extraout_ECX_x00145;
  vector<double,std::allocator<double>> *this_20;
  uint extraout_ECX_x00146;
  uint extraout_ECX_x00147;
  vector<double,std::allocator<double>> *this_21;
  uint extraout_ECX_x00148;
  allocator<double> *this_22;
  uint extraout_ECX_x00149;
  uint extraout_ECX_x00150;
  uint extraout_ECX_x00151;
  uint extraout_ECX_x00152;
  ostream *this_23;
  ostream *this_24;
  ostream *this_25;
  uint extraout_ECX_x00153;
  uint extraout_ECX_x00154;
  ostream *this_26;
  uint extraout_ECX_x00155;
  uint extraout_ECX_x00156;
  uint extraout_ECX_x00157;
  ostream *this_27;
  ostream *this_28;
  ostream *this_29;
  uint extraout_ECX_x00158;
  ostream *this_30;
  ostream *this_31;
  ostream *this_32;
  ostream *extraout_ECX_x00159;
  ostream *extraout_ECX_x00160;
  uint extraout_ECX_x00161;
  ostream *this_33;
  ostream *extraout_ECX_x00162;
  uint extraout_ECX_x00163;
  ostream *this_34;
  ostream *extraout_ECX_x00164;
  ostream *extraout_ECX_x00165;
  uint extraout_ECX_x00166;
  uint extraout_ECX_x00167;
  uint extraout_ECX_x00168;
  uint extraout_ECX_x00169;
  uint extraout_ECX_x00170;
  ostream *extraout_ECX_x00171;
  uint extraout_ECX_x00172;
  uint extraout_ECX_x00173;
  uint extraout_ECX_x00174;
  uint extraout_ECX_x00175;
  uint extraout_ECX_x00176;
  ostream *this_35;
  ostream *extraout_ECX_x00177;
  uint extraout_ECX_x00178;
  uint extraout_ECX_x00179;
  uint extraout_ECX_x00180;
  uint extraout_ECX_x00181;
  uint extraout_ECX_x00182;
  uint extraout_ECX_x00183;
  uint extraout_ECX_x00184;
  uint extraout_ECX_x00185;
  ostream *this_36;
  ostream *extraout_ECX_x00186;
  uint extraout_ECX_x00187;
  uint extraout_ECX_x00188;
  uint extraout_ECX_x00189;
  uint extraout_ECX_x00190;
  uint extraout_ECX_x00191;
  uint extraout_ECX_x00192;
  uint extraout_ECX_x00193;
  uint extraout_ECX_x00194;
  ostream *this_37;
  ostream *extraout_ECX_x00195;
  ostream *extraout_ECX_x00196;
  uint extraout_ECX_x00197;
  ostream *this_38;
  ostream *this_39;
  ostream *this_40;
  uint extraout_ECX_x00198;
  uint extraout_ECX_x00199;
  ostream *this_41;
  uint extraout_ECX_x00200;
  uint extraout_ECX_x00201;
  uint extraout_ECX_x00202;
  ostream *this_42;
  ostream *this_43;
  ostream *this_44;
  uint extraout_ECX_x00203;
  uint extraout_ECX_x00204;
  ostream *this_45;
  ostream *this_46;
  ostream *this_47;
  ostream *extraout_ECX_x00205;
  ostream *extraout_ECX_x00206;
  uint extraout_ECX_x00207;
  ostream *this_48;
  ostream *extraout_ECX_x00208;
  ofstream *extraout_ECX_x00209;
  ofstream *this_49;
  ostream *this_50;
  ostream *extraout_ECX_x00210;
  ostream *extraout_ECX_x00211;
  uint extraout_ECX_x00212;
  uint extraout_ECX_x00213;
  uint extraout_ECX_x00214;
  uint extraout_ECX_x00215;
  uint extraout_ECX_x00216;
  ostream *extraout_ECX_x00217;
  uint extraout_ECX_x00218;
  uint extraout_ECX_x00219;
  uint extraout_ECX_x00220;
  uint extraout_ECX_x00221;
  vector<double,std::allocator<double>> *this_51;
  uint extraout_ECX_x00222;
  uint extraout_ECX_x00223;
  uint extraout_ECX_x00224;
  vector<double,std::allocator<double>> *this_52;
  uint extraout_ECX_x00225;
  ostream *extraout_ECX_x00226;
  uint extraout_ECX_x00227;
  uint extraout_ECX_x00228;
  uint extraout_ECX_x00229;
  uint extraout_ECX_x00230;
  uint extraout_ECX_x00231;
  ostream *this_53;
  ostream *extraout_ECX_x00232;
  uint extraout_ECX_x00233;
  uint extraout_ECX_x00234;
  uint extraout_ECX_x00235;
  uint extraout_ECX_x00236;
  uint extraout_ECX_x00237;
  uint extraout_ECX_x00238;
  uint extraout_ECX_x00239;
  uint extraout_ECX_x00240;
  ostream *this_54;
  ostream *extraout_ECX_x00241;
  uint extraout_ECX_x00242;
  uint extraout_ECX_x00243;
  uint extraout_ECX_x00244;
  uint extraout_ECX_x00245;
  uint extraout_ECX_x00246;
  uint extraout_ECX_x00247;
  uint extraout_ECX_x00248;
  uint extraout_ECX_x00249;
  ostream *this_55;
  ostream *extraout_ECX_x00250;
  ostream *extraout_ECX_x00251;
  ofstream *extraout_ECX_x00252;
  vector<double,std::allocator<double>> *this_56;
  vector<double,std::allocator<double>> *extraout_ECX_x00253;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_57;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_58;
  string *this_59;
  ofstream *this_60;
  size_t unaff_EBX;
  float10 fVar20;
  undefined4 in_stack_00000014;
  uint uStack_1210;
  undefined8 local_1064 [3];
  undefined1 local_104c [20];
  undefined4 local_1038;
  undefined4 local_1034;
  undefined4 local_1030;
  undefined4 local_102c;
  undefined4 local_1028;
  undefined4 local_1024;
  undefined4 local_1020;
  double local_101c [401];
  double local_394;
  int local_388;
  double local_384;
  double local_37c;
  bool local_36d;
  int local_36c;
  int local_368;
  int local_364;
  int local_360;
  double local_35c [2];
  allocator local_34c [16];
  allocator local_33c [16];
  char local_32c [16];
  ostream local_31c [748];
  undefined4 uStack_30;
  
  __alloca(unaff_EBX);
  __Unwind_SjLj_Register();
  strcpy();
  strcat();
  std::ofstream::ofstream();
  std::allocator<char>::allocator();
  std::string::string(this,local_32c,(allocator *)"dbs/ttt/");
  std::allocator<char>::~allocator(this_00);
  std::
  allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>
  ::allocator();
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::vector(this_01,local_33c);
  std::
  allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>
  ::~allocator(this_02);
  std::
  allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>
  ::allocator();
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::vector(this_03,local_34c);
  std::
  allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>
  ::~allocator(this_04);
  local_360 = 0;
  local_364 = 0;
  local_368 = 0;
  local_36c = 0;
  local_37c = 0.0;
  local_384 = 10000.0;
  this_05 = extraout_ECX;
  for (local_388 = 0; local_388 < _numPhasePre; local_388 = local_388 + 1) {
    piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)this_05);
    iVar14 = *piVar3;
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::operator[](extraout_ECX_00);
    pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](iVar14 - 1);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::operator[](extraout_ECX_01);
    pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_02);
    pdVar4 = std::max<double>(pdVar5,pdVar4);
    uVar7 = extraout_ECX_03;
    if (local_37c < *pdVar4) {
      std::vector<int,std::allocator<int>>::operator[](extraout_ECX_03);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_04);
      pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_05);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_06);
      pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_07);
      pdVar4 = std::max<double>(pdVar5,pdVar4);
      local_37c = *pdVar4;
      uVar7 = extraout_ECX_08;
    }
    std::vector<int,std::allocator<int>>::operator[](uVar7);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::operator[](extraout_ECX_09);
    pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_10);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::operator[](extraout_ECX_11);
    pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_12);
    pdVar4 = std::min<double>(pdVar5,pdVar4);
    this_05 = extraout_ECX_13;
    if (*pdVar4 < local_384) {
      std::vector<int,std::allocator<int>>::operator[]((uint)extraout_ECX_13);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_14);
      pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_15);
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_16);
      pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_17);
      pdVar4 = std::min<double>(pdVar5,pdVar4);
      local_384 = *pdVar4;
      this_05 = extraout_ECX_18;
    }
  }
  _maxStep = (double *)((int)ROUND((local_37c - local_384) / __tempStep) + 1);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_05,(uint)local_33c);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_06,(uint)local_34c);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_07,0x515260);
  local_368 = 0;
  pvVar8 = extraout_ECX_19;
  do {
    if (_numPhasePre <= local_368) {
      std::vector<double,std::allocator<double>>::vector(pvVar8,(uint)local_35c);
      memcpy();
      local_368 = 0;
      pvVar8 = extraout_ECX_x00107;
      do {
        if (_numPhasePre <= local_368) {
          iVar14 = std::vector<double,std::allocator<double>>::size(pvVar8);
          if (iVar14 == 0) {
            poVar15 = std::operator<<((ostream *)&std::cout,"#I ERROR = NOTHING FOUND");
            std::ostream::operator<<(this_10,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<(local_31c,"#I ERROR = NOTHING FOUND");
            std::ostream::operator<<(this_11,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<((ostream *)&std::cout,
                                      "#I The input fraction for the starting curve might be too big!"
                                     );
            std::ostream::operator<<(this_12,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<(local_31c,
                                      "#I The input fraction for the starting curve might be too big!"
                                     );
            std::ostream::operator<<(this_13,(_func_ostream_ptr_ostream_ptr *)poVar15);
            std::ofstream::close(this_14);
            pvVar8 = extraout_ECX_x00117;
          }
          else {
            local_1024 = std::vector<double,std::allocator<double>>::end(this_09);
            local_1028 = std::vector<double,std::allocator<double>>::begin(this_15);
            local_1020 = std::
                         min_element<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                                   ();
            pdVar4 = (double *)
                     __gnu_cxx::
                     __normal_iterator<double*,std::vector<double,std::allocator<double>>>::
                     operator*(this_16);
            local_394 = *pdVar4;
            std::string::operator=(this_17,&_timeUnit);
            pvVar6 = extraout_ECX_x00118;
            for (local_368 = 0; local_368 < _numPhasePre; local_368 = local_368 + 1) {
              local_364 = 0;
              while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pvVar6),
                    local_364 < *piVar3) {
                bVar2 = std::operator==((string *)&_timeUnit,"h");
                if ((bVar2) && (0.0 < local_101c[local_368 * 4 + local_364])) {
                  local_101c[local_368 * 4 + local_364] =
                       local_101c[local_368 * 4 + local_364] / 3600.0;
                }
                bVar2 = std::operator==((string *)&_timeUnit,(char *)&PTR_DAT_0050d523);
                if ((bVar2) && (0.0 < local_101c[local_368 * 4 + local_364])) {
                  local_101c[local_368 * 4 + local_364] =
                       local_101c[local_368 * 4 + local_364] / 60.0;
                }
                local_360 = 0;
                pdVar4 = extraout_ECX_x00120;
                while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]
                                                 ((uint)pdVar4), local_360 < *piVar3) {
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[]((uint)extraout_ECX_x00121);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00122);
                  pdVar5 = (double *)
                           std::vector<double,std::allocator<double>>::operator[]
                                     (extraout_ECX_x00123);
                  pdVar4 = extraout_ECX_x00124;
                  if (*pdVar5 != -1.0) {
                    bVar2 = std::operator==((string *)&_timeUnit,"h");
                    if (bVar2) {
                      std::
                      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                      ::operator[](extraout_ECX_x00125);
                      std::
                      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                      ::operator[](extraout_ECX_x00126);
                      pdVar4 = (double *)
                               std::vector<double,std::allocator<double>>::operator[]
                                         (extraout_ECX_x00127);
                      std::
                      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                      ::operator[](extraout_ECX_x00128);
                      std::
                      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                      ::operator[](extraout_ECX_x00129);
                      pdVar5 = (double *)
                               std::vector<double,std::allocator<double>>::operator[]
                                         (extraout_ECX_x00130);
                      *pdVar4 = *pdVar5 / 3600.0;
                    }
                    bVar2 = std::operator==((string *)&_timeUnit,(char *)&PTR_DAT_0050d523);
                    pdVar4 = extraout_ECX_x00131;
                    if (bVar2) {
                      std::
                      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                      ::operator[]((uint)extraout_ECX_x00131);
                      std::
                      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                      ::operator[](extraout_ECX_x00132);
                      pdVar4 = (double *)
                               std::vector<double,std::allocator<double>>::operator[]
                                         (extraout_ECX_x00133);
                      std::
                      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                      ::operator[](extraout_ECX_x00134);
                      std::
                      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                      ::operator[](extraout_ECX_x00135);
                      pdVar5 = (double *)
                               std::vector<double,std::allocator<double>>::operator[]
                                         (extraout_ECX_x00136);
                      *pdVar4 = *pdVar5 / 60.0;
                    }
                  }
                  local_360 = local_360 + 1;
                }
                local_364 = local_364 + 1;
                pvVar6 = extraout_ECX_x00121;
              }
              pvVar6 = extraout_ECX_x00119;
            }
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator=(pvVar6,&_TCopy);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00137);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00138);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00139);
            pdVar5 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00140);
            if (*pdVar5 < *pdVar4) {
              uVar7 = extraout_ECX_x00141;
              for (local_368 = 0; local_368 < _numPhasePre; local_368 = local_368 + 1) {
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](uVar7);
                local_102c = std::vector<double,std::allocator<double>>::end(this_18);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_x00142);
                local_1030 = std::vector<double,std::allocator<double>>::begin(this_19);
                std::
                reverse<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                          ();
                local_36c = 0;
                uVar7 = extraout_ECX_x00143;
                while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7),
                      local_36c < *piVar3) {
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[](extraout_ECX_x00144);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00145);
                  local_1034 = std::vector<double,std::allocator<double>>::end(this_20);
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[](extraout_ECX_x00146);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00147);
                  local_1038 = std::vector<double,std::allocator<double>>::begin(this_21);
                  std::
                  reverse<__gnu_cxx::__normal_iterator<double*,std::vector<double,std::allocator<double>>>>
                            ();
                  local_36c = local_36c + 1;
                  uVar7 = extraout_ECX_x00148;
                }
                uVar7 = extraout_ECX_x00144;
              }
            }
            std::allocator<double>::allocator();
            local_1064[0] = 0;
            std::vector<double,std::allocator<double>>::vector
                      ((uint)local_104c,_maxStep,(allocator *)local_1064);
            std::allocator<double>::~allocator(this_22);
            uVar7 = extraout_ECX_x00149;
            for (local_388 = 0; local_388 < (int)_maxStep; local_388 = local_388 + 1) {
              pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar7);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00150);
              pdVar5 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00151);
              *pdVar4 = *pdVar5 + (double)local_388 * __tempStep;
              uVar7 = extraout_ECX_x00152;
            }
            poVar15 = std::operator<<((ostream *)&std::cout,"#I Type = TTT");
            std::ostream::operator<<(this_23,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<((ostream *)&std::cout,"#I Temp_unit = K");
            std::ostream::operator<<(this_24,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<((ostream *)&std::cout,"#I Time_unit = ");
            poVar15 = std::operator<<(poVar15,(string *)&_timeUnit);
            std::ostream::operator<<(this_25,(_func_ostream_ptr_ostream_ptr *)poVar15);
            uVar7 = extraout_ECX_x00153;
            for (local_360 = 0; local_360 < _numPhasePre; local_360 = local_360 + 1) {
              uStack_30 = 0x43605c;
              poVar15 = (ostream *)std::vector<double,std::allocator<double>>::operator[](uVar7);
              uStack_30 = 0x436078;
              psVar16 = (string *)
                        std::vector<std::string,std::allocator<std::string>>::operator[]
                                  (extraout_ECX_x00154);
              uStack_30 = 0x436092;
              poVar17 = std::operator<<((ostream *)&std::cout,"#P ");
              uStack_30 = 0x4360a4;
              poVar17 = std::operator<<(poVar17,psVar16);
              uStack_30 = 0x4360b4;
              poVar17 = std::operator<<(poVar17," = ");
              uStack_30 = 0x4360c8;
              poVar15 = (ostream *)
                        std::ostream::operator<<
                                  (poVar15,(double)CONCAT44((int)*(undefined8 *)poVar15,poVar17));
              uStack_30 = 0x4360d8;
              poVar15 = std::operator<<(poVar15," K");
              uStack_30 = 0x4360e8;
              std::ostream::operator<<(this_26,(_func_ostream_ptr_ostream_ptr *)poVar15);
              uVar7 = extraout_ECX_x00155;
            }
            for (local_360 = 0; local_360 < _numPhasePre; local_360 = local_360 + 1) {
              local_364 = 0;
              while( true ) {
                uStack_30 = 0x43613b;
                piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7);
                if (*piVar3 <= local_364) break;
                uStack_30 = 0x43615f;
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[](extraout_ECX_x00156);
                uStack_30 = 0x436173;
                psVar16 = (string *)
                          std::vector<std::string,std::allocator<std::string>>::operator[]
                                    (extraout_ECX_x00157);
                uStack_30 = 0x43618d;
                poVar15 = std::operator<<((ostream *)&std::cout,"#I Nose_");
                uStack_30 = 0x43619f;
                poVar15 = std::operator<<(poVar15,psVar16);
                uStack_30 = 0x4361af;
                poVar15 = std::operator<<(poVar15,"(");
                uStack_30 = 0x4361c9;
                poVar15 = (ostream *)
                          std::ostream::operator<<
                                    (this_27,(double)CONCAT44(SUB84(__percentage * 100.0,0),poVar15)
                                    );
                uStack_30 = 0x4361d9;
                poVar15 = std::operator<<(poVar15,"%)");
                uStack_30 = 0x4361e9;
                poVar15 = std::operator<<(poVar15," = ");
                uStack_30 = 0x43620d;
                p_Var18 = (_func_ostream_ptr_ostream_ptr *)
                          std::ostream::operator<<
                                    (this_28,(double)CONCAT44(SUB84(local_101c
                                                                    [local_360 * 4 + local_364],0),
                                                              poVar15));
                uStack_30 = 0x43621d;
                std::ostream::operator<<(this_29,p_Var18);
                local_364 = local_364 + 1;
                uVar7 = extraout_ECX_x00158;
              }
              uVar7 = extraout_ECX_x00156;
            }
            uStack_30 = 0x436255;
            poVar15 = std::operator<<((ostream *)&std::cout,"ARRAY \' \' ");
            uStack_30 = 0x436268;
            poVar15 = (ostream *)std::ostream::operator<<(this_30,(int)poVar15);
            poVar15 = std::operator<<(poVar15,"  ");
            poVar15 = (ostream *)std::ostream::operator<<(this_31,(int)poVar15);
            poVar15 = std::operator<<(poVar15," T");
            std::ostream::operator<<(this_32,(_func_ostream_ptr_ostream_ptr *)poVar15);
            std::operator<<((ostream *)&std::cout," \'\' ");
            poVar15 = extraout_ECX_x00159;
            for (local_368 = 0; local_368 < _numPhasePre; local_368 = local_368 + 1) {
              local_364 = 0;
              while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)poVar15)
                    , local_364 < *piVar3) {
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[]((uint)extraout_ECX_x00160);
                psVar16 = (string *)
                          std::vector<std::string,std::allocator<std::string>>::operator[]
                                    (extraout_ECX_x00161);
                poVar15 = std::operator<<((ostream *)&std::cout," \'");
                poVar15 = std::operator<<(poVar15,psVar16);
                poVar15 = std::operator<<(poVar15,"(");
                poVar15 = (ostream *)
                          std::ostream::operator<<
                                    (this_33,(double)CONCAT44(SUB84(__percentage * 100.0,0),poVar15)
                                    );
                std::operator<<(poVar15,"%)\' ");
                local_364 = local_364 + 1;
                poVar15 = extraout_ECX_x00162;
              }
              poVar15 = extraout_ECX_x00160;
            }
            std::ostream::operator<<(poVar15,(_func_ostream_ptr_ostream_ptr *)&std::cout);
            uVar7 = extraout_ECX_x00163;
            for (local_364 = 0; local_364 < (int)_maxStep; local_364 = local_364 + 1) {
              puVar9 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar7);
              poVar15 = (ostream *)
                        std::ostream::operator<<(this_34,(double)CONCAT44((int)*puVar9,&std::cout));
              std::operator<<(poVar15,"  ");
              poVar15 = extraout_ECX_x00164;
              for (local_360 = 0; local_360 < _numPhasePre; local_360 = local_360 + 1) {
                local_368 = 0;
                while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]
                                                 ((uint)poVar15), local_368 < *piVar3) {
                  pdVar4 = (double *)
                           std::vector<double,std::allocator<double>>::operator[]
                                     ((uint)extraout_ECX_x00165);
                  pdVar5 = (double *)
                           std::vector<double,std::allocator<double>>::operator[]
                                     (extraout_ECX_x00166);
                  if (*pdVar5 < *pdVar4) {
LAB_00436521:
                    poVar15 = std::operator<<((ostream *)&std::cout,"  HOLE");
                    std::operator<<(poVar15,"  ");
                    poVar15 = extraout_ECX_x00171;
                  }
                  else {
                    std::
                    vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                    ::operator[](extraout_ECX_x00167);
                    std::
                    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                    ::operator[](extraout_ECX_x00168);
                    pdVar4 = (double *)
                             std::vector<double,std::allocator<double>>::operator[]
                                       (extraout_ECX_x00169);
                    if (*pdVar4 < 0.0) goto LAB_00436521;
                    pdVar4 = (double *)
                             std::vector<double,std::allocator<double>>::operator[]
                                       (extraout_ECX_x00170);
                    std::
                    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                    ::operator[](extraout_ECX_x00172);
                    pdVar5 = (double *)
                             std::vector<double,std::allocator<double>>::operator[]
                                       (extraout_ECX_x00173);
                    if (ABS(*pdVar4 - *pdVar5) < 0.01) {
                      std::
                      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                      ::operator[](extraout_ECX_x00174);
                      std::
                      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                      ::operator[](extraout_ECX_x00175);
                      puVar9 = (undefined8 *)
                               std::vector<double,std::allocator<double>>::operator[]
                                         (extraout_ECX_x00176);
                      poVar15 = (ostream *)
                                std::ostream::operator<<
                                          (this_35,(double)CONCAT44((int)*puVar9,&std::cout));
                      std::operator<<(poVar15,"  ");
                      poVar15 = extraout_ECX_x00177;
                    }
                    else {
                      uVar7 = extraout_ECX_x00174;
                      if ((int)_maxStep + -1 != local_364) {
                        pdVar4 = (double *)
                                 std::vector<double,std::allocator<double>>::operator[]
                                           (extraout_ECX_x00174);
                        std::
                        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                        ::operator[](extraout_ECX_x00178);
                        pdVar5 = (double *)
                                 std::vector<double,std::allocator<double>>::operator[]
                                           (extraout_ECX_x00179);
                        uVar7 = extraout_ECX_x00180;
                        if (ABS(*pdVar4 - *pdVar5) < 0.01) {
                          std::
                          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                          ::operator[](extraout_ECX_x00180);
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00181);
                          pdVar4 = (double *)
                                   std::vector<double,std::allocator<double>>::operator[]
                                             (extraout_ECX_x00182);
                          uVar7 = extraout_ECX_x00183;
                          if (0.0 < *pdVar4) {
                            std::
                            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                            ::operator[](extraout_ECX_x00183);
                            std::
                            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                            ::operator[](extraout_ECX_x00184);
                            puVar9 = (undefined8 *)
                                     std::vector<double,std::allocator<double>>::operator[]
                                               (extraout_ECX_x00185);
                            poVar15 = (ostream *)
                                      std::ostream::operator<<
                                                (this_36,(double)CONCAT44((int)*puVar9,&std::cout));
                            std::operator<<(poVar15,"  ");
                            poVar15 = extraout_ECX_x00186;
                            goto LAB_004368ec;
                          }
                        }
                      }
                      if (local_364 != 0) {
                        pdVar4 = (double *)
                                 std::vector<double,std::allocator<double>>::operator[](uVar7);
                        std::
                        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                        ::operator[](extraout_ECX_x00187);
                        pdVar5 = (double *)
                                 std::vector<double,std::allocator<double>>::operator[]
                                           (extraout_ECX_x00188);
                        if (ABS(*pdVar4 - *pdVar5) < 0.01) {
                          std::
                          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                          ::operator[](extraout_ECX_x00189);
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00190);
                          pdVar4 = (double *)
                                   std::vector<double,std::allocator<double>>::operator[]
                                             (extraout_ECX_x00191);
                          if (0.0 < *pdVar4) {
                            std::
                            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                            ::operator[](extraout_ECX_x00192);
                            std::
                            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                            ::operator[](extraout_ECX_x00193);
                            puVar9 = (undefined8 *)
                                     std::vector<double,std::allocator<double>>::operator[]
                                               (extraout_ECX_x00194);
                            poVar15 = (ostream *)
                                      std::ostream::operator<<
                                                (this_37,(double)CONCAT44((int)*puVar9,&std::cout));
                            std::operator<<(poVar15,"  ");
                            poVar15 = extraout_ECX_x00195;
                            goto LAB_004368ec;
                          }
                        }
                      }
                      poVar15 = std::operator<<((ostream *)&std::cout,"  HOLE");
                      std::operator<<(poVar15,"  ");
                      poVar15 = extraout_ECX_x00196;
                    }
                  }
LAB_004368ec:
                  local_368 = local_368 + 1;
                }
                poVar15 = extraout_ECX_x00165;
              }
              std::ostream::operator<<(poVar15,(_func_ostream_ptr_ostream_ptr *)&std::cout);
              uVar7 = extraout_ECX_x00197;
            }
            poVar15 = std::operator<<(local_31c,"#I Type = TTT");
            std::ostream::operator<<(this_38,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<(local_31c,"#I Temp_unit = K");
            std::ostream::operator<<(this_39,(_func_ostream_ptr_ostream_ptr *)poVar15);
            poVar15 = std::operator<<(local_31c,"#I Time_unit = ");
            poVar15 = std::operator<<(poVar15,(string *)&_timeUnit);
            std::ostream::operator<<(this_40,(_func_ostream_ptr_ostream_ptr *)poVar15);
            uVar7 = extraout_ECX_x00198;
            for (local_360 = 0; local_360 < _numPhasePre; local_360 = local_360 + 1) {
              poVar15 = (ostream *)std::vector<double,std::allocator<double>>::operator[](uVar7);
              psVar16 = (string *)
                        std::vector<std::string,std::allocator<std::string>>::operator[]
                                  (extraout_ECX_x00199);
              poVar17 = std::operator<<(local_31c,"#P ");
              poVar17 = std::operator<<(poVar17,psVar16);
              poVar17 = std::operator<<(poVar17," = ");
              poVar15 = (ostream *)
                        std::ostream::operator<<
                                  (poVar15,(double)CONCAT44((int)*(undefined8 *)poVar15,poVar17));
              poVar15 = std::operator<<(poVar15," K");
              std::ostream::operator<<(this_41,(_func_ostream_ptr_ostream_ptr *)poVar15);
              uVar7 = extraout_ECX_x00200;
            }
            for (local_360 = 0; local_360 < _numPhasePre; local_360 = local_360 + 1) {
              local_364 = 0;
              while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7),
                    local_364 < *piVar3) {
                std::
                vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                ::operator[](extraout_ECX_x00201);
                psVar16 = (string *)
                          std::vector<std::string,std::allocator<std::string>>::operator[]
                                    (extraout_ECX_x00202);
                poVar15 = std::operator<<(local_31c,"#I Nose_");
                poVar15 = std::operator<<(poVar15,psVar16);
                poVar15 = std::operator<<(poVar15,"(");
                poVar15 = (ostream *)
                          std::ostream::operator<<
                                    (this_42,(double)CONCAT44(SUB84(__percentage * 100.0,0),poVar15)
                                    );
                poVar15 = std::operator<<(poVar15,"%)");
                poVar15 = std::operator<<(poVar15," = ");
                p_Var18 = (_func_ostream_ptr_ostream_ptr *)
                          std::ostream::operator<<
                                    (this_43,(double)CONCAT44(SUB84(local_101c
                                                                    [local_360 * 4 + local_364],0),
                                                              poVar15));
                std::ostream::operator<<(this_44,p_Var18);
                local_364 = local_364 + 1;
                uVar7 = extraout_ECX_x00203;
              }
              uVar7 = extraout_ECX_x00201;
            }
            local_388 = 0;
            for (local_368 = 0; local_368 < _numPhasePre; local_368 = local_368 + 1) {
              local_364 = 0;
              while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7),
                    uVar7 = extraout_ECX_x00204, local_364 < *piVar3) {
                if (0.0 < local_101c[local_368 * 4 + local_364]) {
                  local_388 = local_388 + 1;
                }
                local_364 = local_364 + 1;
              }
            }
            poVar15 = std::operator<<(local_31c,"ARRAY \' \' ");
            poVar15 = (ostream *)std::ostream::operator<<(this_45,(int)poVar15);
            poVar15 = std::operator<<(poVar15,"  ");
            poVar15 = (ostream *)std::ostream::operator<<(this_46,(int)poVar15);
            poVar15 = std::operator<<(poVar15," T");
            std::ostream::operator<<(this_47,(_func_ostream_ptr_ostream_ptr *)poVar15);
            std::operator<<(local_31c," \'\' ");
            poVar15 = extraout_ECX_x00205;
            for (local_368 = 0; local_368 < _numPhasePre; local_368 = local_368 + 1) {
              local_364 = 0;
              while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)poVar15)
                    , poVar15 = extraout_ECX_x00206, local_364 < *piVar3) {
                if (0.0 < local_101c[local_368 * 4 + local_364]) {
                  std::
                  vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
                  ::operator[]((uint)extraout_ECX_x00206);
                  psVar16 = (string *)
                            std::vector<std::string,std::allocator<std::string>>::operator[]
                                      (extraout_ECX_x00207);
                  poVar15 = std::operator<<(local_31c," \'");
                  poVar15 = std::operator<<(poVar15,psVar16);
                  poVar15 = std::operator<<(poVar15,"(");
                  poVar15 = (ostream *)
                            std::ostream::operator<<
                                      (this_48,(double)CONCAT44(SUB84(__percentage * 100.0,0),
                                                                poVar15));
                  std::operator<<(poVar15,"%)\' ");
                  poVar15 = extraout_ECX_x00208;
                }
                local_364 = local_364 + 1;
              }
            }
            std::ostream::operator<<(poVar15,(_func_ostream_ptr_ostream_ptr *)local_31c);
            this_49 = extraout_ECX_x00209;
            for (local_364 = 0; local_364 < (int)_maxStep; local_364 = local_364 + 1) {
              puVar9 = (undefined8 *)
                       std::vector<double,std::allocator<double>>::operator[]((uint)this_49);
              param_1 = (char *)*puVar9;
              poVar15 = (ostream *)
                        std::ostream::operator<<(this_50,(double)CONCAT44(param_1,local_31c));
              std::operator<<(poVar15,"  ");
              poVar15 = extraout_ECX_x00210;
              for (local_360 = 0; local_360 < _numPhasePre; local_360 = local_360 + 1) {
                local_368 = 0;
                while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]
                                                 ((uint)poVar15), poVar15 = extraout_ECX_x00211,
                      local_368 < *piVar3) {
                  if (0.0 < local_101c[local_360 * 4 + local_368]) {
                    pdVar4 = (double *)
                             std::vector<double,std::allocator<double>>::operator[]
                                       ((uint)extraout_ECX_x00211);
                    pdVar5 = (double *)
                             std::vector<double,std::allocator<double>>::operator[]
                                       (extraout_ECX_x00212);
                    if (*pdVar4 <= *pdVar5) {
                      std::
                      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                      ::operator[](extraout_ECX_x00213);
                      std::
                      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                      ::operator[](extraout_ECX_x00214);
                      pdVar4 = (double *)
                               std::vector<double,std::allocator<double>>::operator[]
                                         (extraout_ECX_x00215);
                      if (0.0 <= *pdVar4) {
                        pdVar4 = (double *)
                                 std::vector<double,std::allocator<double>>::operator[]
                                           (extraout_ECX_x00216);
                        std::vector<int,std::allocator<int>>::operator[](extraout_ECX_x00218);
                        std::
                        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                        ::operator[](extraout_ECX_x00219);
                        pdVar5 = (double *)
                                 std::vector<double,std::allocator<double>>::operator[]
                                           (extraout_ECX_x00220);
                        if (*pdVar4 < *pdVar5) {
                          std::
                          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                          ::operator[]((uint)pdVar4);
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00221);
                          std::vector<double,std::allocator<double>>::begin(this_51);
                          std::
                          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                          ::operator[](extraout_ECX_x00222);
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00223);
                          std::vector<double,std::allocator<double>>::insert();
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00224);
                          std::vector<double,std::allocator<double>>::begin(this_52);
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00225);
                          std::vector<double,std::allocator<double>>::insert();
                          poVar15 = std::operator<<(local_31c,"  HOLE");
                          std::operator<<(poVar15,"  ");
                          poVar15 = extraout_ECX_x00226;
                        }
                        else {
                          pdVar4 = (double *)
                                   std::vector<double,std::allocator<double>>::operator[]
                                             ((uint)pdVar4);
                          std::
                          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                          ::operator[](extraout_ECX_x00227);
                          pdVar5 = (double *)
                                   std::vector<double,std::allocator<double>>::operator[]
                                             (extraout_ECX_x00228);
                          if (ABS(*pdVar4 - *pdVar5) < 0.01) {
                            std::
                            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                            ::operator[](extraout_ECX_x00229);
                            std::
                            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                            ::operator[](extraout_ECX_x00230);
                            puVar9 = (undefined8 *)
                                     std::vector<double,std::allocator<double>>::operator[]
                                               (extraout_ECX_x00231);
                            param_1 = (char *)*puVar9;
                            poVar15 = (ostream *)
                                      std::ostream::operator<<
                                                (this_53,(double)CONCAT44(param_1,local_31c));
                            std::operator<<(poVar15,"  ");
                            poVar15 = extraout_ECX_x00232;
                          }
                          else {
                            uVar7 = extraout_ECX_x00229;
                            if ((int)_maxStep + -1 != local_364) {
                              pdVar4 = (double *)
                                       std::vector<double,std::allocator<double>>::operator[]
                                                 (extraout_ECX_x00229);
                              std::
                              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                              ::operator[](extraout_ECX_x00233);
                              pdVar5 = (double *)
                                       std::vector<double,std::allocator<double>>::operator[]
                                                 (extraout_ECX_x00234);
                              uVar7 = extraout_ECX_x00235;
                              if (ABS(*pdVar4 - *pdVar5) < 0.01) {
                                std::
                                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                                ::operator[](extraout_ECX_x00235);
                                std::
                                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                ::operator[](extraout_ECX_x00236);
                                pdVar4 = (double *)
                                         std::vector<double,std::allocator<double>>::operator[]
                                                   (extraout_ECX_x00237);
                                uVar7 = extraout_ECX_x00238;
                                if (0.0 < *pdVar4) {
                                  std::
                                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                                  ::operator[](extraout_ECX_x00238);
                                  std::
                                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                  ::operator[](extraout_ECX_x00239);
                                  puVar9 = (undefined8 *)
                                           std::vector<double,std::allocator<double>>::operator[]
                                                     (extraout_ECX_x00240);
                                  param_1 = (char *)*puVar9;
                                  poVar15 = (ostream *)
                                            std::ostream::operator<<
                                                      (this_54,(double)CONCAT44(param_1,local_31c));
                                  std::operator<<(poVar15,"  ");
                                  poVar15 = extraout_ECX_x00241;
                                  goto LAB_00437544;
                                }
                              }
                            }
                            if (local_364 != 0) {
                              pdVar4 = (double *)
                                       std::vector<double,std::allocator<double>>::operator[](uVar7)
                              ;
                              std::
                              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                              ::operator[](extraout_ECX_x00242);
                              pdVar5 = (double *)
                                       std::vector<double,std::allocator<double>>::operator[]
                                                 (extraout_ECX_x00243);
                              if (ABS(*pdVar4 - *pdVar5) < 0.01) {
                                std::
                                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                                ::operator[](extraout_ECX_x00244);
                                std::
                                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                ::operator[](extraout_ECX_x00245);
                                pdVar4 = (double *)
                                         std::vector<double,std::allocator<double>>::operator[]
                                                   (extraout_ECX_x00246);
                                if (0.0 < *pdVar4) {
                                  std::
                                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                                  ::operator[](extraout_ECX_x00247);
                                  std::
                                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                  ::operator[](extraout_ECX_x00248);
                                  puVar9 = (undefined8 *)
                                           std::vector<double,std::allocator<double>>::operator[]
                                                     (extraout_ECX_x00249);
                                  param_1 = (char *)*puVar9;
                                  poVar15 = (ostream *)
                                            std::ostream::operator<<
                                                      (this_55,(double)CONCAT44(param_1,local_31c));
                                  std::operator<<(poVar15,"  ");
                                  poVar15 = extraout_ECX_x00250;
                                  goto LAB_00437544;
                                }
                              }
                            }
                            poVar15 = std::operator<<(local_31c,"  HOLE");
                            std::operator<<(poVar15,"  ");
                            poVar15 = extraout_ECX_x00251;
                          }
                        }
                        goto LAB_00437544;
                      }
                    }
                    poVar15 = std::operator<<(local_31c,"  HOLE");
                    std::operator<<(poVar15,"  ");
                    poVar15 = extraout_ECX_x00217;
                  }
LAB_00437544:
                  local_368 = local_368 + 1;
                }
              }
              std::ostream::operator<<(poVar15,(_func_ostream_ptr_ostream_ptr *)local_31c);
              this_49 = extraout_ECX_x00252;
            }
            std::ofstream::close(this_49);
            std::vector<double,std::allocator<double>>::~vector(this_56);
            pvVar8 = extraout_ECX_x00253;
          }
          std::vector<double,std::allocator<double>>::~vector(pvVar8);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::~vector(this_57);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::~vector(this_58);
          std::string::~string(this_59);
          std::ofstream::~ofstream(this_60);
          __Unwind_SjLj_Unregister();
          return 0;
        }
        local_364 = 0;
        while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pvVar8),
              local_364 < *piVar3) {
          local_101c[local_368 * 4 + local_364] = -1.0;
          local_360 = 1;
          pvVar8 = extraout_ECX_x00108;
          while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pvVar8),
                local_360 < *piVar3) {
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[]((uint)this_08);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00109);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00110);
            pvVar8 = extraout_ECX_x00111;
            if (0.0 < *pdVar4) {
              pvVar19 = extraout_ECX_x00111;
              if (0.0 <= local_101c[local_368 * 4 + local_364]) {
                pvVar8 = (vector<double,std::allocator<double>> *)(local_364 + local_368 * 4);
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[]((uint)extraout_ECX_x00111);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_x00112);
                pdVar4 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00113)
                ;
                pvVar19 = pvVar8;
                if (local_101c[(int)pvVar8] <= *pdVar4) goto LAB_00435786;
              }
              pvVar8 = (vector<double,std::allocator<double>> *)(local_364 + local_368 * 4);
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[]((uint)pvVar19);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00114);
              pdVar4 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00115);
              local_101c[(int)pvVar8] = *pdVar4;
            }
LAB_00435786:
            local_360 = local_360 + 1;
          }
          pvVar8 = this_08;
          if (0.0 < local_101c[local_368 * 4 + local_364]) {
            std::vector<double,std::allocator<double>>::push_back(this_08,local_35c);
            pvVar8 = extraout_ECX_x00116;
          }
          local_364 = local_364 + 1;
        }
        local_368 = local_368 + 1;
        pvVar8 = extraout_ECX_x00108;
      } while( true );
    }
    pvVar6 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              *)std::vector<int,std::allocator<int>>::operator[]((uint)pvVar8);
    uVar7 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_20);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar6,uVar7);
    pvVar6 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_21);
    uVar7 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_22);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar6,uVar7);
    pvVar6 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_23);
    uVar7 = std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_24);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar6,uVar7);
    local_364 = 0;
    uVar7 = extraout_ECX_25;
    while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar7),
          local_364 < *piVar3) {
      pvVar8 = (vector<double,std::allocator<double>> *)
               std::vector<int,std::allocator<int>>::operator[]((uint)extraout_ECX_26);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_27);
      uVar7 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_28);
      std::vector<double,std::allocator<double>>::resize(pvVar8,uVar7);
      pvVar8 = (vector<double,std::allocator<double>> *)
               std::vector<int,std::allocator<int>>::operator[](extraout_ECX_29);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_30);
      uVar7 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_31);
      std::vector<double,std::allocator<double>>::resize(pvVar8,uVar7);
      pvVar8 = (vector<double,std::allocator<double>> *)
               std::vector<int,std::allocator<int>>::operator[](extraout_ECX_32);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_33);
      uVar7 = std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_34);
      std::vector<double,std::allocator<double>>::resize(pvVar8,uVar7);
      local_360 = 0;
      pdVar4 = extraout_ECX_35;
      while (piVar3 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pdVar4),
            local_360 < *piVar3) {
        local_36d = false;
        dVar1 = __percentage / *(double *)(local_368 * 8 + _matrixMF);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_36);
        pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_37);
        local_394 = dVar1 / *pdVar4;
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_38);
        pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_39);
        pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_40);
        uVar7 = extraout_ECX_41;
        if (ABS(*pdVar4 - *pdVar5) < 1.0) {
LAB_00434d64:
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](uVar7);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_44);
          puVar9 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_45);
          *puVar9 = 0xbff0000000000000;
          pdVar4 = extraout_ECX_46;
        }
        else {
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_41);
          pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_42)
          ;
          uVar7 = extraout_ECX_43;
          if (*pdVar4 == 0.0) goto LAB_00434d64;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_43);
          puVar9 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_47);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_48);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_49);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_50);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_51);
          puVar11 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_52);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_53);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_54);
          puVar12 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_55);
          param_1 = (char *)*puVar10;
          fVar20 = (float10)GetNG(local_36d,
                                  (double)CONCAT44((int)*puVar11,(int)((ulonglong)*puVar12 >> 0x20))
                                  ,(double)CONCAT44(param_1,(int)((ulonglong)*puVar11 >> 0x20)),
                                  (double)CONCAT44((int)*puVar9,(int)((ulonglong)*puVar10 >> 0x20)),
                                  (double)CONCAT44(in_stack_00000014,
                                                   (int)((ulonglong)*puVar9 >> 0x20)));
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_56);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_57);
          pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_58)
          ;
          *pdVar4 = (double)fVar20;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_59);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_60);
          pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_61)
          ;
          if ((*pdVar4 <= 1e-60) || (1.0 <= local_394)) {
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_62);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_63);
            puVar9 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_64);
            *puVar9 = 0xbff0000000000000;
            pdVar4 = extraout_ECX_65;
          }
          else {
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_62);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_66);
            revN(*pdVar4);
            fVar20 = (float10)log();
            uStack_1210 = (uint)((ulonglong)(double)fVar20 >> 0x20);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](uStack_1210 ^ 0x80000000);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_67);
            std::vector<double,std::allocator<double>>::operator[](extraout_ECX_68);
            fVar20 = (float10)pow();
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_69);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_70);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_71);
            *pdVar4 = (double)fVar20;
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_72);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_73);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_74);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_75);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_76);
            pdVar5 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_77);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_78);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_79);
            pdVar13 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_80);
            *pdVar4 = *pdVar5 * *pdVar13;
          }
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)pdVar4);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_81);
          pdVar4 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_82)
          ;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_83);
          pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_84)
          ;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_85);
          pdVar13 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_86);
          if (*pdVar5 * *pdVar13 <= *pdVar4) {
            local_36d = true;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)pdVar4);
            puVar9 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_87);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_88);
            puVar10 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_89);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_90);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_91);
            puVar11 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_92);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_93);
            puVar12 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_94);
            param_1 = (char *)*puVar10;
            fVar20 = (float10)GetNG(local_36d,
                                    (double)CONCAT44((int)*puVar11,
                                                     (int)((ulonglong)*puVar12 >> 0x20)),
                                    (double)CONCAT44(param_1,(int)((ulonglong)*puVar11 >> 0x20)),
                                    (double)CONCAT44((int)*puVar9,(int)((ulonglong)*puVar10 >> 0x20)
                                                    ),
                                    (double)CONCAT44(in_stack_00000014,
                                                     (int)((ulonglong)*puVar9 >> 0x20)));
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_95);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_96);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_97);
            *pdVar4 = (double)fVar20;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_98);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_99);
            revN(*pdVar4 - 1.0);
            log();
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00100);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00101);
            std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00102);
            fVar20 = (float10)pow();
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00103);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00104);
            pdVar4 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00105);
            *pdVar4 = (double)fVar20;
            pdVar4 = extraout_ECX_x00106;
          }
        }
        local_360 = local_360 + 1;
      }
      local_364 = local_364 + 1;
      uVar7 = extraout_ECX_36;
    }
    local_368 = local_368 + 1;
    pvVar8 = extraout_ECX_26;
  } while( true );
}

