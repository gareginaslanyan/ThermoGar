// rea decompile_all
// name: slv_random
// address: 0x46bb8e
// body: available
// range: 0x46bb8e-0x46c19f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0046bed7) */
/* WARNING: Removing unreachable block (ram,0x0046bede) */
/* WARNING: Removing unreachable block (ram,0x0046bee9) */
/* WARNING: Removing unreachable block (ram,0x0046bef6) */
/* WARNING: Removing unreachable block (ram,0x0046bf10) */
/* WARNING: Removing unreachable block (ram,0x0046bf17) */
/* WARNING: Removing unreachable block (ram,0x0046bf3e) */
/* WARNING: Removing unreachable block (ram,0x0046bf45) */
/* WARNING: Removing unreachable block (ram,0x0046bf50) */
/* WARNING: Removing unreachable block (ram,0x0046bf6b) */
/* WARNING: Removing unreachable block (ram,0x0046bf9f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* slv_random */

undefined4 __cdecl slv_random(void)

{
  ostream *poVar1;
  _func_ostream_ptr_ostream_ptr *p_Var2;
  ostream *this;
  ostream *this_00;
  size_t unaff_EBP;
  undefined8 local_7ec [30];
  undefined8 auStack_6fc [31];
  double local_604;
  double local_5fc;
  double local_5f4;
  undefined4 auStack_5ec [179];
  undefined4 auStack_320 [184];
  int local_40;
  int local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  undefined4 uStack_8;
  
  uStack_8 = 0x46bb9b;
  __alloca(unaff_EBP);
  local_28 = 0;
  local_38 = 2;
  local_34 = 2;
  _nos_phases_added = 0;
  _nos_phases_removed = 0;
  for (local_20 = 1; local_20 <= _npha2; local_20 = local_20 + 1) {
    *(undefined4 *)(&_phasechange + local_20 * 4) = 0;
  }
  local_3c = _number_steps + 1;
  local_2c = 1;
  do {
    if (local_3c + -1 < local_2c) {
      return 0;
    }
    uStack_8 = 0x46bc23;
    poVar1 = std::operator<<((ostream *)&std::cout,"Processing composition #");
    uStack_8 = 0x46bc33;
    p_Var2 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this,(int)poVar1);
    std::ostream::operator<<(this_00,p_Var2);
    local_40 = 1;
    local_10 = 1;
    _equil_error = 0;
    for (local_20 = 1; local_20 <= _npha2; local_20 = local_20 + 1) {
      auStack_5ec[local_20] = (&_phapre)[local_20];
      *(undefined4 *)(&_phapre_old + local_20 * 4) = (&_phapre)[local_20];
    }
    for (local_18 = 1; local_18 <= _npha2; local_18 = local_18 + 1) {
      *(undefined4 *)(&_phasechange + local_18 * 4) = 0;
    }
    _ncomp = _ncomp2;
    for (local_1c = 1; local_1c <= _ncomp2; local_1c = local_1c + 1) {
      auStack_6fc[local_1c] = *(undefined8 *)(&_x + local_1c * 8);
    }
    __t = *(double *)(local_2c * 0xf0 + 0x16315b0);
    for (local_1c = 1; local_1c <= _ncomp2; local_1c = local_1c + 1) {
      *(undefined8 *)(&_x + local_1c * 8) =
           *(undefined8 *)((local_2c * 0x1e + local_1c) * 8 + 0x16315b0);
    }
    if (_comp_unit == 1) {
      convert_at_wt();
      for (local_1c = 1; local_1c <= _ncomp2; local_1c = local_1c + 1) {
        *(undefined8 *)(&_x + local_1c * 8) = local_7ec[local_1c];
      }
    }
    local_24 = 0;
    conc_new_old();
    local_30 = 1;
    while( true ) {
      if (local_30 < 1) goto LAB_0046be80;
      mphase();
      stability_check();
      if ((_nos_phases_added == 0) && (_nos_phases_removed == 0)) goto LAB_0046be80;
      if (0x14 < local_30) break;
      local_30 = local_30 + 1;
    }
    local_24 = 1;
    conc_new_old();
    for (local_20 = 1; local_20 <= _npha2; local_20 = local_20 + 1) {
      (&_phapre)[local_20] = auStack_5ec[local_20];
    }
    local_10 = 0;
    local_40 = 0;
LAB_0046be80:
    if (local_10 == 1) {
      temp_output();
      printf();
      fflush();
      if (local_40 == 1) {
        __t = __t - 0.1;
        mphase_short();
        local_5fc = __h;
        __t = __t + 0.1;
        mphase_short();
        local_604 = __h;
        __cp = (__h - local_5fc) / 0.1;
        print_summary_out();
        if (_exit_flag != '\0') {
          return 0;
        }
        if (_dormant_flag != '\0') {
          fprintf();
          for (local_14 = 1; local_14 <= _npha2; local_14 = local_14 + 1) {
            if ((&_dormant)[local_14] != '\0') {
              local_5f4 = ((*(double *)(&_drifrc + local_14 * 8) -
                           *(double *)(&_drifrc_old + local_14 * 8)) / 20.0) * __t +
                          *(double *)(&_drifrc + local_14 * 8);
              fprintf();
              *(undefined8 *)(&_drifrc_old + local_14 * 8) =
                   *(undefined8 *)(&_drifrc + local_14 * 8);
            }
          }
        }
      }
      for (local_20 = 1; local_20 <= _npha2; local_20 = local_20 + 1) {
        auStack_320[local_20] = (&_phapre)[local_20];
      }
    }
    local_2c = local_2c + 1;
  } while( true );
}

