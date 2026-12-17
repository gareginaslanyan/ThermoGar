// rea decompile_all
// name: excludePhases
// address: 0x46df72
// body: available
// range: 0x46df72-0x46dfde inclusive
// range: 0x46e01a-0x46e05d inclusive
// range: 0x46e086-0x46e1c0 inclusive
// range: 0x46e1f6-0x46e268 inclusive
// range: 0x46e29e-0x46e428 inclusive
// range: 0x46e45e-0x46e53c inclusive
// range: 0x46e572-0x46e5ee inclusive
// range: 0x46e624-0x46e680 inclusive
// range: 0x46e6b3-0x46e6cc inclusive
// range: 0x46e702-0x46e7e5 inclusive
// range: 0x46e955-0x46ea49 inclusive
// range: 0x46ea79-0x46ea8f inclusive
// range: 0x46eac2-0x46eadb inclusive
// range: 0x46eb0b-0x46eb21 inclusive
// range: 0x46eb67-0x46eb91 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46e118 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* excludePhases(std::string, int, std::string*) */

void __cdecl excludePhases(undefined4 param_1,int param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  void *pvVar4;
  int iVar5;
  int *piVar6;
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
  vector<std::string,std::allocator<std::string>> *extraout_ECX_01;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_02;
  ostream *this_22;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_03;
  string *extraout_ECX_04;
  string *psVar7;
  string *this_23;
  string *this_24;
  string *this_25;
  string *this_26;
  string *this_27;
  istream *extraout_ECX_05;
  vector<std::string,std::allocator<std::string>> *this_28;
  string *extraout_ECX_06;
  string *extraout_ECX_07;
  string *this_29;
  string *extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *extraout_ECX_11;
  ifstream *this_30;
  string *this_31;
  vector<std::string,std::allocator<std::string>> *this_32;
  string *psVar8;
  string *local_438;
  int local_428;
  int local_398;
  int local_390;
  string local_38c [16];
  string local_37c [16];
  string local_36c [16];
  undefined1 local_35c [512];
  char local_15c [256];
  string local_5c [30];
  char local_3e;
  char local_3d;
  string local_3c [16];
  allocator local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector(this,local_2c);
  std::allocator<std::string>::~allocator(this_00);
  local_3d = '\0';
  local_3e = '\0';
  std::allocator<char>::allocator();
  std::string::string(this_01,(char *)local_3c,(allocator *)"inits/jmp.ini");
  std::allocator<char>::~allocator(this_02);
  std::string::c_str(this_03);
  std::ifstream::ifstream();
  cVar1 = std::ifstream::is_open(this_04);
  if (cVar1 == '\0') {
    poVar3 = std::operator<<((ostream *)&std::cerr,"Couldn\'t open file ");
    poVar3 = std::operator<<(poVar3,local_3c);
    std::ostream::operator<<(this_06,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::string::string(this_05);
  this_07 = extraout_ECX;
  do {
    std::istream::getline(this_07,local_15c,(int)local_35c);
    pvVar4 = std::ios::operator_cast_to_void_(this_08);
    psVar7 = this_09;
    if (pvVar4 == (void *)0x0) {
LAB_0046e71f:
      std::ifstream::close((ifstream *)psVar7);
      iVar5 = std::vector<std::string,std::allocator<std::string>>::size(this_28);
      piVar6 = operator_new__(iVar5 * 4 + 4);
      psVar8 = (string *)(piVar6 + 1);
      *piVar6 = iVar5;
      psVar7 = extraout_ECX_06;
      local_428 = iVar5;
      while (local_428 = local_428 + -1, local_428 != -1) {
        std::string::string(psVar7);
        psVar7 = extraout_ECX_07;
      }
      for (local_398 = 0; local_398 < iVar5; local_398 = local_398 + 1) {
        std::vector<std::string,std::allocator<std::string>>::operator[]((uint)psVar7);
        std::string::operator=(this_29,psVar8 + local_398 * 4);
        psVar7 = extraout_ECX_08;
      }
      setPhases_S(psVar7,psVar8,iVar5);
      psVar7 = extraout_ECX_09;
      if (psVar8 != (string *)0x0) {
        local_438 = psVar8 + *piVar6 * 4;
        while (psVar8 != local_438) {
          local_438 = local_438 + -4;
          std::string::~string(psVar7);
          psVar7 = extraout_ECX_10;
        }
        operator_delete__(piVar6);
        psVar7 = extraout_ECX_11;
      }
      std::string::~string(psVar7);
      std::ifstream::~ifstream(this_30);
      std::string::~string(this_31);
      std::vector<std::string,std::allocator<std::string>>::~vector(this_32);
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
    iVar5 = strcmp();
    if (iVar5 == 0) {
      std::string::~string(this_15);
      psVar7 = (string *)extraout_ECX_00;
      goto LAB_0046e71f;
    }
    local_3e = '\0';
    if (local_3d != '\0') {
      std::string::c_str(this_15);
      iVar5 = strncmp();
      if (iVar5 == 0) {
        std::string::length(this_16);
        std::string::find(this_17,(char *)local_5c,0x4c43a5);
        std::string::find(this_18,(char *)local_5c,0x4c43a5);
        std::string::substr(this_19,(uint)local_37c,(uint)local_5c);
        trim(local_38c);
        std::string::operator=(this_20,local_37c);
        std::string::~string(this_21);
        psVar7 = (string *)extraout_ECX_01;
        for (local_390 = 0; local_390 < param_2; local_390 = local_390 + 1) {
          bVar2 = std::operator==(local_37c,(string *)(local_390 * 4 + param_3));
          if (bVar2) {
            local_3e = '\x01';
            poVar3 = std::operator<<((ostream *)&std::cout,"Removing phase: ");
            poVar3 = std::operator<<(poVar3,local_37c);
            std::ostream::operator<<(this_22,(_func_ostream_ptr_ostream_ptr *)poVar3);
            psVar7 = (string *)extraout_ECX_03;
            break;
          }
          if (param_2 + -1 == local_390) {
            local_3e = '\0';
          }
          psVar7 = (string *)extraout_ECX_02;
        }
        if (local_3e == '\0') {
          std::vector<std::string,std::allocator<std::string>>::push_back
                    ((vector<std::string,std::allocator<std::string>> *)psVar7,(string *)local_2c);
          psVar7 = extraout_ECX_04;
        }
        std::string::~string(psVar7);
      }
    }
    std::operator+((char *)local_37c,(string *)"[Phases ");
    std::operator+(local_38c,(char *)local_37c);
    std::string::~string(this_23);
    std::string::c_str(this_24);
    std::string::c_str(this_25);
    iVar5 = strcmp();
    if (iVar5 == 0) {
      local_3d = '\x01';
    }
    std::string::~string(this_26);
    std::string::~string(this_27);
    this_07 = extraout_ECX_05;
  } while( true );
}

