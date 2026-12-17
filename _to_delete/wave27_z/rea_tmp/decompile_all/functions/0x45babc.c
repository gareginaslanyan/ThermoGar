// rea decompile_all
// name: readin
// address: 0x45babc
// body: available
// range: 0x45babc-0x45ccc7 inclusive
// range: 0x45cd5a-0x45cd78 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x45bc34 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x45c571 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x45c684 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* readin */

undefined4 __cdecl readin(undefined *param_1)

{
  bool bVar1;
  char cVar2;
  ostream *poVar3;
  undefined4 uVar4;
  int iVar5;
  double *pdVar6;
  int *piVar7;
  string *this;
  ifstream *this_00;
  istream *this_01;
  ostream *this_02;
  istream *this_03;
  istream *this_04;
  istream *this_05;
  istream *this_06;
  istream *extraout_ECX;
  istream *this_07;
  istream *this_08;
  istream *this_09;
  istream *this_10;
  istream *extraout_ECX_00;
  istream *this_11;
  istream *extraout_ECX_01;
  istream *this_12;
  istream *this_13;
  istream *extraout_ECX_02;
  istream *extraout_ECX_03;
  istream *extraout_ECX_04;
  istream *this_14;
  istream *this_15;
  istream *this_16;
  istream *this_17;
  istream *this_18;
  istream *this_19;
  istream *extraout_ECX_05;
  istream *this_20;
  istream *this_21;
  istream *this_22;
  istream *extraout_ECX_06;
  istream *extraout_ECX_07;
  istream *extraout_ECX_08;
  istream *this_23;
  istream *this_24;
  istream *this_25;
  istream *this_26;
  istream *this_27;
  istream *this_28;
  istream *extraout_ECX_09;
  istream *this_29;
  istream *this_30;
  ifstream *this_31;
  ifstream *this_32;
  string *this_33;
  istream *extraout_ECX_10;
  istream *extraout_ECX_11;
  istream *piVar8;
  string *this_34;
  float10 fVar9;
  int local_988;
  int local_984;
  int local_774;
  int local_770;
  istream local_76c [286];
  char local_64e;
  char local_64d;
  char local_64c;
  char local_64b;
  undefined4 local_250;
  char local_24c [528];
  char local_3c [31];
  char local_1d;
  
  __Unwind_SjLj_Register();
  _path_for_solver = param_1;
  builtin_strncpy(local_3c,"equilib.in",0xb);
  strcpy();
  strcat();
  builtin_strncpy(local_24c,"dbs/thermo/",0xc);
  local_250 = 1000;
  local_64d = '\0';
  local_64e = '\0';
  _pb_find = 1;
  std::string::string(this);
  std::ifstream::ifstream();
  cVar2 = std::ifstream::is_open(this_00);
  if (cVar2 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    poVar3 = std::operator<<(poVar3,local_3c);
    std::ostream::operator<<(this_02,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::istream::getline(this_01,(char *)local_76c,(int)&local_64c);
  _dbname = operator_new__(200);
  std::istream::getline(this_03,(char *)local_76c,(int)_dbname);
  strcat();
  strcpy();
  pcread(_dbname);
  std::istream::getline(this_04,(char *)local_76c,(int)&local_64c);
  std::istream::operator>>(this_05,(int *)local_76c);
  if (((((_typflg == 1) || (_typflg == 3)) || (_typflg == 6)) || ((_typflg == 7 || (_typflg == 8))))
     || (_typflg == 0xb)) {
    _step_type = 0x74;
  }
  if (_typflg == 2) {
    _step_type = 0x78;
  }
  piVar8 = this_06;
  if (_typflg == 3) {
    std::istream::operator>>(this_06,(int *)local_76c);
    piVar8 = extraout_ECX;
  }
  if (local_770 == 1) {
    _fast_interstitial = 1;
  }
  else if (local_770 == 0) {
    _fast_interstitial = 0;
  }
  std::istream::getline(piVar8,(char *)local_76c,(int)&local_64c);
  std::istream::getline(this_07,(char *)local_76c,(int)&local_64c);
  piVar8 = this_08;
  if (local_64b == 'P') {
    std::istream::operator>>(this_08,(int *)local_76c);
    if (local_774 == 0) {
      _pb_find = 0;
    }
    if (local_774 == 1) {
      _pb_find = 1;
    }
    std::istream::getline(this_09,(char *)local_76c,(int)&local_64c);
    std::istream::getline(this_10,(char *)local_76c,(int)&local_64c);
    piVar8 = extraout_ECX_00;
  }
  std::istream::getline(piVar8,(char *)local_76c,(int)&local_64c);
  strlen();
  DAT_004c73c4 = malloc();
  strcpy();
  strip_white();
  std::istream::getline(this_11,(char *)local_76c,(int)&local_64c);
  _ncomp = 1;
  DAT_016176e8 = 1.0;
  DAT_016175e8 = 1.0;
  _i1 = 2;
  piVar8 = extraout_ECX_01;
  while ((0 < _i1 &&
         (std::istream::getline(piVar8,(char *)local_76c,(int)&local_64c), iVar5 = _i1,
         local_64c != '#'))) {
    strlen();
    uVar4 = malloc();
    (&_elem_name_in)[iVar5] = uVar4;
    strcpy();
    strip_white();
    std::istream::operator>>(this_12,(double *)local_76c);
    if (*(double *)(&_x_in + _i1 * 8) == 0.0) {
      *(undefined8 *)(&_x_in + _i1 * 8) = 0x3e45798ee2308c3a;
    }
    DAT_016175e8 = DAT_016175e8 - *(double *)(&_x_in + _i1 * 8);
    iVar5 = strcmp();
    if ((iVar5 == 0) && (0.001 < *(double *)(&_x_in + _i1 * 8))) {
      local_64d = '\x01';
    }
    iVar5 = strcmp();
    if ((iVar5 == 0) && (0.02 < *(double *)(&_x_in + _i1 * 8))) {
      local_64e = '\x01';
    }
    std::istream::getline(this_13,(char *)local_76c,(int)&local_64c);
    piVar8 = extraout_ECX_02;
    if (_typflg == 2) {
      strip_white();
      iVar5 = _i1;
      if (local_64c == '\0') {
        *(undefined8 *)(&_x_end + _i1 * 8) = *(undefined8 *)(&_x_in + _i1 * 8);
        piVar8 = extraout_ECX_03;
      }
      else {
        fVar9 = (float10)atof();
        *(double *)(&_x_end + iVar5 * 8) = (double)fVar9;
        piVar8 = extraout_ECX_04;
      }
      DAT_016176e8 = DAT_016176e8 - *(double *)(&_x_end + _i1 * 8);
    }
    _ncomp = _ncomp + 1;
    _i1 = _i1 + 1;
  }
  _npha = 0;
  bVar1 = false;
  local_774 = 1;
  do {
    if (local_774 < 1) {
LAB_0045c4b8:
      for (_i1 = 1; _i1 <= _ncomp; _i1 = _i1 + 1) {
        bVar1 = false;
        for (_i2 = 1; _i2 <= _nc_db; _i2 = _i2 + 1) {
          iVar5 = strcmp();
          if (iVar5 == 0) {
            *(int *)(&_jcomp + _i1 * 4) = _i2;
            bVar1 = true;
          }
        }
        if (!bVar1) {
          printf();
                    /* WARNING: Subroutine does not return */
          exit();
        }
      }
      for (_i1 = 1; _i1 <= _npha; _i1 = _i1 + 1) {
        bVar1 = false;
        for (_i2 = 1; _i2 <= _np_db; _i2 = _i2 + 1) {
          iVar5 = strcmp();
          if (iVar5 == 0) {
            *(int *)(&_jpha + _i1 * 4) = _i2;
            bVar1 = true;
            *(undefined4 *)(&_pripha_temp + _i1 * 4) = *(undefined4 *)(&_pripha + _i2 * 4);
            iVar5 = strcmp();
            if (iVar5 == 0) {
              __phase_liquid_db = _i2;
            }
          }
        }
        if (!bVar1) {
          printf();
                    /* WARNING: Subroutine does not return */
          exit();
        }
      }
      for (_i1 = 1; _i1 <= _npha; _i1 = _i1 + 1) {
        *(undefined4 *)(&_pripha + _i1 * 4) = *(undefined4 *)(&_pripha_temp + _i1 * 4);
      }
      std::operator>>(local_76c,&_temp_unit);
      std::istream::getline(this_16,(char *)local_76c,(int)&local_64c);
      if (((_typflg == 1) || (_typflg == 6)) ||
         ((_typflg == 7 || ((_typflg == 8 || (piVar8 = this_17, _typflg == 0xb)))))) {
        pdVar6 = (double *)std::istream::operator>>(this_17,(double *)local_76c);
        pdVar6 = (double *)std::istream::operator>>(this_18,pdVar6);
        std::istream::operator>>(this_19,pdVar6);
        piVar8 = extraout_ECX_05;
      }
      if (_typflg == 3) {
        pdVar6 = (double *)std::istream::operator>>(piVar8,(double *)local_76c);
        pdVar6 = (double *)std::istream::operator>>(this_20,pdVar6);
        pdVar6 = (double *)std::istream::operator>>(this_21,pdVar6);
        std::istream::operator>>(this_22,pdVar6);
        piVar8 = extraout_ECX_06;
      }
      if (((_typflg == 0) || (_typflg == 2)) || (_typflg == 5)) {
        std::istream::operator>>(piVar8,(double *)local_76c);
        piVar8 = extraout_ECX_07;
      }
      if ((_typflg == 4) || (_typflg == 0xe)) {
        std::istream::operator>>(piVar8,(double *)local_76c);
        piVar8 = extraout_ECX_08;
      }
      std::istream::getline(piVar8,(char *)local_76c,(int)&local_64c);
      std::istream::operator>>(this_23,(double *)local_76c);
      std::istream::getline(this_24,(char *)local_76c,(int)&local_64c);
      std::istream::operator>>(this_25,(int *)local_76c);
      std::istream::getline(this_26,(char *)local_76c,(int)&local_64c);
      for (_i1 = 1; _i1 <= _nc_db; _i1 = _i1 + 1) {
        *(undefined4 *)(&_lmy + _i1 * 4) = 0xffffffff;
        *(undefined8 *)(&_cmy + _i1 * 8) = 0;
      }
      piVar8 = this_27;
      if (_typflg == 2) {
        piVar7 = (int *)std::istream::operator>>(this_27,(int *)local_76c);
        std::istream::operator>>(this_28,piVar7);
        _nos_steps_x = _nos_steps_x + 1;
        piVar8 = extraout_ECX_09;
      }
      std::istream::getline(piVar8,(char *)local_76c,(int)&local_64c);
      std::istream::operator>>(this_29,(int *)local_76c);
      std::istream::getline(this_30,(char *)local_76c,(int)&local_64c);
      if ((_typflg == 4) || (_typflg == 0xe)) {
        _number_steps = 0;
        for (local_984 = 0; local_984 < 0x66; local_984 = local_984 + 1) {
          for (local_988 = 0; local_988 < 0x1f; local_988 = local_988 + 1) {
            (&_TX_array)[local_984 * 0x1e + local_988] = 0;
          }
        }
        std::istream::getline((istream *)this_31,(char *)local_76c,(int)&local_64c);
        piVar8 = extraout_ECX_10;
        for (local_984 = 0;
            (-1 < local_984 &&
            (std::istream::operator>>(piVar8,(double *)local_76c), piVar8 = extraout_ECX_11,
            0.0 < (double)(&_TX_array)[local_984 * 0x1e])); local_984 = local_984 + 1) {
          (&DAT_016316a8)[local_984 * 0x1e] = 0x3ff0000000000000;
          for (local_988 = 2; local_988 <= _ncomp; local_988 = local_988 + 1) {
            std::istream::operator>>(piVar8,(double *)local_76c);
            if (0.0 <= (double)(&_TX_array)[local_984 * 0x1e + local_988]) {
              if ((double)(&_TX_array)[local_984 * 0x1e + local_988] < 1e-08) goto LAB_0045cbfb;
            }
            else if (-1e-08 < (double)(&_TX_array)[local_984 * 0x1e + local_988]) {
LAB_0045cbfb:
              (&_TX_array)[local_984 * 0x1e + local_988] = 0x3e45798ee2308c3a;
            }
            piVar8 = (istream *)(local_984 * 0xf0);
            (&DAT_016316a8)[local_984 * 0x1e] =
                 *(double *)(piVar8 + 0x16316a8) -
                 (double)(&_TX_array)[local_984 * 0x1e + local_988];
          }
          _number_steps = _number_steps + 1;
        }
        std::ifstream::~ifstream((ifstream *)piVar8);
        std::string::~string(this_34);
      }
      else {
        std::ifstream::close(this_31);
        std::ifstream::~ifstream(this_32);
        std::string::~string(this_33);
      }
      __Unwind_SjLj_Unregister();
      return 0;
    }
    std::operator>>(local_76c,&local_64c);
    if (local_64c == '#') {
      std::istream::getline(this_14,(char *)local_76c,(int)&local_64c);
      goto LAB_0045c4b8;
    }
    strlen();
    uVar4 = malloc();
    (&_phase_name_in)[local_774] = uVar4;
    strcpy();
    strip_white();
    _npha = _npha + 1;
    iVar5 = strcmp();
    if (iVar5 == 0) {
      __phase_liquid_in = local_774;
    }
    std::istream::getline(this_15,(char *)local_76c,(int)&local_64c);
    strip_white();
    local_1d = local_64c;
    if ((local_64c == 'd') && (!bVar1)) {
      strcpy();
      strcat();
      _dg_out = fopen();
      bVar1 = true;
    }
    if ((local_1d == 'a') || (local_1d != '\0')) {
      (&_active)[local_774] = 1;
    }
    else {
      (&_active)[local_774] = 0;
    }
    if (local_1d == 'd') {
      (&_dormant)[local_774] = 1;
      _dormant_flag = 1;
    }
    else {
      (&_dormant)[local_774] = 0;
    }
    if (local_1d == 'e') {
      (&_exist)[local_774] = 1;
    }
    else {
      (&_exist)[local_774] = 0;
    }
    if (local_1d == 'f') {
      (&_stop_when_present)[local_774] = 1;
    }
    else {
      (&_stop_when_present)[local_774] = 0;
    }
    iVar5 = strcmp();
    if (((iVar5 == 0) && (((local_64e == '\0' || (local_64d == '\0')) && (_typflg != 2)))) &&
       (_typflg != 4)) {
      (&_dormant)[local_774] = 1;
      _dormant_flag = 1;
      if (!bVar1) {
        strcpy();
        strcat();
        _dg_out = fopen();
        bVar1 = true;
      }
    }
    local_774 = local_774 + 1;
  } while( true );
}

