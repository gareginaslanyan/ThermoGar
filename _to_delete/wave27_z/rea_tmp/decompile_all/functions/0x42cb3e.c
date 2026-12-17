// rea decompile_all
// name: reAust
// address: 0x42cb3e
// body: available
// range: 0x42cb3e-0x42cc06 inclusive
// range: 0x42cc45-0x42cc84 inclusive
// range: 0x42ccb0-0x42ccef inclusive
// range: 0x42cd1b-0x42ce5f inclusive
// range: 0x42ce92-0x42ceab inclusive
// range: 0x42ced7-0x42cf68 inclusive
// range: 0x42cf9b-0x42cfb4 inclusive
// range: 0x42cfe0-0x42d045 inclusive
// range: 0x42d078-0x42d091 inclusive
// range: 0x42d0bd-0x42d122 inclusive
// range: 0x42d155-0x42d16e inclusive
// range: 0x42d19a-0x42d1ff inclusive
// range: 0x42d232-0x42d24b inclusive
// range: 0x42d277-0x42d2dc inclusive
// range: 0x42d30f-0x42d328 inclusive
// range: 0x42d354-0x42d3b9 inclusive
// range: 0x42d3ec-0x42d405 inclusive
// range: 0x42d431-0x42d496 inclusive
// range: 0x42d4c9-0x42d4e2 inclusive
// range: 0x42d50e-0x42d573 inclusive
// range: 0x42d5a6-0x42d5bf inclusive
// range: 0x42d5eb-0x42d662 inclusive
// range: 0x42d695-0x42d6ae inclusive
// range: 0x42d6da-0x42d73f inclusive
// range: 0x42d772-0x42d78b inclusive
// range: 0x42d7b7-0x42d81c inclusive
// range: 0x42d84f-0x42d868 inclusive
// range: 0x42d894-0x42d8f9 inclusive
// range: 0x42d92c-0x42d945 inclusive
// range: 0x42d971-0x42d9d6 inclusive
// range: 0x42da09-0x42da22 inclusive
// range: 0x42da4e-0x42dab3 inclusive
// range: 0x42dae6-0x42daff inclusive
// range: 0x42db2b-0x42db90 inclusive
// range: 0x42dbc3-0x42dbdc inclusive
// range: 0x42dc08-0x42dc6d inclusive
// range: 0x42dca0-0x42dcb9 inclusive
// range: 0x42dce5-0x42dd3a inclusive
// range: 0x42dd66-0x42dda5 inclusive
// range: 0x42ddd1-0x42e463 inclusive
// range: 0x42e496-0x42e4af inclusive
// range: 0x42e4e5-0x42e9d6 inclusive
// range: 0x42ea09-0x42ea22 inclusive
// range: 0x42ea58-0x42eb03 inclusive
// range: 0x42eb36-0x42eb4f inclusive
// range: 0x42eb85-0x42fba5 inclusive
// range: 0x42fbdb-0x42fdfb inclusive
// range: 0x42fe27-0x42fe66 inclusive
// range: 0x42fe92-0x430115 inclusive
// range: 0x430148-0x430161 inclusive
// range: 0x430197-0x430543 inclusive
// range: 0x430576-0x43058f inclusive
// range: 0x4305c5-0x430670 inclusive
// range: 0x4306a3-0x4306bc inclusive
// range: 0x4306f2-0x431fa0 inclusive
// range: 0x43246d-0x43248b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x42f951 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x430fc2 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* reAust(char*) */

undefined4 reAust(char *param_1)

