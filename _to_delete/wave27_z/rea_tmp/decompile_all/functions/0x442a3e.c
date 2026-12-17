// rea decompile_all
// name: dichotomy
// address: 0x442a3e
// body: available
// range: 0x442a3e-0x442e6a inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* dichotomy */

undefined4 __cdecl dichotomy(double param_1,double param_2)

{
  undefined8 local_54;
  double local_4c;
  double local_44;
  double local_3c;
  int local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  double local_14;
  int local_8;
  
  local_24 = 10;
  local_28 = 1;
  local_2c = 2;
  local_30 = 0;
  local_44 = (param_2 - param_1) / 2.0;
  local_4c = param_1;
  _nos_phases_added = 0;
  _nos_phases_removed = 0;
  local_54 = 0;
  for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
    *(undefined4 *)(&_startpha + local_8 * 4) = *(undefined4 *)(&_phapre_old + local_8 * 4);
    (&_phapre)[local_8] = *(undefined4 *)(&_phapre_old + local_8 * 4);
  }
  for (local_1c = 1; local_1c <= local_8; local_1c = local_1c + 1) {
    *(undefined4 *)(&_phasechange + local_8 * 4) = 0;
  }
  local_14 = param_1;
  local_3c = local_44;
  for (local_1c = 1; local_1c <= local_24; local_1c = local_1c + 1) {
    if (local_28 == 1) {
      local_14 = local_14 + local_44;
    }
    else {
      local_44 = local_44 / 2.0;
      if (_nos_phases_removed + _nos_phases_added == 0) {
        local_14 = local_14 + local_44;
        if ((local_44 < 0.0) && (local_14 <= param_2)) {
          return 0;
        }
        if ((0.0 < local_44) && (param_2 <= local_14)) {
          return 0;
        }
      }
      if (1 < _nos_phases_removed + _nos_phases_added) {
        local_14 = local_14 - local_44;
      }
    }
    step_value(&local_54,SUB84(local_14,0),(int)((ulonglong)local_14 >> 0x20),(int)_step_type);
    _nos_phases_added = 0;
    _nos_phases_removed = 0;
    for (local_20 = 1; local_20 <= _npha2; local_20 = local_20 + 1) {
      *(undefined4 *)(&_phasechange + local_20 * 4) = 0;
    }
    mphase(&_x);
    if (_equil_error != '\0') {
      _dichotomy_error = 1;
      return 0;
    }
    stability_check(&_x,local_2c,0);
    local_28 = local_28 + 1;
    if (_nos_phases_removed + _nos_phases_added == 1) {
      for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
        if ((*(int *)(&_phasechange + local_18 * 4) >> 0x1f ^
            *(uint *)(&_phasechange + local_18 * 4)) -
            (*(int *)(&_phasechange + local_18 * 4) >> 0x1f) == 1) {
          local_30 = local_18;
        }
      }
      phase_boundary(SUB84(param_1,0),(int)((ulonglong)param_1 >> 0x20),SUB84(param_2,0),
                     (int)((ulonglong)param_2 >> 0x20),local_30);
      if (_exit_flag != '\0') {
        return 0;
      }
      for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
        *(undefined4 *)(&_startpha + local_8 * 4) = (&_phapre)[local_8];
      }
      local_14 = __phase_boundary_value;
      local_44 = param_2 - __phase_boundary_value;
      local_28 = 1;
    }
    for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
      (&_phapre)[local_8] = *(undefined4 *)(&_startpha + local_8 * 4);
    }
  }
  if (local_24 < local_28) {
    _dichotomy_error = 1;
    for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
      if (*(int *)(&_phasechange + local_8 * 4) == -1) {
        (&_phapre)[local_8] = 0;
      }
      if (*(int *)(&_phasechange + local_8 * 4) == 1) {
        (&_phapre)[local_8] = 1;
      }
    }
    step_value(&local_54,(int)__step_end_master,(int)((ulonglong)__step_end_master >> 0x20),
               (int)_step_type);
    mphase(&_x);
    for (local_20 = 1; local_20 < 6; local_20 = local_20 + 1) {
      stability_check(&_x,1,0);
      mphase(&_x);
      if (_nos_phases_added + _nos_phases_removed == 0) break;
    }
    for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
      *(undefined4 *)(&_phasechange + local_8 * 4) = 0;
    }
  }
  return 0;
}

