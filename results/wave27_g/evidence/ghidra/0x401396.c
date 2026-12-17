// rea decompile_all
// name: _main
// address: 0x401396
// body: available
// range: 0x401396-0x401caa inclusive
// range: 0x401cc8-0x401d3e inclusive
// range: 0x401d5c-0x401deb inclusive
// range: 0x401e09-0x40223f inclusive
// range: 0x40225d-0x402579 inclusive
// range: 0x402597-0x402938 inclusive
// range: 0x4029b0-0x4029df inclusive
// range: 0x4029fa-0x402a48 inclusive
// range: 0x402a91-0x402ac3 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x401412 to 0x41bcd0 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4014fb to 0x41bcd0 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __cdecl _main(int _Argc,char **_Argv,char **_Env)

{
  char cVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  bool bVar5;
  undefined4 uVar6;
  sentry *psVar7;
  double *pdVar8;
  int iVar9;
  char *pcVar10;
  uint uVar11;
  ifstream *this;
  undefined4 extraout_ECX;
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
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  undefined4 extraout_ECX_33;
  ostream *this_00;
  undefined4 extraout_ECX_34;
  undefined4 extraout_ECX_35;
  undefined4 extraout_ECX_36;
  undefined4 extraout_ECX_37;
  undefined4 extraout_ECX_38;
  vector<double,std::allocator<double>> *this_01;
  vector<double,std::allocator<double>> *this_02;
  ifstream *extraout_ECX_39;
  ifstream *piVar12;
  undefined4 extraout_ECX_40;
  undefined4 extraout_ECX_41;
  undefined4 extraout_ECX_42;
  undefined4 extraout_ECX_43;
  ifstream *extraout_ECX_44;
  void *this_03;
  undefined4 extraout_ECX_45;
  string *this_04;
  undefined4 extraout_ECX_46;
  string *this_05;
  string *this_06;
  string *this_07;
  undefined4 extraout_ECX_47;
  string *this_08;
  string *this_09;
  string *this_10;
  undefined4 extraout_ECX_48;
  string *this_11;
  string *this_12;
  string *this_13;
  undefined4 extraout_ECX_49;
  string *extraout_ECX_50;
  string *extraout_ECX_51;
  string *extraout_ECX_52;
  string *extraout_ECX_53;
  string *extraout_ECX_54;
  string *extraout_ECX_55;
  string *extraout_ECX_56;
  string *extraout_ECX_57;
  string *extraout_ECX_58;
  string *extraout_ECX_59;
  string *extraout_ECX_60;
  string *extraout_ECX_61;
  string *extraout_ECX_62;
  string *extraout_ECX_63;
  string *extraout_ECX_64;
  string *extraout_ECX_65;
  string *extraout_ECX_66;
  string *extraout_ECX_67;
  string *extraout_ECX_68;
  string *extraout_ECX_69;
  undefined4 extraout_ECX_70;
  string *extraout_ECX_71;
  string *psVar13;
  undefined4 extraout_ECX_72;
  undefined4 extraout_ECX_73;
  undefined4 extraout_ECX_74;
  undefined4 extraout_ECX_75;
  undefined4 extraout_ECX_76;
  string *this_14;
  undefined4 extraout_ECX_77;
  undefined4 extraout_ECX_78;
  undefined4 extraout_ECX_79;
  undefined4 extraout_ECX_80;
  undefined4 extraout_ECX_81;
  undefined4 extraout_ECX_82;
  string *this_15;
  undefined4 extraout_ECX_83;
  string *this_16;
  undefined4 extraout_ECX_84;
  string *this_17;
  undefined4 extraout_ECX_85;
  string *this_18;
  string *this_19;
  string *this_20;
  string *extraout_ECX_86;
  string *extraout_ECX_87;
  ifstream *this_21;
  float10 fVar14;
  float10 fVar15;
  undefined1 auStackY_860 [128];
  size_t in_stack_fffff820;
  double dVar16;
  double local_7ac;
  int local_798;
  undefined8 local_784;
  undefined8 local_77c;
  undefined4 local_770;
  undefined4 local_76c;
  code *local_758;
  undefined *local_754;
  undefined1 *local_750;
  undefined *local_74c;
  undefined1 *local_748;
  int local_73c [4];
  int local_72c [4];
  int local_71c [4];
  ios local_70c [255];
  ios iStack_60d;
  char local_60c [3];
  undefined4 auStack_609 [127];
  undefined1 local_40c [1008];
  undefined1 local_1c [12];
  
  __alloca(in_stack_fffff820);
  local_748 = auStackY_860 + 0x80;
  local_758 = ___gxx_personality_sj0;
  local_754 = &_gcc_except_table;
  local_750 = local_1c;
  local_74c = &DAT_00402939;
  __Unwind_SjLj_Register(&local_770);
  ___main();
  local_76c = 0xffffffff;
  uVar6 = hp(_Argv[1]);
  if ((char)uVar6 == '\0') {
                    /* WARNING: Subroutine does not return */
    exit(1);
  }
  if (_Argc < 3) {
    _pathToTemp = "";
  }
  else {
    _pathToTemp = _Argv[2];
  }
  local_76c = 0xffffffff;
  strcpy(local_60c,_pathToTemp);
  uVar11 = 0xffffffff;
  pcVar10 = local_60c;
  do {
    if (uVar11 == 0) break;
    uVar11 = uVar11 - 1;
    cVar1 = *pcVar10;
    pcVar10 = pcVar10 + 1;
  } while (cVar1 != '\0');
  uVar11 = ~uVar11;
  *(undefined4 *)(local_70c + uVar11 + 0xff) = 0x706d6574;
  *(undefined4 *)((int)auStack_609 + uVar11) = 0x6c73682f;
  *(undefined4 *)((int)auStack_609 + uVar11 + 4) = 0x74747461;
  *(undefined4 *)((int)auStack_609 + uVar11 + 8) = 0x6e692e;
  std::ifstream::ifstream(uVar11 - 1,(int *)local_70c,local_60c,8);
  local_76c = 9;
  bVar5 = std::ifstream::is_open(this,(int)local_70c);
  if (bVar5) {
    local_76c = 9;
    std::istream::getline(extraout_ECX,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_01,(int *)local_70c,&_verbosity);
    std::istream::getline(extraout_ECX_02,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_03,local_70c);
    std::istream::getline(extraout_ECX_04,(int *)local_70c,local_40c,1000,0x3d);
    std::operator>>((int *)local_70c,(string *)&_mode);
    std::istream::getline(extraout_ECX_05,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_06,local_70c);
    std::istream::getline(extraout_ECX_07,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_08,(int *)local_70c,&_displayFerrite);
    std::istream::getline(extraout_ECX_09,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_10,(int *)local_70c,&_displayPearlite);
    std::istream::getline(extraout_ECX_11,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_12,(int *)local_70c,&_displayBainite);
    std::istream::getline(extraout_ECX_13,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_14,local_70c);
    std::istream::getline(extraout_ECX_15,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_16,local_70c);
    std::istream::getline(extraout_ECX_17,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_18,local_70c);
    std::istream::getline(extraout_ECX_19,(int *)local_70c,local_40c,1000,0x3d);
    std::operator>>((int *)local_70c,(string *)&_compostring);
    std::istream::getline(extraout_ECX_20,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_21,local_70c);
    psVar7 = std::operator<<((sentry *)&std::cout,"*TFs=");
    psVar7 = (sentry *)std::ostream::operator<<(extraout_ECX_22,(int *)psVar7);
    psVar7 = std::operator<<(psVar7,"*");
    std::ostream::operator<<(extraout_ECX_23,psVar7,std::endl<char,std::char_traits<char>>);
    std::istream::getline(extraout_ECX_24,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_25,local_70c);
    psVar7 = std::operator<<((sentry *)&std::cout,"*TPs=");
    psVar7 = (sentry *)std::ostream::operator<<(extraout_ECX_26,(int *)psVar7);
    psVar7 = std::operator<<(psVar7,"*");
    std::ostream::operator<<(extraout_ECX_27,psVar7,std::endl<char,std::char_traits<char>>);
    std::istream::getline(extraout_ECX_28,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_29,(int *)local_70c,(int *)&_npointsJominy);
    uVar6 = extraout_ECX_30;
    if (__TFs < __TPs) {
      local_76c = 9;
      psVar7 = std::operator<<((sentry *)&std::cout,
                               "Cementite forms above ferrite, so pearlite forms instead of ferrite."
                              );
      std::ostream::operator<<(extraout_ECX_31,psVar7,std::endl<char,std::char_traits<char>>);
      _displayFerrite = 0;
      uVar6 = extraout_ECX_32;
    }
    __MF_Ferrite = 0;
    _nFlagCutOff = 1;
    local_76c = 9;
    std::istream::getline(uVar6,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_33,(int *)local_70c,&_nFlagCutOff);
    psVar7 = std::operator<<((sentry *)&std::cout,"nFlagCutOff: ");
    uVar6 = std::ostream::operator<<(this_00,(int *)psVar7,_nFlagCutOff);
    std::ostream::operator<<(extraout_ECX_34,uVar6,std::endl<char,std::char_traits<char>>);
    std::istream::getline(extraout_ECX_35,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_36,local_70c);
    std::istream::getline(extraout_ECX_37,(int *)local_70c,local_40c,1000,0x3d);
    std::istream::operator>>(extraout_ECX_38,local_70c);
    fVar14 = floor(__startTemp);
    fVar15 = floor(__dStopTemp);
    _nStepNumber = (int)ROUND(((float10)(double)fVar14 - fVar15) / (float10)__dTempInterval) + 1;
    local_77c = 0;
    std::vector<double,std::allocator<double>>::resize(this_01,&_dTempIn,_nStepNumber,&local_77c);
    local_784 = 0;
    std::vector<double,std::allocator<double>>::resize(this_02,&_dVeqF,_nStepNumber,&local_784);
    local_798 = 0;
    piVar12 = extraout_ECX_39;
    if (0 < (int)_nStepNumber) {
      do {
        local_76c = 9;
        std::vector<double,std::allocator<double>>::operator[](piVar12,&_dTempIn,local_798);
        std::istream::operator>>(extraout_ECX_40,local_70c);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_41,&_dVeqF,local_798);
        std::istream::operator>>(extraout_ECX_42,local_70c);
        pdVar8 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]
                           (extraout_ECX_43,&_dVeqF,local_798);
        *pdVar8 = *pdVar8 / 100.0;
        local_798 = local_798 + 1;
        piVar12 = extraout_ECX_44;
      } while (local_798 < (int)_nStepNumber);
    }
    local_76c = 9;
    std::ifstream::close(piVar12,(int *)local_70c);
    upperCase(this_03,local_71c,(int *)&_compostring);
    uVar6 = extraout_ECX_45;
    while( true ) {
      local_76c = 8;
      iVar9 = std::string::find(uVar6,local_71c,'_',0);
      if (iVar9 == -1) break;
      local_76c = 8;
      uVar11 = std::string::find(extraout_ECX_73,local_71c,'_',0);
      std::string::substr(this_04,local_72c,local_71c,0,uVar11);
      local_76c = 7;
      iVar9 = std::string::find(extraout_ECX_46,local_71c,'_',0);
      std::string::substr(this_05,local_73c,local_71c,iVar9 + 1,0xffffffff);
      local_76c = 6;
      std::string::operator=(this_06,local_71c,local_73c);
      local_76c = 7;
      std::string::~string(this_07,local_73c);
      uVar11 = std::string::find(extraout_ECX_47,local_71c,'_',0);
      std::string::substr(this_08,local_73c,local_71c,0,uVar11);
      local_76c = 5;
      pcVar10 = (char *)std::string::c_str(this_09,local_73c);
      fVar14 = atof(pcVar10);
      dVar16 = (double)fVar14;
      local_76c = 7;
      std::string::~string(this_10,local_73c);
      iVar9 = std::string::find(extraout_ECX_48,local_71c,'_',0);
      std::string::substr(this_11,local_73c,local_71c,iVar9 + 1,0xffffffff);
      local_76c = 4;
      std::string::operator=(this_12,local_71c,local_73c);
      local_76c = 7;
      std::string::~string(this_13,local_73c);
      bVar5 = std::operator==(extraout_ECX_49,local_72c,&DAT_0044f083);
      if (bVar5) {
        psVar13 = extraout_ECX_50;
        __B = dVar16;
      }
      else {
        local_76c = 7;
        bVar5 = std::operator==(extraout_ECX_50,local_72c,&DAT_0044f085);
        if (bVar5) {
          psVar13 = extraout_ECX_51;
          __C = dVar16;
        }
        else {
          local_76c = 7;
          bVar5 = std::operator==(extraout_ECX_51,local_72c,&DAT_0044f087);
          if (bVar5) {
            psVar13 = extraout_ECX_52;
            __Co = dVar16;
          }
          else {
            local_76c = 7;
            bVar5 = std::operator==(extraout_ECX_52,local_72c,&DAT_0044f08a);
            if (bVar5) {
              psVar13 = extraout_ECX_53;
              __Cr = dVar16;
            }
            else {
              local_76c = 7;
              bVar5 = std::operator==(extraout_ECX_53,local_72c,&DAT_0044f08d);
              if (bVar5) {
                psVar13 = extraout_ECX_54;
                __Cu = dVar16;
              }
              else {
                local_76c = 7;
                bVar5 = std::operator==(extraout_ECX_54,local_72c,&DAT_0044f090);
                if (bVar5) {
                  psVar13 = extraout_ECX_55;
                  __Mn = dVar16;
                }
                else {
                  local_76c = 7;
                  bVar5 = std::operator==(extraout_ECX_55,local_72c,&DAT_0044f093);
                  if (bVar5) {
                    psVar13 = extraout_ECX_56;
                    __Mo = dVar16;
                  }
                  else {
                    local_76c = 7;
                    bVar5 = std::operator==(extraout_ECX_56,local_72c,&DAT_0044f096);
                    if (bVar5) {
                      psVar13 = extraout_ECX_57;
                      __N = dVar16;
                    }
                    else {
                      local_76c = 7;
                      bVar5 = std::operator==(extraout_ECX_57,local_72c,&DAT_0044f098);
                      if (bVar5) {
                        psVar13 = extraout_ECX_58;
                        __Ni = dVar16;
                      }
                      else {
                        local_76c = 7;
                        bVar5 = std::operator==(extraout_ECX_58,local_72c,&DAT_0044f09b);
                        if (bVar5) {
                          psVar13 = extraout_ECX_59;
                          __Si = dVar16;
                        }
                        else {
                          local_76c = 7;
                          bVar5 = std::operator==(extraout_ECX_59,local_72c,&DAT_0044f09e);
                          if (bVar5) {
                            psVar13 = extraout_ECX_60;
                            __V = dVar16;
                          }
                          else {
                            local_76c = 7;
                            bVar5 = std::operator==(extraout_ECX_60,local_72c,&DAT_0044f0a0);
                            if (bVar5) {
                              psVar13 = extraout_ECX_61;
                              __W = dVar16;
                            }
                            else {
                              local_76c = 7;
                              bVar5 = std::operator==(extraout_ECX_61,local_72c,&DAT_0044f0a2);
                              if (bVar5) {
                                psVar13 = extraout_ECX_62;
                                __Al = dVar16;
                              }
                              else {
                                local_76c = 7;
                                bVar5 = std::operator==(extraout_ECX_62,local_72c,&DAT_0044f0a5);
                                if (bVar5) {
                                  psVar13 = extraout_ECX_63;
                                  __Nb = dVar16;
                                }
                                else {
                                  local_76c = 7;
                                  bVar5 = std::operator==(extraout_ECX_63,local_72c,&DAT_0044f0a8);
                                  if (bVar5) {
                                    psVar13 = extraout_ECX_64;
                                    __O = dVar16;
                                  }
                                  else {
                                    local_76c = 7;
                                    bVar5 = std::operator==(extraout_ECX_64,local_72c,&DAT_0044f0aa)
                                    ;
                                    if (bVar5) {
                                      psVar13 = extraout_ECX_65;
                                      __Ta = dVar16;
                                    }
                                    else {
                                      local_76c = 7;
                                      bVar5 = std::operator==(extraout_ECX_65,local_72c,
                                                              &DAT_0044f0ad);
                                      if (bVar5) {
                                        psVar13 = extraout_ECX_66;
                                        __Ti = dVar16;
                                      }
                                      else {
                                        local_76c = 7;
                                        bVar5 = std::operator!=(extraout_ECX_66,local_72c,
                                                                &DAT_0044f0b0);
                                        psVar13 = extraout_ECX_67;
                                        if (((bVar5) &&
                                            (bVar5 = std::operator!=(extraout_ECX_67,local_72c,
                                                                     &DAT_0044f0b3),
                                            psVar13 = extraout_ECX_68, bVar5)) &&
                                           (bVar5 = std::operator!=(extraout_ECX_68,local_72c,
                                                                    &DAT_0044f0b5),
                                           psVar13 = extraout_ECX_69, bVar5)) {
                                          psVar7 = std::operator<<((sentry *)&std::cout,"Element ");
                                          psVar7 = std::operator<<(psVar7,local_72c);
                                          psVar7 = std::operator<<(psVar7,
                                                  " has not been considered yet!!!");
                                          std::ostream::operator<<
                                                    (extraout_ECX_70,psVar7,
                                                     std::endl<char,std::char_traits<char>>);
                                          psVar13 = extraout_ECX_71;
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      local_76c = 8;
      std::string::~string(psVar13,local_72c);
      uVar6 = extraout_ECX_72;
    }
    __dBoronLimit = 0x3f40624dd2f1a9fc;
    __dBoronEffectP = 1.0;
    __dBoronEffectB = 1.0;
    if (0.0 < __B) {
      __dBoronEffectP = 5.0;
      __dBoronEffectB = 10.0;
      if (__B < 0.0005) {
        __dBoronEffectB = (__B * 9.0) / 0.0005 + 1.0;
        __dBoronEffectP = (__B * 4.0) / 0.0005 + 1.0;
      }
    }
    __qf = 0x4008000000000000;
    __qp = 3.0 - (__W * 1.62 + __Cr * 0.5 + __Mo * 0.5 + __Si) * 0.05;
    __sum_elements =
         __V + __W + __V + __W + __Si * 0.3 + __Mo * 1.4 + __Mn * 0.75 + __Cr * 0.6 + __C;
    local_7ac = __Cr * 22.0 * __Ni * __Mo;
    if (40.0 < (float)local_7ac) {
      local_7ac = 40.0;
    }
    fVar4 = (float)__C;
    fVar3 = (float)__Mn;
    fVar2 = (float)__Si;
    local_76c = 8;
    __dBoronEffectF = __dBoronEffectB;
    fVar14 = std::__cmath_power<double>((double)fVar2,2);
    fVar14 = ((((((((float10)(((693.0 - fVar4 * 150.0) - fVar3 * 35.0) - fVar2 * 75.0) +
                   fVar14 * (float10)18.0) - (float10)__Ni * (float10)15.0) -
                 (float10)__Cr * (float10)22.0 * (float10)__Ni * (float10)__C) - (float10)local_7ac)
               - (float10)9.0 * (float10)__Mo) - (float10)__W * (float10)15.0) -
             (float10)__Cr * (float10)18.6) + (float10)273.15;
    __TBs = (double)fVar14;
    if (fVar14 < (float10)0) {
      __TBs = 0.0;
    }
    local_76c = 8;
    psVar7 = std::operator<<((sentry *)&std::cout,"Calculated Bainite start temperature: ");
    psVar7 = (sentry *)std::ostream::operator<<(extraout_ECX_74,(int *)psVar7);
    psVar7 = std::operator<<(psVar7,"K");
    std::ostream::operator<<(extraout_ECX_75,psVar7,std::endl<char,std::char_traits<char>>);
    std::string::string(extraout_ECX_76,local_73c,(int *)&_compostring);
    local_76c = 3;
    fVar14 = calculateMs(local_73c);
    __TMs = (double)(fVar14 + (float10)273.15);
    local_76c = 8;
    std::string::~string(this_14,local_73c);
    if (__TMs < 0.0) {
      __TMs = 0.0;
    }
    local_76c = 8;
    psVar7 = std::operator<<((sentry *)&std::cout,"Calculated Martensite start temperature: ");
    psVar7 = (sentry *)std::ostream::operator<<(extraout_ECX_77,(int *)psVar7);
    psVar7 = std::operator<<(psVar7,"K");
    std::ostream::operator<<(extraout_ECX_78,psVar7,std::endl<char,std::char_traits<char>>);
    __ComF = __Cr * 600.0 * __Ni * __C +
             __Mn * 10.0 + __Ni * 6.0 + __Cr * __W * 150.0 + __C * 150.0 + __Cr * __Mo * 150.0;
    __CrMo = __Cr * 15.0 * __Mo;
    dVar16 = __Ni * 25.0 * __Mo;
    if (40.0 < dVar16) {
      dVar16 = 40.0;
    }
    __ComP = (__Mo + __W + __Mo + __W + __Mn + __CrMo + dVar16) * 5.42 + 1.79;
    dVar16 = -4.0;
    local_76c = 8;
    fVar14 = pow(10.0,-4.0);
    __ComB = (double)(fVar14 * (float10)dVar16);
    _DAT_0044e000 = 0x3fd0000000000000;
    __compo_factor = __W * 0.2 + __Mo * 0.2 + __Mn * 0.25 + __Ni * 0.25 + 2.0 + __Cr * 0.25;
    bVar5 = std::operator==(extraout_ECX_79,(undefined4 *)&_mode,&DAT_0044f136);
    if (bVar5) {
      _limit = 0;
      std::vector<double,std::allocator<double>>::resize(extraout_ECX_80,&_x,1);
      pdVar8 = (double *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_81,&_x,0);
      *pdVar8 = (double)((float)__percentage / 100.0);
    }
    else {
      _limit = 1;
      local_76c = 8;
      std::vector<double,std::allocator<double>>::resize(extraout_ECX_80,&_x,2);
      uVar11 = std::string::find(extraout_ECX_82,(int *)&_mode,'-',0);
      std::string::substr(this_15,local_73c,(int *)&_mode,0,uVar11);
      local_76c = 2;
      iVar9 = std::string::find(extraout_ECX_83,(int *)&_mode,'-',0);
      std::string::substr(this_16,local_72c,(int *)&_mode,iVar9 + 1,0xffffffff);
      local_76c = 1;
      pdVar8 = (double *)
               std::vector<double,std::allocator<double>>::operator[](extraout_ECX_84,&_x,0);
      pcVar10 = (char *)std::string::c_str(this_17,local_73c);
      fVar14 = atof(pcVar10);
      *pdVar8 = (double)(fVar14 / (float10)100.0);
      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_85,&_x,1);
      pdVar8 = (double *)std::string::c_str(this_18,local_72c);
      fVar14 = atof((char *)pdVar8);
      *pdVar8 = (double)(fVar14 / (float10)100.0);
      local_76c = 2;
      std::string::~string(this_19,local_72c);
      local_76c = 8;
      std::string::~string(this_20,local_73c);
    }
    local_76c = 8;
    calculateTTT();
    psVar13 = extraout_ECX_86;
    if (_nFlagCutOff != 0) {
      calculateCCT();
      psVar13 = extraout_ECX_87;
    }
    local_76c = 9;
    std::string::~string(psVar13,local_71c);
    local_76c = 0xffffffff;
    std::ifstream::~ifstream(this_21,(filebuf *)local_70c);
    __Unwind_SjLj_Unregister(&local_770);
    return 0;
  }
  psVar7 = std::operator<<((sentry *)&std::cerr,"Couldn\'t open file hslattt.in");
  std::ostream::operator<<(extraout_ECX_00,psVar7,std::endl<char,std::char_traits<char>>);
                    /* WARNING: Subroutine does not return */
  exit(0);
}

