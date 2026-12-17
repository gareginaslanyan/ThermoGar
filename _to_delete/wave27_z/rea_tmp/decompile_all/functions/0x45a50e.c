// rea decompile_all
// name: print_summary_out
// address: 0x45a50e
// body: available
// range: 0x45a50e-0x45b569 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0045b38c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* print_summary_out */

undefined4 __cdecl print_summary_out(undefined4 param_1,undefined4 param_2,char param_3)

{
  size_t unaff_EBP;
  undefined8 local_2a7c [992];
  double adStackY_b7c [146];
  double local_6ec [30];
  double local_5fc [30];
  double local_50c [147];
  double local_74;
  double local_6c;
  double local_64;
  double local_5c;
  double local_54;
  double local_4c;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  undefined4 local_18;
  int local_14;
  char local_d;
  undefined4 uStackY_8;
  
  uStackY_8 = 0x45a51b;
  __alloca(unaff_EBP);
  local_d = param_3;
  _pb_difficult = 0;
  local_4c = __h - __t * __s;
  local_74 = 0.0;
  local_18 = 0;
  param_1 = &_elem_name_in;
  uStackY_8 = 0x45a57f;
  convert_at_wt();
  __total_weight_alloy = __total_weight;
  for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
    local_64 = *(double *)(&_aphas + local_14 * 8) * *(double *)(&DAT_01526d40 + local_14 * 8);
    if (local_64 < 1e-08) {
      local_64 = 0.0;
    }
    local_74 = local_74 + local_64;
  }
  if (0.0 <= 1.0 - local_74) {
    if (1.0 - local_74 < 0.005) goto LAB_0045a706;
  }
  else if (-0.005 < 1.0 - local_74) goto LAB_0045a706;
  if (_typflg != 0xb) {
    __total_weight_alloy = __total_weight;
    _pb_difficult = 1;
    return 0;
  }
  if (0.0 <= __tend - 298.15) {
    if (__tend - 298.15 <= 1e-06) {
      __total_weight_alloy = __total_weight;
      _pb_difficult = 1;
      return 0;
    }
  }
  else if (-1e-06 <= __tend - 298.15) {
    __total_weight_alloy = __total_weight;
    _pb_difficult = 1;
    return 0;
  }
  if (__tend <= __t) {
    if (0.0 <= __t - __tend) {
      if (1e-06 <= __t - __tend) {
        __total_weight_alloy = __total_weight;
        _pb_difficult = 1;
        return 0;
      }
    }
    else if (__t - __tend <= -1e-06) {
      __total_weight_alloy = __total_weight;
      _pb_difficult = 1;
      return 0;
    }
  }
  if (local_d != '\0') {
    __total_weight_alloy = __total_weight;
    _pb_difficult = 1;
    return 0;
  }
