// rea decompile_all
// name: scheil
// address: 0x45d62e
// body: available
// range: 0x45d62e-0x45fff9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* scheil */

undefined4 __cdecl scheil(undefined4 param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  double dVar1;
  double dVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  size_t unaff_EBX;
  double dStackY_19954;
  double dStackY_19944;
  double dStackY_1993c;
  double dStackY_1991c;
  int iStackY_19914;
  int iStackY_19910;
  undefined8 auStackY_1990c [13080];
  double local_4c;
  double local_44;
  
  __alloca(unaff_EBX);
  _pos = 0;
  _print_out = '\x01';
  bVar4 = false;
  bVar3 = false;
  local_44 = 0.0;
  local_4c = 0.0;
  for (_i1 = 1; _i1 <= (int)_ncomp; _i1 = _i1 + 1) {
    auStackY_1990c[_i1] = *(undefined8 *)(&_rmy + _i1 * 8);
  }
LAB_0045d6c2:
  _Ctest = 0;
  _scheil_flag = 1;
  _liquid = -1;
  __value = 0;
  __total_phsamt_extra = 0.0;
  _sum_total_phsamt_extra = 0.0;
  _num_phase = 0;
  _counter = _counter + 1;
  param_1 = _ncomp;
  convert_at_wt();
  __total_weight_alloy = __total_weight;
  mphase_short();
  iStackY_19910 = 0;
  for (_i = 1; _i <= _npha; _i = _i + 1) {
    iVar5 = strcmp();
    if (iVar5 == 0) {
      _liquid = _i;
    }
    iVar5 = strcmp();
    if (iVar5 == 0) {
      bVar4 = true;
    }
  }
  __phsamt_liquid_atomic =
       *(double *)(&_aphas + _liquid * 8) * *(double *)(&DAT_01526d40 + _liquid * 8);
  if ((__phsamt_liquid_atomic < -0.1) || (1.02 < __phsamt_liquid_atomic)) {
    param_1 = (uint)_step_type;
    step_value();
    initph();
    if (_new_exit_flag != '\0') {
      return 0;
    }
  }
  if (_liquid == -1) {
    _exit_flag = '\x01';
  }
  for (_i = 1; _i <= _ncomp2; _i = _i + 1) {
    *(undefined8 *)(&_x_liquid + _i * 8) = *(undefined8 *)(&_cmat + (_i * 0x20 + _liquid) * 8);
  }
  if (scheil::first != '\0') {
    __fraction_liquid_atomic = 1.0;
    __fl_atomic_old = 1.0;
    __fraction_solid_atomic = 0.0;
    __fraction_liquid_weight = 1.0;
    __fraction_solid_weight = 0.0;
    __weight_original = __total_weight_alloy;
    __latent_heat_old = 0.0;
    for (_j = 1; _j <= _npha2; _j = _j + 1) {
      *(undefined8 *)(&_phsamt_atomic + _j * 8) = 0;
      *(undefined8 *)(&_phsamt_weight + _j * 8) = 0;
    }
    for (_j = 1; _j <= _npha; _j = _j + 1) {
      if (0.0 < *(double *)(&_aphas + _j * 8) * *(double *)(&DAT_01526d40 + _j * 8)) {
        *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8) =
             *(double *)(&_aphas + _j * 8) * *(double *)(&DAT_01526d40 + _j * 8);
      }
      for (iStackY_19914 = 1; iStackY_19914 <= (int)_ncomp; iStackY_19914 = iStackY_19914 + 1) {
        if ((*(double *)(&_cmat + (iStackY_19914 * 0x20 + _j) * 8) != 0.0) ||
           (NAN(*(double *)(&_cmat + (iStackY_19914 * 0x20 + _j) * 8)))) {
          *(undefined8 *)(&_x_temp + iStackY_19914 * 8) =
               *(undefined8 *)(&_cmat + (iStackY_19914 * 0x20 + _j) * 8);
        }
        else {
          *(undefined8 *)(&_x_temp + iStackY_19914 * 8) = 0;
        }
      }
      param_1 = _ncomp;
      convert_at_wt();
      *(double *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8) =
           (*(double *)(&_aphas + _j * 8) * *(double *)(&DAT_01526d40 + _j * 8) * __total_weight) /
           __total_weight_alloy;
      if (_scheil_debug_high != '\0') {
        printf();
        param_1 = (uint)((ulonglong)*(undefined8 *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8)
                        >> 0x20);
        printf();
      }
    }
    for (_i = 1; _i <= (int)_ncomp; _i = _i + 1) {
      *(undefined8 *)(&_x_initial_liquid + _i * 8) = *(undefined8 *)(&_x_liquid + _i * 8);
      for (_j = 1; _j <= _npha; _j = _j + 1) {
        if ((*(double *)(&_cmat + (_i * 0x20 + _j) * 8) != 0.0) ||
           (NAN(*(double *)(&_cmat + (_i * 0x20 + _j) * 8)))) {
          *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha + _j * 4) * 0x1d + _i) * 8) =
               *(undefined8 *)(&_cmat + (_i * 0x20 + _j) * 8);
        }
        else {
          *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha + _j * 4) * 0x1d + _i) * 8) = 0;
        }
      }
    }
    scheil::first = '\0';
  }
  __total_elem_extra = 0.0;
  for (_j = 1; _j <= _npha2; _j = _j + 1) {
    _Ctest = 0;
    *(undefined8 *)(&_phsamt_extra + _j * 8) = 0;
    *(undefined8 *)(&_elem_extra_phase + _j * 8) = 0;
    if ((&_phapre)[_j] == 1) {
      _num_phase = _num_phase + 1;
      iVar5 = strcmp();
      if (((((iVar5 == 0) || (iVar5 = strcmp(), iVar5 == 0)) || (iVar5 = strcmp(), iVar5 == 0)) ||
          ((iVar5 = strcmp(), iVar5 == 0 || (iVar5 = strcmp(), iVar5 == 0)))) &&
         (_fast_interstitial != '\0')) {
        *(undefined8 *)(&_total_elem_extra_phase + _j * 8) = 0;
        _Ctest = 1;
        for (_k = 1; _k <= (int)_ncomp; _k = _k + 1) {
          iVar5 = strcmp();
          if (((iVar5 == 0) && (_Ctest == 1)) || ((iVar5 = strcmp(), iVar5 == 0 && (_Ctest == 1))))
          {
            *(double *)(&_elem_extra + (_j * 0x1d + _k) * 8) =
                 *(double *)(&_cmat + (_k * 0x20 + _num_phase) * 8) -
                 *(double *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8);
            if (*(double *)(&_elem_extra + (_j * 0x1d + _k) * 8) < 0.0) {
              *(undefined8 *)(&_phsamt_extra + _j * 8) = 0;
              *(undefined8 *)(&_elem_extra + (_j * 0x1d + _k) * 8) = 0;
              *(undefined8 *)(&_elem_extra_phase + _j * 8) = 0;
            }
            else {
              *(double *)(&_elem_extra_phase + _j * 8) =
                   *(double *)(&_elem_extra_phase + _j * 8) +
                   *(double *)(&_elem_extra + (_j * 0x1d + _k) * 8);
              *(double *)(&_total_elem_extra_phase + _j * 8) =
                   *(double *)(&_total_elem_extra_phase + _j * 8) +
                   *(double *)(&_elem_extra + (_j * 0x1d + _k) * 8);
              __total_elem_extra =
                   __total_elem_extra + *(double *)(&_elem_extra + (_j * 0x1d + _k) * 8);
              for (iStackY_19914 = 1; iStackY_19914 <= (int)_ncomp;
                  iStackY_19914 = iStackY_19914 + 1) {
                *(undefined8 *)(&_x_temp + iStackY_19914 * 8) =
                     *(undefined8 *)(iStackY_19914 * 8 + param_1);
                if (iStackY_19914 == _k) {
                  *(double *)(&_x_temp + iStackY_19914 * 8) =
                       *(double *)(iStackY_19914 * 8 + param_1) + 1e-06;
                }
              }
              mphase_short();
              __phase_amount_last =
                   *(double *)(&_aphas + _num_phase * 8) *
                   *(double *)(&DAT_01526d40 + _num_phase * 8);
              for (iStackY_19914 = 1; iStackY_19914 <= (int)_ncomp;
                  iStackY_19914 = iStackY_19914 + 1) {
                *(undefined8 *)(&_x_temp + iStackY_19914 * 8) =
                     *(undefined8 *)(iStackY_19914 * 8 + param_1);
              }
              mphase_short();
              __phase_amount_first =
                   *(double *)(&_aphas + _num_phase * 8) *
                   *(double *)(&DAT_01526d40 + _num_phase * 8);
              if (0.0 <= __phase_amount_last - __phase_amount_first) {
                dStackY_19954 = __phase_amount_last - __phase_amount_first;
              }
              else {
                dStackY_19954 = -(__phase_amount_last - __phase_amount_first);
              }
              dStackY_19954 = dStackY_19954 / 1e-06;
              __increase_per_inter = dStackY_19954;
              *(double *)(&_phsamt_extra + _j * 8) =
                   *(double *)(&_phsamt_extra + _j * 8) +
                   *(double *)(&_elem_extra + (_j * 0x1d + _k) * 8) *
                   *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) *
                   dStackY_19954;
            }
          }
        }
      }
      *(double *)(&_phsamt_temp + *(int *)(&_jpha + _num_phase * 4) * 8) =
           *(double *)(&_aphas + _num_phase * 8) * *(double *)(&DAT_01526d40 + _num_phase * 8);
      if (*(double *)(&_phsamt_temp + *(int *)(&_jpha + _num_phase * 4) * 8) < 1e-10) {
        *(undefined8 *)(&_phsamt_temp + *(int *)(&_jpha + _num_phase * 4) * 8) = 0;
      }
      *(undefined8 *)(&_phsamt_old + *(int *)(&_jpha + _num_phase * 4) * 8) =
           *(undefined8 *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8);
      *(double *)(&_phsamt_new + *(int *)(&_jpha + _num_phase * 4) * 8) =
           *(double *)(&_phsamt_temp + *(int *)(&_jpha + _num_phase * 4) * 8) * __step_amount_atomic
      ;
      *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) =
           *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) +
           *(double *)(&_phsamt_temp + *(int *)(&_jpha + _num_phase * 4) * 8) * __step_amount_atomic
      ;
      if ((_Ctest == 1) && (_fast_interstitial != '\0')) {
        *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) =
             *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) +
             *(double *)(&_phsamt_extra + _j * 8);
        __total_phsamt_extra = __total_phsamt_extra + *(double *)(&_phsamt_extra + _j * 8);
        _sum_total_phsamt_extra = _sum_total_phsamt_extra + *(double *)(&_phsamt_extra + _j * 8);
      }
      for (_k = 1; _k <= _ncomp2; _k = _k + 1) {
        dVar1 = *(double *)(&_cmat + (_k * 0x20 + _num_phase) * 8);
        dVar2 = *(double *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8);
        if ((*(double *)(&_cmat + (_k * 0x20 + _num_phase) * 8) != 0.0) &&
           (*(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) != 0.0)) {
          iVar5 = strcmp();
          if ((((iVar5 != 0) || ((_Ctest != 1 || (dVar1 < dVar2)))) &&
              ((iVar5 = strcmp(), iVar5 != 0 || ((_Ctest != 1 || (dVar1 < dVar2)))))) ||
             ((iVar5 = strcmp(), iVar5 == 0 || (_fast_interstitial == '\0')))) {
            iVar5 = strcmp();
            if (iVar5 != 0) {
              *(double *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8) =
                   (*(double *)(&_cmat + (_k * 0x20 + _num_phase) * 8) *
                    *(double *)(&_phsamt_new + *(int *)(&_jpha + _num_phase * 4) * 8) +
                   (*(double *)(&_phsamt_old + *(int *)(&_jpha + _num_phase * 4) * 8) +
                   *(double *)(&_phsamt_extra + _j * 8)) *
                   (*(double *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8) /
                   (*(double *)(&_elem_extra_phase + _j * 8) + 1.0))) /
                   *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8);
            }
          }
          else {
            *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8) =
                 *(undefined8 *)(&_cmat + (_k * 0x20 + _num_phase) * 8);
          }
        }
      }
      if (_scheil_debug_high != '\0') {
        printf();
      }
      for (_k = 1; _k <= (int)_ncomp; _k = _k + 1) {
        if ((*(double *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8) != 0.0)
           || (NAN(*(double *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8))))
        {
          *(undefined8 *)(&_x_temp + _k * 8) =
               *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha + _num_phase * 4) * 0x1d + _k) * 8);
        }
        else {
          *(undefined8 *)(&_x_temp + _k * 8) = 0;
        }
      }
      param_1 = _ncomp;
      convert_at_wt();
      *(double *)(&_phsamt_weight + *(int *)(&_jpha + _num_phase * 4) * 8) =
           (*(double *)(&_phsamt_atomic + *(int *)(&_jpha + _num_phase * 4) * 8) * __total_weight) /
           __weight_original;
    }
  }
  __fs_sum_atomic = 0.0;
  __fs_sum_weight = 0.0;
  __phsamt_liquid_atomic =
       *(double *)(&_aphas + _liquid * 8) * *(double *)(&DAT_01526d40 + _liquid * 8);
  for (_j = 1; _j <= _npha; _j = _j + 1) {
    iVar5 = strcmp();
    if (iVar5 != 0) {
      __fs_sum_atomic =
           __fs_sum_atomic + *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8);
      *(double *)(&_sum_phsamt + *(int *)(&_jpha + _j * 4) * 8) =
           *(double *)(&_sum_phsamt + *(int *)(&_jpha + _j * 4) * 8) +
           *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8);
      __fs_sum_weight =
           __fs_sum_weight + *(double *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8);
    }
  }
  dStackY_1991c = 0.0;
  for (_j = 1; _j <= _npha2; _j = _j + 1) {
    iVar5 = strcmp();
    if ((iVar5 != 0) && (0.0 < *(double *)(&_phsamt_atomic + *(int *)(&_jpha2 + _j * 4) * 8))) {
      dStackY_1991c = dStackY_1991c + *(double *)(&_phsamt_atomic + *(int *)(&_jpha2 + _j * 4) * 8);
    }
  }
  if (_fast_interstitial != '\0') {
    __total_solid_diff = dStackY_1991c - __total_solid_atomic_old;
    local_44 = __t - _t_old;
    local_4c = __total_solid_diff / local_44;
  }
  if (((dStackY_1991c <= 1.0) || (_fast_interstitial == '\0')) || (bVar3)) goto LAB_0045ea42;
  if (0.0 <= 1.0 - dStackY_1991c) {
    if (1.0 - dStackY_1991c < 1e-06) goto LAB_0045e8c5;
  }
  else if (-1e-06 < 1.0 - dStackY_1991c) goto LAB_0045e8c5;
  dVar1 = __t + local_44;
  __t = __t + (1.0 - dStackY_1991c) / local_4c;
  for (_j = 1; _j <= _npha2; _j = _j + 1) {
    *(undefined8 *)(&_phsamt_atomic + *(int *)(&_jpha2 + _j * 4) * 8) =
         *(undefined8 *)(&_phsamt_atomic_old + *(int *)(&_jpha2 + _j * 4) * 8);
    for (_k = 1; _k <= (int)_ncomp; _k = _k + 1) {
      *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha2 + _j * 4) * 0x1d + _k) * 8) =
           *(undefined8 *)(&_comp_ave_old + (*(int *)(&_jpha2 + _j * 4) * 0x1d + _k) * 8);
    }
  }
  mphase_short();
  for (_j = 1; _j <= _npha; _j = _j + 1) {
    if (*(double *)(&_aphas + _j * 8) * *(double *)(&DAT_01526d40 + _j * 8) < 0.01) {
      __t = dVar1;
      mphase_short();
      bVar3 = true;
      break;
    }
  }
  goto LAB_0045d6c2;
