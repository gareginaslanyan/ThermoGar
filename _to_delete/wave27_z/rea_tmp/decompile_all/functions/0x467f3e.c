// rea decompile_all
// name: stepping
// address: 0x467f3e
// body: available
// range: 0x467f3e-0x468a1f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004685da) */
/* WARNING: Removing unreachable block (ram,0x004685e1) */
/* WARNING: Removing unreachable block (ram,0x004685ec) */
/* WARNING: Removing unreachable block (ram,0x004685f9) */
/* WARNING: Removing unreachable block (ram,0x00468613) */
/* WARNING: Removing unreachable block (ram,0x0046861a) */
/* WARNING: Removing unreachable block (ram,0x00468641) */
/* WARNING: Removing unreachable block (ram,0x00468648) */
/* WARNING: Removing unreachable block (ram,0x00468653) */
/* WARNING: Removing unreachable block (ram,0x0046866e) */
/* WARNING: Removing unreachable block (ram,0x004686a2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* stepping */

undefined4 __cdecl stepping(void)

{
  size_t unaff_EBX;
  undefined8 auStackY_88c [18];
  double adStackY_7fc [30];
  double adStackY_70c [30];
  undefined8 local_61c;
  double local_614;
  double local_60c;
  double local_604;
  double local_5fc;
  double local_5f4;
  undefined4 auStackY_5ec [179];
  undefined4 auStackY_320 [182];
  int local_48;
  int local_44;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 local_c;
  
  local_c = 0x467f4c;
  __alloca(unaff_EBX);
  _invariant = 0;
  local_2c = 0;
  local_3c = 2;
  local_38 = 2;
  local_44 = 0;
  local_61c = 0x3fb999999999999a;
  _nos_phases_added = 0;
  _nos_phases_removed = 0;
  for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
    *(undefined4 *)(&_phasechange + local_24 * 4) = 0;
  }
  if (((_typflg == 1) || (_typflg == 3)) || (_typflg == 0xb)) {
    for (local_18 = 1; local_18 <= _ncomp2; local_18 = local_18 + 1) {
      *(undefined8 *)(&_x + local_18 * 8) = *(undefined8 *)(&_xstart + local_18 * 8);
    }
    local_40 = _nos_steps_t;
  }
  if (_typflg == 2) {
    local_40 = _nos_steps_x;
  }
  local_30 = 1;
  do {
    if (local_40 + -1 < local_30) {
      return 0;
    }
    local_48 = 1;
    local_10 = 1;
    local_14 = 0;
    if (((_equil_error != '\0') || (_dichotomy_error != '\0')) && (_pb_find != '\0')) {
      local_30 = local_30 + 1;
    }
    _dichotomy_error = '\0';
    _equil_error = '\0';
    for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
      auStackY_5ec[local_24] = (&_phapre)[local_24];
      *(undefined4 *)(&_phapre_old + local_24 * 4) = (&_phapre)[local_24];
    }
    for (local_1c = 1; local_1c <= _npha2; local_1c = local_1c + 1) {
      *(undefined4 *)(&_phasechange + local_1c * 4) = 0;
    }
    _ncomp = _ncomp2;
    for (local_20 = 1; local_20 <= _ncomp2; local_20 = local_20 + 1) {
      auStackY_88c[local_20] = *(undefined8 *)(&_x + local_20 * 8);
    }
    local_614 = (double)(local_30 + -1);
    local_60c = (double)local_30;
    __step_end_master = (double)local_30;
    local_c = 0x468167;
    step_value();
    local_28 = 0;
    local_c = 0x468185;
    conc_new_old();
    if (_pb_find == '\0') {
      local_34 = 1;
LAB_00468478:
      if (0 < local_34) {
        local_c = 0x46848e;
        mphase();
        local_c = 0x4684aa;
        stability_check();
        if ((_nos_phases_added != 0) || (_nos_phases_removed != 0)) {
          if (local_34 < 0x15) break;
          local_28 = 1;
          local_c = 0x4684e0;
          conc_new_old();
          for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
            (&_phapre)[local_24] = auStackY_5ec[local_24];
          }
          local_10 = 0;
          local_48 = 0;
        }
      }
      goto LAB_00468527;
    }
    if (_initph_error == '\0') {
      local_c = 0x4681a7;
      mphase();
    }
    else if (_initph_error != '\0') {
      _initph_error = '\0';
      local_c = 0x4681c8;
      initph();
      _nos_phases_added = 0;
      _nos_phases_removed = 0;
      for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
        if ((&_phapre)[local_24] != *(int *)(&_phapre_old + local_24 * 4)) {
          if ((&_phapre)[local_24] == 1) {
            _nos_phases_added = _nos_phases_added + 1;
          }
          else if (*(int *)(&_phapre_old + local_24 * 4) == 1) {
            _nos_phases_removed = _nos_phases_removed + 1;
          }
        }
      }
    }
    local_c = 0x46824e;
    stability_check();
    local_34 = 1;
    while( true ) {
      if (local_34 < 1) goto LAB_004683d5;
      if (_nos_phases_removed + _nos_phases_added == 1) {
        if (1 < local_34) {
          local_614 = __phase_boundary_value;
        }
        local_14 = 1;
        for (local_1c = 1; local_1c <= _npha2; local_1c = local_1c + 1) {
          if ((*(int *)(&_phasechange + local_1c * 4) >> 0x1f ^
              *(uint *)(&_phasechange + local_1c * 4)) -
              (*(int *)(&_phasechange + local_1c * 4) >> 0x1f) == 1) {
            local_44 = local_1c;
          }
        }
        local_c = 0x4682e5;
        phase_boundary();
        if (_exit_flag != '\0') {
          return 0;
        }
        local_c = 0x468320;
        step_value();
        if ((_equil_error == '\0') || (_initph_error == '\0')) {
          local_c = 0x468355;
          mphase();
        }
        else {
          _equil_error = '\0';
          local_c = 0x468347;
          initph();
        }
        local_c = 0x468370;
        stability_check();
      }
      if (_nos_phases_removed + _nos_phases_added == 0) goto LAB_004683d5;
      if (1 < _nos_phases_removed + _nos_phases_added) break;
      local_34 = local_34 + 1;
    }
    for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
      if (*(int *)(&_phasechange + local_24 * 4) == 0) {
        *(undefined4 *)(&_phapre_old + local_24 * 4) = (&_phapre)[local_24];
      }
    }
