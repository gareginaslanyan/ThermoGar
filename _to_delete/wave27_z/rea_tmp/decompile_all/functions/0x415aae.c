// rea decompile_all
// name: findPhaseBoundary
// address: 0x415aae
// body: available
// range: 0x415aae-0x415c45 inclusive
// range: 0x415c71-0x415e60 inclusive
// range: 0x415e96-0x415f47 inclusive
// range: 0x415fe3-0x41605c inclusive
// range: 0x416092-0x4161d8 inclusive
// range: 0x416281-0x41629c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x415bcc to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* findPhaseBoundary(char*, char*, std::string) */

float10 __cdecl findPhaseBoundary(undefined4 param_1,char *param_2,string *param_3)

{
  double dVar1;
  char cVar2;
  bool bVar3;
  ostream *poVar4;
  void *pvVar5;
  int iVar6;
  double *pdVar7;
  _func_ostream_ptr_ostream_ptr *p_Var8;
  string *this;
  ifstream *this_00;
  ostream *this_01;
  allocator<double> *this_02;
  istream *extraout_ECX;
  istream *this_03;
  ios *this_04;
  string *this_05;
  istream *this_06;
  uint extraout_ECX_00;
  istream *this_07;
  string *extraout_ECX_01;
  string *this_08;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  string *this_14;
  string *this_15;
  string *this_16;
  string *extraout_ECX_02;
  string *this_17;
  ifstream *extraout_ECX_03;
  istream *extraout_ECX_04;
  string *psVar9;
  ostream *this_18;
  vector<double,std::allocator<double>> *extraout_ECX_05;
  ostream *this_19;
  ostream *this_20;
  vector<double,std::allocator<double>> *extraout_ECX_06;
  vector<double,std::allocator<double>> *this_21;
  ifstream *this_22;
  string *this_23;
  float10 fVar10;
  string local_77c [24];
  undefined8 local_764;
  string local_75c [16];
  undefined1 local_74c [24];
  double local_734;
  double local_72c;
  char local_721;
  int local_720;
  double local_71c [32];
  char local_61c [528];
  char local_40c;
  char local_40b;
  
  __Unwind_SjLj_Register();
  std::string::string(this);
  strcpy();
  strcat();
  strcat();
  std::ifstream::ifstream();
  cVar2 = std::ifstream::is_open(this_00);
  if (cVar2 == '\0') {
    poVar4 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    poVar4 = std::operator<<(poVar4,param_2);
    std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar4);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  local_720 = 0;
  local_721 = '\0';
  local_72c = -1.0;
  local_734 = -1.0;
  std::allocator<double>::allocator();
  local_764 = 0;
  std::vector<double,std::allocator<double>>::vector
            ((uint)local_74c,(double *)0x7d0,(allocator *)&local_764);
  std::allocator<double>::~allocator(this_02);
  this_03 = extraout_ECX;
  do {
    do {
      std::istream::getline(this_03,(char *)local_71c,(int)&local_40c);
      pvVar5 = std::ios::operator_cast_to_void_(this_04);
      psVar9 = this_05;
      if (pvVar5 == (void *)0x0) {
LAB_004160af:
        std::ifstream::close((ifstream *)psVar9);
        if (local_721 == '\0') {
          poVar4 = std::operator<<((ostream *)&std::cout,"Phase ");
          poVar4 = std::operator<<(poVar4,param_3);
          poVar4 = std::operator<<(poVar4," NOT found.");
          std::ostream::operator<<(this_18,(_func_ostream_ptr_ostream_ptr *)poVar4);
          this_21 = extraout_ECX_05;
        }
        else {
          poVar4 = std::operator<<((ostream *)&std::cout,"Phase ");
          poVar4 = std::operator<<(poVar4,param_3);
          poVar4 = std::operator<<(poVar4," appears at ");
          p_Var8 = (_func_ostream_ptr_ostream_ptr *)
                   std::ostream::operator<<(this_19,(double)CONCAT44(SUB84(local_734,0),poVar4));
          std::ostream::operator<<(this_20,p_Var8);
          this_21 = extraout_ECX_06;
        }
        dVar1 = local_734;
        std::vector<double,std::allocator<double>>::~vector(this_21);
        std::ifstream::~ifstream(this_22);
        std::string::~string(this_23);
        __Unwind_SjLj_Unregister();
        return (float10)dVar1;
      }
      std::string::operator=(this_05,local_61c);
      iVar6 = strcmp();
      this_03 = this_06;
      if (iVar6 == 0) {
        local_720 = local_720 + 1;
        std::istream::getline(this_06,(char *)local_71c,(int)&local_40c,-0x18);
        std::vector<double,std::allocator<double>>::operator[](extraout_ECX_00);
        std::istream::operator>>(this_07,local_71c);
        this_03 = (istream *)extraout_ECX_01;
      }
    } while ((local_40c != 'M') || (local_40b != 'P'));
    std::string::find((string *)this_03,(char)local_61c,0x5d);
    std::string::find(this_08,(char)local_61c,0x5b);
    std::string::find(this_09,(char)local_61c,0x5b);
    std::string::substr(this_10,(uint)local_75c,(uint)local_61c);
    trim(local_77c);
    std::string::operator=(this_11,local_75c);
    std::string::~string(this_12);
    bVar3 = std::operator==(local_75c,param_3);
    psVar9 = this_13;
    if (bVar3) {
      std::string::find(this_13,local_61c,0x4c0c7d);
      std::string::substr(this_14,(uint)local_77c,(uint)local_61c);
      std::string::c_str(this_15);
      fVar10 = (float10)atof();
      local_72c = (double)fVar10;
      std::string::~string(this_16);
      psVar9 = extraout_ECX_02;
      if (0.0 <= local_72c) {
        local_721 = '\x01';
        pdVar7 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_02);
        local_734 = *pdVar7;
        std::string::~string(this_17);
        psVar9 = (string *)extraout_ECX_03;
        goto LAB_004160af;
      }
    }
    std::string::~string(psVar9);
    this_03 = extraout_ECX_04;
  } while( true );
}