LAB_0045e8c5:
  _exit_flag = '\x01';
LAB_0045ea42:
  _t_old = __t;
  for (_j = 1; _j <= _npha2; _j = _j + 1) {
    *(undefined8 *)(&_phsamt_atomic_old + *(int *)(&_jpha2 + _j * 4) * 8) =
         *(undefined8 *)(&_phsamt_atomic + *(int *)(&_jpha2 + _j * 4) * 8);
    for (_k = 1; _k <= (int)_ncomp; _k = _k + 1) {
      *(undefined8 *)(&_comp_ave_old + (*(int *)(&_jpha2 + _j * 4) * 0x1d + _k) * 8) =
           *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha2 + _j * 4) * 0x1d + _k) * 8);
    }
  }
  __total_solid_atomic_old = dStackY_1991c;
  __fraction_liquid_atomic =
       (__fraction_liquid_atomic - (1.0 - __phsamt_liquid_atomic) * __fraction_liquid_atomic) -
       __total_phsamt_extra;
  __fraction_solid_atomic = 1.0 - __fraction_liquid_atomic;
  if (__fraction_solid_atomic < 1e-06) {
    __fraction_solid_atomic = 0.0;
  }
  if (1.0 < __fraction_solid_atomic) {
    __fraction_solid_atomic = 1.0;
  }
  if (__fraction_liquid_atomic < __fl_limit) {
    _exit_flag = '\x01';
  }
  if (__fl_atomic_old <= __fraction_liquid_atomic - 1e-06) {
    _print_out = '\0';
  }
  if ((_print_out != '\0') || (scheil::first == '\0')) {
    __fl_atomic_old = __fraction_liquid_atomic;
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if ((param_4 == '\0') && (_print_out != '\0')) {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if ((param_4 != '\0') && (_print_out != '\0')) {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  for (_i1 = 1; _i1 <= (int)_ncomp; _i1 = _i1 + 1) {
    if (_print_out != '\0') {
      iVar5 = sprintf();
      _pos = _pos + iVar5;
    }
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  param_1 = _ncomp;
  convert_at_wt();
  __fraction_liquid_weight = (__fraction_liquid_atomic * __total_weight) / __weight_original;
  __fraction_solid_weight = 1.0 - __fraction_liquid_weight;
  if (__fraction_solid_weight < 1e-06) {
    __fraction_solid_weight = 0.0;
  }
  if (_print_out != '\0') {
    param_1 = (uint)((ulonglong)__fraction_liquid_atomic >> 0x20);
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    param_1 = (uint)((ulonglong)__fraction_solid_atomic >> 0x20);
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    param_1 = (uint)((ulonglong)__fraction_liquid_weight >> 0x20);
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    param_1 = (uint)((ulonglong)__fraction_solid_weight >> 0x20);
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  dVar1 = (double)(ulonglong)param_1;
  dStackY_1993c = 0.0;
  dStackY_19944 = 0.0;
  for (_j = 1; _j <= _npha; _j = _j + 1) {
    if (_j != _liquid) {
      dStackY_1993c = dStackY_1993c + *(double *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8);
      dStackY_19944 = dStackY_19944 + *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8);
    }
  }
  _j = 1;
  while( true ) {
    param_2 = (undefined4)((ulonglong)dVar1 >> 0x20);
    param_1 = SUB84(dVar1,0);
    if (_npha < _j) break;
    if (_j == _liquid) {
      if (_j == _liquid) {
        if (_scheil_debug_high != '\0') {
          param_1 = (uint)((ulonglong)__fraction_liquid_atomic >> 0x20);
          printf();
        }
        dVar2 = __fraction_liquid_atomic;
        dVar1 = (double)CONCAT44(param_2,param_1);
        if (_print_out != '\0') {
          iVar5 = sprintf();
          _pos = _pos + iVar5;
          dVar1 = dVar2;
        }
      }
    }
    else {
      if (_scheil_debug_high != '\0') {
        if (0.0 < dStackY_19944) {
          param_1 = (uint)((ulonglong)
                           ((1.0 - __fraction_liquid_atomic) *
                           (*(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8) /
                           dStackY_19944)) >> 0x20);
          printf();
        }
        else {
          param_1 = (uint)((ulonglong)
                           *(undefined8 *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8) >> 0x20)
          ;
          printf();
        }
      }
      dVar1 = (double)CONCAT44(param_2,param_1);
      if (_print_out != '\0') {
        if (0.0 < dStackY_19944) {
          dVar1 = *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8);
          dVar2 = 1.0 - __fraction_liquid_atomic;
          iVar5 = sprintf();
          _pos = _pos + iVar5;
          dVar1 = dVar2 * (dVar1 / dStackY_19944);
        }
        else {
          dVar1 = *(double *)(&_phsamt_atomic + *(int *)(&_jpha + _j * 4) * 8);
          iVar5 = sprintf();
          _pos = _pos + iVar5;
        }
      }
    }
    _j = _j + 1;
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  _j = 1;
  while( true ) {
    param_2 = (undefined4)((ulonglong)dVar1 >> 0x20);
    param_1 = SUB84(dVar1,0);
    if (_npha < _j) break;
    if (_j == _liquid) {
      if (_j == _liquid) {
        if (_scheil_debug_high != '\0') {
          param_1 = (uint)((ulonglong)__fraction_liquid_weight >> 0x20);
          printf();
        }
        dVar2 = __fraction_liquid_weight;
        dVar1 = (double)CONCAT44(param_2,param_1);
        if (_print_out != '\0') {
          iVar5 = sprintf();
          _pos = _pos + iVar5;
          dVar1 = dVar2;
        }
      }
    }
    else {
      if (_scheil_debug_high != '\0') {
        if (0.0 < dStackY_1993c) {
          param_1 = (uint)((ulonglong)
                           ((1.0 - __fraction_liquid_weight) *
                           (*(double *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8) /
                           dStackY_1993c)) >> 0x20);
          printf();
        }
        else {
          param_1 = (uint)((ulonglong)
                           *(undefined8 *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8) >> 0x20)
          ;
          printf();
        }
      }
      dVar1 = (double)CONCAT44(param_2,param_1);
      if (_print_out != '\0') {
        if (0.0 < dStackY_1993c) {
          dVar1 = *(double *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8);
          dVar2 = 1.0 - __fraction_liquid_weight;
          iVar5 = sprintf();
          _pos = _pos + iVar5;
          dVar1 = dVar2 * (dVar1 / dStackY_1993c);
        }
        else {
          dVar1 = *(double *)(&_phsamt_weight + *(int *)(&_jpha + _j * 4) * 8);
          iVar5 = sprintf();
          _pos = _pos + iVar5;
        }
      }
    }
    _j = _j + 1;
  }
  _n1 = 1;
  _i1 = 1;
  while( true ) {
    param_2 = (undefined4)((ulonglong)dVar1 >> 0x20);
    param_1 = SUB84(dVar1,0);
    if (_npha < _i1) break;
    if (_print_out != '\0') {
      iVar5 = sprintf();
      _pos = _pos + iVar5;
    }
    _nsubl = 0;
    _k = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + _i1 * 4) * 0x28);
    _k2 = _k + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + _i1 * 4) * 0x28) + -1;
    _k1 = _k;
    for (; _k <= _k2; _k = _k + 1) {
      _nsubl = _nsubl + 1;
      _l1 = *(int *)(&DAT_0053ee68 + _k * 0x1c);
      _l2 = _l1 + *(int *)(&DAT_0053ee64 + _k * 0x1c) + -1;
      _n2 = (_l2 + _n1) - _l1;
      for (_n = _n1; _n <= _n2; _n = _n + 1) {
        if (((*(double *)(&_conc + _n * 8) != 0.0) || (NAN(*(double *)(&_conc + _n * 8)))) &&
           (_print_out != '\0')) {
          param_3 = (undefined4)*(undefined8 *)(&_conc + _n * 8);
          iVar5 = sprintf();
          _pos = _pos + iVar5;
        }
      }
      _n1 = ((_l2 + _n1) - _l1) + 1;
    }
    if (_print_out != '\0') {
      iVar5 = sprintf();
      _pos = _pos + iVar5;
    }
    for (_j2 = 1; _j2 <= (int)_ncomp; _j2 = _j2 + 1) {
      if ((*(double *)(&_cmat + (_j2 * 0x20 + _i1) * 8) != 0.0) ||
         (NAN(*(double *)(&_cmat + (_j2 * 0x20 + _i1) * 8)))) {
        *(undefined8 *)(&_x_temp + _j2 * 8) = *(undefined8 *)(&_cmat + (_j2 * 0x20 + _i1) * 8);
      }
      else {
        *(undefined8 *)(&_x_temp + _j2 * 8) = 0;
      }
      if (((*(double *)(&_x_temp + _j2 * 8) != 0.0) || (NAN(*(double *)(&_x_temp + _j2 * 8)))) &&
         (_print_out != '\0')) {
        param_3 = (undefined4)((ulonglong)*(undefined8 *)(&_x_temp + _j2 * 8) >> 0x20);
        iVar5 = sprintf();
        _pos = _pos + iVar5;
      }
    }
    if (_print_out != '\0') {
      iVar5 = sprintf();
      _pos = _pos + iVar5;
    }
    param_2 = 0;
    param_1 = _ncomp;
    convert_at_wt();
    for (_j2 = 1; dVar1 = (double)CONCAT44(param_2,param_1), _j2 <= (int)_ncomp; _j2 = _j2 + 1) {
      if (((*(double *)(&_x_weight + _j2 * 8) != 0.0) || (NAN(*(double *)(&_x_weight + _j2 * 8))))
         && (_print_out != '\0')) {
        param_2 = (undefined4)*(undefined8 *)(&_x_weight + _j2 * 8);
        param_3 = (undefined4)((ulonglong)*(undefined8 *)(&_x_weight + _j2 * 8) >> 0x20);
        param_1 = (&_elem_name_in)[_j2];
        iVar5 = sprintf();
        _pos = _pos + iVar5;
      }
    }
    _i1 = _i1 + 1;
  }
  if (_scheil_debug_high != '\0') {
    for (_j = 1; _j <= _npha; _j = _j + 1) {
      if ((*(double *)(&_sum_phsamt + *(int *)(&_jpha + _j * 4) * 8) != 0.0) ||
         (NAN(*(double *)(&_sum_phsamt + *(int *)(&_jpha + _j * 4) * 8)))) {
        printf();
        for (_k = 1; _k <= (int)_ncomp; _k = _k + 1) {
          printf();
        }
        printf();
      }
    }
  }
  conc_new_old();
  if (_print_out != '\0') {
    calculate_enthalpy();
  }
  if (_print_out != '\0') {
    param_1 = (uint)((ulonglong)__h_total >> 0x20);
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    param_1 = (uint)((ulonglong)__h_total_wt >> 0x20);
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    param_2 = SUB84(__h_total,0);
    param_3 = (undefined4)((ulonglong)__h_total >> 0x20);
    param_1 = (uint)((ulonglong)__t >> 0x20);
    fprintf();
  }
  if (_scheil_debug != '\0') {
    printf();
  }
  conc_new_old();
  for (_j = 1; _j <= _npha2; _j = _j + 1) {
    (&_phapre)[_j] = *(undefined4 *)(&_phapre_store + _j * 4);
  }
  for (_i = 1; _i <= (int)_ncomp; _i = _i + 1) {
    *(undefined8 *)(_i * 8 + param_1) = *(undefined8 *)(&_x_liquid + _i * 8);
  }
  __step_amount_atomic = __fraction_liquid_atomic;
  __step_amount_weight = __fraction_liquid_weight;
  conc_new_old();
  for (_i = 1; _i <= _npha2; _i = _i + 1) {
    *(undefined4 *)(&_oldphase + _i * 4) = (&_phapre)[_i];
    (&_phapre)[_i] = 0;
  }
  for (_i = 1; _i <= _npha2; _i = _i + 1) {
    iVar5 = strcmp();
    if (iVar5 == 0) {
      iStackY_19910 = _i;
    }
  }
  (&_phapre)[iStackY_19910] = 1;
  mphase_short();
  if (_scheil_debug_high != '\0') {
    printf();
  }
  if (_counter == 1) {
    __lhm_correct = __h - __h_total;
  }
  __latent_heat = (__h - __h_total) - __lhm_correct;
  if ((__latent_heat < 0.0) && (!bVar4)) {
    __latent_heat = 0.0;
  }
  if (_scheil_debug_high != '\0') {
    printf();
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  conc_new_old();
  for (_i = 1; _i <= _npha2; _i = _i + 1) {
    (&_phapre)[_i] = *(undefined4 *)(&_oldphase + _i * 4);
  }
  if (_print_out != '\0') {
    iVar5 = sprintf();
    _pos = _pos + iVar5;
  }
  fputs();
  __latent_heat_old = __latent_heat;
  if (_exit_flag == '\0') {
    _scheil_flag = 0;
  }
  else {
    printf();
    fflush();
    _scheil_flag = 1;
    __t = (double)CONCAT44(param_3,param_2);
    _solid = 1;
    __normalise = 1.0 / (1.0 - __fraction_liquid_atomic);
    for (_i = 1; _i <= _npha2; _i = _i + 1) {
      *(double *)(&_phsamt_atomic + *(int *)(&_jpha2 + _i * 4) * 8) =
           *(double *)(&_phsamt_atomic + *(int *)(&_jpha2 + _i * 4) * 8) * __normalise;
      *(double *)(&_phsamt_weight + *(int *)(&_jpha2 + _i * 4) * 8) =
           *(double *)(&_phsamt_weight + *(int *)(&_jpha2 + _i * 4) * 8) * __normalise;
    }
    do {
      _pos = 0;
      __t = __t + __tstepsz;
      if (__t <= __tend) {
        __t = __tend;
        _new_exit_flag = '\x01';
      }
      temp_output();
      printf();
      fflush();
      __h_total = 0.0;
      iVar5 = sprintf();
      _pos = _pos + iVar5;
      iVar5 = sprintf();
      _pos = _pos + iVar5;
      calculate_enthalpy();
      iVar5 = sprintf();
      _pos = _pos + iVar5;
      iVar5 = sprintf();
      _pos = _pos + iVar5;
      iVar5 = sprintf();
      _pos = _pos + iVar5;
      fputs();
      fprintf();
      if (0.0 <= __t - 298.15) {
        if (__t - 298.15 < 0.001) goto LAB_0045ffb3;
      }
      else if (-0.001 < __t - 298.15) {
LAB_0045ffb3:
        _new_exit_flag = '\x01';
      }
    } while (_new_exit_flag == '\0');
    _exit_flag = '\x01';
  }
  return 0;
}

