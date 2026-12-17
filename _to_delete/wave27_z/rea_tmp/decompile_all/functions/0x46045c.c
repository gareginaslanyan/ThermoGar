// rea decompile_all
// name: calculateCP
// address: 0x46045c
// body: available
// range: 0x46045c-0x4605b2 inclusive
// range: 0x4605de-0x46061d inclusive
// range: 0x460649-0x460688 inclusive
// range: 0x4606b4-0x4606f3 inclusive
// range: 0x46071f-0x460973 inclusive
// range: 0x4609a9-0x460a97 inclusive
// range: 0x460acd-0x460bbb inclusive
// range: 0x460bf1-0x4614cc inclusive
// range: 0x4615d0-0x4615e9 inclusive
// range: 0x46161c-0x461635 inclusive
// range: 0x461668-0x461681 inclusive
// range: 0x4616b4-0x4616cd inclusive
// range: 0x461700-0x461719 inclusive
// range: 0x46174c-0x461765 inclusive
// range: 0x461798-0x4617b1 inclusive
// range: 0x4617fa-0x461827 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46057c to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4612f3 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x00460507) */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* calculateCP() */

void calculateCP(void)

{
  char cVar1;
  ostream *poVar2;
  void *pvVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  _func_ostream_ptr_ostream_ptr *p_Var7;
  double *pdVar8;
  double *pdVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  char *pcVar12;
  ifstream *this;
  ostream *this_00;
  vector<int,std::allocator<int>> *this_01;
  allocator<int> *this_02;
  vector<double,std::allocator<double>> *this_03;
  allocator<double> *this_04;
  vector<double,std::allocator<double>> *this_05;
  allocator<double> *this_06;
  vector<double,std::allocator<double>> *this_07;
  allocator<double> *this_08;
  string *this_09;
  istream *extraout_ECX;
  ios *this_10;
  ifstream *this_11;
  string *this_12;
  string *this_13;
  string *this_14;
  string *extraout_ECX_00;
  vector<int,std::allocator<int>> *extraout_ECX_01;
  string *this_15;
  string *this_16;
  string *this_17;
  string *this_18;
  vector<double,std::allocator<double>> *this_19;
  string *extraout_ECX_02;
  string *this_20;
  string *this_21;
  string *this_22;
  string *this_23;
  vector<double,std::allocator<double>> *this_24;
  string *extraout_ECX_03;
  string *this_25;
  string *this_26;
  string *this_27;
  string *this_28;
  vector<double,std::allocator<double>> *this_29;
  istream *extraout_ECX_04;
  vector<int,std::allocator<int>> *this_30;
  vector<int,std::allocator<int>> *this_31;
  vector<int,std::allocator<int>> *extraout_ECX_05;
  vector<int,std::allocator<int>> *extraout_ECX_06;
  uint extraout_ECX_07;
  vector<int,std::allocator<int>> *extraout_ECX_08;
  vector<int,std::allocator<int>> *extraout_ECX_09;
  ostream *this_32;
  ostream *this_33;
  ostream *this_34;
  ostream *this_35;
  vector<int,std::allocator<int>> *extraout_ECX_10;
  uint extraout_ECX_11;
  vector<int,std::allocator<int>> *extraout_ECX_12;
  uint extraout_ECX_13;
  ostream *this_36;
  ostream *this_37;
  ostream *this_38;
  vector<int,std::allocator<int>> *extraout_ECX_14;
  uint extraout_ECX_15;
  uint extraout_ECX_16;
  uint extraout_ECX_17;
  ostream *this_39;
  ostream *this_40;
  ostream *this_41;
  uint extraout_ECX_18;
  uint extraout_ECX_19;
  vector<int,std::allocator<int>> *extraout_ECX_20;
  uint extraout_ECX_21;
  ostream *this_42;
  ostream *this_43;
  ostream *this_44;
  vector<int,std::allocator<int>> *extraout_ECX_22;
  vector<int,std::allocator<int>> *pvVar13;
  ifstream *this_45;
  istream *extraout_ECX_23;
  ostream *this_46;
  istream *piVar14;
  ios *this_47;
  ifstream *this_48;
  string *this_49;
  ostream *this_50;
  string *this_51;
  string *extraout_ECX_24;
  ostream *this_52;
  string *extraout_ECX_25;
  istream *extraout_ECX_26;
  ostream *this_53;
  istream *extraout_ECX_27;
  ofstream *this_54;
  ifstream *this_55;
  ofstream *this_56;
  string *this_57;
  vector<double,std::allocator<double>> *this_58;
  vector<double,std::allocator<double>> *this_59;
  vector<double,std::allocator<double>> *this_60;
  vector<int,std::allocator<int>> *this_61;
  ifstream *this_62;
  float10 fVar15;
  char local_bbc [256];
  ostream local_abc [768];
  double local_7bc;
  int local_7b4;
  uint local_7b0;
  void *local_7ac;
  void *local_7a8;
  undefined4 local_7a4;
  int local_7a0;
  undefined1 local_79c [16];
  undefined1 local_78c [1016];
  undefined4 local_394;
  char local_38d;
  double local_38c;
  undefined4 local_384;
  char local_37d;
  char local_37c [16];
  allocator local_36c [16];
  allocator local_35c [16];
  allocator local_34c [16];
  allocator local_33c [31];
  char local_31d;
  char local_31c [780];
  
  __Unwind_SjLj_Register();
  strcpy();
  strcat();
  std::ifstream::ifstream();
  local_31d = '\0';
  cVar1 = std::ifstream::is_open(this);
  if (cVar1 == '\0') {
    poVar2 = std::operator<<((ostream *)&std::cerr,"Couldn\'t open file pre_scheil.out \n");
    std::ostream::operator<<(this_00,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::allocator<int>::allocator();
  std::vector<int,std::allocator<int>>::vector(this_01,local_33c);
  std::allocator<int>::~allocator(this_02);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_03,local_34c);
  std::allocator<double>::~allocator(this_04);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_05,local_35c);
  std::allocator<double>::~allocator(this_06);
  std::allocator<double>::allocator();
  std::vector<double,std::allocator<double>>::vector(this_07,local_36c);
  std::allocator<double>::~allocator(this_08);
  local_37d = '\x01';
  local_384 = 0;
  local_38c = 0.0;
  std::string::string(this_09);
  local_38d = '\0';
  local_394 = 1000;
  piVar14 = extraout_ECX;
  while( true ) {
    std::istream::getline(piVar14,local_31c,(int)local_78c);
    pvVar3 = std::ios::operator_cast_to_void_(this_10);
    if (pvVar3 == (void *)0x0) break;
    std::string::operator=((string *)this_11,local_37c);
    iVar4 = std::string::compare(this_12,local_37c);
    if (iVar4 == 0) {
      local_38d = '\x01';
    }
    piVar14 = (istream *)this_13;
    if (local_38d != '\0') {
      std::string::c_str(this_13);
      iVar4 = strncmp();
      piVar14 = (istream *)this_14;
      if (iVar4 == 0) {
        local_384 = 0;
        pvVar13 = (vector<int,std::allocator<int>> *)this_14;
        if (local_38d != '\0') {
          std::string::c_str(this_14);
          iVar4 = strncmp();
          pvVar13 = (vector<int,std::allocator<int>> *)extraout_ECX_00;
          if (iVar4 == 0) {
            local_384 = 1;
          }
        }
        if (local_38d != '\0') {
          std::string::c_str((string *)pvVar13);
          iVar4 = strncmp();
          pvVar13 = extraout_ECX_01;
          if (iVar4 == 0) {
            if (local_37d == '\0') {
              local_384 = 2;
            }
            else {
              local_384 = 1;
              local_37d = '\0';
            }
          }
        }
        std::vector<int,std::allocator<int>>::push_back(pvVar13,(int *)local_33c);
        std::string::find(this_15,local_37c,0x4c39fc);
        std::string::substr(this_16,(uint)local_79c,(uint)local_37c);
        std::string::c_str(this_17);
        fVar15 = (float10)atof();
        local_38c = (double)fVar15;
        std::string::~string(this_18);
        std::vector<double,std::allocator<double>>::push_back(this_19,(double *)local_34c);
        piVar14 = (istream *)extraout_ECX_02;
      }
    }
    if (local_38d != '\0') {
      std::string::c_str((string *)piVar14);
      iVar4 = strncmp();
      piVar14 = (istream *)this_20;
      if (iVar4 == 0) {
        std::string::find(this_20,local_37c,0x4c39fc);
        std::string::substr(this_21,(uint)local_79c,(uint)local_37c);
        std::string::c_str(this_22);
        fVar15 = (float10)atof();
        local_38c = (double)fVar15;
        std::string::~string(this_23);
        std::vector<double,std::allocator<double>>::push_back(this_24,(double *)local_35c);
        piVar14 = (istream *)extraout_ECX_03;
      }
    }
    if (local_38d != '\0') {
      std::string::c_str((string *)piVar14);
      iVar4 = strncmp();
      piVar14 = (istream *)this_25;
      if (iVar4 == 0) {
        std::string::find(this_25,local_37c,0x4c39fc);
        std::string::substr(this_26,(uint)local_79c,(uint)local_37c);
        std::string::c_str(this_27);
        fVar15 = (float10)atof();
        local_38c = (double)fVar15;
        std::string::~string(this_28);
        std::vector<double,std::allocator<double>>::push_back(this_29,(double *)local_36c);
        piVar14 = extraout_ECX_04;
      }
    }
  }
  std::ifstream::close(this_11);
  local_7a0 = 0;
  local_7a4 = 0;
  iVar4 = std::vector<int,std::allocator<int>>::size(this_30);
  local_7a8 = operator_new__(iVar4 << 3);
  iVar4 = std::vector<int,std::allocator<int>>::size(this_31);
  local_7ac = operator_new__(iVar4 << 3);
  local_7b0 = 0;
  pvVar13 = extraout_ECX_05;
  while (uVar5 = std::vector<int,std::allocator<int>>::size(pvVar13), local_7b0 < uVar5) {
    *(undefined8 *)(local_7b0 * 8 + (int)local_7ac) = 0xbff0000000000000;
    *(undefined8 *)(local_7b0 * 8 + (int)local_7a8) = 0xbff0000000000000;
    local_7b0 = local_7b0 + 1;
    pvVar13 = extraout_ECX_06;
  }
  local_7b0 = 0;
  pvVar13 = extraout_ECX_06;
  do {
    iVar4 = std::vector<int,std::allocator<int>>::size(pvVar13);
    if (iVar4 - 1U <= local_7b0) {
      strcpy();
      strcat();
      std::ofstream::ofstream();
      std::ifstream::ifstream();
      local_7b4 = 0;
      local_7b0 = 0;
      cVar1 = std::ifstream::is_open(this_45);
      piVar14 = extraout_ECX_23;
      if (cVar1 == '\0') {
        poVar2 = std::operator<<((ostream *)&std::cerr,
                                 "Couldn\'t open file pre_scheil.out at round 2\n");
        std::ostream::operator<<(this_46,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
        exit();
      }
      while( true ) {
        std::istream::getline(piVar14,local_bbc,(int)local_78c);
        pvVar3 = std::ios::operator_cast_to_void_(this_47);
        if (pvVar3 == (void *)0x0) break;
        std::string::operator=((string *)this_48,local_37c);
        pcVar12 = (char *)std::string::c_str(this_49);
        poVar2 = std::operator<<(local_abc,pcVar12);
        std::ostream::operator<<(this_50,(_func_ostream_ptr_ostream_ptr *)poVar2);
        piVar14 = (istream *)this_51;
        if (local_38d != '\0') {
          std::string::c_str(this_51);
          iVar4 = strncmp();
          piVar14 = (istream *)extraout_ECX_24;
          if (iVar4 == 0) {
            poVar2 = std::operator<<(local_abc,"CpM = ");
            p_Var7 = (_func_ostream_ptr_ostream_ptr *)
                     std::ostream::operator<<
                               (poVar2,(double)CONCAT44((int)*(undefined8 *)
                                                              (local_7b4 * 8 + (int)local_7ac),
                                                        poVar2));
            std::ostream::operator<<(this_52,p_Var7);
            local_7b4 = local_7b4 + 1;
            piVar14 = (istream *)extraout_ECX_25;
          }
        }
        if (local_38d != '\0') {
          std::string::c_str((string *)piVar14);
          iVar4 = strncmp();
          piVar14 = extraout_ECX_26;
          if (iVar4 == 0) {
            poVar2 = std::operator<<(local_abc,"CpW = ");
            p_Var7 = (_func_ostream_ptr_ostream_ptr *)
                     std::ostream::operator<<
                               (poVar2,(double)CONCAT44((int)*(undefined8 *)
                                                              (local_7b0 * 8 + (int)local_7a8),
                                                        poVar2));
            std::ostream::operator<<(this_53,p_Var7);
            local_7b0 = local_7b0 + 1;
            piVar14 = extraout_ECX_27;
          }
        }
      }
      std::ifstream::close(this_48);
      std::ofstream::close(this_54);
      std::ifstream::~ifstream(this_55);
      std::ofstream::~ofstream(this_56);
      std::string::~string(this_57);
      std::vector<double,std::allocator<double>>::~vector(this_58);
      std::vector<double,std::allocator<double>>::~vector(this_59);
      std::vector<double,std::allocator<double>>::~vector(this_60);
      std::vector<int,std::allocator<int>>::~vector(this_61);
      std::ifstream::~ifstream(this_62);
      __Unwind_SjLj_Unregister();
      return;
    }
    local_7a0 = 0;
    local_7a4 = 0;
    piVar6 = (int *)std::vector<int,std::allocator<int>>::operator[](extraout_ECX_07);
    pvVar13 = extraout_ECX_08;
    if (*piVar6 < 2) {
      for (local_7b4 = 1; local_7b4 <= (int)local_7b0; local_7b4 = local_7b4 + 1) {
        piVar6 = (int *)std::vector<int,std::allocator<int>>::operator[]((uint)pvVar13);
        pvVar13 = extraout_ECX_09;
        if (*piVar6 < 2) {
          local_7a0 = local_7b4;
          break;
        }
      }
      if (local_7a0 != 0) {
        if (local_31d != '\0') {
          poVar2 = std::operator<<((ostream *)&std::cout,"h=");
          poVar2 = (ostream *)std::ostream::operator<<(this_32,(int)poVar2);
          poVar2 = std::operator<<(poVar2," upShift=");
          poVar2 = (ostream *)std::ostream::operator<<(this_33,(int)poVar2);
          poVar2 = std::operator<<(poVar2," downShift=");
          p_Var7 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_34,(int)poVar2);
          std::ostream::operator<<(this_35,p_Var7);
          pvVar13 = extraout_ECX_10;
        }
        pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pvVar13);
        pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_11);
        local_7bc = *pdVar8 - *pdVar9;
        pvVar13 = extraout_ECX_12;
        if (local_31d != '\0') {
          puVar10 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_12);
          puVar11 = (undefined8 *)
                    std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
          poVar2 = std::operator<<((ostream *)&std::cout,"T ");
          poVar2 = (ostream *)
                   std::ostream::operator<<(this_36,(double)CONCAT44((int)*puVar11,poVar2));
          poVar2 = std::operator<<(poVar2," ");
          p_Var7 = (_func_ostream_ptr_ostream_ptr *)
                   std::ostream::operator<<(this_37,(double)CONCAT44((int)*puVar10,poVar2));
          std::ostream::operator<<(this_38,p_Var7);
          pvVar13 = extraout_ECX_14;
        }
        if ((local_7bc != 0.0) || (NAN(local_7bc))) {
          pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[]((uint)pvVar13);
          pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_15)
          ;
          local_38c = *pdVar8 - *pdVar9;
          uVar5 = extraout_ECX_16;
          if (local_31d != '\0') {
            puVar10 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_16);
            puVar11 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_17);
            poVar2 = std::operator<<((ostream *)&std::cout,"HM ");
            poVar2 = (ostream *)
                     std::ostream::operator<<(this_39,(double)CONCAT44((int)*puVar11,poVar2));
            poVar2 = std::operator<<(poVar2," ");
            p_Var7 = (_func_ostream_ptr_ostream_ptr *)
                     std::ostream::operator<<(this_40,(double)CONCAT44((int)*puVar10,poVar2));
            std::ostream::operator<<(this_41,p_Var7);
            uVar5 = extraout_ECX_18;
          }
          local_38c = local_38c / local_7bc;
          *(double *)(local_7b0 * 8 + (int)local_7ac) = local_38c;
          pdVar8 = (double *)std::vector<double,std::allocator<double>>::operator[](uVar5);
          pdVar9 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_19)
          ;
          local_38c = *pdVar8 - *pdVar9;
          pvVar13 = extraout_ECX_20;
          if (local_31d != '\0') {
            puVar10 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_20);
            puVar11 = (undefined8 *)
                      std::vector<double,std::allocator<double>>::operator[](extraout_ECX_21);
            poVar2 = std::operator<<((ostream *)&std::cout,"HW ");
            poVar2 = (ostream *)
                     std::ostream::operator<<(this_42,(double)CONCAT44((int)*puVar11,poVar2));
            poVar2 = std::operator<<(poVar2," ");
            p_Var7 = (_func_ostream_ptr_ostream_ptr *)
                     std::ostream::operator<<(this_43,(double)CONCAT44((int)*puVar10,poVar2));
            std::ostream::operator<<(this_44,p_Var7);
            pvVar13 = extraout_ECX_22;
          }
          local_38c = local_38c / local_7bc;
          *(double *)(local_7b0 * 8 + (int)local_7a8) = local_38c;
        }
      }
    }
    local_7b0 = local_7b0 + 1;
  } while( true );
}

