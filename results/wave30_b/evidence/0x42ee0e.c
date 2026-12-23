// rea decompile_all
// name: CCTCalc
// address: 0x42ee0e
// body: available
// range: 0x42ee0e-0x42eed3 inclusive
// range: 0x42ef12-0x42f635 inclusive
// range: 0x42f661-0x42f6a0 inclusive
// range: 0x42f6cc-0x43101c inclusive
// range: 0x431048-0x4317d0 inclusive
// range: 0x4318ee-0x431907 inclusive
// range: 0x43193d-0x4325ff inclusive
// range: 0x432632-0x43264b inclusive
// range: 0x43267e-0x432697 inclusive
// range: 0x4326ca-0x4326e3 inclusive
// range: 0x432716-0x43272f inclusive
// range: 0x432762-0x43277b inclusive
// range: 0x4327ae-0x4327c7 inclusive
// range: 0x4327fd-0x433882 inclusive
// range: 0x43395b-0x433979 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x42efbc to 0x4be780 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CCTCalc(char*) */

undefined4 CCTCalc(char *param_1)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  bool bVar6;
  char cVar7;
  bool bVar8;
  ostream *poVar9;
  vector<int,std::allocator<int>> *this;
  uint uVar10;
  vector<double,std::allocator<double>> *pvVar11;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *pvVar12;
  int *piVar13;
  double *pdVar14;
  string *psVar15;
  undefined8 *puVar16;
  double *pdVar17;
  undefined4 *puVar18;
  undefined8 *puVar19;
  undefined8 *puVar20;
  undefined8 *puVar21;
  double *pdVar22;
  double *pdVar23;
  _func_ostream_ptr_ostream_ptr *p_Var24;
  int *piVar25;
  ostream *poVar26;
  allocator<double> *this_00;
  ofstream *this_01;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_02;
  ostream *this_03;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_04;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_05;
  vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
  *this_06;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_07;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_08;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_09;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_10;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_11;
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  *this_12;
  double *extraout_ECX;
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
  double *extraout_ECX_27;
  ostream *this_13;
  double *extraout_ECX_28;
  double *extraout_ECX_29;
  uint extraout_ECX_30;
  vector<double,std::allocator<double>> *this_14;
  allocator<double> *this_15;
  vector<double,std::allocator<double>> *this_16;
  allocator<double> *this_17;
  double *extraout_ECX_31;
  uint extraout_ECX_32;
  ostream *this_18;
  uint extraout_ECX_33;
  uint extraout_ECX_34;
  uint extraout_ECX_35;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_19;
  uint extraout_ECX_36;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_20;
  uint extraout_ECX_37;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_21;
  double *extraout_ECX_38;
  uint extraout_ECX_39;
  uint extraout_ECX_40;
  uint extraout_ECX_41;
  uint extraout_ECX_42;
  uint extraout_ECX_43;
  uint extraout_ECX_44;
  uint extraout_ECX_45;
  uint extraout_ECX_46;
  double *extraout_ECX_47;
  double *extraout_ECX_48;
  uint extraout_ECX_49;
  uint extraout_ECX_50;
  uint extraout_ECX_51;
  vector<double,std::allocator<double>> *this_22;
  uint extraout_ECX_52;
  vector<double,std::allocator<double>> *this_23;
  double *extraout_ECX_53;
  double *extraout_ECX_54;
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
  uint extraout_ECX_x00106;
  uint extraout_ECX_x00107;
  uint extraout_ECX_x00108;
  uint extraout_ECX_x00109;
  uint extraout_ECX_x00110;
  uint extraout_ECX_x00111;
  uint extraout_ECX_x00112;
  uint extraout_ECX_x00113;
  uint extraout_ECX_x00114;
  uint extraout_ECX_x00115;
  uint extraout_ECX_x00116;
  uint extraout_ECX_x00117;
  uint extraout_ECX_x00118;
  uint extraout_ECX_x00119;
  uint extraout_ECX_x00120;
  uint extraout_ECX_x00121;
  uint extraout_ECX_x00122;
  uint extraout_ECX_x00123;
  uint extraout_ECX_x00124;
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
  uint extraout_ECX_x00142;
  uint extraout_ECX_x00143;
  uint extraout_ECX_x00144;
  uint extraout_ECX_x00145;
  uint extraout_ECX_x00146;
  uint extraout_ECX_x00147;
  uint extraout_ECX_x00148;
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
  uint extraout_ECX_x00164;
  uint extraout_ECX_x00165;
  uint extraout_ECX_x00166;
  uint extraout_ECX_x00167;
  uint extraout_ECX_x00168;
  uint extraout_ECX_x00169;
  uint extraout_ECX_x00170;
  uint extraout_ECX_x00171;
  uint extraout_ECX_x00172;
  uint extraout_ECX_x00173;
  uint extraout_ECX_x00174;
  uint extraout_ECX_x00175;
  uint extraout_ECX_x00176;
  uint extraout_ECX_x00177;
  uint extraout_ECX_x00178;
  uint extraout_ECX_x00179;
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
  uint extraout_ECX_x00192;
  uint extraout_ECX_x00193;
  uint extraout_ECX_x00194;
  uint extraout_ECX_x00195;
  double *extraout_ECX_x00196;
  uint extraout_ECX_x00197;
  uint extraout_ECX_x00198;
  uint extraout_ECX_x00199;
  uint extraout_ECX_x00200;
  uint extraout_ECX_x00201;
  uint extraout_ECX_x00202;
  uint extraout_ECX_x00203;
  uint extraout_ECX_x00204;
  uint extraout_ECX_x00205;
  uint extraout_ECX_x00206;
  allocator<double> *this_24;
  vector<double,std::allocator<double>> *this_25;
  vector<double,std::allocator<double>> *this_26;
  vector<double,std::allocator<double>> *this_27;
  vector<double,std::allocator<double>> *this_28;
  vector<double,std::allocator<double>> *this_29;
  vector<double,std::allocator<double>> *this_30;
  uint extraout_ECX_x00207;
  uint extraout_ECX_x00208;
  uint extraout_ECX_x00209;
  uint extraout_ECX_x00210;
  vector<double,std::allocator<double>> *extraout_ECX_x00211;
  uint extraout_ECX_x00212;
  uint extraout_ECX_x00213;
  uint extraout_ECX_x00214;
  uint extraout_ECX_x00215;
  uint extraout_ECX_x00216;
  uint extraout_ECX_x00217;
  uint extraout_ECX_x00218;
  uint extraout_ECX_x00219;
  uint extraout_ECX_x00220;
  uint extraout_ECX_x00221;
  uint extraout_ECX_x00222;
  uint extraout_ECX_x00223;
  uint extraout_ECX_x00224;
  uint extraout_ECX_x00225;
  uint extraout_ECX_x00226;
  uint extraout_ECX_x00227;
  uint extraout_ECX_x00228;
  uint extraout_ECX_x00229;
  uint extraout_ECX_x00230;
  uint extraout_ECX_x00231;
  uint extraout_ECX_x00232;
  uint extraout_ECX_x00233;
  uint extraout_ECX_x00234;
  uint extraout_ECX_x00235;
  uint extraout_ECX_x00236;
  uint extraout_ECX_x00237;
  uint extraout_ECX_x00238;
  uint extraout_ECX_x00239;
  uint extraout_ECX_x00240;
  uint extraout_ECX_x00241;
  uint extraout_ECX_x00242;
  uint extraout_ECX_x00243;
  uint extraout_ECX_x00244;
  uint extraout_ECX_x00245;
  uint extraout_ECX_x00246;
  uint extraout_ECX_x00247;
  uint extraout_ECX_x00248;
  vector<double,std::allocator<double>> *this_31;
  vector<double,std::allocator<double>> *this_32;
  vector<double,std::allocator<double>> *extraout_ECX_x00249;
  uint extraout_ECX_x00250;
  uint extraout_ECX_x00251;
  uint extraout_ECX_x00252;
  uint extraout_ECX_x00253;
  uint extraout_ECX_x00254;
  uint extraout_ECX_x00255;
  uint extraout_ECX_x00256;
  uint extraout_ECX_x00257;
  uint extraout_ECX_x00258;
  uint extraout_ECX_x00259;
  uint extraout_ECX_x00260;
  uint extraout_ECX_x00261;
  uint extraout_ECX_x00262;
  uint extraout_ECX_x00263;
  uint extraout_ECX_x00264;
  uint extraout_ECX_x00265;
  uint extraout_ECX_x00266;
  uint extraout_ECX_x00267;
  uint extraout_ECX_x00268;
  uint extraout_ECX_x00269;
  uint extraout_ECX_x00270;
  uint extraout_ECX_x00271;
  uint extraout_ECX_x00272;
  uint extraout_ECX_x00273;
  uint extraout_ECX_x00274;
  uint extraout_ECX_x00275;
  uint extraout_ECX_x00276;
  uint extraout_ECX_x00277;
  uint extraout_ECX_x00278;
  uint extraout_ECX_x00279;
  uint extraout_ECX_x00280;
  uint extraout_ECX_x00281;
  uint extraout_ECX_x00282;
  uint extraout_ECX_x00283;
  uint extraout_ECX_x00284;
  uint extraout_ECX_x00285;
  uint extraout_ECX_x00286;
  uint extraout_ECX_x00287;
  uint extraout_ECX_x00288;
  uint extraout_ECX_x00289;
  uint extraout_ECX_x00290;
  uint extraout_ECX_x00291;
  uint extraout_ECX_x00292;
  uint extraout_ECX_x00293;
  undefined8 *extraout_ECX_x00294;
  uint extraout_ECX_x00295;
  uint extraout_ECX_x00296;
  uint extraout_ECX_x00297;
  uint extraout_ECX_x00298;
  uint extraout_ECX_x00299;
  uint extraout_ECX_x00300;
  uint extraout_ECX_x00301;
  uint extraout_ECX_x00302;
  uint extraout_ECX_x00303;
  uint extraout_ECX_x00304;
  vector<double,std::allocator<double>> *extraout_ECX_x00305;
  uint extraout_ECX_x00306;
  uint extraout_ECX_x00307;
  vector<double,std::allocator<double>> *extraout_ECX_x00308;
  uint extraout_ECX_x00309;
  uint extraout_ECX_x00310;
  uint extraout_ECX_x00311;
  uint extraout_ECX_x00312;
  uint extraout_ECX_x00313;
  vector<double,std::allocator<double>> *extraout_ECX_x00314;
  uint extraout_ECX_x00315;
  uint extraout_ECX_x00316;
  uint extraout_ECX_x00317;
  uint extraout_ECX_x00318;
  uint extraout_ECX_x00319;
  vector<double,std::allocator<double>> *this_33;
  vector<double,std::allocator<double>> *this_34;
  vector<double,std::allocator<double>> *this_35;
  vector<double,std::allocator<double>> *this_36;
  vector<double,std::allocator<double>> *this_37;
  vector<double,std::allocator<double>> *this_38;
  undefined8 *extraout_ECX_x00320;
  uint extraout_ECX_x00321;
  uint extraout_ECX_x00322;
  uint extraout_ECX_x00323;
  uint extraout_ECX_x00324;
  uint extraout_ECX_x00325;
  uint extraout_ECX_x00326;
  uint extraout_ECX_x00327;
  uint extraout_ECX_x00328;
  uint extraout_ECX_x00329;
  undefined8 *extraout_ECX_x00330;
  ostream *this_39;
  ostream *this_40;
  double *extraout_ECX_x00331;
  uint extraout_ECX_x00332;
  uint extraout_ECX_x00333;
  uint extraout_ECX_x00334;
  uint extraout_ECX_x00335;
  uint extraout_ECX_x00336;
  uint extraout_ECX_x00337;
  uint extraout_ECX_x00338;
  uint extraout_ECX_x00339;
  uint extraout_ECX_x00340;
  uint extraout_ECX_x00341;
  uint extraout_ECX_x00342;
  uint extraout_ECX_x00343;
  double *extraout_ECX_x00344;
  uint extraout_ECX_x00345;
  double *extraout_ECX_x00346;
  uint extraout_ECX_x00347;
  uint extraout_ECX_x00348;
  double *extraout_ECX_x00349;
  double *extraout_ECX_x00350;
  uint extraout_ECX_x00351;
  double *extraout_ECX_x00352;
  ostream *this_41;
  ostream *this_42;
  ostream *this_43;
  uint extraout_ECX_x00353;
  uint extraout_ECX_x00354;
  ostream *this_44;
  uint extraout_ECX_x00355;
  uint extraout_ECX_x00356;
  uint extraout_ECX_x00357;
  uint extraout_ECX_x00358;
  uint extraout_ECX_x00359;
  ostream *this_45;
  uint extraout_ECX_x00360;
  ostream *this_46;
  ofstream *this_47;
  ostream *this_48;
  ostream *this_49;
  ostream *this_50;
  ofstream *extraout_ECX_x00361;
  ofstream *extraout_ECX_x00362;
  uint extraout_ECX_x00363;
  ofstream *extraout_ECX_x00364;
  uint extraout_ECX_x00365;
  uint extraout_ECX_x00366;
  ofstream *extraout_ECX_x00367;
  uint extraout_ECX_x00368;
  ostream *this_51;
  ostream *this_52;
  ostream *this_53;
  ostream *extraout_ECX_x00369;
  uint extraout_ECX_x00370;
  uint extraout_ECX_x00371;
  ostream *extraout_ECX_x00372;
  uint extraout_ECX_x00373;
  uint extraout_ECX_x00374;
  uint extraout_ECX_x00375;
  uint extraout_ECX_x00376;
  uint extraout_ECX_x00377;
  uint extraout_ECX_x00378;
  double *extraout_ECX_x00379;
  uint extraout_ECX_x00380;
  uint extraout_ECX_x00381;
  uint extraout_ECX_x00382;
  uint extraout_ECX_x00383;
  uint extraout_ECX_x00384;
  uint extraout_ECX_x00385;
  uint extraout_ECX_x00386;
  uint extraout_ECX_x00387;
  uint extraout_ECX_x00388;
  uint extraout_ECX_x00389;
  ostream *this_54;
  ostream *this_55;
  ostream *this_56;
  uint extraout_ECX_x00390;
  uint extraout_ECX_x00391;
  uint extraout_ECX_x00392;
  uint extraout_ECX_x00393;
  uint extraout_ECX_x00394;
  uint extraout_ECX_x00395;
  ostream *this_57;
  ostream *this_58;
  ostream *extraout_ECX_x00396;
  ofstream *extraout_ECX_x00397;
  ofstream *poVar27;
  vector<double,std::allocator<double>> *this_59;
  vector<double,std::allocator<double>> *this_60;
  ofstream *this_61;
  vector<double,std::allocator<double>> *this_62;
  size_t unaff_EBX;
  float10 fVar28;
  undefined4 uVar29;
  undefined4 in_stack_00000014;
  vector avStack_186f2c [16];
  vector avStack_186f1c [28];
  int iStack_186f00;
  double dStack_186efc;
  double dStack_186ef4;
  double dStack_186eec;
  double dStack_186ee4;
  double dStack_186edc;
  double dStack_186ed4;
  undefined1 auStack_186ecc [16];
  undefined1 auStack_186ebc [16];
  undefined1 auStack_186eac [16];
  undefined1 auStack_186e9c [16];
  undefined1 auStack_186e8c [24];
  undefined8 uStack_186e74;
  undefined1 auStack_186e6c [28];
  int iStack_186e50;
  double dStack_186e4c;
  double dStack_186e44;
  int iStack_186e38;
  undefined8 uStack_186e34;
  undefined8 uStack_186e2c;
  int iStack_186e20;
  undefined1 auStack_186e1c [16];
  allocator aaStack_186e0c [24];
  double dStack_186df4;
  double dStack_186dec;
  double dStack_186de4;
  double dStack_186ddc;
  double dStack_186dd4;
  double dStack_186dcc;
  double dStack_186dc4;
  double dStack_186dbc;
  double dStack_186db4;
  double dStack_186dac;
  double dStack_186da4;
  double dStack_186d9c;
  double dStack_186d94;
  double dStack_186d8c;
  double dStack_186d84;
  double dStack_186d7c;
  undefined8 uStack_186d74;
  int iStack_186d68;
  undefined4 uStack_186d64;
  int iStack_186d60;
  ostream aoStack_186d5c [776];
  undefined8 uStack_186a54;
  allocator aaStack_186a4c [16];
  undefined1 auStack_186a3c [16];
  int aiStack_186a2c [400001];
  int local_28;
  int local_24;
  bool local_1e;
  
  __alloca(unaff_EBX);
  __Unwind_SjLj_Register();
  local_24 = 0;
  local_28 = _totalCases;
  memset();
  std::allocator<double>::allocator();
  uStack_186a54 = 0x3ff0000000000000;
  std::vector<double,std::allocator<double>>::vector
            ((uint)auStack_186a3c,(double *)0x3e8,(allocator *)&uStack_186a54);
  std::allocator<double>::~allocator(this_00);
  strcpy();
  strcat();
  std::ofstream::ofstream();
  cVar7 = std::ofstream::is_open(this_01);
  if (cVar7 == '\0') {
    poVar9 = std::operator<<((ostream *)&std::cerr,"Could not open file temp/cct.out");
    std::ostream::operator<<(this_03,(_func_ostream_ptr_ostream_ptr *)poVar9);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_02,0x5151c4);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_04,0x5151d0);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_05,0x5151dc);
  std::
  vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
  ::resize(this_06,0x5151b8);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_07,0x515224);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(this_08,0x515230);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_09,0x5151f4);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_10,0x515200);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_11,0x51520c);
  std::
  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
  ::resize(this_12,0x515218);
  pdVar17 = extraout_ECX;
  for (iStack_186d60 = 0; iStack_186d60 < _numPhasePre; iStack_186d60 = iStack_186d60 + 1) {
    this = (vector<int,std::allocator<int>> *)
           std::vector<int,std::allocator<int>>::operator[]((uint)pdVar17);
    uVar10 = std::
             vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
             ::operator[](extraout_ECX_00);
    uStack_186d64 = 0;
    std::vector<int,std::allocator<int>>::resize(this,uVar10,*(int **)this);
    pvVar11 = (vector<double,std::allocator<double>> *)
              std::vector<int,std::allocator<int>>::operator[](extraout_ECX_01);
    uVar10 = std::
             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
             ::operator[](extraout_ECX_02);
    std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
    pvVar11 = (vector<double,std::allocator<double>> *)
              std::vector<int,std::allocator<int>>::operator[](extraout_ECX_03);
    uVar10 = std::
             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
             ::operator[](extraout_ECX_04);
    std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
    pvVar12 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_05);
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_06);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar12,uVar10);
    pvVar12 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_07);
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_08);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar12,uVar10);
    pvVar12 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_09);
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_10);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar12,uVar10);
    pvVar12 = (vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_11);
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_12);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(pvVar12,uVar10);
    iStack_186d68 = 0;
    uVar10 = extraout_ECX_13;
    while (piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar10),
          iStack_186d68 < *piVar13) {
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[](extraout_ECX_14);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_15);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_16);
      uStack_186d74 = 0;
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10,*(double **)pvVar11);
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[](extraout_ECX_17);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_18);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_19);
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[](extraout_ECX_20);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_21);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_22);
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[](extraout_ECX_23);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_24);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_25);
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
      iStack_186d68 = iStack_186d68 + 1;
      uVar10 = extraout_ECX_26;
    }
    pdVar14 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_14);
    pdVar17 = extraout_ECX_27;
    if (__dTa < *pdVar14) {
      psVar15 = (string *)
                std::vector<std::string,std::allocator<std::string>>::operator[]
                          ((uint)extraout_ECX_27);
      poVar9 = std::operator<<((ostream *)&std::cout,
                               "Warning! Annealing Temperature is lower than the ");
      poVar9 = std::operator<<(poVar9,psVar15);
      poVar9 = std::operator<<(poVar9," phase transus!");
      std::ostream::operator<<(this_13,(_func_ostream_ptr_ostream_ptr *)poVar9);
      pdVar17 = extraout_ECX_28;
    }
  }
  for (iStack_186d68 = 0; iStack_186d68 < 1000; iStack_186d68 = iStack_186d68 + 1) {
    if (iStack_186d68 == 0) {
      puVar16 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
      *puVar16 = __cRate0;
      pdVar17 = extraout_ECX_29;
    }
    else {
      pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
      pdVar14 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_30);
      *pdVar17 = *pdVar14 + *pdVar14;
    }
  }
  dStack_186ddc = 0.0;
  dStack_186de4 = 0.0;
  dStack_186dec = 0.0;
  dStack_186df4 = 0.0;
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_14,aaStack_186a4c);
  std::allocator<double>::~allocator(this_15);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_16,aaStack_186e0c);
  std::allocator<double>::~allocator(this_17);
  iStack_186d68 = 0;
  pdVar17 = extraout_ECX_31;
  do {
    if (0x3b < iStack_186d68) {
      poVar9 = std::operator<<(aoStack_186d5c,"#I Type = CCT");
      std::ostream::operator<<(this_41,(_func_ostream_ptr_ostream_ptr *)poVar9);
      poVar9 = std::operator<<(aoStack_186d5c,"#I Temp_unit = K");
      std::ostream::operator<<(this_42,(_func_ostream_ptr_ostream_ptr *)poVar9);
      poVar9 = std::operator<<(aoStack_186d5c,"#I Time_unit = ");
      poVar9 = std::operator<<(poVar9,(string *)&_timeUnit);
      std::ostream::operator<<(this_43,(_func_ostream_ptr_ostream_ptr *)poVar9);
      uVar10 = extraout_ECX_x00353;
      for (iStack_186f00 = 0; iStack_186f00 < _numPhasePre; iStack_186f00 = iStack_186f00 + 1) {
        poVar9 = (ostream *)std::vector<double,std::allocator<double>>::operator[](uVar10);
        psVar15 = (string *)
                  std::vector<std::string,std::allocator<std::string>>::operator[]
                            (extraout_ECX_x00354);
        poVar26 = std::operator<<(aoStack_186d5c,"#P ");
        poVar26 = std::operator<<(poVar26,psVar15);
        poVar26 = std::operator<<(poVar26," = ");
        poVar9 = (ostream *)
                 std::ostream::operator<<
                           (poVar9,(double)CONCAT44((int)*(undefined8 *)poVar9,poVar26));
        poVar9 = std::operator<<(poVar9," K");
        std::ostream::operator<<(this_44,(_func_ostream_ptr_ostream_ptr *)poVar9);
        uVar10 = extraout_ECX_x00355;
      }
      for (iStack_186f00 = 0; iStack_186f00 < _numPhasePre; iStack_186f00 = iStack_186f00 + 1) {
        iStack_186e50 = 0;
        while (piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[](uVar10),
              iStack_186e50 < *piVar13) {
          std::
          vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
          ::operator[](extraout_ECX_x00356);
          piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_x00357);
          uVar10 = extraout_ECX_x00358;
          if (*piVar13 < 4) {
            std::
            vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            ::operator[](extraout_ECX_x00358);
            psVar15 = (string *)
                      std::vector<std::string,std::allocator<std::string>>::operator[]
                                (extraout_ECX_x00359);
            poVar9 = std::operator<<(aoStack_186d5c,"#I Nose_");
            poVar9 = std::operator<<(poVar9,psVar15);
            poVar9 = std::operator<<(poVar9," = -1.0");
            std::ostream::operator<<(this_45,(_func_ostream_ptr_ostream_ptr *)poVar9);
            for (iStack_186e38 = 0; iStack_186e38 < 1000; iStack_186e38 = iStack_186e38 + 1) {
              aiStack_186a2c[(iStack_186e38 * 100 + iStack_186f00) * 4 + iStack_186e50] = 0;
            }
            local_28 = local_28 + -1;
            uVar10 = extraout_ECX_x00360;
          }
          iStack_186e50 = iStack_186e50 + 1;
        }
        uVar10 = extraout_ECX_x00356;
      }
      if (local_28 == 0) {
        poVar9 = std::operator<<(aoStack_186d5c,"#I ERROR = NOTHING FOUND");
        std::ostream::operator<<(this_46,(_func_ostream_ptr_ostream_ptr *)poVar9);
        std::ofstream::close(this_47);
      }
      poVar9 = std::operator<<(aoStack_186d5c,"GENERAL \' \' ");
      poVar9 = (ostream *)std::ostream::operator<<(this_48,(int)poVar9);
      poVar9 = std::operator<<(poVar9,"  ");
      poVar9 = (ostream *)std::ostream::operator<<(this_49,(int)poVar9);
      poVar9 = std::operator<<(poVar9," T");
      std::ostream::operator<<(this_50,(_func_ostream_ptr_ostream_ptr *)poVar9);
      poVar27 = extraout_ECX_x00361;
      for (iStack_186f00 = 0; iStack_186f00 < _numPhasePre; iStack_186f00 = iStack_186f00 + 1) {
        iStack_186e50 = 0;
        while (piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)poVar27),
              iStack_186e50 < *piVar13) {
          std::
          vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
          ::operator[]((uint)extraout_ECX_x00362);
          piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_x00363);
          poVar27 = extraout_ECX_x00364;
          if (3 < *piVar13) {
            iStack_186e38 = 0;
            for (iStack_186e20 = 0; iStack_186e20 < 1000; iStack_186e20 = iStack_186e20 + 1) {
              if (aiStack_186a2c[(iStack_186e20 * 100 + iStack_186f00) * 4 + iStack_186e50] != 0) {
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[]((uint)poVar27);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_x00365);
                pdVar17 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_x00366);
                poVar27 = extraout_ECX_x00367;
                if (273.15 < *pdVar17) {
                  iStack_186e38 = iStack_186e38 + 1;
                }
              }
            }
            std::
            vector<std::vector<std::string,std::allocator<std::string>>,std::allocator<std::vector<std::string,std::allocator<std::string>>>>
            ::operator[]((uint)poVar27);
            psVar15 = (string *)
                      std::vector<std::string,std::allocator<std::string>>::operator[]
                                (extraout_ECX_x00368);
            poVar9 = std::operator<<(aoStack_186d5c," \'");
            poVar9 = std::operator<<(poVar9,psVar15);
            poVar9 = std::operator<<(poVar9,"(");
            poVar9 = (ostream *)
                     std::ostream::operator<<
                               (this_51,(double)CONCAT44(SUB84(__percentage * 100.0,0),poVar9));
            poVar9 = std::operator<<(poVar9,"%)\' ");
            p_Var24 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_52,(int)poVar9)
            ;
            std::ostream::operator<<(this_53,p_Var24);
            poVar9 = extraout_ECX_x00369;
            for (iStack_186e20 = 0; iStack_186e20 < 1000; iStack_186e20 = iStack_186e20 + 1) {
              if (aiStack_186a2c[(iStack_186e20 * 100 + iStack_186f00) * 4 + iStack_186e50] != 0) {
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[]((uint)poVar9);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_x00370);
                pdVar17 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_x00371);
                poVar9 = extraout_ECX_x00372;
                if (273.15 < *pdVar17) {
                  bVar8 = std::operator==((string *)&_timeUnit,"h");
                  if (bVar8) {
                    std::
                    vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                    ::operator[](extraout_ECX_x00373);
                    std::
                    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                    ::operator[](extraout_ECX_x00374);
                    pdVar17 = (double *)
                              std::vector<double,std::allocator<double>>::operator[]
                                        (extraout_ECX_x00375);
                    std::
                    vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                    ::operator[](extraout_ECX_x00376);
                    std::
                    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                    ::operator[](extraout_ECX_x00377);
                    pdVar14 = (double *)
                              std::vector<double,std::allocator<double>>::operator[]
                                        (extraout_ECX_x00378);
                    *pdVar17 = *pdVar14 / 3600.0;
                  }
                  bVar8 = std::operator==((string *)&_timeUnit,(char *)&PTR_DAT_0050d400);
                  pdVar17 = extraout_ECX_x00379;
                  if (bVar8) {
                    std::
                    vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                    ::operator[]((uint)extraout_ECX_x00379);
                    std::
                    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                    ::operator[](extraout_ECX_x00380);
                    pdVar17 = (double *)
                              std::vector<double,std::allocator<double>>::operator[]
                                        (extraout_ECX_x00381);
                    std::
                    vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                    ::operator[](extraout_ECX_x00382);
                    std::
                    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                    ::operator[](extraout_ECX_x00383);
                    pdVar14 = (double *)
                              std::vector<double,std::allocator<double>>::operator[]
                                        (extraout_ECX_x00384);
                    *pdVar17 = *pdVar14 / 60.0;
                  }
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[]((uint)pdVar17);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00385);
                  puVar16 = (undefined8 *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_x00386);
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[](extraout_ECX_x00387);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00388);
                  puVar19 = (undefined8 *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_x00389);
                  in_stack_00000014 = (undefined4)*puVar19;
                  poVar9 = (ostream *)
                           std::ostream::operator<<
                                     (this_54,(double)CONCAT44(in_stack_00000014,&std::cout));
                  poVar9 = std::operator<<(poVar9,"  ");
                  in_stack_00000014 = (undefined4)*puVar16;
                  p_Var24 = (_func_ostream_ptr_ostream_ptr *)
                            std::ostream::operator<<
                                      (this_55,(double)CONCAT44(in_stack_00000014,poVar9));
                  std::ostream::operator<<(this_56,p_Var24);
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[](extraout_ECX_x00390);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00391);
                  poVar9 = (ostream *)
                           std::vector<double,std::allocator<double>>::operator[]
                                     (extraout_ECX_x00392);
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[](extraout_ECX_x00393);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00394);
                  puVar16 = (undefined8 *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_x00395);
                  poVar26 = (ostream *)
                            std::ostream::operator<<
                                      (this_57,(double)CONCAT44((int)*puVar16,aoStack_186d5c));
                  poVar26 = std::operator<<(poVar26,"  ");
                  p_Var24 = (_func_ostream_ptr_ostream_ptr *)
                            std::ostream::operator<<
                                      (poVar9,(double)CONCAT44((int)*(undefined8 *)poVar9,poVar26));
                  std::ostream::operator<<(this_58,p_Var24);
                  poVar9 = extraout_ECX_x00396;
                }
              }
            }
            std::ostream::operator<<(poVar9,(_func_ostream_ptr_ostream_ptr *)aoStack_186d5c);
            poVar27 = extraout_ECX_x00397;
          }
          iStack_186e50 = iStack_186e50 + 1;
        }
        poVar27 = extraout_ECX_x00362;
      }
      std::ofstream::close(poVar27);
      std::vector<double,std::allocator<double>>::~vector(this_59);
      std::vector<double,std::allocator<double>>::~vector(this_60);
      std::ofstream::~ofstream(this_61);
      std::vector<double,std::allocator<double>>::~vector(this_62);
      __Unwind_SjLj_Unregister();
      return 0;
    }
    pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
    uVar10 = extraout_ECX_32;
    if (1000000.0 < *pdVar17) {
      poVar9 = std::operator<<((ostream *)&std::cout,"The cooling rate is impracticably high.");
      std::ostream::operator<<(this_18,(_func_ostream_ptr_ostream_ptr *)poVar9);
      uVar10 = extraout_ECX_33;
    }
    bVar8 = false;
    pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar10);
    pdVar14 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_34);
    *pdVar17 = (1.0 / *pdVar14) * __tempStep;
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_35);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_19,uVar10);
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_36);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_20,uVar10);
    uVar10 = std::
             vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
             ::operator[](extraout_ECX_37);
    std::
    vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
    ::resize(this_21,uVar10);
    pdVar17 = extraout_ECX_38;
    for (iStack_186d60 = 0; iStack_186d60 < _numPhasePre; iStack_186d60 = iStack_186d60 + 1) {
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[]((uint)pdVar17);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_39);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_40);
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[](extraout_ECX_41);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_42);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_43);
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
      pvVar11 = (vector<double,std::allocator<double>> *)
                std::vector<int,std::allocator<int>>::operator[](extraout_ECX_44);
      std::
      vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
      ::operator[](extraout_ECX_45);
      uVar10 = std::
               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
               ::operator[](extraout_ECX_46);
      std::vector<double,std::allocator<double>>::resize(pvVar11,uVar10);
      dStack_186d9c = 0.0;
      dStack_186da4 = 0.0;
      iStack_186e20 = 0;
      pdVar17 = extraout_ECX_47;
      while (piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pdVar17),
            pdVar17 = extraout_ECX_48, iStack_186e20 < *piVar13) {
        bVar6 = true;
        local_1e = false;
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[]((uint)extraout_ECX_48);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_49);
        puVar16 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_50);
        *puVar16 = 0;
        puVar18 = (undefined4 *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_51);
        uStack_186e2c = 0;
        std::vector<double,std::allocator<double>>::resize
                  (this_22,(uint)aaStack_186a4c,(double *)*puVar18);
        puVar18 = (undefined4 *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_52);
        uStack_186e34 = 0;
        std::vector<double,std::allocator<double>>::resize
                  (this_23,(uint)aaStack_186e0c,(double *)*puVar18);
        iStack_186e38 = 0;
        pdVar17 = extraout_ECX_53;
        while( true ) {
          piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pdVar17);
          pdVar17 = extraout_ECX_54;
          if (*piVar13 <= iStack_186e38) goto LAB_00432b93;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)extraout_ECX_54);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_55);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_56);
          *puVar16 = 0;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_57);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_58);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_59);
          *puVar16 = 0;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_60);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_61);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_62);
          *puVar16 = 0;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_63);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_64);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_65);
          *puVar16 = 0;
          if (bVar6) {
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_66);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_67);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_68);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_69);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_70);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_71);
            puVar20 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_72);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_73);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_74);
            puVar21 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_75);
            param_1 = (char *)*puVar19;
            fVar28 = (float10)GetNG(local_1e,(double)CONCAT44((int)*puVar20,
                                                              (int)((ulonglong)*puVar21 >> 0x20)),
                                    (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                    (double)CONCAT44((int)*puVar16,
                                                     (int)((ulonglong)*puVar19 >> 0x20)),
                                    (double)CONCAT44(in_stack_00000014,
                                                     (int)((ulonglong)*puVar16 >> 0x20)));
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_76);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_77);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_78);
            *pdVar17 = (double)fVar28;
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_79);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_80);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_81);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_82);
            dVar1 = *pdVar17;
            dVar2 = *pdVar14;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_83);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_84);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_85);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_86);
            if (*pdVar17 * *pdVar14 < dVar1 * dVar2) {
              local_1e = true;
            }
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)pdVar17);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_87);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_88);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_89);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_90);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_91);
            puVar20 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_92);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_93);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_94);
            puVar21 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_95);
            param_1 = (char *)*puVar19;
            fVar28 = (float10)GetNG(false,(double)CONCAT44((int)*puVar20,
                                                           (int)((ulonglong)*puVar21 >> 0x20)),
                                    (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                    (double)CONCAT44((int)*puVar16,
                                                     (int)((ulonglong)*puVar19 >> 0x20)),
                                    (double)CONCAT44(in_stack_00000014,
                                                     (int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186d7c = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_96);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_97);
            dStack_186d8c = *pdVar17;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_98);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_99);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00100);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00101);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00102);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00103);
            puVar20 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00104);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00105);
            puVar21 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00106);
            uVar29 = (undefined4)*puVar16;
            param_1 = (char *)*puVar19;
            fVar28 = (float10)GetNG(true,(double)CONCAT44((int)*puVar20,
                                                          (int)((ulonglong)*puVar21 >> 0x20)),
                                    (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                    (double)CONCAT44(uVar29,(int)((ulonglong)*puVar19 >> 0x20)),
                                    (double)CONCAT44(in_stack_00000014,
                                                     (int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186d84 = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00107);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00108);
            dStack_186d94 = *pdVar17 - 1.0;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00109);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00110);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00111);
            param_1 = (char *)*puVar16;
            fVar28 = (float10)GetX(false,(double)CONCAT44((int)*puVar19,
                                                          (int)((ulonglong)dStack_186d7c >> 0x20)),
                                   (double)CONCAT44(param_1,(int)((ulonglong)*puVar19 >> 0x20)),
                                   (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00112);
            *pdVar17 = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00113);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00114);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00115);
            param_1 = (char *)*puVar16;
            fVar28 = (float10)GetX(true,(double)CONCAT44((int)*puVar19,
                                                         (int)((ulonglong)dStack_186d84 >> 0x20)),
                                   (double)CONCAT44(param_1,(int)((ulonglong)*puVar19 >> 0x20)),
                                   (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00116);
            *pdVar17 = (double)fVar28;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00117);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00118);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00119);
            pdVar22 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00120);
            *pdVar17 = *pdVar14 * *pdVar22;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
            dStack_186d9c = *pdVar17;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00121);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00122);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00123);
            pdVar22 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00124);
            *pdVar17 = *pdVar14 * *pdVar22;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
            dStack_186da4 = *pdVar17;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00125);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00126);
            if (*pdVar17 < *pdVar14) {
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00127);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00128);
              puVar16 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00129);
              puVar19 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00130);
              *puVar16 = *puVar19;
              pdVar17 = extraout_ECX_x00131;
            }
            else {
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00127);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00132);
              pdVar17 = (double *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00133);
              pdVar14 = (double *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00134);
              *pdVar17 = *pdVar14;
            }
            bVar6 = false;
          }
          else {
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_66);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00135);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00136);
            dStack_186dbc = *pdVar17 / *pdVar14;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00137);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00138);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00139);
            dStack_186dc4 = *pdVar17 / *pdVar14;
            if (1.0 <= dStack_186dbc) {
              dStack_186dbc = 0.999999;
            }
            if (1.0 <= dStack_186dc4) {
              dStack_186dc4 = 0.999999;
            }
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[]((uint)pdVar17);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00140);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00141);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00142);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00143);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00144);
            puVar20 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00145);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00146);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00147);
            puVar21 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00148);
            param_1 = (char *)*puVar19;
            fVar28 = (float10)GetNG(false,(double)CONCAT44((int)*puVar20,
                                                           (int)((ulonglong)*puVar21 >> 0x20)),
                                    (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                    (double)CONCAT44((int)*puVar16,
                                                     (int)((ulonglong)*puVar19 >> 0x20)),
                                    (double)CONCAT44(in_stack_00000014,
                                                     (int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186d7c = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00149);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00150);
            dStack_186d8c = *pdVar17;
            fVar28 = (float10)revN(dStack_186d8c);
            dStack_186dcc = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00151);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00152);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00153);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00154);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00155);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00156);
            puVar20 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00157);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00158);
            puVar21 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00159);
            uVar29 = (undefined4)*puVar16;
            param_1 = (char *)*puVar19;
            fVar28 = (float10)GetNG(true,(double)CONCAT44((int)*puVar20,
                                                          (int)((ulonglong)*puVar21 >> 0x20)),
                                    (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                    (double)CONCAT44(uVar29,(int)((ulonglong)*puVar19 >> 0x20)),
                                    (double)CONCAT44(in_stack_00000014,
                                                     (int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186d84 = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00160);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00161);
            dStack_186d94 = *pdVar17 - 1.0;
            fVar28 = (float10)revN(dStack_186d94);
            dStack_186dd4 = (double)fVar28;
            if (0.0 < dStack_186d7c) {
              log();
              fVar28 = (float10)pow();
              dStack_186dac = (double)fVar28;
              uVar10 = extraout_ECX_x00163;
            }
            else {
              dStack_186dac = 0.0;
              uVar10 = extraout_ECX_x00162;
            }
            if (0.0 < dStack_186d84) {
              log();
              fVar28 = (float10)pow();
              dStack_186db4 = (double)fVar28;
              uVar10 = extraout_ECX_x00164;
            }
            else {
              dStack_186db4 = 0.0;
            }
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](uVar10);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00165);
            param_1 = (char *)*puVar16;
            fVar28 = (float10)GetX(false,(double)CONCAT44(SUB84(dStack_186dac,0),
                                                          (int)((ulonglong)dStack_186d7c >> 0x20)),
                                   (double)CONCAT44(param_1,(int)((ulonglong)dStack_186dac >> 0x20))
                                   ,(double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186ddc = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00166);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00167);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00168);
            param_1 = (char *)*puVar16;
            fVar28 = (float10)GetX(false,(double)CONCAT44(SUB84(*pdVar17 + dStack_186dac,0),
                                                          (int)((ulonglong)dStack_186d7c >> 0x20)),
                                   (double)CONCAT44(param_1,(int)((ulonglong)
                                                                  (*pdVar17 + dStack_186dac) >> 0x20
                                                                 )),
                                   (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186de4 = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00169);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00170);
            param_1 = (char *)*puVar16;
            fVar28 = (float10)GetX(true,(double)CONCAT44(SUB84(dStack_186db4,0),
                                                         (int)((ulonglong)dStack_186d84 >> 0x20)),
                                   (double)CONCAT44(param_1,(int)((ulonglong)dStack_186db4 >> 0x20))
                                   ,(double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186dec = (double)fVar28;
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00171);
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00172);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00173);
            param_1 = (char *)*puVar16;
            fVar28 = (float10)GetX(true,(double)CONCAT44(SUB84(*pdVar17 + dStack_186db4,0),
                                                         (int)((ulonglong)dStack_186d84 >> 0x20)),
                                   (double)CONCAT44(param_1,(int)((ulonglong)
                                                                  (*pdVar17 + dStack_186db4) >> 0x20
                                                                 )),
                                   (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
            dStack_186df4 = (double)fVar28;
            dStack_186d9c = (dStack_186d9c + dStack_186de4) - dStack_186ddc;
            dStack_186da4 = (dStack_186da4 + dStack_186df4) - dStack_186dec;
            if (1.0 <= dStack_186d9c) {
              dStack_186d9c = 0.999999;
            }
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00174);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00175);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00176);
            *pdVar17 = *pdVar14 * dStack_186d9c;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00177);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00178);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00179);
            *pdVar17 = *pdVar14 * dStack_186da4;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00180);
            if (*pdVar17 < *pdVar14) {
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00181);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00182);
              puVar16 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00183);
              puVar19 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00184);
              *puVar16 = *puVar19;
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00185);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00186);
              pdVar17 = (double *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00187);
              pdVar14 = (double *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00188);
              *pdVar17 = *pdVar14;
            }
            else {
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00181);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00189);
              puVar16 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00190);
              puVar19 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00191);
              *puVar16 = *puVar19;
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00192);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00193);
              puVar16 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00194);
              puVar19 = (undefined8 *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00195);
              *puVar16 = *puVar19;
              pdVar17 = extraout_ECX_x00196;
            }
          }
          if (0 < iStack_186e38) break;
