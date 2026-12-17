// rea decompile_all
// name: prepare
// address: 0x45b6de
// body: available
// range: 0x45b6de-0x45babb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x45b94e to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x45ba46 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* prepare() */

undefined4 prepare(void)

{
  bool bVar1;
  int iVar2;
  undefined1 local_21c [520];
  int local_14;
  char local_f;
  char local_e;
  char local_d;
  
  local_d = '\0';
  local_e = '\0';
  local_f = '\0';
  for (local_14 = 1; local_14 <= _ncomp; local_14 = local_14 + 1) {
    iVar2 = strcmp((&_elem_name_in)[local_14],&_rdata);
    if ((iVar2 == 0) && (0.001 < *(double *)(&_x_in + local_14 * 8))) {
      local_d = '\x01';
    }
    iVar2 = strcmp((&_elem_name_in)[local_14],&DAT_004c35e3);
    if ((iVar2 == 0) && (0.02 < *(double *)(&_x_in + local_14 * 8))) {
      local_e = '\x01';
    }
  }
  if ((_dormant_flag != '\0') && (local_f == '\0')) {
    strcpy(local_21c,_path_for_solver);
    strcat(local_21c,"temp/dg.out");
    _dg_out = fopen(local_21c,&DAT_004c35f2);
    local_f = '\x01';
  }
  for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
    iVar2 = strcmp((&_phase_name_in)[local_14],"(FE,NI)AL");
    if (((iVar2 == 0) && (((local_e == '\0' || (local_d == '\0')) && (_typflg != 2)))) &&
       (_typflg != 4)) {
      (&_dormant)[local_14] = 1;
      _dormant_flag = '\x01';
      if (local_f == '\0') {
        strcpy(local_21c,_path_for_solver);
        strcat(local_21c,"temp/dg.out");
        _dg_out = fopen(local_21c,&DAT_004c35f2);
        local_f = '\x01';
      }
    }
  }
  local_14 = 1;
  while( true ) {
    if (_ncomp < local_14) {
      local_14 = 1;
      while( true ) {
        if (_npha < local_14) {
          for (local_14 = 1; local_14 <= _npha; local_14 = local_14 + 1) {
            *(undefined4 *)(&_pripha + local_14 * 4) = *(undefined4 *)(&_pripha_temp + local_14 * 4)
            ;
          }
          for (local_14 = 1; local_14 <= _nc_db; local_14 = local_14 + 1) {
            *(undefined4 *)(&_lmy + local_14 * 4) = 0xffffffff;
            *(undefined8 *)(&_cmy + local_14 * 8) = 0;
          }
          return 0;
        }
        bVar1 = false;
        for (_i2 = 1; _i2 <= _np_db; _i2 = _i2 + 1) {
          iVar2 = strcmp((&_phase_name_in)[local_14],*(undefined4 *)(&_phase_name_db + _i2 * 4));
          if (iVar2 == 0) {
            *(int *)(&_jpha + local_14 * 4) = _i2;
            bVar1 = true;
            *(undefined4 *)(&_pripha_temp + local_14 * 4) = *(undefined4 *)(&_pripha + _i2 * 4);
            iVar2 = strcmp(*(undefined4 *)(&_phase_name_db + _i2 * 4),"LIQUID");
            if (iVar2 == 0) {
              __phase_liquid_db = _i2;
            }
          }
        }
        if (!bVar1) break;
        local_14 = local_14 + 1;
      }
      printf("Invalid phase name in equilib.in = %s \n",(&_phase_name_in)[local_14]);
                    /* WARNING: Subroutine does not return */
      exit(1);
    }
    bVar1 = false;
    for (_i2 = 1; _i2 <= _nc_db; _i2 = _i2 + 1) {
      iVar2 = strcmp((&_elem_name_in)[local_14],*(undefined4 *)(&_elem_name_db + _i2 * 4));
      if (iVar2 == 0) {
        *(int *)(&_jcomp + local_14 * 4) = _i2;
        bVar1 = true;
      }
    }
    if (!bVar1) break;
    local_14 = local_14 + 1;
  }
  printf("Invalid component name in equilib.in = %s \n",(&_elem_name_in)[local_14]);
                    /* WARNING: Subroutine does not return */
  exit(1);
}

