// rea decompile_all
// name: calculateCCT
// address: 0x404718
// body: available
// range: 0x404718-0x404992 inclusive
// range: 0x4049aa-0x4049c6 inclusive
// range: 0x4049f4-0x404e5c inclusive
// range: 0x404e80-0x404eb9 inclusive
// range: 0x404ecd-0x404f0c inclusive
// range: 0x404f20-0x404fa5 inclusive
// range: 0x404fb9-0x404ff8 inclusive
// range: 0x40500c-0x40504b inclusive
// range: 0x40505f-0x40509e inclusive
// range: 0x4050b2-0x4050f1 inclusive
// range: 0x405105-0x405144 inclusive
// range: 0x405158-0x405225 inclusive
// range: 0x405239-0x405278 inclusive
// range: 0x40528c-0x4052cb inclusive
// range: 0x4052df-0x406fd7 inclusive
// range: 0x4070f1-0x40710a inclusive
// range: 0x407125-0x40713e inclusive
// range: 0x407159-0x407172 inclusive
// range: 0x40718d-0x4071a6 inclusive
// range: 0x4071c1-0x4071da inclusive
// range: 0x4071f5-0x40720e inclusive
// range: 0x407229-0x407242 inclusive
// range: 0x40725d-0x407276 inclusive
// range: 0x407291-0x4072aa inclusive
// range: 0x4072c5-0x4072de inclusive
// range: 0x4072f9-0x407312 inclusive
// range: 0x40732a-0x407340 inclusive
// range: 0x40736e-0x40739b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* calculateCCT() */

void calculateCCT(void)

