// rea decompile_all
// name: minim
// address: 0x4523fe
// body: available
// range: 0x4523fe-0x4527f0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x0045253c) */
/* WARNING: Removing unreachable block (ram,0x0045243d) */
/* WARNING: Removing unreachable block (ram,0x00452475) */
/* WARNING: Removing unreachable block (ram,0x0045247b) */
/* WARNING: Removing unreachable block (ram,0x00452487) */
/* WARNING: Removing unreachable block (ram,0x00452559) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* minim */

undefined4 __cdecl minim(double *param_1,int *param_2)

{
  double local_34;
  undefined4 local_1c;
  float local_18;
  float local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_1c = 0;
  cpu_time(&local_14);
  local_10 = 0;
  _ncomp = _ncomp2;
  for (local_c = 1; local_c <= _ncomp2; local_c = local_c + 1) {
    if (*(int *)(&_compre + (*param_2 * 0x1d + *(int *)(&_jcomp2 + local_c * 4)) * 4) < 1) {
      local_10 = local_10 + 1;
      _ncomp = _ncomp + -1;
    }
    else {
      *(undefined8 *)(&_cmy + (local_c - local_10) * 8) =
           *(undefined8 *)(&_muarra + *(int *)(&_jcomp2 + local_c * 4) * 8);
      *(undefined4 *)(&_jcomp + (local_c - local_10) * 4) = *(undefined4 *)(&_jcomp2 + local_c * 4);
    }
  }
  for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
    if ((&_phapre)[local_8] == 1) {
      (&_phapre)[local_8] = 2;
    }
  }
  (&_phapre)[*param_2] = 1;
  resetp();
  s_to_c();
  for (local_8 = 1; local_8 <= _nc_db; local_8 = local_8 + 1) {
    *(undefined4 *)(&_lmy + local_8 * 4) = 0;
  }
  _nsc = 4;
  eqcalc(&local_1c,&minim::xalloy);
  c_to_s();
  *param_1 = __gdf / DAT_01526d48;
  for (local_8 = 1; local_8 <= _nc_db; local_8 = local_8 + 1) {
    *(undefined4 *)(&_lmy + local_8 * 4) = 0xffffffff;
    *(undefined8 *)(&_cmy + local_8 * 8) = 0;
  }
  (&_phapre)[*param_2] = 0;
  for (local_8 = 1; local_8 <= _npha2; local_8 = local_8 + 1) {
    if ((&_phapre)[local_8] == 2) {
      (&_phapre)[local_8] = 1;
    }
  }
  _ncomp = _ncomp2;
  for (local_c = 1; local_c <= _ncomp2; local_c = local_c + 1) {
    *(undefined4 *)(&_jcomp + local_c * 4) = *(undefined4 *)(&_jcomp2 + local_c * 4);
  }
  updatx(&minim::xcalc,param_2);
  *(double *)(&_drifrc + *param_2 * 8) = *param_1;
  if (_first == '\x01') {
    local_34 = 0.0;
    for (local_c = 1; local_c <= _ncomp2; local_c = local_c + 1) {
      *(undefined8 *)(&minim::xmodify + local_c * 8) = 0;
      if (*(double *)(&minim::xcalc + local_c * 8) <=
          *(double *)(&_alloy + *(int *)(&_jcomp + local_c * 4) * 8)) {
        *(double *)(&minim::xmodify + local_c * 8) =
             *(double *)(&minim::xcalc + local_c * 8) /
             *(double *)(&_alloy + *(int *)(&_jcomp + local_c * 4) * 8);
      }
      else {
        *(double *)(&minim::xmodify + local_c * 8) =
             *(double *)(&_alloy + *(int *)(&_jcomp + local_c * 4) * 8) /
             *(double *)(&minim::xcalc + local_c * 8);
      }
      local_34 = local_34 + *(double *)(&minim::xmodify + local_c * 8);
    }
    *param_1 = *param_1 * (local_34 / (double)_ncomp2);
  }
  cpu_time(&local_18);
  __delta_time_minim = __delta_time_minim + (local_18 - local_14);
  return 0;
}

