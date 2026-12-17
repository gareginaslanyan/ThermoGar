// rea decompile_all
// name: findFunctionCurve
// address: 0x4154be
// body: available
// range: 0x4154be-0x4157a7 inclusive
// range: 0x415812-0x415897 inclusive
// range: 0x415910-0x41592b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4155dc to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* findFunctionCurve(char*, char*, std::string, double*, double*) */

float10 __cdecl findFunctionCurve(undefined4 param_1,char *param_2,uint param_3,int param_4)

{
  char cVar1;
  char cVar2;
  ostream *poVar3;
  void *pvVar4;
  int iVar5;
  char *pcVar6;
  string *this;
  ifstream *this_00;
  istream *extraout_ECX;
  ostream *this_01;
  istream *piVar7;
  ios *this_02;
  ifstream *this_03;
  istream *this_04;
  istream *this_05;
  string *extraout_ECX_00;
  string *this_06;
  string *this_07;
  string *this_08;
  string *this_09;
  string *this_10;
  istream *extraout_ECX_01;
  ifstream *this_11;
  string *this_12;
  float10 fVar8;
  undefined1 local_74c [24];
  undefined8 local_734;
  double local_72c;
  undefined1 local_721;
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
    poVar3 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    poVar3 = std::operator<<(poVar3,param_2);
    std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  local_720 = 0;
  local_721 = 0;
  local_72c = 0.0;
  local_734 = 0;
  piVar7 = extraout_ECX;
  while( true ) {
    std::istream::getline(piVar7,(char *)local_71c,(int)&local_40c);
    pvVar4 = std::ios::operator_cast_to_void_(this_02);
    if (pvVar4 == (void *)0x0) break;
    std::string::operator=((string *)this_03,local_61c);
    iVar5 = strcmp();
    piVar7 = this_04;
    if (iVar5 == 0) {
      local_720 = local_720 + 1;
      std::istream::getline(this_04,(char *)local_71c,(int)&local_40c,-0x18);
      std::istream::operator>>(this_05,local_71c);
      piVar7 = (istream *)extraout_ECX_00;
    }
    cVar2 = local_40c;
    pcVar6 = (char *)std::string::operator[]((string *)piVar7,param_3);
    cVar1 = local_40b;
    piVar7 = (istream *)this_06;
    if (cVar2 == *pcVar6) {
      pcVar6 = (char *)std::string::operator[](this_06,param_3);
      piVar7 = (istream *)this_07;
      if (cVar1 == *pcVar6) {
        std::string::find(this_07,local_61c,0x4c0c5d);
        std::string::substr(this_08,(uint)local_74c,(uint)local_61c);
        std::string::c_str(this_09);
        fVar8 = (float10)atof();
        local_72c = (double)fVar8;
        std::string::~string(this_10);
        *(double *)(local_720 * 8 + param_4 + -8) = local_72c;
        piVar7 = extraout_ECX_01;
      }
    }
  }
  std::ifstream::close(this_03);
  std::ifstream::~ifstream(this_11);
  std::string::~string(this_12);
  __Unwind_SjLj_Unregister();
  return (float10)0.0;
}