LAB_00430e2c:
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)pdVar17);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00201);
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00202);
          if (__percentage <= *pdVar17 * *(double *)(iStack_186d60 * 8 + _matrixMF))
          goto LAB_00430e9d;
          iStack_186e38 = iStack_186e38 + 1;
        }
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[]((uint)pdVar17);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_x00197);
        pdVar17 = (double *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00198);
        if (*pdVar17 * *(double *)(iStack_186d60 * 8 + _matrixMF) < __percentage) goto LAB_00430e2c;
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[]((uint)pdVar17);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_x00199);
        pdVar17 = (double *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00200);
        if (__percentage <= *pdVar17 * *(double *)(iStack_186d60 * 8 + _matrixMF))
        goto LAB_00430e2c;
LAB_00430e9d:
        bVar8 = true;
        dStack_186e44 = 0.0;
        dStack_186e4c = 0.0;
        if (0 < iStack_186e38) {
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)pdVar17);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00203);
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00204);
          dStack_186e44 = *pdVar17 * *(double *)(iStack_186d60 * 8 + _matrixMF);
        }
        std::
        vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
        ::operator[]((uint)pdVar17);
        std::
        vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
        ::operator[](extraout_ECX_x00205);
        pdVar17 = (double *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00206);
        dStack_186e4c = *pdVar17 * *(double *)(iStack_186d60 * 8 + _matrixMF);
        if ((dStack_186e44 <= 0.0) || (dStack_186e4c - dStack_186e44 <= 0.0)) {
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)pdVar17);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00321);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00322);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00323);
          puVar19 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00324);
          *puVar16 = *puVar19;
          goto LAB_0043289c;
        }
        iStack_186e50 = 10;
        std::allocator<double>::allocator();
        uStack_186e74 = 0;
        std::vector<double,std::allocator<double>>::vector
                  ((uint)auStack_186e1c,(double *)(iStack_186e50 * 10 + 1),
                   (allocator *)&uStack_186e74);
        std::allocator<double>::~allocator(this_24);
        std::vector<double,std::allocator<double>>::vector(this_25,(uint)auStack_186e6c);
        std::vector<double,std::allocator<double>>::vector(this_26,(uint)auStack_186e8c);
        std::vector<double,std::allocator<double>>::vector(this_27,(uint)auStack_186e9c);
        std::vector<double,std::allocator<double>>::vector(this_28,(uint)auStack_186eac);
        std::vector<double,std::allocator<double>>::vector(this_29,(uint)auStack_186ebc);
        std::vector<double,std::allocator<double>>::vector(this_30,(uint)auStack_186ecc);
        dStack_186ed4 = dStack_186d9c - (dStack_186de4 - dStack_186ddc);
        dStack_186edc = dStack_186da4 - (dStack_186df4 - dStack_186dec);
        puVar16 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00207);
        puVar19 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00208);
        *puVar16 = *puVar19;
        puVar16 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00209);
        puVar19 = (undefined8 *)
                  std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00210);
        *puVar16 = *puVar19;
        pvVar11 = extraout_ECX_x00211;
        for (iStack_186f00 = 0; iStack_186f00 < iStack_186e50 * 10 + 1;
            iStack_186f00 = iStack_186f00 + 1) {
          pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00212);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00213);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00214);
          pdVar22 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00215);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00216);
          pdVar23 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00217);
          *pdVar17 = *pdVar14 +
                     (double)iStack_186f00 * ((*pdVar22 - *pdVar23) / (double)iStack_186e50);
          if (iStack_186f00 < iStack_186e50 + 1) {
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar22);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00218);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00219);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00220);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00221);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00222);
            pdVar22 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00223);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00224);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00225);
            pdVar23 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00226);
            *pdVar17 = *pdVar14 +
                       (double)iStack_186f00 * ((*pdVar22 - *pdVar23) / (double)iStack_186e50);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar22);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00227);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00228);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00229);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00230);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00231);
            pdVar22 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00232);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00233);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00234);
            pdVar23 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00235);
            *pdVar17 = *pdVar14 +
                       (double)iStack_186f00 * ((*pdVar22 - *pdVar23) / (double)iStack_186e50);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar22);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00236);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00237);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00238);
            pvVar11 = (vector<double,std::allocator<double>> *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00239);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00240);
            pdVar22 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00241);
            *pdVar17 = *pdVar14 +
                       (double)iStack_186f00 *
                       ((*(double *)pvVar11 - *pdVar22) / (double)iStack_186e50);
          }
          else {
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar22);
            fVar28 = (float10)dNucCalc(iStack_186d60,iStack_186e20,*pdVar17);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00242);
            *pdVar17 = (double)fVar28;
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00243);
            fVar28 = (float10)dGrowthCalc(iStack_186d60,iStack_186e20,*pdVar17);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00244);
            *pdVar17 = (double)fVar28;
            std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00245);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00246);
            std::vector<double,std::allocator<double>>::vector(avStack_186f1c);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00247);
            std::vector<double,std::allocator<double>>::vector(avStack_186f2c);
            fVar28 = (float10)dLinInter();
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00248);
            *pdVar17 = (double)fVar28;
            std::vector<double,std::allocator<double>>::~vector(this_31);
            std::vector<double,std::allocator<double>>::~vector(this_32);
            pvVar11 = extraout_ECX_x00249;
          }
        }
        for (iStack_186f00 = 1; iStack_186f00 < iStack_186e50 * 10 + 1;
            iStack_186f00 = iStack_186f00 + 1) {
          pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00250);
          dStack_186dbc = *pdVar17 / *pdVar14;
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00251);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00252);
          dStack_186dc4 = *pdVar17 / *pdVar14;
          if (1.0 <= dStack_186dbc) {
            dStack_186dbc = 0.999999;
          }
          if (1.0 <= dStack_186dc4) {
            dStack_186dc4 = 0.999999;
          }
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[]((uint)pdVar17);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00253);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00254);
          puVar19 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00255);
          puVar20 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00256);
          puVar21 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00257);
          param_1 = (char *)*puVar19;
          fVar28 = (float10)GetNG(false,(double)CONCAT44((int)*puVar20,
                                                         (int)((ulonglong)*puVar21 >> 0x20)),
                                  (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                  (double)CONCAT44((int)*puVar16,(int)((ulonglong)*puVar19 >> 0x20))
                                  ,(double)CONCAT44(in_stack_00000014,
                                                    (int)((ulonglong)*puVar16 >> 0x20)));
          dStack_186d7c = (double)fVar28;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00258);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00259);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00260);
          puVar19 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00261);
          puVar20 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00262);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00263);
          puVar21 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00264);
          uVar29 = (undefined4)*puVar16;
          param_1 = (char *)*puVar19;
          fVar28 = (float10)GetNG(true,(double)CONCAT44((int)*puVar20,
                                                        (int)((ulonglong)*puVar21 >> 0x20)),
                                  (double)CONCAT44(param_1,(int)((ulonglong)*puVar20 >> 0x20)),
                                  (double)CONCAT44(uVar29,(int)((ulonglong)*puVar19 >> 0x20)),
                                  (double)CONCAT44(in_stack_00000014,
                                                   (int)((ulonglong)*puVar16 >> 0x20)));
          dStack_186d84 = (double)fVar28;
          if (0.0 < dStack_186d7c) {
            log();
            fVar28 = (float10)pow();
            dStack_186dac = (double)fVar28;
            uVar10 = extraout_ECX_x00266;
          }
          else {
            dStack_186dac = 0.0;
            uVar10 = extraout_ECX_x00265;
          }
          if (0.0 < dStack_186d84) {
            log();
            fVar28 = (float10)pow();
            dStack_186db4 = (double)fVar28;
            uVar10 = extraout_ECX_x00267;
          }
          else {
            dStack_186db4 = 0.0;
          }
          std::vector<double,std::allocator<double>>::operator[](uVar10);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00268);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00269);
          uVar10 = std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00270);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00271);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00272);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](uVar10);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00273);
          param_1 = (char *)*puVar16;
          fVar28 = (float10)GetX(false,(double)CONCAT44(SUB84(dStack_186dac,0),
                                                        (int)((ulonglong)dStack_186d7c >> 0x20)),
                                 (double)CONCAT44(param_1,(int)((ulonglong)dStack_186dac >> 0x20)),
                                 (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
          dStack_186ee4 = (double)fVar28;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00274);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00275);
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00276);
          dVar1 = *pdVar17 / (double)iStack_186e50 + dStack_186dac;
          param_1 = (char *)*puVar16;
          fVar28 = (float10)GetX(false,(double)CONCAT44(SUB84(dVar1,0),
                                                        (int)((ulonglong)dStack_186d7c >> 0x20)),
                                 (double)CONCAT44(param_1,(int)((ulonglong)dVar1 >> 0x20)),
                                 (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
          dStack_186eec = (double)fVar28;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00277);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00278);
          param_1 = (char *)*puVar16;
          fVar28 = (float10)GetX(true,(double)CONCAT44(SUB84(dStack_186db4,0),
                                                       (int)((ulonglong)dStack_186d84 >> 0x20)),
                                 (double)CONCAT44(param_1,(int)((ulonglong)dStack_186db4 >> 0x20)),
                                 (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
          dStack_186ef4 = (double)fVar28;
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00279);
          puVar16 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00280);
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00281);
          dVar1 = *pdVar17 / (double)iStack_186e50 + dStack_186db4;
          param_1 = (char *)*puVar16;
          fVar28 = (float10)GetX(true,(double)CONCAT44(SUB84(dVar1,0),
                                                       (int)((ulonglong)dStack_186d84 >> 0x20)),
                                 (double)CONCAT44(param_1,(int)((ulonglong)dVar1 >> 0x20)),
                                 (double)CONCAT44(uVar29,(int)((ulonglong)*puVar16 >> 0x20)));
          dStack_186efc = (double)fVar28;
          dStack_186ed4 = (dStack_186ed4 + dStack_186eec) - dStack_186ee4;
          dStack_186edc = (dStack_186edc + dStack_186efc) - dStack_186ef4;
          if (1.0 <= dStack_186ed4) {
            dStack_186ed4 = 0.999999;
          }
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00282);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00283);
          *pdVar17 = *pdVar14 * dStack_186ed4;
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00284);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00285);
          *pdVar17 = *pdVar14 * dStack_186edc;
          pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00286);
          if (*pdVar17 < *pdVar14) {
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00287);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00288);
            *puVar16 = *puVar19;
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00289);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00290);
            *puVar16 = *puVar19;
          }
          else {
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00287);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00291);
            *puVar16 = *puVar19;
            puVar16 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00292);
            puVar19 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00293);
            *puVar16 = *puVar19;
            puVar16 = extraout_ECX_x00294;
          }
          pvVar11 = (vector<double,std::allocator<double>> *)
                    std::vector<double,std::allocator<double>>::operator[]((uint)puVar16);
          if ((__percentage <= *(double *)pvVar11 * *(double *)(iStack_186d60 * 8 + _matrixMF)) &&
             (pvVar11 = (vector<double,std::allocator<double>> *)
                        std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11),
             *(double *)pvVar11 * *(double *)(iStack_186d60 * 8 + _matrixMF) < __percentage)) {
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pvVar11);
            dVar1 = *pdVar17;
            dVar2 = *(double *)(iStack_186d60 * 8 + _matrixMF);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
            dVar5 = *pdVar17 * *(double *)(iStack_186d60 * 8 + _matrixMF);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
            pdVar14 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00295);
            dVar3 = *pdVar17;
            dVar4 = *pdVar14;
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00296);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00297);
            pvVar11 = (vector<double,std::allocator<double>> *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00298);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00299);
            *(double *)pvVar11 =
                 *pdVar17 - (dVar5 - __percentage) * ((dVar3 - dVar4) / (dVar5 - dVar1 * dVar2));
            if (0 < iStack_186d68) {
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[]((uint)pvVar11);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00300);
              pdVar17 = (double *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00301);
              std::
              vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
              ::operator[](extraout_ECX_x00302);
              std::
              vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
              ::operator[](extraout_ECX_x00303);
              pdVar14 = (double *)
                        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00304);
              pvVar11 = extraout_ECX_x00305;
              if (*pdVar14 < *pdVar17) {
                std::
                vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                ::operator[]((uint)extraout_ECX_x00305);
                std::
                vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                ::operator[](extraout_ECX_x00306);
                pdVar17 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_x00307);
                if ((*pdVar17 != 0.0) || (pvVar11 = extraout_ECX_x00308, NAN(*pdVar17))) {
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[]((uint)extraout_ECX_x00308);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00309);
                  puVar16 = (undefined8 *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_x00310);
                  std::
                  vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
                  ::operator[](extraout_ECX_x00311);
                  std::
                  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                  ::operator[](extraout_ECX_x00312);
                  puVar19 = (undefined8 *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_x00313);
                  *puVar16 = *puVar19;
                  pvVar11 = extraout_ECX_x00314;
                }
              }
            }
            break;
          }
          if ((0 < iStack_186d68) && (iStack_186e50 * 10 == iStack_186f00)) {
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[]((uint)pvVar11);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00315);
            pvVar11 = (vector<double,std::allocator<double>> *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00316);
            std::
            vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
            ::operator[](extraout_ECX_x00317);
            std::
            vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
            ::operator[](extraout_ECX_x00318);
            pdVar17 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00319);
            *(double *)pvVar11 = *pdVar17;
          }
        }
        std::vector<double,std::allocator<double>>::~vector(pvVar11);
        std::vector<double,std::allocator<double>>::~vector(this_33);
        std::vector<double,std::allocator<double>>::~vector(this_34);
        std::vector<double,std::allocator<double>>::~vector(this_35);
        std::vector<double,std::allocator<double>>::~vector(this_36);
        std::vector<double,std::allocator<double>>::~vector(this_37);
        std::vector<double,std::allocator<double>>::~vector(this_38);
        puVar16 = extraout_ECX_x00320;
