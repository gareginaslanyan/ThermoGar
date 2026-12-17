// rea decompile_all
// name: _T0
// address: 0x439dde
// body: available
// range: 0x439dde-0x43a01b inclusive
// range: 0x43a073-0x43a7d9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x439fd7 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 _T0(void)

{
  double dVar1;
  char cVar2;
  ostream *poVar3;
  double *pdVar4;
  ifstream *this;
  istream *this_00;
  ostream *this_01;
  istream *this_02;
  ifstream *this_03;
  ifstream *this_04;
  double local_52c [33];
  undefined4 local_420;
  char local_41c [32];
  char local_3fc [528];
  double local_1ec;
  char local_1de;
  char local_1dd;
  double adStack_ec [4];
  double adStack_cc [6];
  double local_9c;
  double local_94;
  double local_8c;
  double local_84;
  double local_7c;
  double local_74;
  double local_6c;
  double local_64;
  double local_5c;
  double local_54;
  double local_4c;
  double local_44;
  double local_3c;
  double local_34;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  
  __Unwind_SjLj_Register();
  local_1dd = '\x01';
  local_1de = '\0';
  local_1ec = 0.0;
  builtin_strncpy(local_3fc,"ms_factor.in",0xd);
  builtin_strncpy(local_41c,"inits/ms_factor.in",0x13);
  strcpy();
  strcat();
  local_420 = fopen();
  convert_at_wt();
  if ((_typflg == 6) || (_typflg == 8)) {
    if (_typflg == 8) {
      std::ifstream::ifstream();
      cVar2 = std::ifstream::is_open(this);
      if (cVar2 == '\0') {
        poVar3 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
        poVar3 = std::operator<<(poVar3,local_3fc);
        std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
        exit();
      }
      pdVar4 = (double *)std::istream::operator>>(this_00,local_52c);
      std::istream::operator>>(this_02,pdVar4);
      std::ifstream::close(this_03);
      std::ifstream::~ifstream(this_04);
    }
    local_20 = 0;
    local_8c = 1.0;
    local_84 = 0.0;
    local_94 = 300.0;
    local_9c = 0.1;
    local_74 = 473.15;
    __t = 473.15;
    for (local_24 = 1; local_24 < 3; local_24 = local_24 + 1) {
      local_28 = local_24;
      one_phase();
      local_5c = __h - __t * __s;
      adStack_cc[local_24] = local_5c;
    }
    local_3c = adStack_cc[1] - adStack_cc[2];
    if (_typflg == 8) {
      local_3c = local_3c - (local_6c * __t + local_64);
    }
    __t = __t + local_8c;
    local_7c = __t;
    for (local_24 = 1; local_24 < 3; local_24 = local_24 + 1) {
      local_28 = local_24;
      one_phase();
      local_5c = __h - __t * __s;
      adStack_cc[local_24] = local_5c;
    }
    local_44 = adStack_cc[1] - adStack_cc[2];
    if (_typflg == 8) {
      local_44 = local_44 - (local_6c * __t + local_64);
    }
    for (local_2c = 1; dVar1 = local_7c, 0 < local_2c; local_2c = local_2c + 1) {
      local_54 = (local_44 - local_3c) / (local_7c - local_74);
      dVar1 = local_74 - local_3c / local_54;
      local_3c = local_44;
      local_74 = local_7c;
      __t = dVar1;
      local_84 = dVar1;
      if (dVar1 < local_94) {
        local_20 = local_20 + 1;
        __t = local_94;
        if (1 < local_20) break;
      }
      if (__tmax < __t) {
        local_20 = local_20 + 1;
        __t = local_7c + local_8c;
        local_84 = __t;
      }
      local_7c = dVar1;
      for (local_24 = 1; local_24 < 3; local_24 = local_24 + 1) {
        local_28 = local_24;
        one_phase();
        local_5c = __h - __t * __s;
        adStack_cc[local_24] = local_5c;
      }
      local_44 = adStack_cc[1] - adStack_cc[2];
      if (_typflg == 8) {
        local_44 = local_44 - (local_6c * __t + local_64);
      }
      if (local_1dd != '\0') {
        printf();
      }
      dVar1 = local_44;
      if (local_44 < 0.0) {
        dVar1 = -local_44;
      }
      if (dVar1 <= local_9c) {
        local_1ec = __t;
        dVar1 = local_7c;
        break;
      }
    }
    local_7c = dVar1;
    printf();
    fflush();
    fprintf();
    local_1de = '\0';
    for (local_24 = 0; __t = (double)local_24 * __tstepsz + __tstart, __tend <= __t;
        local_24 = local_24 + 1) {
      if ((__t < local_1ec) && (local_1de == '\0')) {
        __t = local_1ec;
        local_1de = '\x01';
        local_24 = local_24 + -1;
      }
      for (local_2c = 1; local_2c < 3; local_2c = local_2c + 1) {
        local_28 = local_2c;
        one_phase();
        local_5c = __h - __t * __s;
        adStack_cc[local_2c] = local_5c;
        adStack_ec[local_2c] = __h;
      }
      local_34 = adStack_cc[1] - adStack_cc[2];
      local_4c = adStack_ec[1] - adStack_ec[2];
      if (_typflg == 8) {
        local_34 = local_34 - (local_6c * __t + local_64);
      }
      if (local_1dd != '\0') {
        printf();
      }
      fprintf();
    }
  }
  if (_typflg == 7) {
    step_value();
    for (local_2c = 1; local_2c < 3; local_2c = local_2c + 1) {
      local_28 = local_2c;
      one_phase();
      local_5c = __h - __t * __s;
      adStack_cc[local_2c] = local_5c;
    }
    for (local_24 = 0; local_24 < _nos_steps_t; local_24 = local_24 + 1) {
      step_value();
      for (local_2c = 1; local_2c < 3; local_2c = local_2c + 1) {
        local_28 = local_2c;
        one_phase();
        local_5c = __h - __t * __s;
        adStack_cc[local_2c] = local_5c;
      }
      local_34 = adStack_cc[1] - adStack_cc[2];
      if (local_1dd != '\0') {
        printf();
      }
      fprintf();
    }
  }
  fclose();
  __Unwind_SjLj_Unregister();
  return 0;
}

