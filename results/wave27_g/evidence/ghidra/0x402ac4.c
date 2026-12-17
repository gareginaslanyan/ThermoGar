// rea decompile_all
// name: calculateTTT
// address: 0x402ac4
// body: available
// range: 0x402ac4-0x402d7d inclusive
// range: 0x402d95-0x402db1 inclusive
// range: 0x402ddf-0x404694 inclusive
// range: 0x4046e6-0x404716 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* calculateTTT() */

void calculateTTT(void)

{
  double dVar1;
  char cVar2;
  ostream *this;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  double *pdVar7;
  sentry *psVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  vector<double,std::allocator<double>> *this_00;
  vector<double,std::allocator<double>> *this_01;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  int iVar9;
  uint uVar10;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  undefined4 extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  ostream *this_02;
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  ostream *extraout_ECX_33;
  ostream *this_03;
  undefined4 extraout_ECX_34;
  undefined4 extraout_ECX_35;
  undefined4 extraout_ECX_36;
  undefined4 extraout_ECX_37;
  undefined4 extraout_ECX_38;
  undefined4 extraout_ECX_39;
  undefined4 extraout_ECX_40;
  undefined4 extraout_ECX_41;
  ostream *extraout_ECX_42;
  ostream *this_04;
  ostream *extraout_ECX_43;
  undefined4 extraout_ECX_44;
  undefined4 extraout_ECX_45;
  undefined4 extraout_ECX_46;
  undefined4 extraout_ECX_47;
  undefined4 extraout_ECX_48;
  undefined4 extraout_ECX_49;
  undefined4 extraout_ECX_50;
  undefined4 extraout_ECX_51;
  undefined4 uVar11;
  undefined4 extraout_ECX_52;
  undefined4 extraout_ECX_53;
  ofstream *extraout_ECX_54;
  ofstream *extraout_ECX_55;
  ofstream *extraout_ECX_56;
  ofstream *extraout_ECX_57;
  ofstream *extraout_ECX_58;
  ofstream *this_05;
  int iVar12;
  char *pcVar13;
  float10 fVar14;
  undefined1 auStackY_57c [128];
  undefined4 local_4ac;
  int local_49c;
  int local_498;
  int local_478;
  int local_458;
  int local_454;
  int local_3f8;
  double local_3b4;
  int local_39c;
  double local_384;
  undefined4 local_370;
  undefined4 local_36c;
  code *local_358;
  undefined *local_354;
  undefined1 *local_350;
  undefined *local_34c;
  undefined1 *local_348;
  sentry local_33c [255];
  sentry sStack_23d;
  char local_23c [3];
  undefined4 auStack_239 [2];
  undefined1 auStack_231 [501];
  int local_3c [4];
  undefined4 local_2c [4];
  undefined1 local_1c [12];
  
  local_348 = auStackY_57c + 0x80;
  local_358 = ___gxx_personality_sj0;
  local_354 = &DAT_0044bf36;
  local_350 = local_1c;
  local_34c = &DAT_00404695;
  __Unwind_SjLj_Register(&local_370);
  local_384 = __dStopTemp;
  if (__dStopTemp < __TMs) {
    local_384 = __TMs;
  }
  this = (ostream *)((int)ROUND(__startTemp - local_384) / 10);
  local_36c = 0xffffffff;
  pvVar3 = (void *)operator_new__((int)this * 8);
  pvVar4 = (void *)operator_new__((_limit + 1) * (int)this * 8);
  pvVar5 = (void *)operator_new__((_limit + 1) * (int)this * 8);
  pvVar6 = (void *)operator_new__((_limit + 1) * (int)this * 8);
  if (_nFlagCutOff == 1) {
    local_39c = 0;
    if (_limit < 0x80000000) {
      do {
        local_36c = 0xffffffff;
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[](local_39c,&_x,local_39c);
        IntegralCalc(*pdVar7,0.0);
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[](extraout_ECX,&_x,local_39c);
        IntegralCalc(*pdVar7,__compo_factor);
        _I = 0;
        if (0 < (int)this) {
          do {
            *(double *)((int)pvVar3 + _I * 8) =
                 (double)((int)ROUND(local_384 - 273.15) + _I * 10) + 273.15;
            local_36c = 0xffffffff;
            std::vector<double,std::allocator<double>>::vector(local_2c,local_2c,&_dVeqF);
            local_36c = 3;
            std::vector<double,std::allocator<double>>::vector(extraout_ECX_00,local_3c,&_dTempIn);
            local_36c = 2;
            fVar14 = dLinInter(local_2c,local_3c,local_2c,*(double *)((int)pvVar3 + _I * 8));
            local_3b4 = (double)fVar14;
            local_36c = 3;
            std::vector<double,std::allocator<double>>::~vector(this_00,local_3c);
            local_36c = 0xffffffff;
            std::vector<double,std::allocator<double>>::~vector(this_01,local_2c);
            if (local_3b4 < 0.0) {
              local_3b4 = 0.0;
            }
            if (local_3b4 != 0.0) {
              local_36c = 0xffffffff;
              pdVar7 = (double *)
                       std::vector<double,std::allocator<double>>::operator[]
                                 (extraout_ECX_01,&_x,local_39c);
              IntegralCalcF(__MF_Ferrite,*pdVar7 / local_3b4,0.0);
            }
            local_36c = 0xffffffff;
            calculateDiffusionF(*(double *)((int)pvVar3 + _I * 8));
            calculateDiffusionP(*(double *)((int)pvVar3 + _I * 8));
            calculateDiffusionB(*(double *)((int)pvVar3 + _I * 8));
            if (__TFs <= *(double *)((int)pvVar3 + _I * 8)) {
LAB_00402fbb:
              iVar9 = local_39c * (int)this + _I;
              *(undefined4 *)((int)pvVar4 + iVar9 * 8) = 0;
              *(undefined4 *)((int)pvVar4 + iVar9 * 8 + 4) = 0xbff00000;
            }
            else {
              local_36c = 0xffffffff;
              pdVar7 = (double *)
                       std::vector<double,std::allocator<double>>::operator[]
                                 (extraout_ECX_02,&_x,local_39c);
              if (local_3b4 < *pdVar7) goto LAB_00402fbb;
              local_36c = 0xffffffff;
              fVar14 = (float10)timeCalc();
              *(double *)((int)pvVar4 + (local_39c * (int)this + _I) * 8) = (double)fVar14;
            }
            if ((__TPs <= *(double *)((int)pvVar3 + _I * 8)) || (__TPs <= 0.0)) {
              iVar9 = local_39c * (int)this + _I;
              *(undefined4 *)((int)pvVar5 + iVar9 * 8) = 0;
              *(undefined4 *)((int)pvVar5 + iVar9 * 8 + 4) = 0xbff00000;
            }
            else {
              local_36c = 0xffffffff;
              fVar14 = (float10)timeCalc();
              *(double *)((int)pvVar5 + (local_39c * (int)this + _I) * 8) = (double)fVar14;
            }
            if ((__TBs <= *(double *)((int)pvVar3 + _I * 8)) || (__TBs <= 0.0)) {
              iVar9 = local_39c * (int)this + _I;
              *(undefined4 *)((int)pvVar6 + iVar9 * 8) = 0;
              *(undefined4 *)((int)pvVar6 + iVar9 * 8 + 4) = 0xbff00000;
            }
            else {
              local_36c = 0xffffffff;
              fVar14 = (float10)timeCalc();
              *(double *)((int)pvVar6 + (local_39c * (int)this + _I) * 8) = (double)fVar14;
            }
            _I = _I + 1;
          } while (_I < (int)this);
        }
        local_39c = local_39c + 1;
      } while (local_39c <= (int)_limit);
    }
  }
  else {
    local_3f8 = 0;
    if (_limit < 0x80000000) {
      do {
        local_36c = 0xffffffff;
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[](local_3f8,&_x,local_3f8);
        IntegralCalcF(__MF_Ferrite,*pdVar7,0.0);
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]
                           (extraout_ECX_03,&_x,local_3f8);
        IntegralCalc(*pdVar7,0.0);
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]
                           (extraout_ECX_04,&_x,local_3f8);
        IntegralCalc(*pdVar7,__compo_factor);
        _I = 0;
        if (0 < (int)this) {
          iVar9 = local_3f8 * (int)this;
          do {
            *(double *)((int)pvVar3 + _I * 8) =
                 (double)((int)ROUND(local_384 - 273.15) + _I * 10) + 273.15;
            local_36c = 0xffffffff;
            calculateDiffusionF(*(double *)((int)pvVar3 + _I * 8));
            calculateDiffusionP(*(double *)((int)pvVar3 + _I * 8));
            calculateDiffusionB(*(double *)((int)pvVar3 + _I * 8));
            if (__TFs <= *(double *)((int)pvVar3 + _I * 8)) {
              iVar12 = iVar9 + _I;
              *(undefined4 *)((int)pvVar4 + iVar12 * 8) = 0;
              *(undefined4 *)((int)pvVar4 + iVar12 * 8 + 4) = 0xbff00000;
            }
            else {
              local_36c = 0xffffffff;
              fVar14 = (float10)timeCalc();
              *(double *)((int)pvVar4 + (iVar9 + _I) * 8) = (double)fVar14;
            }
            if ((__TPs <= *(double *)((int)pvVar3 + _I * 8)) || (__TPs <= 0.0)) {
              iVar12 = iVar9 + _I;
              *(undefined4 *)((int)pvVar5 + iVar12 * 8) = 0;
              *(undefined4 *)((int)pvVar5 + iVar12 * 8 + 4) = 0xbff00000;
            }
            else {
              local_36c = 0xffffffff;
              fVar14 = (float10)timeCalc();
              *(double *)((int)pvVar5 + (iVar9 + _I) * 8) = (double)fVar14;
            }
            if ((__TBs <= *(double *)((int)pvVar3 + _I * 8)) || (__TBs <= 0.0)) {
              iVar12 = iVar9 + _I;
              *(undefined4 *)((int)pvVar6 + iVar12 * 8) = 0;
              *(undefined4 *)((int)pvVar6 + iVar12 * 8 + 4) = 0xbff00000;
            }
            else {
              local_36c = 0xffffffff;
              fVar14 = (float10)timeCalc();
              *(double *)((int)pvVar6 + (iVar9 + _I) * 8) = (double)fVar14;
            }
            _I = _I + 1;
          } while (_I < (int)this);
        }
        local_3f8 = local_3f8 + 1;
      } while (local_3f8 <= (int)_limit);
    }
  }
  _I = 0;
  if (0 < (int)this) {
    do {
      if ((_nFlagCutOff == 1) && (iVar9 = 0, _limit < 0x80000000)) {
        do {
          if ((*(double *)((int)pvVar3 + _I * 8) <= __TBs) &&
             ((_displayBainite == 1 && (0.0 < __TPs)))) {
            iVar12 = (int)this * iVar9 + _I;
            if (*(double *)((int)pvVar6 + iVar12 * 8) < *(double *)((int)pvVar4 + iVar12 * 8)) {
              *(undefined8 *)((int)pvVar4 + iVar12 * 8) = 0xbff0000000000000;
            }
            iVar12 = (int)this * iVar9 + _I;
            if (*(double *)((int)pvVar6 + iVar12 * 8) < *(double *)((int)pvVar5 + iVar12 * 8)) {
              *(undefined8 *)((int)pvVar5 + iVar12 * 8) = 0xbff0000000000000;
            }
            dVar1 = *(double *)((int)pvVar5 + (int)(this + _I) * 8);
            if (((dVar1 < *(double *)((int)pvVar6 + _I * 8)) && (0.0 < dVar1)) && (_limit != 0)) {
              *(undefined8 *)((int)pvVar6 + _I * 8) = 0xbff0000000000000;
            }
          }
          iVar9 = iVar9 + 1;
        } while (iVar9 <= (int)_limit);
      }
      iVar9 = 0;
      if (0 < (int)(_limit + 1)) {
        do {
          iVar12 = (int)this * iVar9 + _I;
          if (__maxTime < *(double *)((int)pvVar4 + iVar12 * 8)) {
            *(undefined8 *)((int)pvVar4 + iVar12 * 8) = 0xbff0000000000000;
          }
          iVar12 = (int)this * iVar9 + _I;
          if (__maxTime < *(double *)((int)pvVar5 + iVar12 * 8)) {
            *(undefined8 *)((int)pvVar5 + iVar12 * 8) = 0xbff0000000000000;
          }
          iVar12 = (int)this * iVar9 + _I;
          if (__maxTime < *(double *)((int)pvVar6 + iVar12 * 8)) {
            *(undefined8 *)((int)pvVar6 + iVar12 * 8) = 0xbff0000000000000;
          }
          iVar9 = iVar9 + 1;
        } while (iVar9 < (int)(_limit + 1));
      }
      _I = _I + 1;
    } while (_I < (int)this);
  }
  local_36c = 0xffffffff;
  strcpy(local_23c,_pathToTemp);
  uVar10 = 0xffffffff;
  pcVar13 = local_23c;
  do {
    if (uVar10 == 0) break;
    uVar10 = uVar10 - 1;
    cVar2 = *pcVar13;
    pcVar13 = pcVar13 + 1;
  } while (cVar2 != '\0');
  uVar10 = ~uVar10;
  *(undefined4 *)(local_33c + uVar10 + 0xff) = 0x706d6574;
  *(undefined4 *)((int)auStack_239 + uVar10) = 0x7474742f;
  *(undefined4 *)((int)auStack_239 + uVar10 + 4) = 0x74756f2e;
  auStack_231[uVar10] = 0;
  std::ofstream::ofstream(uVar10 - 1,(int *)local_33c,local_23c,0x10);
  if (_verbosity == 1) {
    local_36c = 1;
    psVar8 = std::operator<<((sentry *)&std::cout,"#P Ferrite = ");
    psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_05,(int *)psVar8);
    psVar8 = std::operator<<(psVar8," K");
    std::ostream::operator<<(extraout_ECX_06,psVar8,std::endl<char,std::char_traits<char>>);
    if (__TPs <= 0.0) {
      local_36c = 1;
      psVar8 = std::operator<<((sentry *)&std::cout,"#I Pearlite = not found");
      std::ostream::operator<<(extraout_ECX_09,psVar8,std::endl<char,std::char_traits<char>>);
    }
    else {
      local_36c = 1;
      psVar8 = std::operator<<((sentry *)&std::cout,"#P Pearlite = ");
      psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_07,(int *)psVar8);
      psVar8 = std::operator<<(psVar8," K");
      std::ostream::operator<<(extraout_ECX_08,psVar8,std::endl<char,std::char_traits<char>>);
    }
    local_36c = 1;
    psVar8 = std::operator<<((sentry *)&std::cout,"#P Bainite = ");
    psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_10,(int *)psVar8);
    psVar8 = std::operator<<(psVar8," K");
    std::ostream::operator<<(extraout_ECX_11,psVar8,std::endl<char,std::char_traits<char>>);
    psVar8 = std::operator<<((sentry *)&std::cout,"#I Martensite_start = ");
    psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_12,(int *)psVar8);
    psVar8 = std::operator<<(psVar8," K");
    std::ostream::operator<<(extraout_ECX_13,psVar8,std::endl<char,std::char_traits<char>>);
    psVar8 = std::operator<<((sentry *)&std::cout,"#I Martensite_finish = ");
    psVar8 = std::operator<<(psVar8,"NONE");
    std::ostream::operator<<(extraout_ECX_14,psVar8,std::endl<char,std::char_traits<char>>);
  }
  local_36c = 1;
  psVar8 = std::operator<<(local_33c,"#P Ferrite = ");
  psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_15,(int *)psVar8);
  psVar8 = std::operator<<(psVar8," K");
  std::ostream::operator<<(extraout_ECX_16,psVar8,std::endl<char,std::char_traits<char>>);
  if (__TPs <= 0.0) {
    local_36c = 1;
    psVar8 = std::operator<<(local_33c,"#I Pearlite = not found");
    std::ostream::operator<<(extraout_ECX_19,psVar8,std::endl<char,std::char_traits<char>>);
  }
  else {
    local_36c = 1;
    psVar8 = std::operator<<(local_33c,"#P Pearlite = ");
    psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_17,(int *)psVar8);
    psVar8 = std::operator<<(psVar8," K");
    std::ostream::operator<<(extraout_ECX_18,psVar8,std::endl<char,std::char_traits<char>>);
  }
  local_36c = 1;
  psVar8 = std::operator<<(local_33c,"#P Bainite = ");
  psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_20,(int *)psVar8);
  psVar8 = std::operator<<(psVar8," K");
  std::ostream::operator<<(extraout_ECX_21,psVar8,std::endl<char,std::char_traits<char>>);
  psVar8 = std::operator<<(local_33c,"#I Martensite_start = ");
  psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_22,(int *)psVar8);
  psVar8 = std::operator<<(psVar8," K");
  std::ostream::operator<<(extraout_ECX_23,psVar8,std::endl<char,std::char_traits<char>>);
  psVar8 = std::operator<<(local_33c,"#I Martensite_finish = ");
  psVar8 = std::operator<<(psVar8,"NONE");
  std::ostream::operator<<(extraout_ECX_24,psVar8,std::endl<char,std::char_traits<char>>);
  local_454 = 0;
  if (_nFlagCutOff == 0) {
    local_454 = _limit * 2 + 3;
  }
  else {
    if (_displayFerrite == 1) {
      local_454 = (_displayBainite + 1 + _displayPearlite) * (_limit + 1) - _limit;
    }
    if (_displayFerrite == 0) {
      local_454 = (_displayPearlite + _displayBainite) * (_limit + 1);
    }
  }
  local_36c = 1;
  psVar8 = std::operator<<(local_33c,"ARRAY \' \' ");
  psVar8 = (sentry *)std::ostream::operator<<(this_02,(int *)psVar8,local_454);
  psVar8 = std::operator<<(psVar8,"  ");
  psVar8 = (sentry *)std::ostream::operator<<(this,(int *)psVar8,this);
  psVar8 = std::operator<<(psVar8," T");
  std::ostream::operator<<(extraout_ECX_25,psVar8,std::endl<char,std::char_traits<char>>);
  std::operator<<(local_33c," \'\' ");
  local_458 = 0;
  uVar11 = extraout_ECX_26;
  if (0 < (int)(_limit + 1)) {
    do {
      if (((_displayFerrite != 0) || (_nFlagCutOff == 0)) && (_limit != 1 || local_458 != 1)) {
        local_36c = 1;
        std::vector<double,std::allocator<double>>::operator[](uVar11,&_x,local_458);
        psVar8 = std::operator<<(local_33c," \'Ferrite(");
        psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_27,(int *)psVar8);
        std::operator<<(psVar8,"%)\' ");
        uVar11 = extraout_ECX_28;
      }
      if (_displayPearlite == 1) {
        local_36c = 1;
        std::vector<double,std::allocator<double>>::operator[](uVar11,&_x,local_458);
        psVar8 = std::operator<<(local_33c," \'Pearlite(");
        psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_29,(int *)psVar8);
        std::operator<<(psVar8,"%)\' ");
        uVar11 = extraout_ECX_30;
      }
      if (_displayBainite == 1) {
        local_36c = 1;
        std::vector<double,std::allocator<double>>::operator[](uVar11,&_x,local_458);
        psVar8 = std::operator<<(local_33c," \'Bainite(");
        psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_31,(int *)psVar8);
        std::operator<<(psVar8,"%)\' ");
        uVar11 = extraout_ECX_32;
      }
      local_458 = local_458 + 1;
    } while (local_458 < (int)(_limit + 1));
  }
  local_36c = 1;
  std::ostream::operator<<(uVar11,local_33c,std::endl<char,std::char_traits<char>>);
  this_04 = extraout_ECX_33;
  if (_verbosity == 1) {
    psVar8 = std::operator<<((sentry *)&std::cout,"ARRAY \' \' ");
    psVar8 = (sentry *)std::ostream::operator<<(this_03,(int *)psVar8,local_454);
    psVar8 = std::operator<<(psVar8,"  ");
    psVar8 = (sentry *)std::ostream::operator<<(this,(int *)psVar8,this);
    psVar8 = std::operator<<(psVar8," T");
    std::ostream::operator<<(extraout_ECX_34,psVar8,std::endl<char,std::char_traits<char>>);
    std::operator<<((sentry *)&std::cout," \'\' ");
    local_478 = 0;
    uVar11 = extraout_ECX_35;
    if (0 < (int)(_limit + 1)) {
      do {
        if (((_displayFerrite != 0) || (_nFlagCutOff == 0)) && (_limit != 1 || local_478 != 1)) {
          local_36c = 1;
          std::vector<double,std::allocator<double>>::operator[](uVar11,&_x,local_478);
          psVar8 = std::operator<<((sentry *)&std::cout," \'Ferrite(");
          psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_36,(int *)psVar8);
          std::operator<<(psVar8,"%)\' ");
          uVar11 = extraout_ECX_37;
        }
        if (_displayPearlite == 1) {
          local_36c = 1;
          std::vector<double,std::allocator<double>>::operator[](uVar11,&_x,local_478);
          psVar8 = std::operator<<((sentry *)&std::cout," \'Pearlite(");
          psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_38,(int *)psVar8);
          std::operator<<(psVar8,"%)\' ");
          uVar11 = extraout_ECX_39;
        }
        if (_displayBainite == 1) {
          local_36c = 1;
          std::vector<double,std::allocator<double>>::operator[](uVar11,&_x,local_478);
          psVar8 = std::operator<<((sentry *)&std::cout," \'Bainite(");
          psVar8 = (sentry *)std::ostream::operator<<(extraout_ECX_40,(int *)psVar8);
          std::operator<<(psVar8,"%)\' ");
          uVar11 = extraout_ECX_41;
        }
        local_478 = local_478 + 1;
      } while (local_478 < (int)(_limit + 1));
    }
    local_36c = 1;
    std::ostream::operator<<(uVar11,&std::cout,std::endl<char,std::char_traits<char>>);
    this_04 = extraout_ECX_42;
  }
  local_498 = 0;
  if (0 < (int)this) {
    do {
      if (_verbosity == 1) {
        local_36c = 1;
        psVar8 = (sentry *)std::ostream::operator<<(pvVar3,(int *)&std::cout);
        std::operator<<(psVar8,"  ");
        this_04 = extraout_ECX_43;
      }
      local_36c = 1;
      psVar8 = (sentry *)std::ostream::operator<<(this_04,(int *)local_33c);
      std::operator<<(psVar8,"  ");
      local_49c = 0;
      uVar11 = extraout_ECX_44;
      if (0 < (int)(_limit + 1)) {
        do {
          if (((_displayFerrite != 0) || (_nFlagCutOff == 0)) && (_limit != 1 || local_49c != 1)) {
            if (*(double *)((int)pvVar4 + (local_49c * (int)this + local_498) * 8) == -1.0) {
              if (_verbosity == 1) {
                local_36c = 1;
                psVar8 = std::operator<<((sentry *)&std::cout,"  HOLE");
                std::operator<<(psVar8,"  ");
              }
              local_36c = 1;
              psVar8 = std::operator<<(local_33c,"  HOLE");
              std::operator<<(psVar8,"  ");
              uVar11 = extraout_ECX_46;
            }
            else {
              if (_verbosity == 1) {
                local_36c = 1;
                psVar8 = (sentry *)std::ostream::operator<<(pvVar4,(int *)&std::cout);
                std::operator<<(psVar8,"  ");
              }
              local_36c = 1;
              psVar8 = (sentry *)std::ostream::operator<<(local_33c,(int *)local_33c);
              std::operator<<(psVar8,"  ");
              uVar11 = extraout_ECX_45;
            }
          }
          if (_displayPearlite == 1) {
            if (*(double *)((int)pvVar5 + (local_49c * (int)this + local_498) * 8) == -1.0) {
              if (_verbosity == 1) {
                local_36c = 1;
                psVar8 = std::operator<<((sentry *)&std::cout,"  HOLE");
                std::operator<<(psVar8,"  ");
              }
              local_36c = 1;
              psVar8 = std::operator<<(local_33c,"  HOLE");
              std::operator<<(psVar8,"  ");
              uVar11 = extraout_ECX_48;
            }
            else {
              if (_verbosity == 1) {
                local_36c = 1;
                psVar8 = (sentry *)std::ostream::operator<<(uVar11,(int *)&std::cout);
                std::operator<<(psVar8,"  ");
              }
              local_36c = 1;
              psVar8 = (sentry *)std::ostream::operator<<(local_33c,(int *)local_33c);
              std::operator<<(psVar8,"  ");
              uVar11 = extraout_ECX_47;
            }
          }
          if (_displayBainite == 1) {
            if (*(double *)((int)pvVar6 + (local_49c * (int)this + local_498) * 8) == -1.0) {
              if (_verbosity == 1) {
                local_36c = 1;
                psVar8 = std::operator<<((sentry *)&std::cout,"  HOLE");
                std::operator<<(psVar8,"  ");
              }
              local_36c = 1;
              psVar8 = std::operator<<((sentry *)&std::cout,"  HOLE");
              std::operator<<(psVar8,"  ");
              psVar8 = std::operator<<(local_33c,"  HOLE");
              std::operator<<(psVar8,"  ");
              uVar11 = extraout_ECX_51;
            }
            else {
              if (_verbosity == 1) {
                local_36c = 1;
                psVar8 = (sentry *)std::ostream::operator<<(uVar11,(int *)&std::cout);
                std::operator<<(psVar8,"  ");
                uVar11 = extraout_ECX_49;
              }
              local_4ac = (undefined4)
                          ((ulonglong)
                           *(undefined8 *)((int)pvVar6 + (local_49c * (int)this + local_498) * 8) >>
                          0x20);
              local_36c = 1;
              psVar8 = (sentry *)std::ostream::operator<<(uVar11,(int *)&std::cout);
              std::operator<<(psVar8,"  ");
              psVar8 = (sentry *)std::ostream::operator<<(local_4ac,(int *)local_33c);
              std::operator<<(psVar8,"  ");
              uVar11 = extraout_ECX_50;
            }
          }
          local_49c = local_49c + 1;
        } while (local_49c < (int)(_limit + 1));
      }
      if (_verbosity == 1) {
        local_36c = 1;
        std::ostream::operator<<(uVar11,&std::cout,std::endl<char,std::char_traits<char>>);
        uVar11 = extraout_ECX_52;
      }
      local_36c = 1;
      std::ostream::operator<<(uVar11,&std::cout,std::endl<char,std::char_traits<char>>);
      std::ostream::operator<<(extraout_ECX_53,local_33c,std::endl<char,std::char_traits<char>>);
      local_498 = local_498 + 1;
      this_04 = this;
    } while (local_498 < (int)this);
  }
  local_36c = 1;
  std::ofstream::close((ofstream *)this_04,(int *)local_33c);
  this_05 = extraout_ECX_54;
  if (pvVar3 != (void *)0x0) {
    operator_delete__(pvVar3);
    this_05 = extraout_ECX_55;
  }
  if (pvVar4 != (void *)0x0) {
    operator_delete__(pvVar4);
    this_05 = extraout_ECX_56;
  }
  if (pvVar5 != (void *)0x0) {
    operator_delete__(pvVar5);
    this_05 = extraout_ECX_57;
  }
  if (pvVar6 != (void *)0x0) {
    operator_delete__(pvVar6);
    this_05 = extraout_ECX_58;
  }
  local_36c = 0xffffffff;
  std::ofstream::~ofstream(this_05,(filebuf *)local_33c);
  __Unwind_SjLj_Unregister(&local_370);
  return;
}

