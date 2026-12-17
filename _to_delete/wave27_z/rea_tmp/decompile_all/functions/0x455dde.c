// rea decompile_all
// name: pcread
// address: 0x455dde
// body: available
// range: 0x455dde-0x4561e1 inclusive
// range: 0x456217-0x456301 inclusive
// range: 0x456337-0x4563b7 inclusive
// range: 0x4563ed-0x456456 inclusive
// range: 0x45648c-0x4564f5 inclusive
// range: 0x45652b-0x456594 inclusive
// range: 0x4565ca-0x456633 inclusive
// range: 0x456669-0x4566d3 inclusive
// range: 0x456709-0x456a09 inclusive
// range: 0x456a3c-0x456a55 inclusive
// range: 0x456a8b-0x456b79 inclusive
// range: 0x456bac-0x456c23 inclusive
// range: 0x456c59-0x456ff8 inclusive
// range: 0x45702e-0x457097 inclusive
// range: 0x4570cd-0x457149 inclusive
// range: 0x45717f-0x457399 inclusive
// range: 0x4573cc-0x4573e5 inclusive
// range: 0x45741b-0x45773f inclusive
// range: 0x457894-0x458298 inclusive
// range: 0x458341-0x45835c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x455ec9 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4562f1 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4567fb to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x456826 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x456851 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x45687c to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4568a7 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4568d2 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4568fd to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x456ef1 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x456f23 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x456f66 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verificati
// limitations_truncated: true; decompile-index.json keeps the complete list
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* pcread(char*) */

undefined4 __cdecl pcread(char *param_1)