LAB_0043289c:
        if (iStack_186d68 == 0) {
LAB_004329ac:
          aiStack_186a2c[(iStack_186d68 * 100 + iStack_186d60) * 4 + iStack_186e20] = 1;
          std::
          vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
          ::operator[]((uint)puVar16);
          piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_x00332);
          std::
          vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
          ::operator[](extraout_ECX_x00333);
          piVar25 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_x00334);
          *piVar13 = *piVar25 + 1;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_x00335);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00336);
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00337);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_x00338);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00339);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00340);
          dVar1 = __dTa - *pdVar14;
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00341);
          *pdVar17 = dVar1 / *pdVar14;
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)pdVar17);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00342);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00343);
          pdVar17 = extraout_ECX_x00344;
          if (*pdVar14 <= 0.0) {
            aiStack_186a2c[(iStack_186d68 * 100 + iStack_186d60) * 4 + iStack_186e20] = 0;
          }
        }
        else {
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[]((uint)puVar16);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00325);
          pdVar17 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00326);
          std::
          vector<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>,std::allocator<std::vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>>>
          ::operator[](extraout_ECX_x00327);
          std::
          vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
          ::operator[](extraout_ECX_x00328);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00329);
          puVar16 = extraout_ECX_x00330;
          if (*pdVar17 - *pdVar14 <= 100.0) goto LAB_004329ac;
          poVar9 = std::operator<<((ostream *)&std::cout,"The cooling rate interval is too big!");
          poVar9 = std::operator<<(poVar9,"   m= ");
          p_Var24 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_39,(int)poVar9);
          std::ostream::operator<<(this_40,p_Var24);
          bVar8 = false;
          pdVar17 = extraout_ECX_x00331;
        }
