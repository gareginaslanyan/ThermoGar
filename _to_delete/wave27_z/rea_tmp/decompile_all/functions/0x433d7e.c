// rea decompile_all
// name: processFile
// address: 0x433d7e
// body: available
// range: 0x433d7e-0x4341c9 inclusive
// range: 0x4341ff-0x434409 inclusive
// range: 0x43447e-0x4344ec inclusive
// range: 0x43451f-0x434538 inclusive
// range: 0x434581-0x4345b1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x433eaf to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x434172 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Ghidra Listing reports a terminal call at 0x4343ae to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* processFile(std::string, std::string, int) */

void __cdecl processFile(string *param_1,string *param_2,int param_3)

{
  char cVar1;
  ostream *poVar2;
  _func_ostream_ptr_ostream_ptr *p_Var3;
  string *this;
  ios *this_00;
  istream *this_01;
  ifstream *this_02;
  istream *this_03;
  Rijndael *extraout_ECX;
  ostream *this_04;
  ostream *this_05;
  Rijndael *extraout_ECX_00;
  ostream *this_06;
  ostream *this_07;
  Rijndael *extraout_ECX_01;
  Rijndael *extraout_ECX_02;
  ostream *this_08;
  ostream *this_09;
  ostream *this_10;
  Rijndael *this_11;
  ostream *this_12;
  ostream *this_13;
  string *this_14;
  ios *this_15;
  ostream *this_16;
  ofstream *this_17;
  ofstream *extraout_ECX_03;
  ofstream *extraout_ECX_04;
  Rijndael *extraout_ECX_05;
  ostream *this_18;
  Rijndael *extraout_ECX_06;
  Rijndael *this_19;
  ostream *this_20;
  string *this_21;
  ios *this_22;
  ostream *this_23;
  ofstream *this_24;
  ofstream *extraout_ECX_07;
  ofstream *extraout_ECX_08;
  ofstream *poVar4;
  Rijndael *extraout_ECX_09;
  ostream *this_25;
  ostream *this_26;
  Rijndael *extraout_ECX_10;
  Rijndael *pRVar5;
  Rijndael *extraout_ECX_11;
  ifstream *this_27;
  char local_35c [264];
  void *local_254;
  int local_250;
  uchar local_24c [280];
  void *local_134;
  uchar *local_130;
  char local_12c [264];
  void *local_24;
  undefined *local_20;
  
  __Unwind_SjLj_Register();
  poVar2 = std::operator<<((ostream *)&std::cout,"Processing: ");
  poVar2 = std::operator<<(poVar2,param_2);
  std::operator<<(poVar2," \n");
  local_20 = &DAT_005b8d80;
  local_24 = operator_new__(6000000);
  std::operator|();
  std::string::c_str(this);
  std::ifstream::ifstream();
  cVar1 = std::ios::operator!(this_00);
  if (cVar1 != '\0') {
    poVar2 = std::operator<<((ostream *)&std::cerr,"Could not open ");
    poVar2 = std::operator<<(poVar2,param_1);
    std::operator<<(poVar2," \n");
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::istream::read(this_01,local_12c,(int)local_24);
  std::ifstream::close(this_02);
  local_130 = (uchar *)std::istream::gcount(this_03);
  pRVar5 = extraout_ECX;
  if (param_3 == 0) {
    poVar2 = std::operator<<((ostream *)&std::cout,"input raw file length=");
    p_Var3 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_04,(int)poVar2);
    std::ostream::operator<<(this_05,p_Var3);
    pRVar5 = extraout_ECX_00;
  }
  if (param_3 == 1) {
    poVar2 = std::operator<<((ostream *)&std::cout,"input coded file length=");
    p_Var3 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_06,(int)poVar2);
    std::ostream::operator<<(this_07,p_Var3);
    pRVar5 = extraout_ECX_01;
  }
  local_134 = local_24;
  Rijndael::Rijndael(pRVar5);
  pRVar5 = extraout_ECX_02;
  if (param_3 == 0) {
    poVar2 = std::operator<<((ostream *)&std::cout,"in_length=");
    p_Var3 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_08,(int)poVar2);
    std::ostream::operator<<(this_09,p_Var3);
    poVar2 = std::operator<<((ostream *)&std::cout,"still here");
    std::ostream::operator<<(this_10,(_func_ostream_ptr_ostream_ptr *)poVar2);
    local_254 = operator_new__((uint)(local_130 + 0x10));
    Rijndael::init();
    local_250 = Rijndael::padEncrypt(this_11,local_24c,(int)local_134,local_130);
    if (local_250 < 0) {
      poVar2 = std::operator<<((ostream *)&std::cout,"PROBLEM ENCRYPTING!");
      std::ostream::operator<<(this_18,(_func_ostream_ptr_ostream_ptr *)poVar2);
      pRVar5 = extraout_ECX_06;
    }
    else {
      poVar2 = std::operator<<((ostream *)&std::cout,"ok! encrypted! len=");
      p_Var3 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_12,(int)poVar2);
      std::ostream::operator<<(this_13,p_Var3);
      std::operator|();
      std::string::c_str(this_14);
      std::ofstream::ofstream();
      cVar1 = std::ios::operator!(this_15);
      if (cVar1 != '\0') {
        poVar2 = std::operator<<((ostream *)&std::cerr,"Could not open ");
        poVar2 = std::operator<<(poVar2,param_2);
        std::operator<<(poVar2," \n");
                    /* WARNING: Subroutine does not return */
        exit();
      }
      std::ostream::write(this_16,local_35c,(int)local_254);
      std::ofstream::close(this_17);
      poVar4 = extraout_ECX_03;
      if (local_254 != (void *)0x0) {
        operator_delete__(local_254);
        poVar4 = extraout_ECX_04;
      }
      std::ofstream::~ofstream(poVar4);
      pRVar5 = extraout_ECX_05;
    }
  }
  if (param_3 == 1) {
    local_254 = operator_new__((uint)local_130);
    Rijndael::init();
    local_250 = Rijndael::padDecrypt(this_19,local_24c,(int)local_134,local_130);
    if (local_250 < 0) {
      poVar2 = std::operator<<((ostream *)&std::cout,"PROBLEM DECRYPTING! ");
      p_Var3 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_25,(int)poVar2);
      std::ostream::operator<<(this_26,p_Var3);
      pRVar5 = extraout_ECX_10;
    }
    else {
      poVar2 = std::operator<<((ostream *)&std::cout,"ok!");
      std::ostream::operator<<(this_20,(_func_ostream_ptr_ostream_ptr *)poVar2);
      std::flush<char,std::char_traits<char>>((ostream *)&std::cout);
      std::operator|();
      std::string::c_str(this_21);
      std::ofstream::ofstream();
      cVar1 = std::ios::operator!(this_22);
      if (cVar1 != '\0') {
        poVar2 = std::operator<<((ostream *)&std::cerr,"Could not open ");
        poVar2 = std::operator<<(poVar2,param_2);
        std::operator<<(poVar2," \n");
                    /* WARNING: Subroutine does not return */
        exit();
      }
      std::ostream::write(this_23,local_35c,(int)local_254);
      std::ofstream::close(this_24);
      poVar4 = extraout_ECX_07;
      if (local_254 != (void *)0x0) {
        operator_delete__(local_254);
        poVar4 = extraout_ECX_08;
      }
      std::ofstream::~ofstream(poVar4);
      pRVar5 = extraout_ECX_09;
    }
  }
  if (local_24 != (void *)0x0) {
    operator_delete__(local_24);
    pRVar5 = extraout_ECX_11;
  }
  Rijndael::~Rijndael(pRVar5);
  std::ifstream::~ifstream(this_27);
  __Unwind_SjLj_Unregister();
  return;
}

