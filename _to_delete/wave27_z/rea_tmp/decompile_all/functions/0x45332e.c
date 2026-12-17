// rea decompile_all
// name: mphase_short
// address: 0x45332e
// body: available
// range: 0x45332e-0x45372b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00453581) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* mphase_short */

undefined4 __cdecl mphase_short(int param_1,int param_2)

{
  double dVar1;
  double local_34;
  double local_2c;
  double local_24;
  int local_10;
  
  for (mphase_short::iphs = 1; mphase_short::iphs <= _npha2;
      mphase_short::iphs = mphase_short::iphs + 1) {
    *(undefined4 *)(&_jpha + mphase_short::iphs * 4) = 0;
  }
  if (param_2 == 1) {
    mphase_short::np = 0;
    for (mphase_short::iphs = 1; mphase_short::iphs <= _npha2;
        mphase_short::iphs = mphase_short::iphs + 1) {
      if ((&_phapre)[mphase_short::iphs] == 1) {
        mphase_short::np = mphase_short::np + 1;
        *(undefined4 *)(&_jpha + mphase_short::np * 4) =
             *(undefined4 *)(&_jpha2 + mphase_short::iphs * 4);
        if ((*(int *)(&_phasechange + mphase_short::iphs * 4) >> 0x1f ^
            *(uint *)(&_phasechange + mphase_short::iphs * 4)) -
            (*(int *)(&_phasechange + mphase_short::iphs * 4) >> 0x1f) == 1) {
          _phase_zero_label = mphase_short::np;
        }
      }
    }
    _num_eq_phases = mphase_short::np;
  }
  if (param_2 == 2) {
    mphase_short::np = 0;
    for (mphase_short::iphs = 1; mphase_short::iphs <= _npha2;
        mphase_short::iphs = mphase_short::iphs + 1) {
      if ((&_phapre)[mphase_short::iphs] == 1) {
        mphase_short::np = mphase_short::np + 1;
        *(undefined4 *)(&_jpha + mphase_short::np * 4) =
             *(undefined4 *)(&_jpha2 + mphase_short::iphs * 4);
      }
    }
    _num_eq_phases = mphase_short::np;
  }
  if ((param_2 == 3) || (param_2 == 4)) {
    local_10 = 0;
    for (mphase_short::icmp = 1; mphase_short::icmp <= _ncomp2;
        mphase_short::icmp = mphase_short::icmp + 1) {
      *(undefined8 *)(&mphase_short::x_store + mphase_short::icmp * 8) =
           *(undefined8 *)(mphase_short::icmp * 8 + param_1);
      dVar1 = *(double *)(mphase_short::icmp * 8 + param_1);
      if ((dVar1 != 0.0) || (NAN(dVar1))) {
        *(undefined4 *)(&_jcomp + (mphase_short::icmp - local_10) * 4) =
             *(undefined4 *)(&_jcomp2 + mphase_short::icmp * 4);
      }
      else {
        local_10 = local_10 + 1;
        _ncomp = _ncomp + -1;
      }
    }
  }
  resetp();
  s_to_c();
  _nsc = 1;
  if (param_2 == 3) {
    _nsc = 10;
  }
  eqcalc(&mphase_short::iter,param_1);
  if (param_2 == 3) {
    DAT_01524e48 = 1.0 / DAT_01526d48;
  }
  else {
    c_to_s();
  }
  mphase_short::nfkt = 2;
  hsval(2);
  for (mphase_short::icmp = 1; mphase_short::icmp <= _ncomp2;
      mphase_short::icmp = mphase_short::icmp + 1) {
    *(undefined8 *)(&_muarra + *(int *)(&_jcomp + mphase_short::icmp * 4) * 8) =
         *(undefined8 *)(&_rmy + mphase_short::icmp * 8);
  }
  if (param_2 == 1) {
    __phase_zero_amount =
         *(double *)(&_aphas + _phase_zero_label * 8) *
         *(double *)(&DAT_01526d40 + _phase_zero_label * 8);
    local_24 = 0.0;
    local_2c = 0.0;
    for (mphase_short::iphs = 1; mphase_short::iphs <= _npha2;
        mphase_short::iphs = mphase_short::iphs + 1) {
      local_34 = *(double *)(&_aphas + mphase_short::iphs * 8) *
                 *(double *)(&DAT_01526d40 + mphase_short::iphs * 8);
      dVar1 = local_2c;
      if (local_2c < 0.0) {
        dVar1 = -local_2c;
      }
      if (dVar1 < local_34) {
        local_2c = local_34;
      }
      if (0.0 <= local_34) {
        local_34 = local_34 + local_24;
      }
      else {
        local_34 = local_24 - local_34;
      }
      local_24 = local_34;
    }
    if (1.5 < local_24) {
      _pb_type_flag = 0;
    }
  }
  if (param_2 == 3) {
    for (mphase_short::icmp = 1; mphase_short::icmp <= _ncomp2;
        mphase_short::icmp = mphase_short::icmp + 1) {
      _ncomp = _ncomp2;
      *(undefined8 *)(mphase_short::icmp * 8 + param_1) =
           *(undefined8 *)(&mphase_short::x_store + mphase_short::icmp * 8);
      *(undefined4 *)(&_jcomp + mphase_short::icmp * 4) =
           *(undefined4 *)(&_jcomp2 + mphase_short::icmp * 4);
    }
  }
  return 0;
}

