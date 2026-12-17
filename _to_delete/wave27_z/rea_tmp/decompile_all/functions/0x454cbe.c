// rea decompile_all
// name: phase_boundary
// address: 0x454cbe
// body: available
// range: 0x454cbe-0x455be6 inclusive
// range: 0x455c3e-0x455c5c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0045520b) */
/* WARNING: Removing unreachable block (ram,0x00454e7e) */
/* WARNING: Removing unreachable block (ram,0x00454df8) */
/* WARNING: Removing unreachable block (ram,0x00455109) */
/* WARNING: Removing unreachable block (ram,0x00455544) */
/* WARNING: Removing unreachable block (ram,0x00454ecf) */
/* WARNING: Removing unreachable block (ram,0x004555aa) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* phase_boundary */

undefined4 __cdecl phase_boundary(undefined4 param_1,undefined4 param_2,double param_3,int param_4)

{
  double dVar1;
  double dVar2;
  double dVar3;
  string *this;
  string *extraout_ECX;
  string *this_00;
  string *this_01;
  string *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  string *this_06;
  size_t unaff_EBX;
  double dStackY_19904;
  char acStackY_1989c [104416];
  double local_bc;
  double local_b4;
  double local_ac;
  double local_6c;
  double local_54;
  int local_48;
  int local_40;
  string *local_2c;
  
  __alloca(unaff_EBX);
  __Unwind_SjLj_Register();
  _pb_error = 0;
  _p_boundary = 1;
  _invariant = '\0';
  local_48 = 0;
  dVar1 = (param_3 - (double)CONCAT44(param_2,param_1)) / 2.0;
  _pb_type_flag = 1;
  std::string::string(this);
  __phase_zero_amount = 0.0;
  step_value();
  for (local_2c = (string *)0x1; (int)local_2c <= _npha2; local_2c = local_2c + 1) {
    if ((*(int *)(&_phasechange + (int)local_2c * 4) >> 0x1f ^
        *(uint *)(&_phasechange + (int)local_2c * 4)) -
        (*(int *)(&_phasechange + (int)local_2c * 4) >> 0x1f) == 1) {
      (&_phapre)[(int)local_2c] = 1;
      this_00 = local_2c;
      if (*(int *)(&_phasechange + (int)local_2c * 4) == 1) {
        std::string::operator=(local_2c,acStackY_1989c);
        this_00 = extraout_ECX;
      }
      if (*(int *)(&_phasechange + (int)local_2c * 4) == -1) {
        std::string::operator=(this_00,acStackY_1989c);
      }
    }
    if ((&_phapre)[(int)local_2c] == 1) {
      local_48 = local_48 + 1;
    }
  }
  if (_ncomp2 < local_48) {
    _invariant = '\x01';
    _pb_type_flag = 0;
    for (local_2c = (string *)0x1; (int)local_2c <= _npha2; local_2c = (string *)((int)local_2c + 1)
        ) {
      if ((*(int *)(&_phasechange + (int)local_2c * 4) >> 0x1f ^
          *(uint *)(&_phasechange + (int)local_2c * 4)) -
          (*(int *)(&_phasechange + (int)local_2c * 4) >> 0x1f) == 1) {
        (&_phapre)[(int)local_2c] = 0;
      }
    }
  }
  conc_new_old();
  local_b4 = ((double)CONCAT44(param_2,param_1) + param_3) / 2.0;
  step_value();
  mphase_short();
  local_54 = __phase_zero_amount;
  step_value();
  if (_pb_type_flag == 1) {
    local_40 = 0;
    mphase_short();
    local_bc = dVar1 / 10.0 + local_b4;
    for (local_2c = (string *)0x1; 0 < (int)local_2c; local_2c = (string *)((int)local_2c + 1)) {
      local_40 = local_40 + 1;
      dVar2 = local_b4 - local_54 / ((__phase_zero_amount - local_54) / (local_bc - local_b4));
      local_54 = __phase_zero_amount;
      local_b4 = local_bc;
      step_value();
      mphase_short();
      __phase_boundary_value = dVar2;
      if ((__phase_zero_amount <= -2.0) || (2.0 <= __phase_zero_amount)) {
LAB_004551b6:
        _pb_type_flag = 0;
        _pb_difficult = 1;
        break;
      }
      if (0.0 <= dVar2 - local_bc) {
        local_bc = dVar2 - local_bc;
      }
      else {
        local_bc = -(dVar2 - local_bc);
      }
      if (dVar1 + dVar1 < local_bc) goto LAB_004551b6;
      dVar3 = __phase_zero_amount;
      if (__phase_zero_amount < 0.0) {
        dVar3 = -__phase_zero_amount;
      }
      if ((dVar3 < 1e-07) || (9 < local_40)) break;
      local_bc = dVar2;
    }
  }
  if (_pb_type_flag == 0) {
    local_40 = 0;
    conc_new_old();
    for (local_2c = (string *)0x1; (int)local_2c <= _npha2; local_2c = (string *)((int)local_2c + 1)
        ) {
      if ((*(int *)(&_phasechange + (int)local_2c * 4) >> 0x1f ^
          *(uint *)(&_phasechange + (int)local_2c * 4)) -
          (*(int *)(&_phasechange + (int)local_2c * 4) >> 0x1f) == 1) {
        (&_phapre)[(int)local_2c] = 0;
      }
    }
    local_b4 = ((double)CONCAT44(param_2,param_1) + param_3) / 2.0;
    step_value();
    mphase_short();
    stability_check();
    local_6c = __df_specific_phase;
    local_bc = dVar1 / 10.0 + local_b4;
    step_value();
    mphase_short();
    stability_check();
    for (local_2c = (string *)0x1; 0 < (int)local_2c; local_2c = (string *)((int)local_2c + 1)) {
      local_40 = local_40 + 1;
      local_ac = local_b4 - local_6c / ((__df_specific_phase - local_6c) / (local_bc - local_b4));
      if (0.0 <= local_ac - local_b4) {
        dVar2 = local_ac - local_b4;
      }
      else {
        dVar2 = -(local_ac - local_b4);
      }
      if (dVar1 / 3.0 < dVar2) {
        if (local_b4 < local_ac) {
          local_ac = dVar1 / 3.0 + local_b4;
        }
        if (local_ac < local_b4) {
          local_ac = local_b4 - dVar1 / 3.0;
        }
      }
      local_6c = __df_specific_phase;
      local_b4 = local_bc;
      local_bc = local_ac;
      step_value();
      mphase_short();
      stability_check();
      __phase_boundary_value = local_ac;
      dVar2 = __df_specific_phase;
      if (__df_specific_phase < 0.0) {
        dVar2 = -__df_specific_phase;
      }
      if ((dVar2 < 1e-05) || (0x1d < local_40)) break;
    }
  }
  dVar1 = __t;
  if (_phase_boundary_phase_old == param_4) {
    dStackY_19904 = __t_pb_old - __t;
    if (__t_pb_old - __t < 0.0) {
      dStackY_19904 = -dStackY_19904;
    }
    if (0.0 <= __tstepsz / 10.0) {
      dVar2 = __tstepsz / 10.0;
    }
    else {
      dVar2 = __tstepsz / -10.0;
    }
    if (dStackY_19904 <= dVar2) {
      _pb_error = 1;
      step_value();
      initph();
      _p_boundary = 0;
      std::string::~string(this_01);
      goto LAB_00455c3e;
    }
  }
  step_value();
  if (((__tstepsz <= 0.0) || (dVar1 < __t)) || (_typflg == 2)) {
    if (((0.0 <= __tstepsz) || (__t < dVar1)) || (_typflg == 2)) {
      __t = dVar1;
      if ((_invariant == '\0') && (_pb_type_flag == 0)) {
        (&_phapre)[param_4] = 1;
      }
      if (((_typflg == 1) || (_typflg == 3)) || (_typflg == 0xb)) {
        step_value();
        temp_output();
        printf();
        fflush();
      }
      if (_typflg == 2) {
        step_value();
        printf();
        fflush();
      }
      printf();
      std::string::c_str(this_03);
      printf();
      fflush();
      if (_typflg == 3) {
        mphase_short();
        scheil();
      }
      else if ((_restart == '\0') || (__t < __tstart_original + 1e-06)) {
        mphase_short();
        print_summary_out();
      }
      fprintf();
      _phase_boundary_phase_old = param_4;
      __t_pb_old = __t;
      for (local_2c = (string *)0x1; (int)local_2c <= _npha2;
          local_2c = (string *)((int)local_2c + 1)) {
        if (*(int *)(&_phasechange + (int)local_2c * 4) == -1) {
          (&_phapre)[(int)local_2c] = 0;
        }
        if ((*(int *)(&_phasechange + (int)local_2c * 4) == 1) && (_invariant == '\x01')) {
          (&_phapre)[(int)local_2c] = 1;
        }
        if (((&_phapre)[(int)local_2c] == 0) && ((&_exist)[(int)local_2c] == '\x01')) {
          printf();
          _exit_flag = 1;
          _p_boundary = 0;
          std::string::~string(this_05);
          goto LAB_00455c3e;
        }
        if (((&_phapre)[(int)local_2c] == 1) && ((&_stop_when_present)[(int)local_2c] != '\0')) {
          printf();
          _exit_flag = 1;
          _p_boundary = 0;
          std::string::~string(this_06);
          goto LAB_00455c3e;
        }
      }
      if (_invariant == '\0') {
        for (local_2c = (string *)0x1; (int)local_2c <= _npha2;
            local_2c = (string *)((int)local_2c + 1)) {
          *(undefined4 *)(&_phasechange + (int)local_2c * 4) = 0;
        }
      }
      _invariant = '\0';
      _p_boundary = 0;
      _pb_difficult = 0;
      std::string::~string(this_04);
    }
    else {
      _p_boundary = 0;
      std::string::~string(this_02);
    }
  }
  else {
    _p_boundary = 0;
    std::string::~string(this_02);
  }
LAB_00455c3e:
  __Unwind_SjLj_Unregister();
  return 0;
}