{
  char cVar1;
  ostream *poVar2;
  _func_ostream_ptr_ostream_ptr *p_Var3;
  char *pcVar4;
  int iVar5;
  undefined4 uVar6;
  ios *this;
  istream *this_00;
  ostream *this_01;
  ifstream *this_02;
  istream *this_03;
  Rijndael *this_04;
  Rijndael *this_05;
  ostream *this_06;
  ostream *extraout_ECX;
  ostream *this_07;
  ostream *this_08;
  ostream *extraout_ECX_00;
  ostream *extraout_ECX_01;
  ostream *extraout_ECX_02;
  ostream *extraout_ECX_03;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  ostream *this_14;
  string *this_15;
  string *this_16;
  ostream *this_17;
  string *extraout_ECX_04;
  string *this_18;
  string *this_19;
  string *this_20;
  string *this_21;
  string *this_22;
  string *this_23;
  string *this_24;
  string *this_25;
  string *this_26;
  string *this_27;
  string *this_28;
  string *this_29;
  string *this_30;
  string *this_31;
  string *this_32;
  string *this_33;
  string *this_34;
  string *extraout_ECX_05;
  string *this_35;
  string *this_36;
  string *extraout_ECX_06;
  string *extraout_ECX_07;
  string *this_37;
  string *this_38;
  string *this_39;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *this_40;
  string *this_41;
  string *this_42;
  string *this_43;
  string *this_44;
  string *extraout_ECX_11;
  string *this_45;
  string *this_46;
  string *this_47;
  string *this_48;
  string *this_49;
  string *this_50;
  string *this_51;
  string *this_52;
  string *this_53;
  string *this_54;
  string *this_55;
  string *this_56;
  ostream *this_57;
  ostream *this_58;
  ostream *this_59;
  string *this_60;
  string *this_61;
  string *this_62;
  string *this_63;
  string *this_64;
  string *this_65;
  string *this_66;
  string *extraout_ECX_12;
  string *this_67;
  string *this_68;
  string *this_69;
  string *this_70;
  string *this_71;
  string *this_72;
  string *this_73;
  string *this_74;
  string *this_75;
  string *this_76;
  string *this_77;
  string *this_78;
  ostream *this_79;
  string *extraout_ECX_13;
  string *extraout_ECX_14;
  string *extraout_ECX_15;
  Rijndael *this_80;
  ifstream *this_81;
  string *psVar7;
  float10 fVar8;
  int local_290;
  string local_28c [16];
  string local_27c [16];
  char local_26c [24];
  int local_254;
  int local_250;
  uchar local_24c [272];
  void *local_13c;
  void *local_138;
  void *local_134;
  uchar *local_130;
  char local_12c [256];
  void *local_2c;
  undefined *local_28;
  int local_24;
  char *local_20;
  
  __Unwind_SjLj_Register();
  local_20 = operator_new__(0x50);
  local_28 = &DAT_005b8d80;
  local_2c = operator_new__(6000000);
  std::ifstream::ifstream();
  cVar1 = std::ios::operator!(this);
  if (cVar1 != '\0') {
    poVar2 = std::operator<<((ostream *)&std::cerr,"Could not open ");
    poVar2 = std::operator<<(poVar2,param_1);
    std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::istream::read(this_00,local_12c,(int)local_2c);
  std::ifstream::close(this_02);
  local_130 = (uchar *)std::istream::gcount(this_03);
  std::flush<char,std::char_traits<char>>((ostream *)&std::cout);
  local_134 = operator_new__((uint)local_130);
  local_13c = local_2c;
  Rijndael::Rijndael(this_04);
  for (local_254 = 0; local_254 < (int)local_130; local_254 = local_254 + 1) {
    *(undefined1 *)(local_254 + (int)local_134) = 0x20;
  }
  Rijndael::init();
  local_250 = Rijndael::padDecrypt(this_05,local_24c,(int)local_13c,local_130);
  if (local_250 < 0) {
    poVar2 = std::operator<<((ostream *)&std::cout,"PROBLEM DECRYPTING! ");
    p_Var3 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_07,(int)poVar2);
    std::ostream::operator<<(this_08,p_Var3);
    poVar2 = extraout_ECX_00;
    if (local_2c != (void *)0x0) {
      operator_delete__(local_2c);
      poVar2 = extraout_ECX_01;
    }
    if (local_134 != (void *)0x0) {
      operator_delete__(local_134);
      poVar2 = extraout_ECX_02;
    }
    if (local_138 != (void *)0x0) {
      operator_delete__(local_138);
      poVar2 = extraout_ECX_03;
    }
  }
  else {
    poVar2 = std::operator<<((ostream *)&std::cout,"database read successful!");
    std::ostream::operator<<(this_06,(_func_ostream_ptr_ostream_ptr *)poVar2);
    poVar2 = extraout_ECX;
  }
  std::ostream::flush(poVar2);
  local_138 = local_134;
  std::string::string(this_09);
  initialise();
  pcread(char*)::i2 = 1;
  pcread(char*)::j2 = 1;
  pcread(char*)::ns = 0;
  pcread(char*)::nx = 0;
  _itcf = 0;
  local_134 = (void *)strtok();
  std::string::operator=(this_10,local_26c);
  pcVar4 = (char *)std::string::c_str(this_11);
  local_254 = std::strstr(pcVar4,"HSER");
  if (local_254 == 0) {
    _itcf = 0;
    psVar7 = this_12;
  }
  else {
    std::string::string(this_12,local_28c);
    getToken();
    std::string::~string(this_13);
    poVar2 = std::operator<<((ostream *)&std::cout,param_1);
    std::ostream::operator<<(this_14,(_func_ostream_ptr_ostream_ptr *)poVar2);
    pcVar4 = (char *)std::string::c_str(this_15);
    iVar5 = std::strstr(param_1,pcVar4);
    if (iVar5 == 0) {
      poVar2 = std::operator<<((ostream *)&std::cout,"THE DATABASE IS CORRUPT. END OF CALCULATION.")
      ;
      std::ostream::operator<<(this_17,(_func_ostream_ptr_ostream_ptr *)poVar2);
      if (local_2c != (void *)0x0) {
        operator_delete__(local_2c);
      }
      if (local_134 != (void *)0x0) {
        operator_delete__(local_134);
      }
      if (local_138 != (void *)0x0) {
        operator_delete__(local_138);
      }
                    /* WARNING: Subroutine does not return */
      exit();
    }
    _itcf = 1;
    std::string::~string(this_16);
    psVar7 = extraout_ECX_04;
  }
  if (_itcf == 0) {
    std::string::substr(psVar7,(uint)local_28c,(uint)local_26c);
    std::string::c_str(this_18);
    _nc_db = atoi();
    std::string::~string(this_19);
    std::string::substr(this_20,(uint)local_28c,(uint)local_26c);
    std::string::c_str(this_21);
    _np_db = atoi();
    std::string::~string(this_22);
    std::string::substr(this_23,(uint)local_28c,(uint)local_26c);
    std::string::c_str(this_24);
    _nt = atoi();
    std::string::~string(this_25);
    std::string::substr(this_26,(uint)local_28c,(uint)local_26c);
    std::string::c_str(this_27);
    _ntu = (string *)atoi();
    std::string::~string(this_28);
    std::string::substr(this_29,(uint)local_28c,(uint)local_26c);
    std::string::c_str(this_30);
    __itmat = atoi();
    std::string::~string(this_31);
    std::string::substr(this_32,(uint)local_28c,(uint)local_26c);
    std::string::c_str(this_33);
    fVar8 = (float10)atof();
    __tmax = (double)fVar8;
    std::string::~string(this_34);
    psVar7 = extraout_ECX_05;
  }
  if (_itcf == 1) {
    local_134 = (void *)strtok();
    std::string::operator=(this_35,local_26c);
    std::string::c_str(this_36);
    sscanf();
    local_134 = (void *)strtok();
    psVar7 = extraout_ECX_06;
  }
  if (0x91 < _np_db) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (_np_db < 1) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (0x1d < _nc_db) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (_nc_db < 1) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (6 < _nt) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (_nt < 1) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (0xe < (int)_ntu) {
    printf();
                    /* WARNING: Subroutine does not return */
    exit();
  }
  if (_ntu == (string *)0x0) {
    __tmax = 10000.0;
  }
  if (9 < (int)_ntu) {
    std::string::operator=(psVar7,local_26c);
    psVar7 = extraout_ECX_07;
    for (pcread(char*)::i = 1; pcread(char*)::i <= (int)(_ntu + -9);
        pcread(char*)::i = pcread(char*)::i + 1) {
      *(undefined4 *)(&_ntpow + pcread(char*)::i * 4) = 0;
      iVar5 = pcread(char*)::i;
      std::string::string(psVar7,local_27c);
      getToken();
      std::string::c_str(this_37);
      uVar6 = atoi();
      *(undefined4 *)(&_ntpow + iVar5 * 4) = uVar6;
      std::string::~string(this_38);
      std::string::~string(this_39);
      psVar7 = extraout_ECX_08;
    }
    local_134 = (void *)strtok();
    psVar7 = extraout_ECX_09;
  }
  std::string::operator=(psVar7,local_26c);
  psVar7 = extraout_ECX_10;
  for (pcread(char*)::i1 = 1; pcread(char*)::i1 <= _nc_db; pcread(char*)::i1 = pcread(char*)::i1 + 1
      ) {
    std::string::string(psVar7);
    std::string::substr(this_40,(uint)local_27c,(uint)local_26c);
    std::string::operator=(this_41,local_28c);
    std::string::~string(this_42);
    iVar5 = pcread(char*)::i1;
    uVar6 = malloc();
    *(undefined4 *)(&_elem_name_db + iVar5 * 4) = uVar6;
    std::string::c_str(this_43);
    strcpy();
    strip_white();
    std::string::~string(this_44);
    psVar7 = extraout_ECX_11;
  }
  pcread(char*)::i2 = 1;
  pcread(char*)::j2 = 1;
  pcread(char*)::ns = 0;
  pcread(char*)::nx = 0;
  pcread(char*)::nh = 0;
  pcread(char*)::i = 1;
  do {
    if (_np_db < pcread(char*)::i) {
      pcread(char*)::i = 1;
      while( true ) {
        if (_np_db < pcread(char*)::i) {
          _number_coefficient_lines = pcread(char*)::nx;
          poVar2 = std::operator<<((ostream *)&std::cout,"initialised...");
          std::ostream::operator<<(this_79,(_func_ostream_ptr_ostream_ptr *)poVar2);
          for (local_290 = 0; local_290 < (int)local_130; local_290 = local_290 + 1) {
            *(undefined1 *)(local_290 + (int)local_138) = 0x62;
          }
          psVar7 = extraout_ECX_13;
          if (local_2c != (void *)0x0) {
            operator_delete__(local_2c);
            psVar7 = extraout_ECX_14;
          }
          if (local_138 != (void *)0x0) {
            operator_delete__(local_138);
            psVar7 = extraout_ECX_15;
          }
          std::string::~string(psVar7);
          Rijndael::~Rijndael(this_80);
          std::ifstream::~ifstream(this_81);
          __Unwind_SjLj_Unregister();
          return 0;
        }
        if ((*(int *)(&DAT_00530bbc + pcread(char*)::i * 0x28) != 0) &&
           (1 < *(int *)(&DAT_00530ba4 + *(int *)(&DAT_00530bbc + pcread(char*)::i * 0x28) * 0x28)))
        break;
        pcread(char*)::i = pcread(char*)::i + 1;
      }
                    /* WARNING: Subroutine does not return */
      exit();
    }
    local_134 = (void *)strtok();
    std::string::operator=(this_45,local_26c);
    std::string::c_str(this_46);
    sscanf();
    iVar5 = pcread(char*)::i;
    strlen();
    uVar6 = malloc();
    *(undefined4 *)(&_phase_name_db + iVar5 * 4) = uVar6;
    strcpy();
    strip_greater_than();
    if (pcread(char*)::i_phase == 1) {
      *(undefined4 *)(&_pripha + pcread(char*)::i * 4) = 1;
    }
    else {
      *(undefined4 *)(&_pripha + pcread(char*)::i * 4) = 0;
    }
    *(int *)(&DAT_00530ba4 + pcread(char*)::i * 0x28) = pcread(char*)::i1;
    *(int *)(&DAT_00530ba8 + pcread(char*)::i * 0x28) = pcread(char*)::i2;
    pcread(char*)::i2 = pcread(char*)::i2 + pcread(char*)::i1;
    *(int *)(&DAT_00530bac + pcread(char*)::i * 0x28) = pcread(char*)::i3;
    *(int *)(&DAT_00530bb4 + pcread(char*)::i * 0x28) = pcread(char*)::i5;
    *(int *)(&DAT_00530bb8 + pcread(char*)::i * 0x28) = pcread(char*)::i6;
    *(int *)(&DAT_00530bbc + pcread(char*)::i * 0x28) = pcread(char*)::i7;
    *(undefined4 *)(pcread(char*)::i * 0x28 + 0x530bc0) = pcread(char*)::i8;
    if ((pcread(char*)::i7 != 0) && (_itcf != 0)) {
                    /* WARNING: Subroutine does not return */
      exit();
    }
    pcread(char*)::ihs = 1;
    if ((0 < pcread(char*)::i5) && (pcread(char*)::i6 == 0)) {
                    /* WARNING: Subroutine does not return */
      exit();
    }
    for (pcread(char*)::j = 1; pcread(char*)::j <= pcread(char*)::i1;
        pcread(char*)::j = pcread(char*)::j + 1) {
      pcread(char*)::ns = pcread(char*)::ns + 1;
      if (0x122 < pcread(char*)::ns) {
                    /* WARNING: Subroutine does not return */
        exit();
      }
      local_134 = (void *)strtok();
      std::string::operator=(this_47,local_26c);
      std::string::substr(this_48,(uint)local_28c,(uint)local_26c);
      std::string::c_str(this_49);
      pcread(char*)::j1 = atoi();
      std::string::~string(this_50);
      std::string::substr(this_51,(uint)local_28c,(uint)local_26c);
      std::string::c_str(this_52);
      pcread(char*)::j3 = atoi();
      std::string::~string(this_53);
      iVar5 = pcread(char*)::ns;
      std::string::substr(this_54,(uint)local_28c,(uint)local_26c);
      std::string::c_str(this_55);
      fVar8 = (float10)atof();
      *(double *)(&_asubl + iVar5 * 8) = (double)fVar8;
      std::string::~string(this_56);
      *(int *)(&DAT_0053ee64 + pcread(char*)::ns * 0x1c) = pcread(char*)::j1;
      *(int *)(&DAT_0053ee68 + pcread(char*)::ns * 0x1c) = pcread(char*)::j2;
      pcread(char*)::j2 = pcread(char*)::j2 + pcread(char*)::j1;
      *(int *)(&DAT_0053ee6c + pcread(char*)::ns * 0x1c) = pcread(char*)::j3;
      *(int *)(&DAT_0053ee70 + pcread(char*)::ns * 0x1c) = pcread(char*)::j2;
      pcread(char*)::j2 = pcread(char*)::j2 + pcread(char*)::j3;
      pcread(char*)::ihs = pcread(char*)::ihs * pcread(char*)::j1;
      for (pcread(char*)::k = (string *)0x1; (int)pcread(char*)::k <= pcread(char*)::j1;
          pcread(char*)::k = pcread(char*)::k + 1) {
        pcread(char*)::nx = pcread(char*)::nx + 1;
        if (0xa9ec < pcread(char*)::nx) {
          poVar2 = std::operator<<((ostream *)&std::cout,"!! Nos. of coefficient lines read = ");
          poVar2 = (ostream *)std::ostream::operator<<(this_57,(int)poVar2);
          poVar2 = std::operator<<(poVar2," greater than NCF !!");
          poVar2 = (ostream *)
                   std::ostream::operator<<(this_58,(_func_ostream_ptr_ostream_ptr *)poVar2);
          poVar2 = std::operator<<(poVar2,"   Check value of NCF in global.ini");
          std::ostream::operator<<(this_59,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
          exit();
        }
        local_134 = (void *)strtok();
        std::string::operator=(this_60,local_26c);
        std::string::string(this_61,local_27c);
        getToken();
        std::string::c_str(this_62);
        strcpy();
        std::string::~string(this_63);
        std::string::~string(this_64);
        strip_white();
        local_24 = std::strchr(local_20,0x25);
        if (local_24 != 0) {
          *(undefined4 *)(&_major + pcread(char*)::nx * 4) = 1;
          strip_percent();
        }
        iVar5 = pcread(char*)::nx;
        strlen();
        uVar6 = malloc();
        *(undefined4 *)(&_ntext_db + iVar5 * 4) = uVar6;
        strcpy();
        std::string::substr(this_65,(uint)local_28c,(uint)local_26c);
        std::string::c_str(this_66);
        sscanf();
        psVar7 = extraout_ECX_12;
        if ((_nc_db < 0xf) && (_ntu == (string *)0x0)) {
          for (pcread(char*)::k2 = (string *)0x1; (int)pcread(char*)::k2 < 0x11;
              pcread(char*)::k2 = pcread(char*)::k2 + 1) {
            *(undefined4 *)(&_istch + (int)(pcread(char*)::k2 + pcread(char*)::nx * 0x1f) * 4) =
                 *(undefined4 *)(&pcread(char*)::istin + (int)pcread(char*)::k2 * 4);
          }
        }
        else {
          *(undefined4 *)(&DAT_00ffe738 + pcread(char*)::nx * 0x7c) = DAT_01987d04;
          for (pcread(char*)::k2 = (string *)0x2; (int)pcread(char*)::k2 < 0xf;
              pcread(char*)::k2 = pcread(char*)::k2 + 3) {
            if (0 < *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k2 * 4)) {
              if (0x1d < *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k2 * 4)) {
                    /* WARNING: Subroutine does not return */
                exit();
              }
              *(undefined4 *)
               (&_istch +
               (pcread(char*)::nx * 0x1f +
               *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k2 * 4)) * 4) =
                   (&DAT_01987d04)[(int)pcread(char*)::k2];
              psVar7 = pcread(char*)::k2;
              pcread(char*)::k3 = pcread(char*)::k2 + 2;
              if (((0 < *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k3 * 4)) &&
                  (*(int *)(&DAT_015245e4 +
                           *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k2 * 4) * 0xc) <
                   *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k3 * 4))) ||
                 (*(int *)(&pcread(char*)::istin + (int)pcread(char*)::k3 * 4) < 0)) {
                    /* WARNING: Subroutine does not return */
                exit();
              }
              *(undefined4 *)
               (&_ipref +
               (pcread(char*)::nx * 0x1d +
               *(int *)(&pcread(char*)::istin + (int)pcread(char*)::k2 * 4)) * 4) =
                   *(undefined4 *)(&pcread(char*)::istin + (int)pcread(char*)::k3 * 4);
            }
          }
        }
        std::string::~string(psVar7);
      }
    }
    if (pcread(char*)::i3 != 0) {
      *(int *)(&DAT_00530bb0 + pcread(char*)::i * 0x28) = pcread(char*)::j2;
      pcread(char*)::j2 = pcread(char*)::j2 + pcread(char*)::i3;
      pcread(char*)::k3 = (string *)0x1;
      if (_itcf != 0) {
        if (pcread(char*)::i3 < pcread(char*)::ihs) {
                    /* WARNING: Subroutine does not return */
          exit();
        }
        *(int *)(&DAT_01524764 + pcread(char*)::i * 0xc) = pcread(char*)::ihs;
        *(int *)(&DAT_01524768 + pcread(char*)::i * 0xc) = pcread(char*)::nh + 1;
        for (pcread(char*)::j = 1; pcread(char*)::j <= pcread(char*)::ihs;
            pcread(char*)::j = pcread(char*)::j + 1) {
          pcread(char*)::nx = pcread(char*)::nx + 1;
          if (0xa9ec < pcread(char*)::nx) {
                    /* WARNING: Subroutine does not return */
            exit();
          }
          local_134 = (void *)strtok();
          std::string::operator=(this_67,local_26c);
          std::string::c_str(this_68);
          sscanf();
          for (pcread(char*)::k = (string *)0x1;
              (int)pcread(char*)::k <= *(int *)(&DAT_00ffe6c4 + pcread(char*)::nx * 0x7c);
              pcread(char*)::k = pcread(char*)::k + 1) {
            pcread(char*)::nh = pcread(char*)::nh + 1;
            if (0x5221 < pcread(char*)::nh) {
                    /* WARNING: Subroutine does not return */
              exit();
            }
            for (pcread(char*)::k2 = (string *)0x0; (int)pcread(char*)::k2 <= (int)_ntu;
                pcread(char*)::k2 = pcread(char*)::k2 + 1) {
              local_134 = (void *)strtok();
              std::string::operator=(this_69,local_26c);
              psVar7 = pcread(char*)::k2 + pcread(char*)::nh * 0x10;
              std::string::c_str(this_70);
              fVar8 = (float10)atof();
              *(double *)(&_phasta + (int)psVar7 * 8) = (double)fVar8;
              if (pcread(char*)::k2 == _ntu) {
                local_134 = (void *)strtok();
              }
            }
          }
          if (0 < pcread(char*)::i5) {
            local_134 = (void *)strtok();
            std::string::operator=(this_71,local_26c);
            std::string::c_str(this_72);
            sscanf();
          }
        }
        pcread(char*)::k3 = pcread(char*)::k3 + pcread(char*)::ihs;
      }
      if ((int)pcread(char*)::k3 <= pcread(char*)::i3) {
        for (pcread(char*)::k = pcread(char*)::k3; (int)pcread(char*)::k <= pcread(char*)::i3;
            pcread(char*)::k = pcread(char*)::k + 1) {
          pcread(char*)::nx = pcread(char*)::nx + 1;
          if (0xa9ec < pcread(char*)::nx) {
                    /* WARNING: Subroutine does not return */
            exit();
          }
          local_134 = (void *)strtok();
          std::string::operator=(this_73,local_26c);
          std::string::c_str(this_74);
          sscanf();
          local_134 = (void *)strtok();
          std::string::operator=(this_75,local_26c);
          _nt = 4;
          sscanf();
          if (0 < pcread(char*)::i5) {
            std::string::operator=(this_76,local_26c);
            local_134 = (void *)strtok();
            std::string::operator=(this_77,local_26c);
            std::string::c_str(this_78);
            sscanf();
          }
        }
      }
    }
    pcread(char*)::i = pcread(char*)::i + 1;
  } while( true );
}