LAB_00432b93:
        if (((!bVar8) &&
            (aiStack_186a2c[(iStack_186d68 * 100 + iStack_186d60) * 4 + iStack_186e20] == 0)) &&
           (local_24 == 0)) break;
        iStack_186e20 = iStack_186e20 + 1;
      }
      if ((!bVar8) && (local_24 == 0)) break;
    }
    if ((!bVar8) && (iStack_186d68 + local_24 < 1000)) {
      local_24 = local_24 + 1;
      for (iStack_186f00 = iStack_186d68; iStack_186f00 < 1000; iStack_186f00 = iStack_186f00 + 1) {
        if ((iStack_186f00 == iStack_186d68) && (iStack_186d68 == 0)) {
          pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00345);
          *pdVar17 = *pdVar14 / 10.0;
          pdVar17 = extraout_ECX_x00346;
        }
        else if ((iStack_186f00 == iStack_186d68) && (iStack_186d68 != 0)) {
          pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00347);
          *pdVar17 = (0.5 / (double)local_24 + 1.0) * *pdVar14;
        }
        else {
          pdVar17 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pdVar17);
          pdVar14 = (double *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_x00348);
          *pdVar17 = *pdVar14 * 1.25;
          pdVar17 = extraout_ECX_x00349;
        }
      }
      for (iStack_186f00 = 0; iStack_186f00 < _numPhasePre; iStack_186f00 = iStack_186f00 + 1) {
        iStack_186e50 = 0;
        while (piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pdVar17),
              pdVar17 = extraout_ECX_x00350, iStack_186e50 < *piVar13) {
          if (aiStack_186a2c[(iStack_186d68 * 100 + iStack_186f00) * 4 + iStack_186e50] == 1) {
            std::
            vector<std::vector<int,std::allocator<int>>,std::allocator<std::vector<int,std::allocator<int>>>>
            ::operator[]((uint)extraout_ECX_x00350);
            piVar13 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_x00351);
            *piVar13 = *piVar13 + -1;
            pdVar17 = extraout_ECX_x00352;
          }
          iStack_186e50 = iStack_186e50 + 1;
        }
      }
      iStack_186d68 = iStack_186d68 + -1;
    }
    iStack_186d68 = iStack_186d68 + 1;
  } while( true );
}

