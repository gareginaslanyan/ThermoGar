// rea decompile_all
// name: findFractionCurve
// address: 0x42490e
// body: available
// range: 0x42490e-0x424c40 inclusive
// range: 0x424cab-0x424e1e inclusive
// range: 0x424e97-0x424eb2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x424a2c to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* findFractionCurve(char*, char*, std::string, double*, double*) */

float10 __cdecl
findFractionCurve(undefined4 param_1,char *param_2,string *param_3,int param_4,int param_5)

{
  char cVar1;
  char cVar2;
  ostream *poVar3;
  void *pvVar4;
  int iVar5;
  char *pcVar6;
  _func_ostream_ptr_ostream_ptr *p_Var7;
  string *this;
  ifstream *this_00;
  istream *extraout_ECX;
  ostream *this_01;
  istream *this_02;
  ios *this_03;
  ifstream *this_04;
  istream *this_05;
  istream *this_06;
  string *extraout_ECX_00;
  string *this_07;
  string *this_08;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  istream *extraout_ECX_01;
  ostream *this_13;
  ifstream *extraout_ECX_02;
  ostream *this_14;
  ostream *this_15;
  ifstream *extraout_ECX_03;
  ifstream *this_16;
  string *this_17;
  float10 fVar8;
  undefined1 local_74c [24];
  undefined8 local_734;
  double local_72c;
  char local_721;
  int local_720;
  double local_71c [32];
  char local_61c [528];
  char local_40c;
  char local_40b;
  char local_409;
  char local_408;
  char local_407;
  
  __Unwind_SjLj_Register();
  std::string::string(this);
  strcpy();
  strcat();
  strcat();
  std::ifstream::ifstream();
  cVar2 = std::ifstream::is_open(this_00);
  if (cVar2 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    poVar3 = std::operator<<(poVar3,param_2);
    std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  local_720 = 0;
  local_721 = '\0';
  local_72c = 0.0;
  local_734 = 0;
  this_02 = extraout_ECX;
  while( true ) {
    std::istream::getline(this_02,(char *)local_71c,(int)&local_40c);
    pvVar4 = std::ios::operator_cast_to_void_(this_03);
    if (pvVar4 == (void *)0x0) break;
    std::string::operator=((string *)this_04,local_61c);
    iVar5 = strcmp();
    this_02 = this_05;
    if (iVar5 == 0) {
      local_720 = local_720 + 1;
      std::istream::getline(this_05,(char *)local_71c,(int)&local_40c,-0x18);
      std::istream::operator>>(this_06,local_71c);
      this_02 = (istream *)extraout_ECX_00;
    }
    cVar2 = local_409;
    if ((((local_40c == 'M') && (local_40b == 'P')) &&
        (pcVar6 = (char *)std::string::operator[]((string *)this_02,(uint)param_3),
        cVar1 = local_408, this_02 = (istream *)this_07, cVar2 == *pcVar6)) &&
       ((pcVar6 = (char *)std::string::operator[](this_07,(uint)param_3), cVar2 = local_407,
        this_02 = (istream *)this_08, cVar1 == *pcVar6 &&
        (pcVar6 = (char *)std::string::operator[](this_08,(uint)param_3),
        this_02 = (istream *)this_09, cVar2 == *pcVar6)))) {
      std::string::find(this_09,local_61c,0x4c0e4d);
      std::string::substr(this_10,(uint)local_74c,(uint)local_61c);
      std::string::c_str(this_11);
      fVar8 = (float10)atof();
      local_72c = (double)fVar8;
      std::string::~string(this_12);
      *(double *)(local_720 * 8 + param_4 + -8) = local_72c;
      this_02 = extraout_ECX_01;
      if ((0.0 < local_72c) && (local_721 == '\0')) {
        local_721 = '\x01';
        local_734 = *(undefined8 *)(local_720 * 8 + param_5 + -8);
      }
    }
  }
  std::ifstream::close(this_04);
  if (local_721 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cout,"Phase ");
    poVar3 = std::operator<<(poVar3,param_3);
    poVar3 = std::operator<<(poVar3," NOT found.");
    std::ostream::operator<<(this_13,(_func_ostream_ptr_ostream_ptr *)poVar3);
    this_16 = extraout_ECX_02;
  }
  else {
    poVar3 = std::operator<<((ostream *)&std::cout,"Phase ");
    poVar3 = std::operator<<(poVar3,param_3);
    poVar3 = std::operator<<(poVar3," appears at ");
    p_Var7 = (_func_ostream_ptr_ostream_ptr *)
             std::ostream::operator<<(this_14,(double)CONCAT44((int)local_734,poVar3));
    std::ostream::operator<<(this_15,p_Var7);
    this_16 = extraout_ECX_03;
  }
  std::ifstream::~ifstream(this_16);
  std::string::~string(this_17);
  __Unwind_SjLj_Unregister();
  return (float10)0.0;
}

