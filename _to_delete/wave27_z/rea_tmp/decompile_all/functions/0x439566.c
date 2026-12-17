// rea decompile_all
// name: solver
// address: 0x439566
// body: available
// range: 0x439566-0x439c22 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* solver() */

undefined4 solver(void)

{
  double dVar1;
  float10 fVar2;
  double local_44;
  int local_38;
  double local_34;
  int local_28;
  double local_24;
  int local_1c;
  
  __i_call_hsval = 0;
  __i_call_calfun = 0;
  __delta_time_hsval = 0;
  __delta_time_minim = 0;
  __delta_time_eqcalc = 0;
  __delta_time_mdinv = 0;
  __delta_time_ling = 0;
  __delta_time_polyfu = 0;
  cpu_time(&_time_begin);
  __i_call_lingld = 0;
  __i_polyfu = 0;
  _exit_flag = '\0';
  _dbgflg = 0;
  set();
  if (((_typflg != 6) && (_typflg != 7)) && (_exit_flag == '\0')) {
    _first = 1;
    _initph_error = '\0';
    _restart = 0;
    initph(&_xstart);
  }
  dVar1 = __tstart;
  if ((_typflg == 2) && (_initph_error != '\0')) {
    _first = 1;
    _old_typflg = 2;
    _typflg = 1;
    _step_type = 0x74;
    _pb_find = 0;
    __tend = __tstart;
    __tstart_original = __tstart;
    do {
      __t = __tstart + 10.0;
      __tstart = __t;
    } while (__t <= 1900.0);
    __tstepsz = -10.0;
    dVar1 = ABS((__t - dVar1) / -10.0);
    fVar2 = (float10)floor(dVar1);
    local_24 = (double)fVar2 - dVar1;
    fVar2 = (float10)floor(dVar1);
    if (fVar2 - (float10)dVar1 < (float10)0) {
      local_24 = -local_24;
    }
    fVar2 = (float10)ceil(dVar1);
    if ((float10)0 <= fVar2 - (float10)dVar1) {
      fVar2 = (float10)ceil(dVar1);
      if (fVar2 - (float10)dVar1 <= (float10)local_24) goto LAB_00439790;
LAB_0043976c:
      fVar2 = (float10)floor(dVar1);
    }
    else {
      fVar2 = (float10)ceil(dVar1);
      if ((float10)local_24 < -(fVar2 - (float10)dVar1)) goto LAB_0043976c;
LAB_00439790:
      fVar2 = (float10)ceil(dVar1);
    }
    local_1c = (int)ROUND(fVar2);
    _nos_steps_t = local_1c + 1;
    initph(&_xstart);
    _initph_error = '\0';
    _restart = 1;
    stepping();
    __t = __tstart_original;
    _typflg = 2;
    _step_type = 0x78;
  }
  dVar1 = __tstart;
  if ((_typflg == 0) && (_initph_error != '\0')) {
    _first = 1;
    _typflg = 1;
    _step_type = 0x74;
    _pb_find = 0;
    __tend = __tstart;
    __tstart_original = __tstart;
    do {
      __t = __tstart + 10.0;
      __tstart = __t;
    } while (__t <= 1900.0);
    __tstepsz = -10.0;
    dVar1 = ABS((__t - dVar1) / -10.0);
    fVar2 = (float10)floor(dVar1);
    local_34 = (double)fVar2 - dVar1;
    fVar2 = (float10)floor(dVar1);
    if (fVar2 - (float10)dVar1 < (float10)0) {
      local_34 = -local_34;
    }
    fVar2 = (float10)ceil(dVar1);
    if ((float10)0 <= fVar2 - (float10)dVar1) {
      fVar2 = (float10)ceil(dVar1);
      if (fVar2 - (float10)dVar1 <= (float10)local_34) goto LAB_00439954;
LAB_00439930:
      fVar2 = (float10)floor(dVar1);
    }
    else {
      fVar2 = (float10)ceil(dVar1);
      if ((float10)local_34 < -(fVar2 - (float10)dVar1)) goto LAB_00439930;
LAB_00439954:
      fVar2 = (float10)ceil(dVar1);
    }
    local_28 = (int)ROUND(fVar2);
    _nos_steps_t = local_28 + 1;
    initph(&_xstart);
    _initph_error = '\0';
    _restart = 1;
  }
  if ((((_typflg != 1) && (_typflg != 0xb)) || (_initph_error == '\0')) || (__tstart <= __tend))
  goto LAB_00439b34;
  _first = 1;
  __tstart_original = __tstart;
  do {
    __t = __tstart + 10.0;
    __tstart = __t;
  } while (__t <= 1900.0);
  dVar1 = ABS((__t - __tend) / __tstepsz);
  fVar2 = (float10)floor(dVar1);
  local_44 = (double)fVar2 - dVar1;
  fVar2 = (float10)floor(dVar1);
  if (fVar2 - (float10)dVar1 < (float10)0) {
    local_44 = -local_44;
  }
  fVar2 = (float10)ceil(dVar1);
  if ((float10)0 <= fVar2 - (float10)dVar1) {
    fVar2 = (float10)ceil(dVar1);
    if (fVar2 - (float10)dVar1 <= (float10)local_44) goto LAB_00439aea;
LAB_00439ac6:
    fVar2 = (float10)floor(dVar1);
  }
  else {
    fVar2 = (float10)ceil(dVar1);
    if ((float10)local_44 < -(fVar2 - (float10)dVar1)) goto LAB_00439ac6;
LAB_00439aea:
    fVar2 = (float10)ceil(dVar1);
  }
  local_38 = (int)ROUND(fVar2);
  _nos_steps_t = local_38 + 1;
  initph(&_xstart);
  _initph_error = '\0';
  _restart = 1;
LAB_00439b34:
  if ((((_typflg == 6) || (_typflg == 7)) || (_typflg == 8)) && (_exit_flag == '\0')) {
    _T0(&_xstart);
  }
  if ((((_typflg == 1) || (_typflg == 2)) || ((_typflg == 3 || (_typflg == 0xb)))) &&
     (_exit_flag == '\0')) {
    stepping();
  }
  if ((_typflg == 4) && (_exit_flag == '\0')) {
    slv_random();
  }
  cpu_time(&_time_end);
  __r1 = __time_end - __time_begin;
  printf("CPU time = %6.1f seconds\n",(double)__r1);
  fflush(_iob_exref + 0x20);
  open_close(0x43,_typflg);
  if (_typflg == 3) {
    calculateCP();
  }
  return 0;
}