{
  int iVar1;
  double dVar2;
  double dVar3;
  char cVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  double *pdVar12;
  int *piVar13;
  double *pdVar14;
  undefined8 *puVar15;
  sentry *psVar16;
  undefined4 extraout_ECX;
  vector<double,std::allocator<double>> *this;
  vector<double,std::allocator<double>> *this_00;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  vector<double,std::allocator<double>> *this_01;
  undefined4 extraout_ECX_11;
  vector<double,std::allocator<double>> *this_02;
  undefined4 extraout_ECX_12;
  vector<double,std::allocator<double>> *this_03;
  undefined4 extraout_ECX_13;
  vector<double,std::allocator<double>> *this_04;
  undefined4 extraout_ECX_14;
  vector<double,std::allocator<double>> *this_05;
  undefined4 extraout_ECX_15;
  vector<double,std::allocator<double>> *this_06;
  undefined4 extraout_ECX_16;
  vector<double,std::allocator<double>> *this_07;
  undefined4 extraout_ECX_17;
  vector<double,std::allocator<double>> *this_08;
  undefined4 extraout_ECX_18;
  vector<double,std::allocator<double>> *this_09;
  vector<double,std::allocator<double>> *this_10;
  vector<double,std::allocator<double>> *this_11;
  vector<double,std::allocator<double>> *this_12;
  undefined4 extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  undefined4 extraout_ECX_33;
  undefined4 extraout_ECX_34;
  undefined4 extraout_ECX_35;
  undefined4 extraout_ECX_36;
  undefined4 extraout_ECX_37;
  undefined4 extraout_ECX_38;
  undefined4 extraout_ECX_39;
  undefined4 extraout_ECX_40;
  undefined4 extraout_ECX_41;
  undefined4 extraout_ECX_42;
  undefined4 extraout_ECX_43;
  undefined4 extraout_ECX_44;
  undefined4 extraout_ECX_45;
  undefined4 extraout_ECX_46;
  undefined4 extraout_ECX_47;
  undefined4 extraout_ECX_48;
  undefined4 extraout_ECX_49;
  undefined4 extraout_ECX_50;
  undefined4 extraout_ECX_51;
  undefined4 extraout_ECX_52;
  undefined4 extraout_ECX_53;
  undefined4 extraout_ECX_54;
  undefined4 extraout_ECX_55;
  undefined4 extraout_ECX_56;
  ostream *this_13;
  ostream *this_14;
  undefined4 extraout_ECX_57;
  undefined4 extraout_ECX_58;
  undefined4 extraout_ECX_59;
  undefined4 extraout_ECX_60;
  undefined4 extraout_ECX_61;
  undefined4 extraout_ECX_62;
  undefined4 extraout_ECX_63;
  undefined4 extraout_ECX_64;
  undefined4 extraout_ECX_65;
  undefined4 extraout_ECX_66;
  undefined4 extraout_ECX_67;
  undefined4 extraout_ECX_68;
  undefined4 extraout_ECX_69;
  undefined4 extraout_ECX_70;
  undefined4 extraout_ECX_71;
  undefined4 extraout_ECX_72;
  undefined4 extraout_ECX_73;
  undefined4 extraout_ECX_74;
  undefined4 extraout_ECX_75;
  undefined4 extraout_ECX_76;
  undefined4 extraout_ECX_77;
  undefined4 extraout_ECX_78;
  undefined4 extraout_ECX_79;
  undefined4 extraout_ECX_80;
  undefined4 extraout_ECX_81;
  undefined4 extraout_ECX_82;
  undefined4 extraout_ECX_83;
  undefined4 extraout_ECX_84;
  undefined4 extraout_ECX_85;
  undefined4 extraout_ECX_86;
  undefined4 extraout_ECX_87;
  undefined4 extraout_ECX_88;
  undefined4 extraout_ECX_89;
  undefined4 extraout_ECX_90;
  uint uVar17;
  undefined4 extraout_ECX_91;
  undefined4 extraout_ECX_92;
  undefined4 extraout_ECX_93;
  undefined4 extraout_ECX_94;
  undefined4 extraout_ECX_95;
  undefined4 extraout_ECX_96;
  undefined4 extraout_ECX_97;
  undefined4 extraout_ECX_98;
  undefined4 extraout_ECX_99;
  undefined4 extraout_ECX_x00100;
  undefined4 extraout_ECX_x00101;
  ostream *this_15;
  ostream *this_16;
  undefined4 extraout_ECX_x00102;
  ofstream *poVar18;
  undefined4 extraout_ECX_x00103;
  undefined4 extraout_ECX_x00104;
  undefined4 extraout_ECX_x00105;
  undefined4 extraout_ECX_x00106;
  undefined4 extraout_ECX_x00107;
  ofstream *extraout_ECX_x00108;
  undefined4 extraout_ECX_x00109;
  ofstream *extraout_ECX_x00110;
  undefined4 extraout_ECX_x00111;
  undefined4 extraout_ECX_x00112;
  undefined4 extraout_ECX_x00113;
  ofstream *extraout_ECX_x00114;
  undefined4 extraout_ECX_x00115;
  undefined4 extraout_ECX_x00116;
  undefined4 extraout_ECX_x00117;
  undefined4 extraout_ECX_x00118;
  undefined4 extraout_ECX_x00119;
  ofstream *extraout_ECX_x00120;
  undefined4 extraout_ECX_x00121;
  ofstream *extraout_ECX_x00122;
  undefined4 extraout_ECX_x00123;
  undefined4 extraout_ECX_x00124;
  undefined4 extraout_ECX_x00125;
  ofstream *extraout_ECX_x00126;
  undefined4 extraout_ECX_x00127;
  undefined4 extraout_ECX_x00128;
  undefined4 extraout_ECX_x00129;
  undefined4 extraout_ECX_x00130;
  undefined4 extraout_ECX_x00131;
  ofstream *extraout_ECX_x00132;
  undefined4 extraout_ECX_x00133;
  ofstream *extraout_ECX_x00134;
  undefined4 extraout_ECX_x00135;
  undefined4 extraout_ECX_x00136;
  undefined4 extraout_ECX_x00137;
  ofstream *extraout_ECX_x00138;
  ofstream *extraout_ECX_x00139;
  ofstream *extraout_ECX_x00140;
  ofstream *extraout_ECX_x00141;
  ofstream *extraout_ECX_x00142;
  ofstream *extraout_ECX_x00143;
  vector<double,std::allocator<double>> *this_17;
  vector<double,std::allocator<double>> *this_18;
  vector<double,std::allocator<double>> *this_19;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_20;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_21;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_22;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_23;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_24;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_25;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_26;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_27;
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  *this_28;
  char *pcVar19;
  float10 fVar20;
  float10 fVar21;
  undefined1 auStackY_88c [128];
  int *piVar22;
  undefined4 uVar23;
  code *pcVar24;
  undefined *puVar25;
  int local_7a8;
  int local_790;
  code *local_77c;
  int local_778;
  int local_768;
  int local_758;
  int local_744;
  int local_740;
  int local_6f0;
  int local_6e8;
  int local_6d8;
  int local_6c8;
  double local_684;
  int local_664;
  undefined8 local_644;
  undefined8 local_63c;
  undefined8 local_634;
  undefined8 local_62c;
  undefined8 local_624;
  undefined8 local_61c;
  undefined8 local_614;
  undefined8 local_60c;
  undefined8 local_604;
  undefined8 local_5fc;
  undefined8 local_5f4;
  undefined8 local_5ec;
  undefined4 local_5e0;
  undefined4 local_5dc;
  code *local_5c8;
  undefined *local_5c4;
  undefined1 *local_5c0;
  undefined *local_5bc;
  undefined1 *local_5b8;
  sentry local_5ac [255];
  sentry sStack_4ad;
  char local_4ac [3];
  undefined4 auStack_4a9 [2];
  undefined1 auStack_4a1 [517];
  int local_29c [4];
  int local_28c [4];
  int local_27c [4];
  int local_26c [4];
  int local_25c [4];
  int local_24c [4];
  int local_23c [4];
  int local_22c [4];
  int local_21c [4];
  int local_20c [4];
  double local_1fc [56];
  int local_3c [4];
  int local_2c [4];
  undefined1 local_1c [12];
  
  local_5b8 = auStackY_88c + 0x80;
  local_5c8 = ___gxx_personality_sj0;
  local_5c4 = &DAT_0044bf40;
  local_5c0 = local_1c;
  local_5bc = &DAT_00406fd8;
  __Unwind_SjLj_Register(&local_5e0);
  dVar2 = __dStopTemp;
  if (__dStopTemp < __TMs) {
    dVar2 = __TMs;
  }
  iVar1 = (int)ROUND(__startTemp - dVar2);
  local_5dc = 0xffffffff;
  pvVar8 = (void *)operator_new__(iVar1 << 3);
  pvVar9 = (void *)operator_new__((_limit + 1) * iVar1 * 8);
  pvVar10 = (void *)operator_new__((_limit + 1) * iVar1 * 8);
  pvVar11 = (void *)operator_new__((_limit + 1) * iVar1 * 8);
  local_664 = 0;
  if (_limit < 0x80000000) {
    do {
      local_5dc = 0xffffffff;
      pdVar12 = (double *)
                std::vector<double,std::allocator<double>>::operator[](local_664,&_x,local_664);
      IntegralCalc(*pdVar12,0.0);
      pdVar12 = (double *)
                std::vector<double,std::allocator<double>>::operator[](extraout_ECX,&_x,local_664);
      IntegralCalc(*pdVar12,__compo_factor);
      _I = 0;
      if (0 < iVar1) {
        do {
          *(double *)((int)pvVar8 + _I * 8) = (__startTemp - 1.0) - (double)_I;
          local_684 = 0.0;
          if (((local_664 == 0) && (dVar2 = *(double *)((int)pvVar8 + _I * 8), dVar2 < __TFs)) &&
             (__TMs <= dVar2)) {
            local_5dc = 0xffffffff;
            std::vector<double,std::allocator<double>>::vector(pvVar8,local_2c,&_dVeqF);
            local_5dc = 0x1b;
            std::vector<double,std::allocator<double>>::vector(local_3c,local_3c,&_dTempIn);
            local_5dc = 0x1a;
            fVar20 = dLinInter(local_2c,local_3c,local_2c,*(double *)((int)pvVar8 + _I * 8));
            local_684 = (double)fVar20;
            local_5dc = 0x1b;
            std::vector<double,std::allocator<double>>::~vector(this,local_3c);
            local_5dc = 0xffffffff;
            std::vector<double,std::allocator<double>>::~vector(this_00,local_2c);
            if (local_684 < 0.0) {
              local_684 = 0.0;
            }
            local_5dc = 0xffffffff;
            pdVar12 = (double *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_00,&_x,0);
            if (*pdVar12 <= local_684) {
              local_5dc = 0xffffffff;
              pdVar12 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_01,&_x,0);
              IntegralCalcF(__MF_Ferrite,*pdVar12 / local_684,0.0);
            }
          }
          local_5dc = 0xffffffff;
          calculateDiffusionF(*(double *)((int)pvVar8 + _I * 8));
          calculateDiffusionP(*(double *)((int)pvVar8 + _I * 8));
          calculateDiffusionB(*(double *)((int)pvVar8 + _I * 8));
          if (((local_664 != 0) || (dVar2 = *(double *)((int)pvVar8 + _I * 8), __TFs - 1.0 <= dVar2)
              ) || ((__TFs <= 0.0 || (dVar2 < __TMs)))) {
LAB_00404c39:
            *(undefined8 *)((int)pvVar9 + (local_664 * iVar1 + _I) * 8) = 0x46293e5939a08cea;
          }
          else {
            local_5dc = 0xffffffff;
            pdVar12 = (double *)std::vector<double,std::allocator<double>>::operator[](pvVar8,&_x,0)
            ;
            if (local_684 < *pdVar12) goto LAB_00404c39;
            local_5dc = 0xffffffff;
            fVar20 = (float10)timeCalc();
            *(double *)((int)pvVar9 + _I * 8) = (double)fVar20;
          }
          if ((__TPs - 1.0 <= *(double *)((int)pvVar8 + _I * 8)) || (__TPs <= 0.0)) {
            *(undefined8 *)((int)pvVar10 + (local_664 * iVar1 + _I) * 8) = 0x46293e5939a08cea;
          }
          else {
            local_5dc = 0xffffffff;
            fVar20 = (float10)timeCalc();
            *(double *)((int)pvVar10 + (local_664 * iVar1 + _I) * 8) = (double)fVar20;
          }
          if (__TBs - 1.0 <= *(double *)((int)pvVar8 + _I * 8)) {
            *(undefined8 *)((int)pvVar11 + (local_664 * iVar1 + _I) * 8) = 0x46293e5939a08cea;
          }
          else {
            local_5dc = 0xffffffff;
            fVar20 = (float10)timeCalc();
            *(double *)((int)pvVar11 + (local_664 * iVar1 + _I) * 8) = (double)fVar20;
          }
          _I = _I + 1;
        } while (_I < iVar1);
      }
      local_664 = local_664 + 1;
    } while (local_664 <= (int)_limit);
  }
  dVar2 = __startTemp;
  memcpy(local_1fc,&DAT_0044e010,0x1b8);
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0x19;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_3c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0x17;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_2c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0x15;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_20c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  local_5dc = 0x14;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_02,local_3c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_03,local_2c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_04,local_20c,0x37);
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0x13;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_21c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0x11;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_22c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0xf;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_23c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0xd;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_24c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 0xb;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_25c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  std::allocator<std::vector<double,std::allocator<double>>>::allocator();
  local_5dc = 9;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::vector(local_26c);
  std::allocator<std::vector<double,std::allocator<double>>>::~allocator();
  local_5dc = 8;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_05,local_21c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_06,local_22c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_07,local_23c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_08,local_24c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_09,local_25c,0x37);
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::resize(extraout_ECX_10,local_26c,0x37);
  std::allocator<double>::allocator();
  local_5dc = 7;
  std::vector<double,std::allocator<double>>::vector(local_27c);
  std::allocator<double>::~allocator();
  std::allocator<double>::allocator();
  local_5dc = 5;
  std::vector<double,std::allocator<double>>::vector(local_28c);
  std::allocator<double>::~allocator();
  std::allocator<double>::allocator();
  local_5dc = 3;
  std::vector<double,std::allocator<double>>::vector(local_29c);
  std::allocator<double>::~allocator();
  local_6c8 = 0;
  do {
    local_5dc = 2;
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](local_6c8,local_3c,local_6c8);
    local_5ec = 0;
    std::vector<double,std::allocator<double>>::resize(this_01,piVar13,_limit + 1,&local_5ec);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_11,local_2c,local_6c8);
    local_5f4 = 0;
    std::vector<double,std::allocator<double>>::resize(this_02,piVar13,_limit + 1,&local_5f4);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_12,local_20c,local_6c8);
    local_5fc = 0;
    std::vector<double,std::allocator<double>>::resize(this_03,piVar13,_limit + 1,&local_5fc);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_13,local_21c,local_6c8);
    local_604 = 0;
    std::vector<double,std::allocator<double>>::resize(this_04,piVar13,_limit + 1,&local_604);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_14,local_22c,local_6c8);
    local_60c = 0;
    std::vector<double,std::allocator<double>>::resize(this_05,piVar13,_limit + 1,&local_60c);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_15,local_23c,local_6c8);
    local_614 = 0;
    std::vector<double,std::allocator<double>>::resize(this_06,piVar13,_limit + 1,&local_614);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_16,local_24c,local_6c8);
    local_61c = 0;
    std::vector<double,std::allocator<double>>::resize(this_07,piVar13,_limit + 1,&local_61c);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_17,local_25c,local_6c8);
    local_624 = 0;
    std::vector<double,std::allocator<double>>::resize(this_08,piVar13,_limit + 1,&local_624);
    piVar13 = (int *)std::
                     vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                     ::operator[](extraout_ECX_18,local_26c,local_6c8);
    local_62c = 0;
    std::vector<double,std::allocator<double>>::resize(this_09,piVar13,_limit + 1,&local_62c);
    local_634 = 0;
    std::vector<double,std::allocator<double>>::resize(this_10,local_27c,_limit + 1,&local_634);
    local_63c = 0;
    std::vector<double,std::allocator<double>>::resize(this_11,local_28c,_limit + 1,&local_63c);
    local_644 = 0;
    std::vector<double,std::allocator<double>>::resize(this_12,local_29c,_limit + 1,&local_644);
    local_6c8 = local_6c8 + 1;
  } while (local_6c8 < 0x37);
  local_5dc = 2;
  fVar20 = (float10)calculateErrFunc(973.15,dVar2);
  local_6d8 = 0;
  do {
    local_5dc = 2;
    fVar21 = calculateEta(local_1fc[local_6d8],dVar2);
    fVar21 = calculateRate(dVar2,(double)fVar21,(double)fVar20,local_1fc[local_6d8]);
    dVar3 = (double)fVar21;
    local_6e8 = 0;
    if (_limit < 0x80000000) {
      do {
        bVar6 = false;
        bVar7 = false;
        bVar5 = false;
        local_6f0 = 0;
        if (0 < iVar1) {
          do {
            if ((local_6e8 == 0) && (!bVar5)) {
              local_5dc = 2;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](local_3c,local_3c,local_6d8);
              pdVar12 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_19,piVar13,0);
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_20,local_3c,local_6d8);
              pdVar14 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_21,piVar13,0);
              *pdVar12 = 1.0 / (dVar3 * *(double *)((int)pvVar9 + local_6f0 * 8)) + *pdVar14;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](pdVar12,local_3c,local_6d8);
              pdVar12 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_22,piVar13,0);
              if (1.0 <= *pdVar12) {
                local_5dc = 2;
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](extraout_ECX_23,local_21c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_24,piVar13,0);
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_6d8,local_3c,local_6d8);
                pdVar14 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_25,piVar13,0);
                *pdVar12 = (*pdVar14 - 1.0) /
                           (1.0 / (dVar3 * *(double *)((int)pvVar9 + local_6f0 * 8))) +
                           *(double *)((int)pvVar8 + local_6f0 * 8);
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_6d8,local_22c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_26,piVar13,0);
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_21c,local_21c,local_6d8);
                pdVar14 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_27,piVar13,0);
                *pdVar12 = (dVar2 - *pdVar14) / dVar3;
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_22c,local_22c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_28,piVar13,0);
                if (*pdVar12 <= __maxTime) {
                  local_5dc = 2;
                  pdVar12 = (double *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_29,local_27c,0);
                  pdVar14 = (double *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (local_27c,local_27c,0);
                  *pdVar12 = *pdVar14 + 1.0;
                }
                bVar5 = true;
              }
            }
            if (((!bVar6) && (*(double *)((int)pvVar8 + local_6f0 * 8) <= __TPs - 1.0)) &&
               (0.0 < __TPs)) {
              local_5dc = 2;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](local_2c,local_2c,local_6d8);
              pdVar12 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_30,piVar13,local_6e8);
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](local_6d8,local_2c,local_6d8);
              pdVar14 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_31,piVar13,local_6e8);
              *pdVar12 = 1.0 / (dVar3 * *(double *)
                                         ((int)pvVar10 + (local_6e8 * iVar1 + local_6f0) * 8)) +
                         *pdVar14;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](local_2c,local_2c,local_6d8);
              pdVar12 = (double *)
                        std::vector<double,std::allocator<double>>::operator[]
                                  (extraout_ECX_32,piVar13,local_6e8);
              if (1.0 <= *pdVar12) {
                local_5dc = 2;
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](extraout_ECX_33,local_23c,local_6d8);
                puVar15 = (undefined8 *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_34,piVar13,local_6e8);
                *puVar15 = *(undefined8 *)((int)pvVar8 + local_6f0 * 8);
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_6d8,local_24c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_35,piVar13,local_6e8);
                *pdVar12 = (dVar2 - *(double *)((int)pvVar8 + local_6f0 * 8)) / dVar3;
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_6d8,local_24c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_36,piVar13,local_6e8);
                if (*pdVar12 <= __maxTime) {
                  local_5dc = 2;
                  pdVar12 = (double *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (local_28c,local_28c,local_6e8);
                  pdVar14 = (double *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_37,local_28c,local_6e8);
                  *pdVar12 = *pdVar14 + 1.0;
                }
                bVar6 = true;
              }
            }
            if (bVar7) {
LAB_00405dab:
              if ((bVar6) && (bVar5)) break;
            }
            else {
              if (*(double *)((int)pvVar8 + local_6f0 * 8) <= __TBs - 1.0) {
                local_5dc = 2;
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_20c,local_20c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_38,piVar13,local_6e8);
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_6d8,local_20c,local_6d8);
                pdVar14 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_39,piVar13,local_6e8);
                *pdVar12 = 1.0 / (dVar3 * *(double *)
                                           ((int)pvVar11 + (local_6e8 * iVar1 + local_6f0) * 8)) +
                           *pdVar14;
                piVar13 = (int *)std::
                                 vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                 ::operator[](local_20c,local_20c,local_6d8);
                pdVar12 = (double *)
                          std::vector<double,std::allocator<double>>::operator[]
                                    (extraout_ECX_40,piVar13,local_6e8);
                if (1.0 <= *pdVar12) {
                  local_5dc = 2;
                  piVar13 = (int *)std::
                                   vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                   ::operator[](extraout_ECX_41,local_25c,local_6d8);
                  puVar15 = (undefined8 *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_42,piVar13,local_6e8);
                  *puVar15 = *(undefined8 *)((int)pvVar8 + local_6f0 * 8);
                  piVar13 = (int *)std::
                                   vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                   ::operator[](local_6d8,local_26c,local_6d8);
                  pdVar12 = (double *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_43,piVar13,local_6e8);
                  *pdVar12 = (dVar2 - *(double *)((int)pvVar8 + local_6f0 * 8)) / dVar3;
                  piVar13 = (int *)std::
                                   vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                                   ::operator[](local_6d8,local_26c,local_6d8);
                  pdVar12 = (double *)
                            std::vector<double,std::allocator<double>>::operator[]
                                      (extraout_ECX_44,piVar13,local_6e8);
                  if (*pdVar12 <= __maxTime) {
                    local_5dc = 2;
                    pdVar12 = (double *)
                              std::vector<double,std::allocator<double>>::operator[]
                                        (local_29c,local_29c,local_6e8);
                    pdVar14 = (double *)
                              std::vector<double,std::allocator<double>>::operator[]
                                        (extraout_ECX_45,local_29c,local_6e8);
                    *pdVar12 = *pdVar14 + 1.0;
                  }
                  bVar7 = true;
                }
              }
              if (bVar7) goto LAB_00405dab;
            }
            local_6f0 = local_6f0 + 1;
          } while (local_6f0 < iVar1);
        }
        local_6e8 = local_6e8 + 1;
      } while (local_6e8 <= (int)_limit);
    }
    local_6d8 = local_6d8 + 1;
  } while (local_6d8 < 0x37);
  local_740 = 0;
  if (_displayFerrite == 1) {
    local_740 = (_displayBainite + 1 + _displayPearlite) * (_limit + 1) - _limit;
  }
  if (_displayFerrite == 0) {
    local_740 = (_displayPearlite + _displayBainite) * (_limit + 1);
  }
  if (_verbosity == 1) {
    local_5dc = 2;
    psVar16 = std::operator<<((sentry *)&std::cout,"#I Type = CCT");
    std::ostream::operator<<(extraout_ECX_46,psVar16,std::endl<char,std::char_traits<char>>);
    psVar16 = std::operator<<((sentry *)&std::cout,"#P Ferrite = ");
    psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_47,(int *)psVar16);
    psVar16 = std::operator<<(psVar16," K");
    std::ostream::operator<<(extraout_ECX_48,psVar16,std::endl<char,std::char_traits<char>>);
    if (__TPs <= 0.0) {
      local_5dc = 2;
      psVar16 = std::operator<<((sentry *)&std::cout,"#I Pearlite = not found");
      std::ostream::operator<<(extraout_ECX_51,psVar16,std::endl<char,std::char_traits<char>>);
    }
    else {
      local_5dc = 2;
      psVar16 = std::operator<<((sentry *)&std::cout,"#P Pearlite = ");
      psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_49,(int *)psVar16);
      psVar16 = std::operator<<(psVar16," K");
      std::ostream::operator<<(extraout_ECX_50,psVar16,std::endl<char,std::char_traits<char>>);
    }
    local_5dc = 2;
    psVar16 = std::operator<<((sentry *)&std::cout,"#P Bainite = ");
    psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_52,(int *)psVar16);
    psVar16 = std::operator<<(psVar16," K");
    std::ostream::operator<<(extraout_ECX_53,psVar16,std::endl<char,std::char_traits<char>>);
    psVar16 = std::operator<<((sentry *)&std::cout,"#I Martensite_start = ");
    psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_54,(int *)psVar16);
    psVar16 = std::operator<<(psVar16," K");
    std::ostream::operator<<(extraout_ECX_55,psVar16,std::endl<char,std::char_traits<char>>);
    psVar16 = std::operator<<((sentry *)&std::cout,"#I Martensite_finish = ");
    psVar16 = std::operator<<(psVar16,"NONE");
    std::ostream::operator<<(extraout_ECX_56,psVar16,std::endl<char,std::char_traits<char>>);
    psVar16 = std::operator<<((sentry *)&std::cout,"GENERAL \' \' ");
    psVar16 = (sentry *)std::ostream::operator<<(this_13,(int *)psVar16,local_740);
    psVar16 = std::operator<<(psVar16,"  ");
    psVar16 = (sentry *)std::ostream::operator<<(this_14,(int *)psVar16,0x3c);
    psVar16 = std::operator<<(psVar16," T");
    std::ostream::operator<<(extraout_ECX_57,psVar16,std::endl<char,std::char_traits<char>>);
    local_744 = 0;
    if (0 < (int)(_limit + 1)) {
      do {
        if ((_displayFerrite == 1) && (_limit != 1 || local_744 != 1)) {
          local_5dc = 2;
          std::vector<double,std::allocator<double>>::operator[](local_744,local_27c,local_744);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_58,&_x,local_744);
          psVar16 = std::operator<<((sentry *)&std::cout," \'Ferrite(");
          psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_59,(int *)psVar16);
          psVar16 = std::operator<<(psVar16,"%)\' ");
          piVar13 = std::ostream::operator<<(extraout_ECX_60,(int *)psVar16);
          std::ostream::operator<<(extraout_ECX_61,piVar13,std::endl<char,std::char_traits<char>>);
        }
        local_758 = 0;
        do {
          local_5dc = 2;
          piVar13 = (int *)std::
                           vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                           ::operator[](local_758,local_3c,local_758);
          pdVar12 = (double *)
                    std::vector<double,std::allocator<double>>::operator[]
                              (extraout_ECX_62,piVar13,local_744);
          if (1.0 <= *pdVar12) {
            local_5dc = 2;
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](extraout_ECX_63,local_21c,local_758);
            std::vector<double,std::allocator<double>>::operator[](local_744,piVar13,local_744);
            psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_64,(int *)&std::cout);
            std::operator<<(psVar16,"  ");
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](extraout_ECX_65,local_22c,local_758);
            std::vector<double,std::allocator<double>>::operator[]
                      (extraout_ECX_66,piVar13,local_744);
            piVar13 = std::ostream::operator<<(extraout_ECX_67,(int *)&std::cout);
            std::ostream::operator<<(extraout_ECX_68,piVar13,std::endl<char,std::char_traits<char>>)
            ;
          }
          local_758 = local_758 + 1;
        } while (local_758 < 0x37);
        if (_displayPearlite == 1) {
          local_5dc = 2;
          std::vector<double,std::allocator<double>>::operator[](local_744,local_28c,local_744);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_69,&_x,local_744);
          psVar16 = std::operator<<((sentry *)&std::cout," \'Pearlite(");
          psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_70,(int *)psVar16);
          psVar16 = std::operator<<(psVar16,"%)\' ");
          piVar13 = std::ostream::operator<<(extraout_ECX_71,(int *)psVar16);
          std::ostream::operator<<(extraout_ECX_72,piVar13,std::endl<char,std::char_traits<char>>);
          local_768 = 0;
          do {
            local_5dc = 2;
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](local_768,local_2c,local_768);
            pdVar12 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_73,piVar13,local_744);
            if (1.0 <= *pdVar12) {
              local_5dc = 2;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_74,local_23c,local_768);
              std::vector<double,std::allocator<double>>::operator[](local_744,piVar13,local_744);
              psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_75,(int *)&std::cout);
              std::operator<<(psVar16,"  ");
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_76,local_24c,local_768);
              std::vector<double,std::allocator<double>>::operator[]
                        (extraout_ECX_77,piVar13,local_744);
              piVar13 = std::ostream::operator<<(extraout_ECX_78,(int *)&std::cout);
              std::ostream::operator<<
                        (extraout_ECX_79,piVar13,std::endl<char,std::char_traits<char>>);
            }
            local_768 = local_768 + 1;
          } while (local_768 < 0x37);
        }
        if (_displayBainite == 1) {
          local_5dc = 2;
          std::vector<double,std::allocator<double>>::operator[](local_744,local_29c,local_744);
          std::vector<double,std::allocator<double>>::operator[](extraout_ECX_80,&_x,local_744);
          psVar16 = std::operator<<((sentry *)&std::cout," \'Bainite(");
          psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_81,(int *)psVar16);
          psVar16 = std::operator<<(psVar16,"%)\' ");
          piVar13 = std::ostream::operator<<(extraout_ECX_82,(int *)psVar16);
          std::ostream::operator<<(extraout_ECX_83,piVar13,std::endl<char,std::char_traits<char>>);
          local_778 = 0;
          do {
            local_5dc = 2;
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](local_778,local_20c,local_778);
            pdVar12 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_84,piVar13,local_744);
            if (1.0 <= *pdVar12) {
              local_5dc = 2;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_85,local_25c,local_778);
              std::vector<double,std::allocator<double>>::operator[](local_744,piVar13,local_744);
              psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_86,(int *)&std::cout);
              std::operator<<(psVar16,"  ");
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_87,local_26c,local_778);
              std::vector<double,std::allocator<double>>::operator[]
                        (extraout_ECX_88,piVar13,local_744);
              piVar13 = std::ostream::operator<<(extraout_ECX_89,(int *)&std::cout);
              std::ostream::operator<<
                        (extraout_ECX_90,piVar13,std::endl<char,std::char_traits<char>>);
            }
            local_778 = local_778 + 1;
          } while (local_778 < 0x37);
        }
        local_744 = local_744 + 1;
      } while (local_744 < (int)(_limit + 1));
    }
  }
  local_5dc = 2;
  strcpy(local_4ac,_pathToTemp);
  uVar17 = 0xffffffff;
  pcVar19 = local_4ac;
  do {
    if (uVar17 == 0) break;
    uVar17 = uVar17 - 1;
    cVar4 = *pcVar19;
    pcVar19 = pcVar19 + 1;
  } while (cVar4 != '\0');
  uVar17 = ~uVar17;
  *(undefined4 *)(local_5ac + uVar17 + 0xff) = 0x706d6574;
  *(undefined4 *)((int)auStack_4a9 + uVar17) = 0x7463632f;
  *(undefined4 *)((int)auStack_4a9 + uVar17 + 4) = 0x74756f2e;
  auStack_4a1[uVar17] = 0;
  std::ofstream::ofstream(uVar17 - 1,(int *)local_5ac,local_4ac,0x10);
  local_5dc = 1;
  psVar16 = std::operator<<(local_5ac,"#I Type = CCT");
  std::ostream::operator<<(extraout_ECX_91,psVar16,std::endl<char,std::char_traits<char>>);
  psVar16 = std::operator<<(local_5ac,"#P Ferrite = ");
  psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_92,(int *)psVar16);
  psVar16 = std::operator<<(psVar16," K");
  std::ostream::operator<<(extraout_ECX_93,psVar16,std::endl<char,std::char_traits<char>>);
  if (__TPs <= 0.0) {
    local_5dc = 1;
    psVar16 = std::operator<<(local_5ac,"#I Pearlite = not found");
    std::ostream::operator<<(extraout_ECX_96,psVar16,std::endl<char,std::char_traits<char>>);
  }
  else {
    local_5dc = 1;
    psVar16 = std::operator<<(local_5ac,"#P Pearlite = ");
    psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_94,(int *)psVar16);
    psVar16 = std::operator<<(psVar16," K");
    std::ostream::operator<<(extraout_ECX_95,psVar16,std::endl<char,std::char_traits<char>>);
  }
  local_5dc = 1;
  psVar16 = std::operator<<(local_5ac,"#P Bainite = ");
  psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_97,(int *)psVar16);
  psVar16 = std::operator<<(psVar16," K");
  std::ostream::operator<<(extraout_ECX_98,psVar16,std::endl<char,std::char_traits<char>>);
  psVar16 = std::operator<<(local_5ac,"#I Martensite_start = ");
  psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_99,(int *)psVar16);
  psVar16 = std::operator<<(psVar16," K");
  std::ostream::operator<<(extraout_ECX_x00100,psVar16,std::endl<char,std::char_traits<char>>);
  psVar16 = std::operator<<(local_5ac,"#I Martensite_finish = ");
  psVar16 = std::operator<<(psVar16,"NONE");
  std::ostream::operator<<(extraout_ECX_x00101,psVar16,std::endl<char,std::char_traits<char>>);
  psVar16 = std::operator<<(local_5ac,"GENERAL \' \' ");
  psVar16 = (sentry *)std::ostream::operator<<(this_15,(int *)psVar16,local_740);
  psVar16 = std::operator<<(psVar16,"  ");
  psVar16 = (sentry *)std::ostream::operator<<(this_16,(int *)psVar16,0x3c);
  psVar16 = std::operator<<(psVar16," T");
  std::ostream::operator<<(extraout_ECX_x00102,psVar16,std::endl<char,std::char_traits<char>>);
  local_77c = (code *)0x0;
  poVar18 = (ofstream *)0x0;
  if (_limit < 0x80000000) {
    do {
      if ((_displayFerrite == 1) && (_limit != 1 || local_77c != (code *)0x1)) {
        local_5dc = 1;
        std::vector<double,std::allocator<double>>::operator[](poVar18,local_27c,(int)local_77c);
        std::vector<double,std::allocator<double>>::operator[]
                  (extraout_ECX_x00103,&_x,(int)local_77c);
        psVar16 = std::operator<<(local_5ac," \'Ferrite(");
        psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_x00104,(int *)psVar16);
        psVar16 = std::operator<<(psVar16,"%)\' ");
        piVar13 = std::ostream::operator<<(extraout_ECX_x00105,(int *)psVar16);
        std::ostream::operator<<(extraout_ECX_x00106,piVar13,std::endl<char,std::char_traits<char>>)
        ;
        local_790 = 0;
        poVar18 = (ofstream *)local_5ac;
        do {
          local_5dc = 1;
          piVar13 = (int *)std::
                           vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                           ::operator[](poVar18,local_3c,local_790);
          pdVar12 = (double *)
                    std::vector<double,std::allocator<double>>::operator[]
                              (extraout_ECX_x00107,piVar13,(int)local_77c);
          poVar18 = extraout_ECX_x00108;
          if (1.0 <= *pdVar12) {
            local_5dc = 1;
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](local_22c,local_22c,local_790);
            pdVar12 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_x00109,piVar13,(int)local_77c);
            poVar18 = extraout_ECX_x00110;
            if (*pdVar12 <= __maxTime) {
              local_5dc = 1;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_x00110,local_21c,local_790);
              std::vector<double,std::allocator<double>>::operator[]
                        (local_77c,piVar13,(int)local_77c);
              psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_x00111,(int *)local_5ac);
              std::operator<<(psVar16,"  ");
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](local_22c,local_22c,local_790);
              std::vector<double,std::allocator<double>>::operator[]
                        (extraout_ECX_x00112,piVar13,(int)local_77c);
              piVar13 = std::ostream::operator<<((ofstream *)local_5ac,(int *)local_5ac);
              std::ostream::operator<<
                        (extraout_ECX_x00113,piVar13,std::endl<char,std::char_traits<char>>);
              poVar18 = extraout_ECX_x00114;
            }
          }
          local_790 = local_790 + 1;
        } while (local_790 < 0x37);
      }
      if (_displayPearlite == 1) {
        local_5dc = 1;
        std::vector<double,std::allocator<double>>::operator[](poVar18,local_28c,(int)local_77c);
        std::vector<double,std::allocator<double>>::operator[]
                  (extraout_ECX_x00115,&_x,(int)local_77c);
        psVar16 = std::operator<<(local_5ac," \'Pearlite(");
        psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_x00116,(int *)psVar16);
        psVar16 = std::operator<<(psVar16,"%)\' ");
        piVar13 = std::ostream::operator<<(extraout_ECX_x00117,(int *)psVar16);
        std::ostream::operator<<(extraout_ECX_x00118,piVar13,std::endl<char,std::char_traits<char>>)
        ;
        local_7a8 = 0;
        poVar18 = (ofstream *)local_5ac;
        do {
          local_5dc = 1;
          piVar13 = (int *)std::
                           vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                           ::operator[](poVar18,local_2c,local_7a8);
          pdVar12 = (double *)
                    std::vector<double,std::allocator<double>>::operator[]
                              (extraout_ECX_x00119,piVar13,(int)local_77c);
          poVar18 = extraout_ECX_x00120;
          if (1.0 <= *pdVar12) {
            local_5dc = 1;
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](local_24c,local_24c,local_7a8);
            pdVar12 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_x00121,piVar13,(int)local_77c);
            poVar18 = extraout_ECX_x00122;
            if (*pdVar12 <= __maxTime) {
              local_5dc = 1;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_x00122,local_23c,local_7a8);
              std::vector<double,std::allocator<double>>::operator[]
                        (local_77c,piVar13,(int)local_77c);
              psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_x00123,(int *)local_5ac);
              std::operator<<(psVar16,"  ");
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](local_24c,local_24c,local_7a8);
              std::vector<double,std::allocator<double>>::operator[]
                        (extraout_ECX_x00124,piVar13,(int)local_77c);
              piVar13 = std::ostream::operator<<((ofstream *)local_5ac,(int *)local_5ac);
              std::ostream::operator<<
                        (extraout_ECX_x00125,piVar13,std::endl<char,std::char_traits<char>>);
              poVar18 = extraout_ECX_x00126;
            }
          }
          local_7a8 = local_7a8 + 1;
        } while (local_7a8 < 0x37);
      }
      if (_displayBainite == 1) {
        local_5dc = 1;
        std::vector<double,std::allocator<double>>::operator[](poVar18,local_29c,(int)local_77c);
        std::vector<double,std::allocator<double>>::operator[]
                  (extraout_ECX_x00127,&_x,(int)local_77c);
        psVar16 = std::operator<<(local_5ac," \'Bainite(");
        psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_x00128,(int *)psVar16);
        psVar16 = std::operator<<(psVar16,"%)\' ");
        piVar13 = std::ostream::operator<<(extraout_ECX_x00129,(int *)psVar16);
        std::ostream::operator<<(extraout_ECX_x00130,piVar13,std::endl<char,std::char_traits<char>>)
        ;
        pcVar24 = (code *)0x0;
        poVar18 = (ofstream *)local_5ac;
        do {
          local_5dc = 1;
          piVar13 = (int *)std::
                           vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                           ::operator[](poVar18,local_20c,(int)pcVar24);
          pcVar24 = local_77c;
          pdVar12 = (double *)
                    std::vector<double,std::allocator<double>>::operator[]
                              (extraout_ECX_x00131,piVar13,(int)local_77c);
          poVar18 = extraout_ECX_x00132;
          if (1.0 <= *pdVar12) {
            local_5dc = 1;
            piVar13 = (int *)std::
                             vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                             ::operator[](local_26c,local_26c,(int)pcVar24);
            pcVar24 = local_77c;
            pdVar12 = (double *)
                      std::vector<double,std::allocator<double>>::operator[]
                                (extraout_ECX_x00133,piVar13,(int)local_77c);
            poVar18 = extraout_ECX_x00134;
            if (*pdVar12 <= __maxTime) {
              local_5dc = 1;
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](extraout_ECX_x00134,local_25c,(int)pcVar24);
              piVar22 = (int *)0x406ebe;
              std::vector<double,std::allocator<double>>::operator[]
                        (local_77c,piVar13,(int)local_77c);
              psVar16 = (sentry *)std::ostream::operator<<(extraout_ECX_x00135,piVar22);
              puVar25 = &DAT_0044f2a5;
              std::operator<<(psVar16,"  ");
              piVar13 = (int *)std::
                               vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
                               ::operator[](psVar16,(int *)psVar16,(int)puVar25);
              uVar23 = 0x406f0c;
              std::vector<double,std::allocator<double>>::operator[]
                        (extraout_ECX_x00136,piVar13,(int)local_77c);
              piVar13 = std::ostream::operator<<(uVar23,(int *)uVar23);
              pcVar24 = std::endl<char,std::char_traits<char>>;
              std::ostream::operator<<
                        (extraout_ECX_x00137,piVar13,std::endl<char,std::char_traits<char>>);
              poVar18 = extraout_ECX_x00138;
            }
          }
          pcVar24 = pcVar24 + 1;
        } while ((int)pcVar24 < 0x37);
      }
      local_77c = local_77c + 1;
    } while ((int)local_77c <= (int)_limit);
  }
  local_5dc = 1;
  std::ofstream::close(poVar18,(int *)local_5ac);
  poVar18 = extraout_ECX_x00139;
  if (pvVar8 != (void *)0x0) {
    operator_delete__(pvVar8);
    poVar18 = extraout_ECX_x00140;
  }
  if (pvVar9 != (void *)0x0) {
    operator_delete__(pvVar9);
    poVar18 = extraout_ECX_x00141;
  }
  if (pvVar10 != (void *)0x0) {
    operator_delete__(pvVar10);
    poVar18 = extraout_ECX_x00142;
  }
  if (pvVar11 != (void *)0x0) {
    operator_delete__(pvVar11);
    poVar18 = extraout_ECX_x00143;
  }
  local_5dc = 2;
  std::ofstream::~ofstream(poVar18,(filebuf *)local_5ac);
  local_5dc = 4;
  std::vector<double,std::allocator<double>>::~vector(this_17,local_29c);
  local_5dc = 6;
  std::vector<double,std::allocator<double>>::~vector(this_18,local_28c);
  local_5dc = 8;
  std::vector<double,std::allocator<double>>::~vector(this_19,local_27c);
  local_5dc = 10;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_20,local_26c);
  local_5dc = 0xc;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_21,local_25c);
  local_5dc = 0xe;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_22,local_24c);
  local_5dc = 0x10;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_23,local_23c);
  local_5dc = 0x12;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_24,local_22c);
  local_5dc = 0x14;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_25,local_21c);
  local_5dc = 0x16;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_26,local_20c);
  local_5dc = 0x18;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_27,local_2c);
  local_5dc = 0xffffffff;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::~vector(this_28,local_3c);
  __Unwind_SjLj_Unregister(&local_5e0);
  return;
}

