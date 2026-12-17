// rea decompile_all
// name: calculate_enthalpy
// address: 0x45fffa
// body: available
// range: 0x45fffa-0x46045b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* calculate_enthalpy() */

undefined4 calculate_enthalpy(void)

{
  int iVar1;
  double adStack_4ac [146];
  char local_1c [24];
  
  __h_total = 0.0;
  __h_total_wt = 0.0;
  builtin_strncpy(local_1c,"LIQUID",7);
  for (_i = 1; _i <= _npha2; _i = _i + 1) {
    *(undefined4 *)(&_phapre_store + _i * 4) = (&_phapre)[_i];
    (&_phapre)[_i] = 0;
    *(undefined8 *)(&_h_phase + _i * 8) = 0;
  }
  for (_i = 1; _i <= _npha2; _i = _i + 1) {
    iVar1 = strcmp(*(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),local_1c);
    _liquid_phase = iVar1 == 0;
    for (_j = 1; _j <= _npha2; _j = _j + 1) {
      if ((&_phapre)[_j] == 1) {
        (&_phapre)[_j] = 0;
      }
    }
    if ((0.0 < *(double *)(&_sum_phsamt + *(int *)(&_jpha2 + _i * 4) * 8)) ||
       (_liquid_phase != '\0')) {
      (&_phapre)[_i] = 1;
      for (_k = 1; _k <= _ncomp2; _k = _k + 1) {
        if (_liquid_phase == '\0') {
          *(undefined8 *)(&_x_temp + _k * 8) =
               *(undefined8 *)(&_comp_ave + (*(int *)(&_jpha2 + _i * 4) * 0x1d + _k) * 8);
        }
        else {
          *(undefined8 *)(&_x_temp + _k * 8) = *(undefined8 *)(&_x_liquid + _k * 8);
        }
      }
      mphase_short(&_x_temp,1);
      convert_at_wt(&_x_temp,&_x_weight,&_elem_name_in,_ncomp,0);
      if (_liquid_phase == '\0') {
        *(double *)(&_h_phase + _i * 8) =
             *(double *)(&_phsamt_atomic + *(int *)(&_jpha2 + _i * 4) * 8) * __h;
        adStack_4ac[_i] =
             (*(double *)(&_phsamt_weight + *(int *)(&_jpha2 + _i * 4) * 8) * __h) / __total_weight;
      }
      else {
        *(double *)(&_h_phase + _i * 8) = __h * __fraction_liquid_atomic;
        adStack_4ac[_i] = (__h * __fraction_liquid_weight) / __weight_original;
        if (_solid != '\0') {
          *(undefined8 *)(&_h_phase + _i * 8) = 0;
          adStack_4ac[_i] = 0.0;
        }
      }
      if (_scheil_debug_high != '\0') {
        printf("%-12s = %6.1f\n",*(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),
               SUB84(__h,0),(int)((ulonglong)__h >> 0x20));
        printf("%-12s = %6.1f\n",*(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),
               (int)*(undefined8 *)(&_h_phase + _i * 8),
               (int)((ulonglong)*(undefined8 *)(&_h_phase + _i * 8) >> 0x20));
        printf("%-12s = %6.1f\n",*(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),
               __h / __total_weight);
        printf("%-12s = %6.1f\n",*(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),
               SUB84(adStack_4ac[_i],0),(int)((ulonglong)adStack_4ac[_i] >> 0x20));
      }
      iVar1 = sprintf(&_t_block + _pos,"\nHM[%-12s]  = %-11.3f\n",
                      *(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),SUB84(__h,0)
                      ,(int)((ulonglong)__h >> 0x20));
      _pos = _pos + iVar1;
      iVar1 = sprintf(&_t_block + _pos,"HW[%-12s]  = %-11.3f\n",
                      *(undefined4 *)(&_phase_name_db + *(int *)(&_jpha2 + _i * 4) * 4),
                      __h / __total_weight);
      _pos = _pos + iVar1;
      __h_total = __h_total + *(double *)(&_h_phase + _i * 8);
      __h_total_wt = __h_total_wt + adStack_4ac[_i];
    }
  }
  return 0;
}