LAB_004683d5:
    if (1 < _nos_phases_removed + _nos_phases_added) {
      local_10 = 1;
      if (local_14 == 1) {
        local_48 = 1;
        local_614 = __phase_boundary_value;
      }
      _dichotomy_error = '\0';
      local_c = 0x468424;
      dichotomy();
      if (_dichotomy_error != '\0') {
        local_10 = 0;
        local_30 = local_30 + -1;
      }
      if (_exit_flag != '\0') {
        return 0;
      }
    }
    if (_pb_error != '\0') {
      local_10 = 0;
      _pb_error = '\0';
    }
LAB_00468527:
    if (local_10 == 1) {
      if (((_typflg == 1) || (_typflg == 3)) || (_typflg == 0xb)) {
        local_c = 0x468567;
        temp_output();
        local_c = 0x468582;
        printf();
        local_c = 0x468592;
        fflush();
      }
      if (_typflg == 2) {
        local_c = 0x4685c1;
        printf();
        local_c = 0x4685d1;
        fflush();
      }
      if ((_restart != '\0') &&
         ((((_typflg == 0 || (_typflg == 1)) || (_typflg == 0xb)) &&
          (__tstart_original + 1e-06 < __t)))) {
        local_48 = 0;
      }
      if (local_48 == 1) {
        local_c = 0x468720;
        step_value();
        if (_typflg == 3) {
          local_c = 0x46873e;
          mphase_short();
          local_c = 0x46875c;
          scheil();
          if (_exit_flag != '\0') {
            return 0;
          }
        }
        else {
          __t = __t - 0.1;
          local_c = 0x4687a9;
          mphase_short();
          local_5fc = __h;
          for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
            adStackY_70c[local_1c] = *(double *)(&_rmy + local_1c * 8);
          }
          __t = __t + 0.1;
          local_c = 0x468807;
          mphase_short();
          local_604 = __h;
          for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
            adStackY_7fc[local_1c] = *(double *)(&_rmy + local_1c * 8);
          }
          for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
            *(double *)(&_partial_h + local_1c * 8) =
                 adStackY_7fc[local_1c] +
                 ((adStackY_70c[local_1c] - adStackY_7fc[local_1c]) / 0.1) * __t;
          }
          __cp = (local_604 - local_5fc) / 0.1;
          local_c = 0x4688c4;
          print_summary_out();
          if (_exit_flag != '\0') {
            return 0;
          }
          if (_dormant_flag != '\0') {
            local_c = 0x468908;
            fprintf();
            for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
              if ((&_dormant)[local_18] != '\0') {
                local_5f4 = ((*(double *)(&_drifrc + local_18 * 8) -
                             *(double *)(&_drifrc_old + local_18 * 8)) / 20.0) * __t +
                            *(double *)(&_drifrc + local_18 * 8);
                local_c = 0x4689b2;
                fprintf();
                *(undefined8 *)(&_drifrc_old + local_18 * 8) =
                     *(undefined8 *)(&_drifrc + local_18 * 8);
              }
            }
          }
        }
      }
      for (local_24 = 1; local_24 <= _npha2; local_24 = local_24 + 1) {
        auStackY_320[local_24] = (&_phapre)[local_24];
      }
    }
    local_30 = local_30 + 1;
  } while( true );
  local_34 = local_34 + 1;
  goto LAB_00468478;
}