LAB_0045a706:
  uStackY_8 = 0x45a71b;
  fprintf();
  uStackY_8 = 0x45a730;
  fprintf();
  if (((_typflg == 2) || (_typflg == 4)) || (_old_typflg == 2)) {
    for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
      if (*(double *)(param_1 + local_14 * 2) < __component_cutoff * 10.0) {
        param_1 = (undefined4 *)(&_elem_name_in)[local_14];
        uStackY_8 = 0x45a7b4;
        fprintf();
      }
      else {
        param_1 = (undefined4 *)(&_elem_name_in)[local_14];
        uStackY_8 = 0x45a7ed;
        fprintf();
      }
    }
    uStackY_8 = 0x45a80c;
    fprintf();
    for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
      if (local_6ec[local_14] < __component_cutoff * 10.0) {
        uStackY_8 = 0x45a86e;
        fprintf();
      }
      else {
        uStackY_8 = 0x45a8a1;
        fprintf();
      }
    }
    uStackY_8 = 0x45a8c0;
    fprintf();
  }
  if (local_d == '\0') {
    uStackY_8 = 0x45a8e5;
    fprintf();
  }
  if (local_d != '\0') {
    uStackY_8 = 0x45a90a;
    fprintf();
  }
  uStackY_8 = 0x45a929;
  fprintf();
  uStackY_8 = 0x45a945;
  fprintf();
  uStackY_8 = 0x45a964;
  fprintf();
  uStackY_8 = 0x45a983;
  fprintf();
  if (local_d != '\0') {
    uStackY_8 = 0x45a9a8;
    fprintf();
  }
  if (local_d == '\0') {
    uStackY_8 = 0x45a9cd;
    fprintf();
  }
  uStackY_8 = 0x45a9ef;
  fprintf();
  uStackY_8 = 0x45aa14;
  fprintf();
  uStackY_8 = 0x45aa39;
  fprintf();
  if (local_d != '\0') {
    uStackY_8 = 0x45aa5e;
    fprintf();
  }
  if (local_d == '\0') {
    uStackY_8 = 0x45aa89;
    fprintf();
  }
  for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
    uStackY_8 = 0x45aacc;
    fprintf();
  }
  uStackY_8 = 0x45aae8;
  fprintf();
  for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
    uStackY_8 = 0x45ab2b;
    fprintf();
  }
  uStackY_8 = 0x45ab47;
  fprintf();
  for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
    local_64 = *(double *)(&_aphas + local_14 * 8) * *(double *)(&DAT_01526d40 + local_14 * 8);
    if (local_64 < 1e-08) {
      local_64 = 0.0;
    }
    if (1.0 < local_64) {
      local_64 = 1.0;
    }
    local_74 = local_74 + local_64;
    uStackY_8 = 0x45abda;
    fprintf();
  }
  if (_invariant != '\0') {
    for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
      if ((*(int *)(&_phasechange + local_14 * 4) >> 0x1f ^ *(uint *)(&_phasechange + local_14 * 4))
          - (*(int *)(&_phasechange + local_14 * 4) >> 0x1f) == 1) {
        uStackY_8 = 0x45ac43;
        fprintf();
      }
    }
  }
  uStackY_8 = 0x45ac5f;
  fprintf();
  for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
    for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
      if ((*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8) != 0.0) ||
         (NAN(*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8)))) {
        local_5fc[local_1c] = *(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8);
      }
      else {
        local_5fc[local_1c] = 0.0;
      }
    }
    local_18 = 0;
    uStackY_8 = 0x45ad0c;
    convert_at_wt();
    adStackY_b7c[local_14] =
         (*(double *)(&_aphas + local_14 * 8) * *(double *)(&DAT_01526d40 + local_14 * 8) *
         __total_weight) / __total_weight_alloy;
    if (adStackY_b7c[local_14] < 1e-08) {
      adStackY_b7c[local_14] = 0.0;
    }
    if (1.0 < adStackY_b7c[local_14]) {
      adStackY_b7c[local_14] = 1.0;
    }
    uStackY_8 = 0x45adb6;
    fprintf();
  }
  if (_invariant != '\0') {
    for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
      if ((*(int *)(&_phasechange + local_14 * 4) >> 0x1f ^ *(uint *)(&_phasechange + local_14 * 4))
          - (*(int *)(&_phasechange + local_14 * 4) >> 0x1f) == 1) {
        uStackY_8 = 0x45ae1f;
        fprintf();
      }
    }
  }
  local_38 = 1;
  for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
    local_5c = *(double *)(&_hi + local_14 * 8) / *(double *)(&DAT_01526d40 + local_14 * 8);
    local_6c = *(double *)(&_si + local_14 * 8) / *(double *)(&DAT_01526d40 + local_14 * 8);
    local_54 = local_5c - local_6c * __t;
    for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
      if ((*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8) != 0.0) ||
         (NAN(*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8)))) {
        local_5fc[local_1c] = *(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8);
      }
      else {
        local_5fc[local_1c] = 0.0;
      }
    }
    local_18 = 0;
    uStackY_8 = 0x45af19;
    convert_at_wt();
    uStackY_8 = 0x45af77;
    fprintf();
    uStackY_8 = 0x45afab;
    fprintf();
    uStackY_8 = 0x45afdc;
    fprintf();
    uStackY_8 = 0x45b010;
    fprintf();
    uStackY_8 = 0x45b041;
    fprintf();
    uStackY_8 = 0x45b075;
    fprintf();
    uStackY_8 = 0x45b08a;
    fprintf();
    local_40 = 0;
    local_24 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + local_14 * 4) * 0x28);
    local_28 = local_24 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + local_14 * 4) * 0x28) + -1;
    for (local_20 = local_24; local_20 <= local_28; local_20 = local_20 + 1) {
      local_40 = local_40 + 1;
      local_2c = *(int *)(&DAT_0053ee68 + local_20 * 0x1c);
      local_30 = local_2c + *(int *)(&DAT_0053ee64 + local_20 * 0x1c) + -1;
      local_3c = (local_30 + local_38) - local_2c;
      for (local_34 = local_38; local_34 <= local_3c; local_34 = local_34 + 1) {
        if ((*(double *)(&_conc + local_34 * 8) != 0.0) || (NAN(*(double *)(&_conc + local_34 * 8)))
           ) {
          uStackY_8 = 0x45b1a7;
          fprintf();
        }
      }
      local_38 = ((local_30 + local_38) - local_2c) + 1;
    }
    uStackY_8 = 0x45b1da;
    fprintf();
    for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
      if ((*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8) != 0.0) ||
         (NAN(*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8)))) {
        local_5fc[local_1c] = *(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8);
      }
      else {
        local_5fc[local_1c] = 0.0;
      }
      if ((local_5fc[local_1c] != 0.0) || (NAN(local_5fc[local_1c]))) {
        uStackY_8 = 0x45b296;
        fprintf();
      }
    }
    uStackY_8 = 0x45b2b5;
    fprintf();
    local_18 = 0;
    uStackY_8 = 0x45b2ec;
    convert_at_wt();
    for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
      if ((local_6ec[local_1c] != 0.0) || (NAN(local_6ec[local_1c]))) {
        uStackY_8 = 0x45b35d;
        fprintf();
      }
    }
  }
  uStackY_8 = 0x45b383;
  fprintf();
  if (_typflg != 0xb) {
    return 0;
  }
  if (0.0 <= __tend - 298.15) {
    if (__tend - 298.15 <= 1e-06) {
      return 0;
    }
  }
  else if (-1e-06 <= __tend - 298.15) {
    return 0;
  }
  if (__tend <= __t) {
    if (0.0 <= __t - __tend) {
      if (1e-06 <= __t - __tend) {
        return 0;
      }
    }
    else if (__t - __tend <= -1e-06) {
      return 0;
    }
  }
  if (local_d == '\0') {
    local_34 = 0;
    for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
      local_50c[local_14] =
           *(double *)(&_aphas + local_14 * 8) * *(double *)(&DAT_01526d40 + local_14 * 8);
      for (local_1c = 1; local_1c <= _ncomp; local_1c = local_1c + 1) {
        if ((*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8) != 0.0) ||
           (NAN(*(double *)(&_cmat + (local_1c * 0x20 + local_14) * 8)))) {
          local_2a7c[local_1c * 0x20 + local_14] =
               *(undefined8 *)(&_cmat + (local_1c * 0x20 + local_14) * 8);
        }
        else {
          local_2a7c[local_1c * 0x20 + local_14] = 0;
        }
      }
    }
    uStackY_8 = 0x45b558;
    phase_properties();
  }
  return 0;
}

