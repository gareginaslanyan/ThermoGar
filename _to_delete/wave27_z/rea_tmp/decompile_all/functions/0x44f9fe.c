// rea decompile_all
// name: initph
// address: 0x44f9fe
// body: available
// range: 0x44f9fe-0x450476 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0044fac0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* initph */

undefined4 __cdecl initph(undefined4 param_1)

{
  float10 fVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int local_210;
  int local_1fc;
  int local_1f8;
  undefined4 local_1f4;
  char local_1ed;
  double adStack_1ec [30];
  double adStack_fc [30];
  
  _i_pol = 1;
  initph::lowpha = 0;
  _equil_error = '\0';
  if (_initph_error == '\x01') {
    for (local_210 = 1; local_210 <= _npha2; local_210 = local_210 + 1) {
      (&_phapre)[local_210] = 0;
    }
  }
  local_1ed = '\0';
  local_1f4 = 0;
  local_1f8 = 0;
  local_1fc = 0;
  _gmin = 0.0;
  for (initph::iphs = 1; initph::iphs <= _npha2; initph::iphs = initph::iphs + 1) {
    if ((*(int *)(&_pripha + initph::iphs * 4) == 1) && ((&_dormant)[initph::iphs] == '\0')) {
      if (local_1ed != '\0') {
        printf("Trying primary phase: %s\n",(&_phase_name_in)[initph::iphs]);
      }
      one_phase(param_1,&initph::iphs);
      _g = __h - __t * __s;
      if (_g < _gmin) {
        initph::lowpha = initph::iphs;
        _gmin = _g;
        for (initph::icmp = 1; initph::icmp <= _ncomp; initph::icmp = initph::icmp + 1) {
          *(undefined8 *)(&_muarra + *(int *)(&_jcomp + initph::icmp * 4) * 8) =
               *(undefined8 *)(&_rmy + initph::icmp * 8);
        }
      }
      if (local_1ed != '\0') {
        uVar2 = SUB84(_g,0);
        uVar3 = (undefined4)((ulonglong)_g >> 0x20);
        printf("G and Mu values: %10.3e ",uVar2,uVar3);
        for (initph::icmp = 1; initph::icmp <= _ncomp; initph::icmp = initph::icmp + 1) {
          uVar2 = (undefined4)*(undefined8 *)(&_rmy + initph::icmp * 8);
          uVar3 = (undefined4)((ulonglong)*(undefined8 *)(&_rmy + initph::icmp * 8) >> 0x20);
          printf(" %10.3e ",uVar2,uVar3);
        }
        printf(&DAT_004c2830,uVar2,uVar3);
      }
    }
  }
  if (initph::lowpha == 0) {
    if (_typflg != 5) {
      printf("!!! Error determining phase with lowest delta G value !!!\n");
    }
  }
  else {
    (&_phapre)[initph::lowpha] = 1;
    if (local_1ed != '\0') {
      printf("Phase with lowest delta G is: %s",(&_phase_name_in)[initph::lowpha]);
    }
  }
  if (_typflg == 5) {
    initph::iphs = 1;
    DAT_00545524 = 1;
    __t = __t - 0.1;
    mphase_short(param_1,2);
    _h1 = __h;
    __t = __t + 0.1;
    mphase_short(param_1,2);
    _h2 = __h;
    __cp = (__h - _h1) / 0.1;
    print_summary_out(param_1,&local_1f4,0);
  }
  else {
    if (local_1ed != '\0') {
      printf("### About to start minimisation procedure ###\n");
    }
    local_210 = 0;
    for (initph::i1 = 1; 0 < initph::i1; initph::i1 = initph::i1 + 1) {
      local_210 = local_210 + 1;
      if ((initph::i1 == 1) && (_first != '\0')) {
        printf("Working out start equilibrium......\n");
        fflush(_iob_exref + 0x20);
      }
      if ((1 < initph::i1) && (_first != '\0')) {
        printf("Working OK......\n");
        fflush(_iob_exref + 0x20);
      }
      if (local_1ed != '\0') {
        printf("\nPhases present\n");
        fflush(_iob_exref + 0x20);
        for (initph::iphs = 1; initph::iphs <= _npha2; initph::iphs = initph::iphs + 1) {
          if ((&_phapre)[initph::iphs] == 1) {
            printf(&DAT_004c290c,(&_phase_name_in)[initph::iphs]);
            fflush(_iob_exref + 0x20);
          }
        }
      }
      stability_check(param_1,1,0);
      mphase(param_1);
      for (initph::icmp = 1; initph::icmp <= _ncomp; initph::icmp = initph::icmp + 1) {
        *(undefined8 *)(&_muarra + *(int *)(&_jcomp + initph::icmp * 4) * 8) =
             *(undefined8 *)(&_rmy + initph::icmp * 8);
      }
      if ((_initph_error == '\x01') || (0x19 < local_210)) {
        _initph_error = 1;
        return 0;
      }
      if (_nos_phases_added + _nos_phases_removed == 0) {
        major_reset(param_1,&local_1fc);
        if ((local_1f8 != 0) || (local_1fc == 0)) break;
        local_1f8 = 1;
        if (local_1ed != '\0') {
          printf("Phase(s) have been reset \n");
        }
      }
    }
    if (_first != '\0') {
      printf("\nPhases present\n");
      fflush(_iob_exref + 0x20);
      for (initph::iphs = 1; initph::iphs <= _npha2; initph::iphs = initph::iphs + 1) {
        if ((&_phapre)[initph::iphs] == 1) {
          printf(&DAT_004c290c,(&_phase_name_in)[initph::iphs]);
          fflush(_iob_exref + 0x20);
        }
      }
      printf(&DAT_004c2830);
      fflush(_iob_exref + 0x20);
    }
    if ((((_typflg == 0) || (_typflg == 1)) || (_typflg == 3)) ||
       ((_typflg == 4 || (_typflg == 0xb)))) {
      fVar1 = (float10)temp_output(SUB84(__t,0),(int)((ulonglong)__t >> 0x20),(int)_temp_unit);
      printf("T(%c) = %-7.2f\n",(int)_temp_unit,(double)fVar1);
      fflush(_iob_exref + 0x20);
    }
    if (_typflg == 2) {
      printf("x[%-2s] = %7.4f\n",(&_elem_name_in)[_indx1],(int)*(undefined8 *)(&_x_in + _indx1 * 8),
             (int)((ulonglong)*(undefined8 *)(&_x_in + _indx1 * 8) >> 0x20));
      fflush(_iob_exref + 0x20);
    }
    if (((_typflg == 0) || (_typflg == 1)) ||
       ((_typflg == 2 || (((_typflg == 4 || (_typflg == 5)) || (_typflg == 0xb)))))) {
      __t = __t - 0.1;
      mphase_short(param_1,2);
      _h1 = __h;
      for (initph::i1 = 1; initph::i1 <= _ncomp; initph::i1 = initph::i1 + 1) {
        adStack_fc[initph::i1] = *(double *)(&_rmy + initph::i1 * 8);
      }
      __t = __t + 0.1;
      mphase_short(param_1,2);
      _h2 = __h;
      for (initph::i1 = 1; initph::i1 <= _ncomp; initph::i1 = initph::i1 + 1) {
        adStack_1ec[initph::i1] = *(double *)(&_rmy + initph::i1 * 8);
      }
      for (initph::i1 = 1; initph::i1 <= _ncomp; initph::i1 = initph::i1 + 1) {
        *(double *)(&_partial_h + initph::i1 * 8) =
             adStack_1ec[initph::i1] +
             ((adStack_fc[initph::i1] - adStack_1ec[initph::i1]) / 0.1) * __t;
      }
      __cp = (_h2 - _h1) / 0.1;
      print_summary_out(param_1,&local_1f4,0);
      if (_dormant_flag != '\0') {
        fprintf(_dg_out,"Temp        ");
        for (initph::i = 1; initph::i <= _npha2; initph::i = initph::i + 1) {
          if ((&_dormant)[initph::i] != '\0') {
            fprintf(_dg_out,"%-12s ",(&_phase_name_in)[initph::i]);
          }
        }
        for (initph::i = 1; initph::i <= _npha2; initph::i = initph::i + 1) {
          if ((&_dormant)[initph::i] != '\0') {
            *(undefined8 *)(&_drifrc_old + initph::i * 8) =
                 *(undefined8 *)(&_drifrc + initph::i * 8);
          }
        }
      }
    }
    for (initph::iphs = 1; initph::iphs <= _npha2; initph::iphs = initph::iphs + 1) {
      if (((&_phapre)[initph::iphs] == 0) && ((&_exist)[initph::iphs] != '\0')) {
        printf("Phase %s is not present, end calculation\n",(&_phase_name_in)[initph::iphs]);
        _exit_flag = 1;
        return 0;
      }
      if (((&_phapre)[initph::iphs] == 1) && ((&_stop_when_present)[initph::iphs] != '\0')) {
        printf("Phase %s has appeared, end calculation\n",(&_phase_name_in)[initph::iphs]);
        _exit_flag = 1;
        return 0;
      }
    }
    if (_typflg == 3) {
      if ((_first == '\0') && (_equil_error != '\0')) {
        return 0;
      }
      scheil(param_1,SUB84(__t,0),(int)((ulonglong)__t >> 0x20),0);
    }
    _first = '\0';
  }
  return 0;
}

