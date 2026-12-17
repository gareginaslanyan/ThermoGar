// rea decompile_all
// name: setDefaultPhases
// address: 0x46cee2
// body: available
// range: 0x46cee2-0x46cf4e inclusive
// range: 0x46cf8a-0x46cfc9 inclusive
// range: 0x46cff2-0x46d12c inclusive
// range: 0x46d162-0x46d1d4 inclusive
// range: 0x46d20a-0x46d390 inclusive
// range: 0x46d3c3-0x46d3f1 inclusive
// range: 0x46d427-0x46d4a3 inclusive
// range: 0x46d4d9-0x46d535 inclusive
// range: 0x46d568-0x46d581 inclusive
// range: 0x46d5b7-0x46d69a inclusive
// range: 0x46d80a-0x46d8fe inclusive
// range: 0x46d92e-0x46d944 inclusive
// range: 0x46d977-0x46d990 inclusive
// range: 0x46d9c0-0x46d9d6 inclusive
// range: 0x46da1c-0x46da46 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46d084 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* setDefaultPhases(std::string) */

void __cdecl setDefaultPhases(void)

{
  char cVar1;
  ostream *poVar2;
  void *pvVar3;
  int iVar4;
  int *piVar5;
  vector<std::string,std::allocator<std::string>> *this;
  allocator<std::string> *this_00;
  string *this_01;
  allocator<char> *this_02;
  string *this_03;
  ifstream *this_04;
  string *this_05;
  ostream *this_06;
  istream *extraout_ECX;
  istream *this_07;
  ios *this_08;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *this_13;
  string *this_14;
  string *this_15;
  ifstream *extraout_ECX_00;
  string *this_16;
  string *this_17;
  string *this_18;
  string *this_19;
  string *this_20;
  string *this_21;
  vector<std::string,std::allocator<std::string>> *this_22;
  string *this_23;
  string *this_24;
  string *this_25;
  string *this_26;
  string *this_27;
  string *this_28;
  istream *extraout_ECX_01;
  vector<std::string,std::allocator<std::string>> *this_29;
  string *extraout_ECX_02;
  string *extraout_ECX_03;
  string *this_30;
  string *extraout_ECX_04;
  string *extraout_ECX_05;
  string *psVar6;
  string *extraout_ECX_06;
  string *extraout_ECX_07;
  ifstream *this_31;
  string *this_32;
  vector<std::string,std::allocator<std::string>> *this_33;
  string *psVar7;
  string *local_438;
  int local_428;
  int local_398;
  string local_38c [16];
  string local_37c [16];
  string local_36c [16];
  undefined1 local_35c [512];
  char local_15c [256];
  string local_5c [31];
  char local_3d;
  string local_3c [16];
  allocator local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector(this,local_2c);
  std::allocator<std::string>::~allocator(this_00);
  local_3d = '\0';
  std::allocator<char>::allocator();
  std::string::string(this_01,(char *)local_3c,(allocator *)"inits/jmp.ini");
  std::allocator<char>::~allocator(this_02);
  std::string::c_str(this_03);
  std::ifstream::ifstream();
  cVar1 = std::ifstream::is_open(this_04);
  if (cVar1 == '\0') {
    poVar2 = std::operator<<((ostream *)&std::cerr,"Couldn\'t open file ");
    poVar2 = std::operator<<(poVar2,local_3c);
    std::ostream::operator<<(this_06,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::string::string(this_05);
  this_07 = extraout_ECX;
  do {
    std::istream::getline(this_07,local_15c,(int)local_35c);
    pvVar3 = std::ios::operator_cast_to_void_(this_08);
    psVar6 = this_09;
    if (pvVar3 == (void *)0x0) {
LAB_0046d5d4:
      std::ifstream::close((ifstream *)psVar6);
      iVar4 = std::vector<std::string,std::allocator<std::string>>::size(this_29);
      piVar5 = operator_new__(iVar4 * 4 + 4);
      psVar7 = (string *)(piVar5 + 1);
      *piVar5 = iVar4;
      psVar6 = extraout_ECX_02;
      local_428 = iVar4;
      while (local_428 = local_428 + -1, local_428 != -1) {
        std::string::string(psVar6);
        psVar6 = extraout_ECX_03;
      }
      for (local_398 = 0; local_398 < iVar4; local_398 = local_398 + 1) {
        std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar6);
        std::string::operator=(this_30,psVar7 + local_398 * 4);
        psVar6 = extraout_ECX_04;
      }
      setPhases_S(psVar6,psVar7,iVar4);
      psVar6 = extraout_ECX_05;
      if (psVar7 != (string *)0x0) {
        local_438 = psVar7 + *piVar5 * 4;
        while (psVar7 != local_438) {
          local_438 = local_438 + -4;
          std::string::~string(psVar6);
          psVar6 = extraout_ECX_06;
        }
        operator_delete__(piVar5);
        psVar6 = extraout_ECX_07;
      }
      std::string::~string(psVar6);
      std::ifstream::~ifstream(this_31);
      std::string::~string(this_32);
      std::vector<std::string,std::allocator<std::string>>::~vector(this_33);
      __Unwind_SjLj_Unregister();
      return;
    }
    std::string::operator=(this_09,(char *)local_5c);
    trim(local_36c);
    std::string::operator=(this_10,local_5c);
    std::string::~string(this_11);
    std::operator+((char *)local_37c,(string *)"[Phases ");
    std::operator+(local_36c,(char *)local_37c);
    std::string::~string(this_12);
    std::string::c_str(this_13);
    std::string::c_str(this_14);
    iVar4 = strcmp();
    if (iVar4 == 0) {
      std::string::~string(this_15);
      psVar6 = (string *)extraout_ECX_00;
      goto LAB_0046d5d4;
    }
    if (local_3d != '\0') {
      std::string::c_str(this_15);
      iVar4 = strncmp();
      if (iVar4 == 0) {
        std::string::length(this_16);
        std::string::find(this_17,(char *)local_5c,0x4c43a5);
        std::string::find(this_18,(char *)local_5c,0x4c43a5);
        std::string::substr(this_19,(uint)local_37c,(uint)local_5c);
        trim(local_38c);
        std::string::operator=(this_20,local_37c);
        std::string::~string(this_21);
        std::vector<std::string,std::allocator<std::string>>::push_back(this_22,(string *)local_2c);
        std::string::~string(this_23);
      }
    }
    std::operator+((char *)local_37c,(string *)"[Phases ");
    std::operator+(local_38c,(char *)local_37c);
    std::string::~string(this_24);
    std::string::c_str(this_25);
    std::string::c_str(this_26);
    iVar4 = strcmp();
    if (iVar4 == 0) {
      local_3d = '\x01';
    }
    std::string::~string(this_27);
    std::string::~string(this_28);
    this_07 = extraout_ECX_01;
  } while( true );
}