{
  double dVar1;
  char cVar2;
  double *pdVar3;
  uint uVar4;
  undefined8 *puVar5;
  double *pdVar6;
  ostream *poVar7;
  _func_ostream_ptr_ostream_ptr *p_Var8;
  double *pdVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  ostream *poVar12;
  string *psVar13;
  undefined8 *puVar14;
  vector<double,std::allocator<double>> *this;
  allocator<double> *this_00;
  vector<double,std::allocator<double>> *this_01;
  allocator<double> *this_02;
  vector<double,std::allocator<double>> *this_03;
  allocator<double> *this_04;
  vector<double,std::allocator<double>> *this_05;
  vector<double,std::allocator<double>> *this_06;
  vector<double,std::allocator<double>> *this_07;
  string *this_08;
  string *this_09;
  allocator<char> *this_10;
  string *this_11;
  string *this_12;
  allocator<char> *this_13;
  string *this_14;
  string *this_15;
  allocator<char> *this_16;
  string *this_17;
  string *this_18;
  allocator<char> *this_19;
  string *this_20;
  string *this_21;
  allocator<char> *this_22;
  string *this_23;
  string *this_24;
  allocator<char> *this_25;
  string *this_26;
  string *this_27;
  allocator<char> *this_28;
  string *this_29;
  string *this_30;
  allocator<char> *this_31;
  string *this_32;
  string *this_33;
  allocator<char> *this_34;
  string *this_35;
  string *this_36;
  allocator<char> *this_37;
  string *this_38;
  string *this_39;
  allocator<char> *this_40;
  string *this_41;
  string *this_42;
  allocator<char> *this_43;
  string *this_44;
  string *this_45;
  allocator<char> *this_46;
  string *this_47;
  string *this_48;
  allocator<char> *this_49;
  string *this_50;
  string *this_51;
  allocator<char> *this_52;
  string *this_53;
  string *this_54;
  allocator<char> *this_55;
  string *this_56;
  string *this_57;
  allocator<char> *this_58;
  vector<double,std::allocator<double>> *this_59;
  allocator<double> *this_60;
  vector<double,std::allocator<double>> *this_61;
  allocator<double> *this_62;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_63;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_64;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_65;
  uint extraout_ECX;
  vector<double,std::allocator<double>> *this_66;
  vector<double,std::allocator<double>> *this_67;
  vector<double,std::allocator<double>> *this_68;
  vector<double,std::allocator<double>> *this_69;
  vector<double,std::allocator<double>> *this_70;
  vector<double,std::allocator<double>> *this_71;
  vector<double,std::allocator<double>> *this_72;
  uint extraout_ECX_00;
  vector<double,std::allocator<double>> *this_73;
  uint extraout_ECX_01;
  vector<double,std::allocator<double>> *this_74;
  uint extraout_ECX_02;
  vector<double,std::allocator<double>> *this_75;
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
  vector<double,std::allocator<double>> *this_76;
  vector<double,std::allocator<double>> *this_77;
  uint extraout_ECX_23;
  uint extraout_ECX_24;
  uint extraout_ECX_25;
  uint extraout_ECX_26;
  uint extraout_ECX_27;
  uint extraout_ECX_28;
  uint extraout_ECX_29;
  ostream *this_78;
  ostream *this_79;
  uint extraout_ECX_30;
  uint extraout_ECX_31;
  uint extraout_ECX_32;
  uint extraout_ECX_33;
  uint extraout_ECX_34;
  ostream *this_80;
  ostream *this_81;
  uint extraout_ECX_35;
  uint extraout_ECX_36;
  uint extraout_ECX_37;
  uint extraout_ECX_38;
  uint extraout_ECX_39;
  vector<double,std::allocator<double>> *this_82;
  vector<double,std::allocator<double>> *this_83;
  uint extraout_ECX_40;
  vector<double,std::allocator<double>> *this_84;
  vector<double,std::allocator<double>> *this_85;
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
  ostream *this_86;
  ostream *this_87;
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
  ostream *this_88;
  uint extraout_ECX_x00100;
  ostream *this_89;
  uint extraout_ECX_x00101;
  ostream *this_90;
  uint extraout_ECX_x00102;
  ostream *this_91;
  uint extraout_ECX_x00103;
  ofstream *this_92;
  ostream *this_93;
  ostream *this_94;
  ostream *this_95;
  ofstream *extraout_ECX_x00104;
  uint extraout_ECX_x00105;
  uint extraout_ECX_x00106;
  uint extraout_ECX_x00107;
  ostream *this_96;
  ostream *this_97;
  ostream *this_98;
  ostream *this_99;
  ofstream *extraout_ECX_x00108;
  ofstream *this_x00100;
  vector<double,std::allocator<double>> *this_x00101;
  vector<double,std::allocator<double>> *this_x00102;
  vector<double,std::allocator<double>> *this_x00103;
  vector<double,std::allocator<double>> *this_x00104;
  vector<double,std::allocator<double>> *this_x00105;
  vector<double,std::allocator<double>> *this_x00106;
  vector<double,std::allocator<double>> *this_x00107;
  vector<double,std::allocator<double>> *this_x00108;
  vector<double,std::allocator<double>> *this_x00109;
  uint extraout_ECX_x00109;
  uint extraout_ECX_x00110;
  uint extraout_ECX_x00111;
  uint extraout_ECX_x00112;
  uint extraout_ECX_x00113;
  uint extraout_ECX_x00114;
  uint extraout_ECX_x00115;
  uint extraout_ECX_x00116;
  vector<double,std::allocator<double>> *this_x00110;
  allocator<double> *this_x00111;
  vector<double,std::allocator<double>> *this_x00112;
  allocator<double> *this_x00113;
  vector<double,std::allocator<double>> *this_x00114;
  vector<double,std::allocator<double>> *this_x00115;
  uint extraout_ECX_x00117;
  uint extraout_ECX_x00118;
  uint extraout_ECX_x00119;
  uint extraout_ECX_x00120;
  uint extraout_ECX_x00121;
  uint extraout_ECX_x00122;
  uint extraout_ECX_x00123;
  uint extraout_ECX_x00124;
  uint extraout_ECX_x00125;
  vector<double,std::allocator<double>> *this_x00116;
  vector<double,std::allocator<double>> *this_x00117;
  uint extraout_ECX_x00126;
  uint extraout_ECX_x00127;
  uint extraout_ECX_x00128;
  uint extraout_ECX_x00129;
  uint extraout_ECX_x00130;
  uint extraout_ECX_x00131;
  ostream *this_x00118;
  ostream *this_x00119;
  uint extraout_ECX_x00132;
  uint extraout_ECX_x00133;
  uint extraout_ECX_x00134;
  vector<double,std::allocator<double>> *this_x00120;
  vector<double,std::allocator<double>> *this_x00121;
  uint extraout_ECX_x00135;
  vector<double,std::allocator<double>> *this_x00122;
  vector<double,std::allocator<double>> *this_x00123;
  uint extraout_ECX_x00136;
  uint extraout_ECX_x00137;
  uint extraout_ECX_x00138;
  uint extraout_ECX_x00139;
  uint extraout_ECX_x00140;
  uint extraout_ECX_x00141;
  uint extraout_ECX_x00142;
  uint extraout_ECX_x00143;
  uint extraout_ECX_x00144;
  uint extraout_ECX_x00145;
  uint extraout_ECX_x00146;
  uint extraout_ECX_x00147;
  uint extraout_ECX_x00148;
  ostream *this_x00124;
  ostream *this_x00125;
  uint extraout_ECX_x00149;
  uint extraout_ECX_x00150;
  uint extraout_ECX_x00151;
  uint extraout_ECX_x00152;
  uint extraout_ECX_x00153;
  uint extraout_ECX_x00154;
  uint extraout_ECX_x00155;
  uint extraout_ECX_x00156;
  uint extraout_ECX_x00157;
  uint extraout_ECX_x00158;
  uint extraout_ECX_x00159;
  uint extraout_ECX_x00160;
  uint extraout_ECX_x00161;
  uint extraout_ECX_x00162;
  uint extraout_ECX_x00163;
  ostream *this_x00126;
  uint extraout_ECX_x00164;
  uint extraout_ECX_x00165;
  uint extraout_ECX_x00166;
  uint extraout_ECX_x00167;
  uint extraout_ECX_x00168;
  uint extraout_ECX_x00169;
  uint extraout_ECX_x00170;
  uint extraout_ECX_x00171;
  uint extraout_ECX_x00172;
  ofstream *this_x00127;
  ostream *this_x00128;
  ostream *this_x00129;
  ostream *extraout_ECX_x00173;
  uint extraout_ECX_x00174;
  ostream *extraout_ECX_x00175;
  uint extraout_ECX_x00176;
  ostream *this_x00130;
  ostream *extraout_ECX_x00177;
  ostream *extraout_ECX_x00178;
  ostream *this_x00131;
  ostream *this_x00132;
  ostream *this_x00133;
  ostream *this_x00134;
  ostream *this_x00135;
  ostream *this_x00136;
  ostream *this_x00137;
  ostream *this_x00138;
  ostream *this_x00139;
  ofstream *extraout_ECX_x00179;
  uint extraout_ECX_x00180;
  uint extraout_ECX_x00181;
  uint extraout_ECX_x00182;
  uint extraout_ECX_x00183;
  uint extraout_ECX_x00184;
  uint extraout_ECX_x00185;
  uint extraout_ECX_x00186;
  uint extraout_ECX_x00187;
  uint extraout_ECX_x00188;
  uint extraout_ECX_x00189;
  uint extraout_ECX_x00190;
  uint extraout_ECX_x00191;
  ostream *this_x00140;
  ostream *this_x00141;
  ostream *this_x00142;
  ostream *this_x00143;
  ostream *this_x00144;
  ostream *this_x00145;
  ostream *this_x00146;
  ostream *this_x00147;
  ostream *this_x00148;
  uint extraout_ECX_x00192;
  uint extraout_ECX_x00193;
  uint extraout_ECX_x00194;
  uint extraout_ECX_x00195;
  uint extraout_ECX_x00196;
  ostream *this_x00149;
  ostream *this_x00150;
  ostream *this_x00151;
  ostream *this_x00152;
  ostream *this_x00153;
  ostream *this_x00154;
  ostream *this_x00155;
  ofstream *extraout_ECX_x00197;
  ofstream *poVar15;
  uint extraout_ECX_x00198;
  uint extraout_ECX_x00199;
  uint extraout_ECX_x00200;
  uint extraout_ECX_x00201;
  uint extraout_ECX_x00202;
  uint extraout_ECX_x00203;
  uint extraout_ECX_x00204;
  uint extraout_ECX_x00205;
  uint extraout_ECX_x00206;
  uint extraout_ECX_x00207;
  uint extraout_ECX_x00208;
  uint extraout_ECX_x00209;
  uint extraout_ECX_x00210;
  ostream *this_x00156;
  ostream *this_x00157;
  ostream *this_x00158;
  ostream *this_x00159;
  ostream *this_x00160;
  ostream *this_x00161;
  ostream *this_x00162;
  ostream *this_x00163;
  ostream *this_x00164;
  uint extraout_ECX_x00211;
  uint extraout_ECX_x00212;
  uint extraout_ECX_x00213;
  uint extraout_ECX_x00214;
  uint extraout_ECX_x00215;
  ostream *this_x00165;
  ostream *this_x00166;
  ostream *this_x00167;
  ostream *this_x00168;
  ostream *this_x00169;
  ostream *this_x00170;
  ostream *this_x00171;
  ofstream *extraout_ECX_x00216;
  ofstream *this_x00172;
  vector<double,std::allocator<double>> *this_x00173;
  vector<double,std::allocator<double>> *this_x00174;
  vector<double,std::allocator<double>> *this_x00175;
  vector<double,std::allocator<double>> *this_x00176;
  vector<double,std::allocator<double>> *this_x00177;
  vector<double,std::allocator<double>> *this_x00178;
  vector<double,std::allocator<double>> *this_x00179;
  float10 fVar16;
  double local_6ac;
  double local_6a4;
  ostream local_69c [264];
  undefined8 local_594;
  undefined8 local_58c;
  undefined8 local_584;
  undefined8 local_57c;
  undefined8 local_574;
  undefined8 local_56c;
  undefined8 local_564;
  ostream local_55c [16];
  vector local_54c [766];
  char local_24e;
  undefined1 local_24d;
  allocator local_24c [28];
  int local_230;
  undefined8 local_22c;
  undefined8 local_224;
  undefined8 local_21c;
  undefined8 local_214;
  undefined8 local_20c;
  undefined8 local_204;
  int local_1f8;
  double local_1f4;
  double local_1ec;
  double local_1e4;
  double local_1dc;
  double local_1d4;
  double local_1cc;
  double local_1c4;
  double local_1bc;
  double local_1b4;
  double local_1ac;
  double local_1a4;
  double local_19c;
  double local_194;
  double local_18c;
  double local_184;
  double local_17c;
  double local_174;
  double local_16c;
  char local_160;
  char local_15f;
  char local_15e;
  char local_15d;
  allocator local_15c [28];
  undefined4 local_140;
  double local_13c;
  double local_134;
  allocator local_12c [16];
  double local_11c;
  double local_114;
  double local_10c;
  double local_104;
  double local_fc;
  double local_f4;
  double local_ec;
  double local_e4;
  char local_d7;
  char local_d6;
  char local_d5;
  undefined8 local_d4;
  undefined8 local_cc;
  undefined8 local_c4;
  allocator local_bc [16];
  allocator local_ac [16];
  allocator local_9c [16];
  allocator local_8c [16];
  double local_7c;
  double local_74;
  double local_6c;
  double local_64;
  double local_5c;
  undefined4 local_50;
  double local_4c;
  double local_44;
  int local_3c;
  int local_38;
  double local_34;
  undefined8 local_2c;
  double local_24;
  
  __Unwind_SjLj_Register();
  local_24 = 1.5e-05;
  local_2c = 0x41009a0000000000;
  local_38 = 1;
  local_44 = 0.0;
  local_4c = 0.0;
  local_50 = 0;
  local_5c = 0.01;
  local_64 = 0.0;
  local_6c = 3e-07;
  local_74 = 6e-08;
  local_7c = 0.95;
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this,local_8c);
  std::allocator<double>::~allocator(this_00);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_01,local_9c);
  std::allocator<double>::~allocator(this_02);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_03,local_ac);
  std::allocator<double>::~allocator(this_04);
  local_c4 = 0;
  std::vector<double,std::allocator<double>>::resize(this_05,(uint)local_8c,_NosHeatingRates);
  local_cc = 0;
  std::vector<double,std::allocator<double>>::resize(this_06,(uint)local_9c,_NosHeatingRates);
  local_d4 = 0;
  std::vector<double,std::allocator<double>>::resize(this_07,(uint)local_ac,_NosHeatingRates);
  local_e4 = -1.0;
  local_ec = -1.0;
  local_f4 = -1.0;
  local_fc = -1.0;
  local_104 = -1.0;
  local_10c = -1.0;
  local_114 = -1.0;
  local_11c = -1.0;
  std::allocator<char>::allocator();
  std::string::string(this_08,(char *)local_bc,(allocator *)0x4c1270);
  readConfigFile();
  std::string::~string(this_09);
  std::allocator<char>::~allocator(this_10);
  if (_bNoCm == '\0') {
    local_134 = 0.1;
  }
  else {
    local_134 = 0.0;
  }
  if (_InitMicroType == 0) {
    std::allocator<char>::allocator();
    std::string::string(this_11,(char *)local_12c,(allocator *)"Reaustenitisation,N-PTOA-p");
    fVar16 = (float10)extractValue();
    local_e4 = (double)fVar16;
    std::string::~string(this_12);
    std::allocator<char>::~allocator(this_13);
    std::allocator<char>::allocator();
    std::string::string(this_14,(char *)local_12c,(allocator *)"Reaustenitisation,N-PTOA-Nv");
    fVar16 = (float10)extractValue();
    local_ec = (double)fVar16;
    std::string::~string(this_15);
    std::allocator<char>::~allocator(this_16);
    std::allocator<char>::allocator();
    std::string::string(this_17,(char *)local_12c,(allocator *)"Reaustenitisation,N-PTOA-k");
    fVar16 = (float10)extractValue();
    local_f4 = (double)fVar16;
    std::string::~string(this_18);
    std::allocator<char>::~allocator(this_19);
    std::allocator<char>::allocator();
    std::string::string(this_20,(char *)local_12c,(allocator *)"Reaustenitisation,N-PTOA-L0");
    fVar16 = (float10)extractValue();
    local_fc = (double)fVar16;
    std::string::~string(this_21);
    std::allocator<char>::~allocator(this_22);
    std::allocator<char>::allocator();
    std::string::string(this_23,(char *)local_12c,(allocator *)"Reaustenitisation,N-FATOA-p");
    fVar16 = (float10)extractValue();
    local_104 = (double)fVar16;
    std::string::~string(this_24);
    std::allocator<char>::~allocator(this_25);
    std::allocator<char>::allocator();
    std::string::string(this_26,(char *)local_12c,(allocator *)"Reaustenitisation,N-FATOA-Nv");
    fVar16 = (float10)extractValue();
    local_10c = (double)fVar16;
    std::string::~string(this_27);
    std::allocator<char>::~allocator(this_28);
    std::allocator<char>::allocator();
    std::string::string(this_29,(char *)local_12c,(allocator *)"Reaustenitisation,N-FATOA-k");
    fVar16 = (float10)extractValue();
    local_114 = (double)fVar16;
    std::string::~string(this_30);
    std::allocator<char>::~allocator(this_31);
    std::allocator<char>::allocator();
    std::string::string(this_32,(char *)local_12c,(allocator *)"Reaustenitisation,N-FATOA-L0");
    fVar16 = (float10)extractValue();
    local_11c = (double)fVar16;
    std::string::~string(this_33);
    std::allocator<char>::~allocator(this_34);
  }
  else if (_InitMicroType == 1) {
    std::allocator<char>::allocator();
    std::string::string(this_35,(char *)local_12c,(allocator *)"Reaustenitisation,Q-PTOA-p");
    fVar16 = (float10)extractValue();
    local_e4 = (double)fVar16;
    std::string::~string(this_36);
    std::allocator<char>::~allocator(this_37);
    std::allocator<char>::allocator();
    std::string::string(this_38,(char *)local_12c,(allocator *)"Reaustenitisation,Q-PTOA-Nv");
    fVar16 = (float10)extractValue();
    local_ec = (double)fVar16;
    std::string::~string(this_39);
    std::allocator<char>::~allocator(this_40);
    std::allocator<char>::allocator();
    std::string::string(this_41,(char *)local_12c,(allocator *)"Reaustenitisation,Q-PTOA-k");
    fVar16 = (float10)extractValue();
    local_f4 = (double)fVar16;
    std::string::~string(this_42);
    std::allocator<char>::~allocator(this_43);
    std::allocator<char>::allocator();
    std::string::string(this_44,(char *)local_12c,(allocator *)"Reaustenitisation,Q-PTOA-L0");
    fVar16 = (float10)extractValue();
    local_fc = (double)fVar16;
    std::string::~string(this_45);
    std::allocator<char>::~allocator(this_46);
    std::allocator<char>::allocator();
    std::string::string(this_47,(char *)local_12c,(allocator *)"Reaustenitisation,Q-FATOA-p");
    fVar16 = (float10)extractValue();
    local_104 = (double)fVar16;
    std::string::~string(this_48);
    std::allocator<char>::~allocator(this_49);
    std::allocator<char>::allocator();
    std::string::string(this_50,(char *)local_12c,(allocator *)"Reaustenitisation,Q-FATOA-Nv");
    fVar16 = (float10)extractValue();
    local_10c = (double)fVar16;
    std::string::~string(this_51);
    std::allocator<char>::~allocator(this_52);
    std::allocator<char>::allocator();
    std::string::string(this_53,(char *)local_12c,(allocator *)"Reaustenitisation,Q-FATOA-k");
    fVar16 = (float10)extractValue();
    local_114 = (double)fVar16;
    std::string::~string(this_54);
    std::allocator<char>::~allocator(this_55);
    std::allocator<char>::allocator();
    std::string::string(this_56,(char *)local_12c,(allocator *)"Reaustenitisation,Q-FATOA-L0");
    fVar16 = (float10)extractValue();
    local_11c = (double)fVar16;
    std::string::~string(this_57);
    std::allocator<char>::~allocator(this_58);
  }
  local_13c = 0.999;
  local_140 = 1;
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_59,local_12c);
  std::allocator<double>::~allocator(this_60);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_61,local_bc);
  std::allocator<double>::~allocator(this_62);
  local_16c = __TPs;
  local_1f4 = 1.0;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_63,0x4c727c);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_64,0x4c7288);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_65,0x4c7294);
  uVar4 = extraout_ECX;
  for (local_1f8 = 0; local_1f8 < (int)_NosHeatingRates; local_1f8 = local_1f8 + 1) {
    pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
    __dHeatRate = *pdVar3;
    _nNumCHT = (double *)(int)ROUND((float10)1 + (float10)(int)ROUND((__dTst - 298.15) / local_1f4))
    ;
    local_204 = 0;
    std::vector<double,std::allocator<double>>::resize(this_66,0x4c7204,_nNumCHT);
    std::vector<double,std::allocator<double>>::resize(this_67,0x4c7210,_nNumCHT);
    std::vector<double,std::allocator<double>>::resize(this_68,0x4c721c,_nNumCHT);
    local_20c = 0;
    std::vector<double,std::allocator<double>>::resize(this_69,0x4c7228,_nNumCHT);
    local_214 = 0;
    std::vector<double,std::allocator<double>>::resize(this_70,0x4c7234,_nNumCHT);
    local_21c = 0;
    std::vector<double,std::allocator<double>>::resize(this_71,(uint)local_12c,_nNumCHT);
    local_224 = 0;
    std::vector<double,std::allocator<double>>::resize(this_72,(uint)local_bc,_nNumCHT);
    uVar4 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_00);
    local_22c = 0;
    std::vector<double,std::allocator<double>>::resize(this_73,uVar4,_nNumCHT);
    uVar4 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_01);
    std::vector<double,std::allocator<double>>::resize(this_74,uVar4,_nNumCHT);
    uVar4 = std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_02);
    std::vector<double,std::allocator<double>>::resize(this_75,uVar4,_nNumCHT);
    local_15d = '\x01';
    local_15e = '\x01';
    local_15f = '\0';
    local_160 = '\0';
    local_1a4 = 0.0;
    local_1ac = 0.0;
    local_1cc = 0.0;
    local_1d4 = 0.0;
    local_1dc = 0.0;
    local_1e4 = 0.0;
    local_1b4 = 0.0;
    local_1ec = 0.0;
    local_d5 = '\0';
    local_d6 = '\0';
    local_d7 = '\0';
    local_4c = 0.0;
    uVar4 = extraout_ECX_03;
    for (local_230 = 0; local_230 < (int)_nNumCHT; local_230 = local_230 + 1) {
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar4);
      *puVar5 = 0;
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_04);
      *pdVar3 = __dPeaFraTPs;
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_05);
      *pdVar3 = __dFerFraTPs;
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_06)
      ;
      *puVar5 = 0;
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_07)
      ;
      *puVar5 = 0;
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_08);
      *pdVar3 = (double)local_230 * local_1f4 + 298.15;
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_09);
      pdVar6 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_10);
      *pdVar3 = (*pdVar6 - 298.15) / __dHeatRate;
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11);
      fVar16 = (float10)exp();
      local_34 = (double)(fVar16 * (float10)local_24);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_12);
      if (*pdVar3 <= __TPs) {
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
        *pdVar3 = __dIniAusFra;
        puVar5 = (undefined8 *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX_14);
        *puVar5 = 0;
        puVar5 = (undefined8 *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX_15);
        *puVar5 = 0;
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_16);
        *pdVar3 = __dPeaFraTPs;
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_17);
        *pdVar3 = __dFerFraTPs;
        uVar4 = extraout_ECX_18;
      }
      else {
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
        if (__TMs <= *pdVar3) {
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_19);
          *puVar5 = 0x3ff0000000000000;
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_20);
          *puVar5 = 0;
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_21);
          *puVar5 = 0;
          local_15f = '\x01';
          local_160 = '\x01';
          uVar4 = extraout_ECX_22;
        }
        else {
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_19);
          std::vector<double,std::allocator<double>>::vector(local_15c);
          std::vector<double,std::allocator<double>>::vector(local_24c);
          fVar16 = (float10)dLinInter();
          local_17c = (double)fVar16;
          std::vector<double,std::allocator<double>>::~vector(this_76);
          std::vector<double,std::allocator<double>>::~vector(this_77);
          pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_23)
          ;
          fVar16 = (float10)dGrowthCalc(local_f4,local_34,local_17c,*pdVar3);
          local_174 = (double)fVar16;
          if (local_174 < 0.0) {
            local_174 = 0.0;
          }
          if (local_15f == '\0') {
            if (local_15d == '\0') {
              fVar16 = (float10)GetNG(local_ec,local_174,local_fc,local_e4);
              local_184 = (double)fVar16;
              if (0.0 < local_184) {
                log();
                fVar16 = (float10)pow();
                local_1bc = (double)fVar16;
              }
              else {
                local_1bc = 0.0;
              }
              fVar16 = (float10)GetX(local_184,local_1bc,local_e4);
              local_1cc = (double)fVar16;
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_31);
              pdVar6 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_32);
              fVar16 = (float10)GetX(local_184,(*pdVar3 - *pdVar6) + local_1bc,local_e4);
              local_1d4 = (double)fVar16;
              local_1a4 = local_1a4 + (local_1d4 - local_1cc);
              uVar4 = extraout_ECX_33;
              if (local_13c <= local_1a4) {
                local_15f = '\x01';
                local_1a4 = 1.0;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_33);
                local_16c = *pdVar3;
                uVar4 = extraout_ECX_34;
                if (_nCalType == 0) {
                  poVar7 = std::operator<<((ostream *)&std::cout,
                                           "Pearlite to Austenite completes at ");
                  p_Var8 = (_func_ostream_ptr_ostream_ptr *)
                           std::ostream::operator<<
                                     (this_80,(double)CONCAT44(SUB84(local_16c,0),poVar7));
                  std::ostream::operator<<(this_81,p_Var8);
                  uVar4 = extraout_ECX_35;
                }
              }
              pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
              *pdVar3 = (1.0 - local_1a4) * __dPeaFraTPs;
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_36);
              *pdVar3 = __dPeaFraTPs * local_1a4;
              uVar4 = extraout_ECX_37;
            }
            else {
              fVar16 = (float10)GetNG(local_ec,local_174,local_fc,local_e4);
              local_184 = (double)fVar16;
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_25);
              pdVar6 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_26);
              fVar16 = (float10)GetX(local_184,*pdVar3 - *pdVar6,local_e4);
              local_1a4 = (double)fVar16;
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_27);
              *pdVar3 = (1.0 - local_1a4) * __dPeaFraTPs;
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_28);
              *pdVar3 = __dPeaFraTPs * local_1a4;
              uVar4 = extraout_ECX_29;
              if (_nCalType == 0) {
                poVar7 = std::operator<<((ostream *)&std::cout,"Pearlite to Austenite starts at at "
                                        );
                p_Var8 = (_func_ostream_ptr_ostream_ptr *)
                         std::ostream::operator<<(this_78,(double)CONCAT44(SUB84(__TPs,0),poVar7));
                std::ostream::operator<<(this_79,p_Var8);
                uVar4 = extraout_ECX_30;
              }
              local_15d = '\0';
            }
          }
          else {
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_24);
            *puVar5 = 0;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_38);
            *pdVar3 = __dPeaFraTPs;
            uVar4 = extraout_ECX_39;
          }
          if ((local_1a4 < local_134) || (_bNoF != '\0')) {
            puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar4);
            puVar10 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_76);
            *puVar5 = *puVar10;
            uVar4 = extraout_ECX_77;
          }
          else {
            std::vector<double,std::allocator<double>>::operator[](uVar4);
            std::vector<double,std::allocator<double>>::vector(local_24c);
            std::vector<double,std::allocator<double>>::vector(local_15c);
            fVar16 = (float10)dLinInter();
            local_194 = (double)fVar16;
            std::vector<double,std::allocator<double>>::~vector(this_82);
            std::vector<double,std::allocator<double>>::~vector(this_83);
            std::vector<double,std::allocator<double>>::operator[](extraout_ECX_40);
            std::vector<double,std::allocator<double>>::vector(local_24c);
            std::vector<double,std::allocator<double>>::vector(local_15c);
            fVar16 = (float10)dLinInter();
            local_1ec = (double)fVar16;
            std::vector<double,std::allocator<double>>::~vector(this_84);
            std::vector<double,std::allocator<double>>::~vector(this_85);
            if (local_160 == '\0') {
              if (local_15e == '\0') {
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_41);
                local_1b4 = (1.0 - *pdVar3) * local_194;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_58);
                if (local_5c <= *pdVar3) {
                  local_1b4 = (1.0 - local_5c) * local_194;
                }
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_59);
                fVar16 = (float10)dGrowthCalc(local_114,local_34,local_1b4,*pdVar3);
                local_18c = (double)fVar16;
                if (local_18c < 0.0) {
                  local_18c = 0.0;
                }
                fVar16 = (float10)GetNG(local_10c,local_18c,local_11c,local_104);
                local_19c = (double)fVar16;
                if (0.0 < local_19c) {
                  log();
                  fVar16 = (float10)pow();
                  local_1c4 = (double)fVar16;
                }
                else {
                  local_1c4 = 0.0;
                }
                fVar16 = (float10)GetX(local_19c,local_1c4,local_104);
                local_1dc = (double)fVar16;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_60);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_61);
                fVar16 = (float10)GetX(local_19c,(*pdVar3 - *pdVar6) + local_1c4,local_104);
                local_1e4 = (double)fVar16;
                local_1ac = local_1ac + (local_1e4 - local_1dc);
                if (local_13c <= local_1ac) {
                  local_1ac = 1.0;
                }
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_62);
                *pdVar3 = __dFerFraTPs * local_1ac;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_63);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_64);
                pdVar9 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_65);
                *pdVar3 = *pdVar6 + *pdVar9 + __dIniAusFra;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
                uVar4 = extraout_ECX_66;
                if (local_1ec < *pdVar3) {
                  pdVar3 = (double *)
                           std::vector<double,std::allocator<double>>::operator[](extraout_ECX_66);
                  *pdVar3 = local_1ec;
                  uVar4 = extraout_ECX_67;
                }
                pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_68);
                dVar1 = *pdVar6;
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_69);
                *pdVar3 = (1.0 - dVar1) - *pdVar6;
                uVar4 = extraout_ECX_70;
              }
              else {
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_41);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_42);
                *pdVar3 = *pdVar6 + __dIniAusFra;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_43);
                local_1b4 = (1.0 - *pdVar3) * local_194;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_44);
                if (local_5c <= *pdVar3) {
                  local_1b4 = (1.0 - local_5c) * local_194;
                }
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_45);
                fVar16 = (float10)dGrowthCalc(local_114,local_34,local_1b4,*pdVar3);
                local_18c = (double)fVar16;
                if (local_18c < 0.0) {
                  local_18c = 0.0;
                }
                fVar16 = (float10)GetNG(local_10c,local_18c,local_11c,local_104);
                local_19c = (double)fVar16;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_46);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_47);
                fVar16 = (float10)GetX(local_19c,*pdVar3 - *pdVar6,local_104);
                local_1ac = (double)fVar16;
                if (local_13c <= local_1ac) {
                  local_1ac = 1.0;
                }
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_48);
                *pdVar3 = __dFerFraTPs * local_1ac;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_49);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_50);
                pdVar9 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_51);
                *pdVar3 = *pdVar6 + *pdVar9 + __dIniAusFra;
                pdVar3 = (double *)
                         std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
                uVar4 = extraout_ECX_52;
                if (local_1ec < *pdVar3) {
                  pdVar3 = (double *)
                           std::vector<double,std::allocator<double>>::operator[](extraout_ECX_52);
                  *pdVar3 = local_1ec;
                  uVar4 = extraout_ECX_53;
                }
                pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_54);
                dVar1 = *pdVar6;
                pdVar6 = (double *)
                         std::vector<double,std::allocator<double>>::operator[](extraout_ECX_55);
                *pdVar3 = (1.0 - dVar1) - *pdVar6;
                uVar4 = extraout_ECX_56;
                if (_nCalType == 0) {
                  poVar7 = std::operator<<((ostream *)&std::cout,
                                           "Ferrite+Austenite to Austenite starts at ");
                  p_Var8 = (_func_ostream_ptr_ostream_ptr *)
                           std::ostream::operator<<
                                     (this_86,(double)CONCAT44(SUB84(local_16c,0),poVar7));
                  std::ostream::operator<<(this_87,p_Var8);
                  uVar4 = extraout_ECX_57;
                }
                local_15e = '\0';
              }
            }
            else {
              puVar5 = (undefined8 *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_41);
              puVar10 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_71);
              *puVar5 = *puVar10;
              puVar5 = (undefined8 *)
                       std::vector<double,std::allocator<double>>::operator[]((uint)puVar5);
              puVar10 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_72);
              *puVar5 = *puVar10;
              puVar5 = (undefined8 *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_73);
              puVar10 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_74);
              *puVar5 = *puVar10;
              uVar4 = extraout_ECX_75;
            }
          }
        }
      }
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](uVar4);
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_78)
      ;
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_79);
      *puVar5 = *puVar10;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[]((uint)puVar5);
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_80)
      ;
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_81);
      *puVar5 = *puVar10;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_82);
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_83)
      ;
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_84);
      *puVar5 = *puVar10;
      uVar4 = extraout_ECX_85;
      if (_nCalType == 1) {
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_85);
        uVar4 = extraout_ECX_86;
        if ((0.01 < *pdVar3) && (local_d5 == '\0')) {
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_86);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_87);
          *puVar5 = *puVar10;
          local_d5 = '\x01';
          uVar4 = extraout_ECX_88;
        }
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
        uVar4 = extraout_ECX_89;
        if ((0.99 < *pdVar3) && (local_d6 == '\0')) {
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_89);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_90);
          *puVar5 = *puVar10;
          local_d6 = '\x01';
          uVar4 = extraout_ECX_91;
        }
        pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
        uVar4 = extraout_ECX_92;
        if (local_7c < *pdVar3) {
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_92);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_93);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_94);
          exp();
          fVar16 = (float10)sqrt();
          local_4c = (double)((float10)local_4c + fVar16);
          if (((_InitMicroType != 0) || (local_4c <= local_6c)) || (local_d7 != '\0')) {
            uVar4 = extraout_ECX_95;
            if (((_InitMicroType == 1) && (local_74 < local_4c)) && (local_d7 == '\0')) {
              puVar5 = (undefined8 *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_95);
              puVar10 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_98);
              *puVar5 = *puVar10;
              local_d7 = '\x01';
              uVar4 = extraout_ECX_99;
            }
          }
          else {
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_95);
            puVar10 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_96);
            *puVar5 = *puVar10;
            local_d7 = '\x01';
            uVar4 = extraout_ECX_97;
          }
        }
      }
    }
    if ((local_15f == '\0') && (_nCalType == 0)) {
      local_24d = 0;
      poVar7 = std::operator<<((ostream *)&std::cout,
                               "Pearlite to Austenite has not completed during heating.");
      std::ostream::operator<<(this_88,(_func_ostream_ptr_ostream_ptr *)poVar7);
      uVar4 = extraout_ECX_x00100;
    }
    else {
      local_24d = 1;
      if (_nCalType == 0) {
        poVar7 = std::operator<<((ostream *)&std::cout,
                                 "Pearlite to Austenite has completed during heating.");
        std::ostream::operator<<(this_89,(_func_ostream_ptr_ostream_ptr *)poVar7);
        uVar4 = extraout_ECX_x00101;
      }
    }
    if ((local_160 == '\0') && (_nCalType == 0)) {
      local_24e = '\0';
      poVar7 = std::operator<<((ostream *)&std::cout,
                               "Ferrite+Austenite to Austenite has not completed during heating.");
      std::ostream::operator<<(this_90,(_func_ostream_ptr_ostream_ptr *)poVar7);
      uVar4 = extraout_ECX_x00102;
    }
    else {
      local_24e = '\x01';
      if (_nCalType == 0) {
        poVar7 = std::operator<<((ostream *)&std::cout,
                                 "Ferrite+Austenite to Austenite has completed during heating.");
        std::ostream::operator<<(this_91,(_func_ostream_ptr_ostream_ptr *)poVar7);
        uVar4 = extraout_ECX_x00103;
      }
    }
  }
  if (_nCalType == 1) {
    strcpy();
    strcat();
    std::ofstream::ofstream();
    cVar2 = std::ofstream::is_open(this_92);
    if (cVar2 == '\0') {
      poVar7 = std::operator<<((ostream *)&std::cerr,"Could not open file temp/reaust.out");
      std::ostream::operator<<(this_93,(_func_ostream_ptr_ostream_ptr *)poVar7);
                    /* WARNING: Subroutine does not return */
      exit();
    }
    poVar7 = std::operator<<(local_55c,"Material type = ");
    poVar7 = std::operator<<(poVar7,(string *)&_sMatType);
    std::ostream::operator<<(this_94,(_func_ostream_ptr_ostream_ptr *)poVar7);
    poVar7 = std::operator<<(local_55c,
                             "Label = Heating rate (K/s) ^ TTAStartTemp ^ TTAEndTemp ^ TTAHomogTemp"
                            );
    std::ostream::operator<<(this_95,(_func_ostream_ptr_ostream_ptr *)poVar7);
    poVar15 = extraout_ECX_x00104;
    for (local_230 = 0; local_230 < (int)_NosHeatingRates; local_230 = local_230 + 1) {
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)poVar15);
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00105);
      poVar7 = (ostream *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00106);
      puVar11 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00107);
      poVar12 = (ostream *)
                std::ostream::operator<<(this_96,(double)CONCAT44((int)*puVar11,local_55c));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12))
      ;
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)std::ostream::operator<<(this_97,(double)CONCAT44((int)*puVar10,poVar7));
      poVar7 = std::operator<<(poVar7,"   ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_98,(double)CONCAT44((int)*puVar5,poVar7));
      std::ostream::operator<<(this_99,p_Var8);
      poVar15 = extraout_ECX_x00108;
    }
    std::ofstream::close(poVar15);
    std::ofstream::~ofstream(this_x00100);
    std::vector<double,std::allocator<double>>::~vector(this_x00101);
    std::vector<double,std::allocator<double>>::~vector(this_x00102);
    std::vector<double,std::allocator<double>>::~vector(this_x00103);
    std::vector<double,std::allocator<double>>::~vector(this_x00104);
    std::vector<double,std::allocator<double>>::~vector(this_x00105);
  }
  else {
    local_3c = _dStopTime / local_38;
    local_564 = 0;
    std::vector<double,std::allocator<double>>::resize
              ((vector<double,std::allocator<double>> *)&local_38,0x4c7240,(double *)(local_3c + 1))
    ;
    local_56c = 0;
    std::vector<double,std::allocator<double>>::resize
              (this_x00106,0x4c724c,(double *)(local_3c + 1));
    local_574 = 0;
    std::vector<double,std::allocator<double>>::resize
              (this_x00107,0x4c7258,(double *)(local_3c + 1));
    std::vector<double,std::allocator<double>>::resize
              (this_x00108,0x4c7264,(double *)(local_3c + 1));
    local_57c = 0xbff0000000000000;
    std::vector<double,std::allocator<double>>::resize
              (this_x00109,0x4c7270,(double *)(local_3c + 1));
    puVar5 = (undefined8 *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00109);
    puVar10 = (undefined8 *)
              std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00110);
    *puVar5 = *puVar10;
    puVar5 = (undefined8 *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00111);
    puVar10 = (undefined8 *)
              std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00112);
    *puVar5 = *puVar10;
    puVar5 = (undefined8 *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00113);
    puVar10 = (undefined8 *)
              std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00114);
    *puVar5 = *puVar10;
    pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)puVar5);
    *pdVar3 = __dTst;
    puVar5 = (undefined8 *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00115);
    puVar10 = (undefined8 *)
              std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00116);
    *puVar5 = *puVar10;
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_x00110,local_24c);
    std::allocator<double>::~allocator(this_x00111);
    std::allocator<double>::allocator();
    std::vector<double,std::allocator<double>>::vector(this_x00112,local_15c);
    std::allocator<double>::~allocator(this_x00113);
    local_584 = 0;
    std::vector<double,std::allocator<double>>::resize
              (this_x00114,(uint)local_24c,(double *)(local_3c + 1));
    local_58c = 0;
    std::vector<double,std::allocator<double>>::resize
              (this_x00115,(uint)local_15c,(double *)(local_3c + 1));
    puVar5 = (undefined8 *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00117);
    puVar10 = (undefined8 *)
              std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00118);
    *puVar5 = *puVar10;
    puVar5 = (undefined8 *)
             std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00119);
    puVar10 = (undefined8 *)
              std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00120);
    *puVar5 = *puVar10;
    uVar4 = extraout_ECX_x00121;
    for (local_230 = 1; local_230 <= local_3c; local_230 = local_230 + 1) {
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
      pdVar6 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00122)
      ;
      *pdVar3 = *pdVar6 + (double)(local_38 * local_230);
      if (__TMs <= __dTst) {
        puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
        *puVar5 = 0x3ff0000000000000;
        puVar5 = (undefined8 *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00123);
        *puVar5 = 0;
        puVar5 = (undefined8 *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00124);
        *puVar5 = 0;
        local_15f = '\x01';
        local_160 = '\x01';
        uVar4 = extraout_ECX_x00125;
      }
      else {
        if (local_15f == '\0') {
          std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
          std::vector<double,std::allocator<double>>::vector(local_55c);
          std::vector<double,std::allocator<double>>::vector(local_54c);
          fVar16 = (float10)dLinInter();
          local_17c = (double)fVar16;
          std::vector<double,std::allocator<double>>::~vector(this_x00116);
          std::vector<double,std::allocator<double>>::~vector(this_x00117);
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00126);
          fVar16 = (float10)dGrowthCalc(local_f4,local_34,local_17c,*pdVar3);
          local_174 = (double)fVar16;
          if (local_174 < 0.0) {
            local_174 = 0.0;
          }
          fVar16 = (float10)GetNG(local_ec,local_174,local_fc,local_e4);
          local_184 = (double)fVar16;
          if (0.0 < local_184) {
            log();
            fVar16 = (float10)pow();
            local_1bc = (double)fVar16;
          }
          else {
            local_1bc = 0.0;
          }
          fVar16 = (float10)GetX(local_184,local_1bc,local_e4);
          local_1cc = (double)fVar16;
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00127);
          pdVar6 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00128);
          fVar16 = (float10)GetX(local_184,(*pdVar3 - *pdVar6) + local_1bc,local_e4);
          local_1d4 = (double)fVar16;
          local_1a4 = local_1a4 + (local_1d4 - local_1cc);
          if (local_13c <= local_1a4) {
            local_15f = '\x01';
            local_1a4 = 1.0;
          }
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00129);
          *pdVar3 = (1.0 - local_1a4) * __dPeaFraTPs;
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00130);
          *pdVar3 = __dPeaFraTPs * local_1a4;
          uVar4 = extraout_ECX_x00131;
          if (local_15f != '\0') {
            puVar5 = (undefined8 *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00131);
            local_594 = *puVar5;
            poVar7 = std::operator<<((ostream *)&std::cout,
                                     "Pearlite to Austenite completes at time ");
            p_Var8 = (_func_ostream_ptr_ostream_ptr *)
                     std::ostream::operator<<(this_x00118,(double)CONCAT44((int)local_594,poVar7));
            std::ostream::operator<<(this_x00119,p_Var8);
            uVar4 = extraout_ECX_x00132;
          }
        }
        else {
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
          *puVar5 = 0;
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00133);
          *pdVar3 = __dPeaFraTPs;
          uVar4 = extraout_ECX_x00134;
        }
        if ((local_1a4 < local_134) || (_bNoF != '\0')) {
          puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar4);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00171);
          *puVar5 = *puVar10;
          uVar4 = extraout_ECX_x00172;
        }
        else if (local_160 == '\0') {
          std::vector<double,std::allocator<double>>::operator[](uVar4);
          std::vector<double,std::allocator<double>>::vector(local_54c);
          std::vector<double,std::allocator<double>>::vector(local_55c);
          fVar16 = (float10)dLinInter();
          local_194 = (double)fVar16;
          std::vector<double,std::allocator<double>>::~vector(this_x00120);
          std::vector<double,std::allocator<double>>::~vector(this_x00121);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00135);
          std::vector<double,std::allocator<double>>::vector(local_54c);
          std::vector<double,std::allocator<double>>::vector(local_55c);
          fVar16 = (float10)dLinInter();
          local_1ec = (double)fVar16;
          std::vector<double,std::allocator<double>>::~vector(this_x00122);
          std::vector<double,std::allocator<double>>::~vector(this_x00123);
          if (local_15e == '\0') {
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00136);
            local_1b4 = (1.0 - *pdVar3) * local_194;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00150);
            if (local_5c <= *pdVar3) {
              local_1b4 = (1.0 - local_5c) * local_194;
            }
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00151);
            fVar16 = (float10)dGrowthCalc(local_114,local_34,local_1b4,*pdVar3);
            local_18c = (double)fVar16;
            if (local_18c < 0.0) {
              local_18c = 0.0;
            }
            fVar16 = (float10)GetNG(local_10c,local_18c,local_11c,local_104);
            local_19c = (double)fVar16;
            if (0.0 < local_19c) {
              log();
              fVar16 = (float10)pow();
              local_1c4 = (double)fVar16;
            }
            else {
              local_1c4 = 0.0;
            }
            fVar16 = (float10)GetX(local_19c,local_1c4,local_104);
            local_1dc = (double)fVar16;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00152);
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00153);
            fVar16 = (float10)GetX(local_19c,(*pdVar3 - *pdVar6) + local_1c4,local_104);
            local_1e4 = (double)fVar16;
            local_1ac = local_1ac + (local_1e4 - local_1dc);
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00154);
            if (local_13c <= *pdVar3) {
              local_160 = '\x01';
              local_1ac = 1.0;
            }
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00155);
            *pdVar3 = local_1ac * __dFerFraTPs;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00156);
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00157);
            pdVar9 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00158);
            *pdVar3 = *pdVar6 + *pdVar9;
            pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar3);
            uVar4 = extraout_ECX_x00159;
            if (local_1ec < *pdVar3) {
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00159);
              *pdVar3 = local_1ec;
              uVar4 = extraout_ECX_x00160;
            }
            pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00161);
            dVar1 = *pdVar6;
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00162);
            *pdVar3 = (1.0 - dVar1) - *pdVar6;
            uVar4 = extraout_ECX_x00163;
            if (local_160 != '\0') {
              poVar7 = (ostream *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00163);
              poVar12 = std::operator<<((ostream *)&std::cout,
                                        "Ferrite+Austenite to Austenite transformation completes after "
                                       );
              poVar7 = (ostream *)
                       std::ostream::operator<<
                                 (poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12));
              poVar7 = std::operator<<(poVar7," seconds.");
              std::ostream::operator<<(this_x00126,(_func_ostream_ptr_ostream_ptr *)poVar7);
              uVar4 = extraout_ECX_x00164;
            }
          }
          else {
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00136);
            local_1b4 = (1.0 - *pdVar3) * local_194;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00137);
            if (local_5c <= *pdVar3) {
              local_1b4 = (1.0 - local_5c) * local_194;
            }
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00138);
            fVar16 = (float10)dGrowthCalc(local_114,local_34,local_1b4,*pdVar3);
            local_18c = (double)fVar16;
            if (local_18c < 0.0) {
              local_18c = 0.0;
            }
            fVar16 = (float10)GetNG(local_10c,local_18c,local_11c,local_104);
            local_19c = (double)fVar16;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00139);
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00140);
            fVar16 = (float10)GetX(local_19c,*pdVar3 - *pdVar6,local_104);
            local_1ac = (double)fVar16;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00141);
            *pdVar3 = local_1ac * __dFerFraTPs;
            pdVar3 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00142);
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00143);
            pdVar9 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00144);
            *pdVar3 = *pdVar6 + *pdVar9;
            pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar6);
            uVar4 = extraout_ECX_x00145;
            if (local_1ec < *pdVar3) {
              pdVar3 = (double *)
                       std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00145);
              *pdVar3 = local_1ec;
              uVar4 = extraout_ECX_x00146;
            }
            pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00147);
            dVar1 = *pdVar6;
            pdVar6 = (double *)
                     std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00148);
            *pdVar3 = (1.0 - dVar1) - *pdVar6;
            poVar7 = std::operator<<((ostream *)&std::cout,
                                     "Ferrite+Austenite to Austenite starts at ");
            p_Var8 = (_func_ostream_ptr_ostream_ptr *)
                     std::ostream::operator<<(this_x00124,(double)CONCAT44((int)local_594,poVar7));
            std::ostream::operator<<(this_x00125,p_Var8);
            local_15e = '\0';
            uVar4 = extraout_ECX_x00149;
          }
        }
        else {
          puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar4);
          *puVar5 = 0;
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00165);
          *pdVar3 = __dFerFraTPs;
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00166);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00167);
          *puVar5 = *puVar10;
          puVar5 = (undefined8 *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00168);
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00169);
          *puVar5 = *puVar10;
          uVar4 = extraout_ECX_x00170;
        }
      }
    }
    strcpy();
    strcat();
    std::ofstream::ofstream();
    cVar2 = std::ofstream::is_open(this_x00127);
    if (cVar2 == '\0') {
      poVar7 = std::operator<<((ostream *)&std::cerr,"Could not open file temp/reaust.out");
      std::ostream::operator<<(this_x00128,(_func_ostream_ptr_ostream_ptr *)poVar7);
                    /* WARNING: Subroutine does not return */
      exit();
    }
    poVar7 = std::operator<<(local_69c,"Material type = ");
    poVar7 = std::operator<<(poVar7,(string *)&_sMatType);
    std::ostream::operator<<(this_x00129,(_func_ostream_ptr_ostream_ptr *)poVar7);
    std::operator<<(local_69c,"Alloy composition (wtNOT%) = ");
    poVar7 = extraout_ECX_x00173;
    for (local_230 = 0; local_230 < _nEleNumMat; local_230 = local_230 + 1) {
      if (local_230 == 0) {
        poVar7 = (ostream *)std::vector<double,std::allocator<double>>::operator[]((uint)poVar7);
        psVar13 = (string *)
                  std::vector<std::string,std::allocator<std::string>>::operator[]
                            (extraout_ECX_x00174);
        poVar12 = std::operator<<(local_69c,psVar13);
        poVar12 = std::operator<<(poVar12,"_");
        std::ostream::operator<<(poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12));
        poVar7 = extraout_ECX_x00175;
      }
      else {
        puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)poVar7);
        psVar13 = (string *)
                  std::vector<std::string,std::allocator<std::string>>::operator[]
                            (extraout_ECX_x00176);
        poVar7 = std::operator<<(local_69c,"_");
        poVar7 = std::operator<<(poVar7,psVar13);
        poVar7 = std::operator<<(poVar7,"_");
        std::ostream::operator<<(this_x00130,(double)CONCAT44((int)*puVar5,poVar7));
        poVar7 = extraout_ECX_x00177;
      }
      if (_nEleNumMat + -1 == local_230) {
        std::ostream::operator<<(poVar7,(_func_ostream_ptr_ostream_ptr *)local_69c);
        poVar7 = extraout_ECX_x00178;
      }
    }
    poVar7 = std::operator<<(local_69c,"Heating rate (1/s) = ");
    p_Var8 = (_func_ostream_ptr_ostream_ptr *)
             std::ostream::operator<<(this_x00131,(double)CONCAT44(SUB84(__dHeatRate,0),poVar7));
    std::ostream::operator<<(this_x00132,p_Var8);
    poVar7 = std::operator<<(local_69c,"Grain size (m) = ");
    p_Var8 = (_func_ostream_ptr_ostream_ptr *)
             std::ostream::operator<<(this_x00133,(double)CONCAT44((int)__dGrainSize,poVar7));
    std::ostream::operator<<(this_x00134,p_Var8);
    poVar7 = std::operator<<(local_69c,"Number of heating steps = ");
    p_Var8 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_x00135,(int)poVar7);
    std::ostream::operator<<(this_x00136,p_Var8);
    poVar7 = std::operator<<(local_69c,"Number of iso time steps = ");
    p_Var8 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(poVar7,(int)poVar7);
    std::ostream::operator<<(this_x00137,p_Var8);
    poVar7 = std::operator<<((ostream *)&std::cout,
                             "Temperature(K)  time(s)  Pearlite  Ferrite  Austenite");
    std::ostream::operator<<(this_x00138,(_func_ostream_ptr_ostream_ptr *)poVar7);
    poVar7 = std::operator<<(local_69c,
                             "Label = Temp(K)^time(s)^Pearlite^Ferrite^Austenite^Homogenised^Grain size"
                            );
    std::ostream::operator<<(this_x00139,(_func_ostream_ptr_ostream_ptr *)poVar7);
    local_24e = '\0';
    local_6a4 = 0.0;
    local_6ac = 0.0;
    local_4c = 0.0;
    local_44 = 0.0;
    poVar15 = extraout_ECX_x00179;
    for (local_230 = 0; local_230 < (int)_nNumCHT; local_230 = local_230 + 1) {
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)poVar15);
      uVar4 = extraout_ECX_x00180;
      if (local_7c < *pdVar3) {
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00180);
        exp();
        fVar16 = (float10)sqrt();
        local_44 = (double)((float10)local_44 + fVar16);
        uVar4 = extraout_ECX_x00181;
        if ((_InitMicroType != 0) || (local_44 <= local_6c)) {
          if ((_InitMicroType == 1) && (local_74 < local_44)) {
            local_50 = 1;
          }
        }
        else {
          local_50 = 1;
        }
      }
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
      uVar4 = extraout_ECX_x00182;
      if (0.999 <= *pdVar3) {
        if (local_24e == '\0') {
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00182);
          exp();
          fVar16 = (float10)pow();
          fVar16 = (float10)6.0 + (float10)1000.0 * fVar16;
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00183);
          local_6ac = *pdVar3;
          uVar4 = extraout_ECX_x00184;
        }
        else {
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00182);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00185);
          exp();
          fVar16 = (float10)pow();
          fVar16 = (float10)6.0 + (float10)1000.0 * fVar16;
          uVar4 = extraout_ECX_x00186;
        }
        local_6a4 = (double)fVar16;
        local_24e = '\x01';
      }
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar4);
      poVar7 = (ostream *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00187);
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00188);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00189)
      ;
      dVar1 = *pdVar3;
      puVar11 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00190);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00191)
      ;
      poVar12 = (ostream *)
                std::ostream::operator<<
                          (this_x00140,(double)CONCAT44(SUB84(*pdVar3 - 273.15,0),&std::cout));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00141,(double)CONCAT44((int)*puVar11,poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<
                          (this_x00142,(double)CONCAT44(SUB84(dVar1 - local_6ac,0),poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00143,(double)CONCAT44((int)*puVar10,poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12))
      ;
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00144,(double)CONCAT44((int)*puVar5,poVar7));
      poVar7 = std::operator<<(poVar7,"    ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00145,(double)CONCAT44(SUB84(local_44,0),poVar7));
      poVar7 = std::operator<<(poVar7,"   ");
      poVar7 = (ostream *)std::ostream::operator<<(this_x00146,(int)poVar7);
      poVar7 = std::operator<<(poVar7,"   ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_x00147,(double)CONCAT44(SUB84(local_6a4,0),poVar7));
      std::ostream::operator<<(this_x00148,p_Var8);
      puVar5 = (undefined8 *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00192);
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00193);
      poVar7 = (ostream *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00194);
      puVar11 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00195);
      puVar14 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00196);
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00149,(double)CONCAT44((int)*puVar14,local_69c));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00150,(double)CONCAT44((int)*puVar11,poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12))
      ;
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00151,(double)CONCAT44((int)*puVar10,poVar7));
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00152,(double)CONCAT44((int)*puVar5,poVar7));
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)std::ostream::operator<<(this_x00153,(int)poVar7);
      poVar7 = std::operator<<(poVar7,"  ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_x00154,(double)CONCAT44(SUB84(local_6a4,0),poVar7));
      std::ostream::operator<<(this_x00155,p_Var8);
      poVar15 = extraout_ECX_x00197;
    }
    for (local_230 = 1; local_230 <= local_3c; local_230 = local_230 + 1) {
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)poVar15);
      uVar4 = extraout_ECX_x00198;
      if (local_7c < *pdVar3) {
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00198);
        exp();
        fVar16 = (float10)sqrt();
        local_4c = (double)(fVar16 + (float10)local_44);
        uVar4 = extraout_ECX_x00199;
        if ((_InitMicroType != 0) || (local_4c <= local_6c)) {
          if ((_InitMicroType == 1) && (local_74 < local_4c)) {
            local_50 = 1;
          }
        }
        else {
          local_50 = 1;
        }
      }
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar4);
      uVar4 = extraout_ECX_x00200;
      if (0.999 <= *pdVar3) {
        if (local_24e == '\0') {
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00200);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00201);
          exp();
          fVar16 = (float10)pow();
          local_64 = (double)((float10)6.0 + (float10)1000.0 * fVar16);
          pdVar3 = (double *)
                   std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00202);
          local_6ac = *pdVar3;
          uVar4 = extraout_ECX_x00203;
        }
        std::vector<double,std::allocator<double>>::operator[](uVar4);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00204);
        exp();
        fVar16 = (float10)pow();
        local_64 = (double)((float10)6.0 + (float10)1000.0 * fVar16);
        local_24e = '\x01';
        uVar4 = extraout_ECX_x00205;
      }
      puVar5 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[](uVar4);
      poVar7 = (ostream *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00206);
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00207);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00208)
      ;
      dVar1 = *pdVar3;
      puVar11 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00209);
      pdVar3 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00210)
      ;
      poVar12 = (ostream *)
                std::ostream::operator<<
                          (this_x00156,(double)CONCAT44(SUB84(*pdVar3 - 273.15,0),&std::cout));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00157,(double)CONCAT44((int)*puVar11,poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<
                          (this_x00158,(double)CONCAT44(SUB84(dVar1 - local_6ac,0),poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00159,(double)CONCAT44((int)*puVar10,poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12))
      ;
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00160,(double)CONCAT44((int)*puVar5,poVar7));
      poVar7 = std::operator<<(poVar7,"    ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00161,(double)CONCAT44(SUB84(local_4c,0),poVar7));
      poVar7 = std::operator<<(poVar7,"   ");
      poVar7 = (ostream *)std::ostream::operator<<(this_x00162,(int)poVar7);
      poVar7 = std::operator<<(poVar7,"   ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_x00163,(double)CONCAT44(SUB84(local_64,0),poVar7));
      std::ostream::operator<<(this_x00164,p_Var8);
      puVar5 = (undefined8 *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00211);
      puVar10 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00212);
      poVar7 = (ostream *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00213);
      puVar11 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00214);
      puVar14 = (undefined8 *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00215);
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00165,(double)CONCAT44((int)*puVar14,local_69c));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar12 = (ostream *)
                std::ostream::operator<<(this_x00166,(double)CONCAT44((int)*puVar11,poVar12));
      poVar12 = std::operator<<(poVar12,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(poVar7,(double)CONCAT44((int)*(undefined8 *)poVar7,poVar12))
      ;
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00167,(double)CONCAT44((int)*puVar10,poVar7));
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)
               std::ostream::operator<<(this_x00168,(double)CONCAT44((int)*puVar5,poVar7));
      poVar7 = std::operator<<(poVar7,"  ");
      poVar7 = (ostream *)std::ostream::operator<<(this_x00169,(int)poVar7);
      poVar7 = std::operator<<(poVar7,"  ");
      p_Var8 = (_func_ostream_ptr_ostream_ptr *)
               std::ostream::operator<<(this_x00170,(double)CONCAT44(SUB84(local_64,0),poVar7));
      std::ostream::operator<<(this_x00171,p_Var8);
      poVar15 = extraout_ECX_x00216;
    }
    std::ofstream::close(poVar15);
    std::ofstream::~ofstream(this_x00172);
    std::vector<double,std::allocator<double>>::~vector(this_x00173);
    std::vector<double,std::allocator<double>>::~vector(this_x00174);
    std::vector<double,std::allocator<double>>::~vector(this_x00175);
    std::vector<double,std::allocator<double>>::~vector(this_x00176);
    std::vector<double,std::allocator<double>>::~vector(this_x00177);
    std::vector<double,std::allocator<double>>::~vector(this_x00178);
    std::vector<double,std::allocator<double>>::~vector(this_x00179);
  }
  __Unwind_SjLj_Unregister();
  return 0;
}

