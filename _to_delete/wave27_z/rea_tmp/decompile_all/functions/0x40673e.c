// rea decompile_all
// name: readConfigFile
// address: 0x40673e
// body: available
// range: 0x40673e-0x40685d inclusive
// range: 0x406889-0x4068d0 inclusive
// range: 0x4068fc-0x40699d inclusive
// range: 0x4069d3-0x406ab0 inclusive
// range: 0x406ae3-0x406afc inclusive
// range: 0x406b32-0x406bf3 inclusive
// range: 0x406cc3-0x406cdc inclusive
// range: 0x406d0f-0x406d6f inclusive
// range: 0x406da2-0x406dbb inclusive
// range: 0x406dee-0x406e07 inclusive
// range: 0x406e3a-0x406e53 inclusive
// range: 0x406e9c-0x406ec9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x406807 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* readConfigFile(std::string) */

void __cdecl readConfigFile(string *param_1)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  char *pcVar4;
  string *psVar5;
  string *this;
  ifstream *this_00;
  string *this_01;
  ostream *this_02;
  string *this_03;
  allocator<char> *this_04;
  string *this_05;
  allocator<char> *this_06;
  ios *extraout_ECX;
  ios *this_07;
  ifstream *this_08;
  ios *extraout_ECX_00;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  string *this_14;
  string *this_15;
  string *this_16;
  string *this_17;
  string *this_18;
  string *this_19;
  string *this_20;
  string *this_21;
  map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
  *this_22;
  string *this_23;
  ios *extraout_ECX_01;
  string *this_24;
  string *this_25;
  string *this_26;
  ifstream *this_27;
  string local_16c [16];
  string local_15c [16];
  string local_14c [16];
  string local_13c [16];
  string local_12c [16];
  istream local_11c [268];
  
  __Unwind_SjLj_Register();
  std::string::c_str(this);
  std::ifstream::ifstream();
  cVar1 = std::ifstream::is_open(this_00);
  if (cVar1 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cerr,"Could not open: ");
    poVar3 = std::operator<<(poVar3,param_1);
    std::ostream::operator<<(this_02,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::string::string(this_01);
  std::allocator<char>::allocator();
  std::string::string(this_03,(char *)local_13c,(allocator *)&DAT_004be3a1);
  std::allocator<char>::~allocator(this_04);
  std::allocator<char>::allocator();
  std::string::string(this_05,(char *)local_14c,(allocator *)&DAT_004be3a1);
  std::allocator<char>::~allocator(this_06);
  this_07 = extraout_ECX;
  while( true ) {
    cVar1 = std::ios::fail(this_07);
    if (cVar1 != '\0') break;
    std::getline<char,std::char_traits<char>,std::allocator<char>>(local_11c,local_12c);
    bVar2 = std::operator!=(local_12c,"");
    this_07 = extraout_ECX_00;
    if (bVar2) {
      trim(local_15c);
      std::string::operator=(this_09,local_12c);
      std::string::~string(this_10);
      pcVar4 = (char *)std::string::operator[](this_11,(uint)local_12c);
      this_07 = (ios *)this_12;
      if (*pcVar4 == '[') {
        std::string::find(this_12,(char)local_12c,0x5d);
        std::string::substr(this_13,(uint)local_16c,(uint)local_12c);
        trim(local_15c);
        std::string::operator=(this_14,local_13c);
        std::string::~string(this_15);
        std::string::~string(this_16);
        std::string::find(this_17,(char)local_12c,0x3d);
        std::string::substr(this_18,(uint)local_15c,(uint)local_12c);
        trim(local_16c);
        std::string::operator=(this_19,local_14c);
        std::string::~string(this_20);
        std::string::~string(this_21);
        psVar5 = (string *)
                 std::
                 map<std::string,std::string,std::less<std::string>,std::allocator<std::pair<std::string_const,std::string>>>
                 ::operator[](this_22,(string *)&_configMap);
        std::string::operator=(this_23,psVar5);
        this_07 = extraout_ECX_01;
      }
    }
  }
  std::ifstream::close(this_08);
  std::string::~string(this_24);
  std::string::~string(this_25);
  std::string::~string(this_26);
  std::ifstream::~ifstream(this_27);
  __Unwind_SjLj_Unregister();
  return;
}

