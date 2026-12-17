// rea decompile_all
// name: mphase
// address: 0x45296e
// body: available
// range: 0x45296e-0x4531b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* mphase */

undefined4 __cdecl mphase(void)

{
  double dVar1;
  bool bVar2;
  double dVar3;
  size_t unaff_EBP;
  double dStackY_19f5c;
  int iStackY_19f50;
  int iStackY_19f4c;
  int iStackY_19f48;
  int iStackY_19f44;
  undefined4 auStackY_19f3c [148];
  int aiStackY_19cec [148];
  double dStackY_19a9c;
  double dStackY_19a94;
  double dStackY_19a8c;
  double dStackY_19a84;
  char cStackY_19a78;
  char cStackY_19a77;
  char cStackY_19a76;
  char cStackY_19a75;
  undefined4 uStackY_19a74;
  char cStackY_19a6d;
  double local_28c;
  int aiStackY_27c [148];
  int local_2c;
  undefined4 local_28;
  int local_24;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  int local_14;
  undefined1 local_e;
  char local_d;
  undefined4 uStackY_8;
  
  uStackY_8 = 0x45297b;
  __alloca(unaff_EBP);
  local_e = 0;
  _nos_phases_removed = 0;
  cStackY_19a6d = '\0';
  uStackY_19a74 = 2;
  cStackY_19a75 = '\0';
  cStackY_19a76 = '\0';
  cStackY_19a77 = '\0';
  cStackY_19a78 = '\0';
  dStackY_19a8c = 10000000000.0;
  bVar2 = false;
  local_1c = 0;
  uStackY_8 = 0x4529e8;
  conc_new_old();
  for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
    *(undefined4 *)(&_phasechange + local_24 * 4) = 0;
  }
  iStackY_19f44 = 0;
  for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
    aiStackY_27c[local_24] = (&_phapre)[local_24];
    if ((&_phapre)[local_24] == 1) {
      iStackY_19f44 = iStackY_19f44 + 1;
    }
  }
  if (_ncomp < iStackY_19f44) {
    cStackY_19a77 = '\x01';
  }
  for (iStackY_19f48 = 1; 0 < iStackY_19f48; iStackY_19f48 = iStackY_19f48 + 1) {
    local_20 = 0;
    local_28c = 0.0;
    uStackY_8 = 0x452a9b;
    resetp();
    uStackY_8 = 0x452aa0;
    s_to_c();
    _nsc = 1;
    uStackY_8 = 0x452abc;
    eqcalc();
    local_28 = 2;
    uStackY_8 = 0x452ac8;
    c_to_s();
    if (cStackY_19a75 != '\0') {
      uStackY_8 = 0x452adf;
      print_screen_results();
    }
    local_d = '\0';
    local_2c = 0;
    for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
      if ((&_phapre)[local_18] == 1) {
        local_2c = local_2c + 1;
        dVar1 = *(double *)(&_aphas + local_2c * 8) * *(double *)(&DAT_01526d40 + local_2c * 8);
        dVar3 = local_28c;
        if (local_28c < 0.0) {
          dVar3 = -local_28c;
        }
        if (dVar3 < dVar1) {
          local_28c = dVar1;
        }
        if (dVar1 <= 0.0) {
          if (cStackY_19a76 != '\0') {
            uStackY_8 = 0x452bcb;
            printf();
          }
          *(undefined4 *)(&_phase_removed + local_18 * 4) = 1;
          (&_phapre)[local_18] = 0;
          *(undefined4 *)(&_phasechange + local_18 * 4) = 0xffffffff;
          local_d = '\x01';
        }
      }
    }
    if (((3.0 <= local_28c) || (local_28c <= -1.0)) || (cStackY_19a77 != '\0')) {
      for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
        *(undefined4 *)(&_phase_removed + local_18 * 4) = 0;
        *(undefined4 *)(&_phasechange + local_18 * 4) = 0;
        auStackY_19f3c[local_18] = 0;
        aiStackY_19cec[local_18] = 0;
      }
      for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
        for (iStackY_19f4c = 1; iStackY_19f4c <= _npha2; iStackY_19f4c = iStackY_19f4c + 1) {
          (&_phapre)[iStackY_19f4c] = aiStackY_27c[iStackY_19f4c];
        }
        local_1c = 1;
        uStackY_8 = 0x452cf8;
        conc_new_old();
        if (aiStackY_27c[local_24] == 1) {
          if (aiStackY_19cec[local_24] == 0) {
            (&_phapre)[local_24] = 0;
          }
          aiStackY_19cec[local_24] = 1;
          bVar2 = true;
          iStackY_19f4c = 0;
          for (iStackY_19f50 = 1; iStackY_19f50 <= _npha2; iStackY_19f50 = iStackY_19f50 + 1) {
            if (((&_phapre)[iStackY_19f50] == 1) && (*(int *)(&_pripha + iStackY_19f50 * 4) == 1)) {
              iStackY_19f4c = iStackY_19f4c + 1;
            }
          }
          if (iStackY_19f4c == 0) {
            bVar2 = false;
          }
        }
        if (bVar2) {
          uStackY_8 = 0x452db5;
          resetp();
          uStackY_8 = 0x452dba;
          s_to_c();
          _nsc = 1;
          uStackY_8 = 0x452dd6;
          eqcalc();
          local_28 = 2;
          uStackY_8 = 0x452de8;
          hsval();
          uStackY_8 = 0x452ded;
          c_to_s();
          if (cStackY_19a75 != '\0') {
            uStackY_8 = 0x452e04;
            print_screen_results();
          }
          iStackY_19f50 = 0;
          dStackY_19a94 = 0.0;
          for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
            if (((&_phapre)[local_18] == 1) &&
               (iStackY_19f50 = iStackY_19f50 + 1,
               *(double *)(&_aphas + iStackY_19f50 * 8) *
               *(double *)(&DAT_01526d40 + iStackY_19f50 * 8) <= 0.0)) {
              (&_phapre)[local_18] = 0;
              cStackY_19a78 = '\x01';
            }
          }
          iStackY_19f50 = 0;
          if (cStackY_19a78 != '\0') {
            cStackY_19a78 = '\0';
            uStackY_8 = 0x452ea9;
            s_to_c();
            uStackY_8 = 0x452eae;
            resetp();
            _nsc = 1;
            uStackY_8 = 0x452eca;
            eqcalc();
            local_28 = 2;
            uStackY_8 = 0x452edc;
            hsval();
            uStackY_8 = 0x452ee1;
            c_to_s();
            if (cStackY_19a75 != '\0') {
              uStackY_8 = 0x452ef8;
              print_screen_results();
            }
          }
          for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
            if ((&_phapre)[local_18] == 1) {
              iStackY_19f50 = iStackY_19f50 + 1;
              dStackY_19a9c =
                   *(double *)(&_aphas + iStackY_19f50 * 8) *
                   *(double *)(&DAT_01526d40 + iStackY_19f50 * 8);
              if (0.0 <= dStackY_19a9c) {
                dStackY_19f5c = dStackY_19a9c + dStackY_19a94;
              }
              else {
                dStackY_19f5c = dStackY_19a94 - dStackY_19a9c;
              }
              dStackY_19a94 = dStackY_19f5c;
            }
          }
          dStackY_19a84 = __h - __t * __s;
          if ((dStackY_19a84 < dStackY_19a8c) && (dStackY_19a94 <= 1.01)) {
            dStackY_19a8c = dStackY_19a84;
            for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
              auStackY_19f3c[local_18] = (&_phapre)[local_18];
            }
            for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
              *(undefined8 *)(&_muarra + *(int *)(&_jcomp + local_14 * 4) * 8) =
                   *(undefined8 *)(&_rmy + local_14 * 8);
            }
          }
          bVar2 = false;
        }
      }
      for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
        (&_phapre)[local_18] = auStackY_19f3c[local_18];
      }
      for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
        if (aiStackY_27c[local_24] != (&_phapre)[local_24]) {
          *(undefined4 *)(&_phase_removed + local_24 * 4) = 1;
          *(undefined4 *)(&_phasechange + local_24 * 4) = 0xffffffff;
        }
      }
      uStackY_8 = 0x4530d7;
      s_to_c();
      uStackY_8 = 0x4530dc;
      resetp();
      _nsc = 1;
      uStackY_8 = 0x4530f8;
      eqcalc();
      local_28 = 2;
      uStackY_8 = 0x45310a;
      hsval();
      uStackY_8 = 0x45310f;
      c_to_s();
      if (cStackY_19a75 != '\0') {
        uStackY_8 = 0x453126;
        print_screen_results();
      }
      local_d = '\0';
    }
    if (local_d == '\0') break;
  }
  if (cStackY_19a6d == '\0') {
    for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
      *(undefined8 *)(&_muarra + *(int *)(&_jcomp + local_14 * 4) * 8) =
           *(undefined8 *)(&_rmy + local_14 * 8);
    }
  }
  for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
    if (aiStackY_27c[local_24] != (&_phapre)[local_24]) {
      _nos_phases_removed = _nos_phases_removed + 1;
    }
  }
  return 0;
}

