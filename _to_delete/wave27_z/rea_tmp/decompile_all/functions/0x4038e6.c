// rea decompile_all
// name: createColdfireIn
// address: 0x4038e6
// body: available
// range: 0x4038e6-0x403952 inclusive
// range: 0x40398e-0x403b01 inclusive
// range: 0x403b2d-0x403b74 inclusive
// range: 0x403ba0-0x403c4d inclusive
// range: 0x403c83-0x403d36 inclusive
// range: 0x403d6c-0x403e1b inclusive
// range: 0x403e4e-0x403e67 inclusive
// range: 0x403e9a-0x404140 inclusive
// range: 0x404173-0x4042a1 inclusive
// range: 0x40437a-0x404393 inclusive
// range: 0x4043c6-0x4043df inclusive
// range: 0x404412-0x40442b inclusive
// range: 0x404471-0x40449b inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x403a20 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* createColdfireIn(std::string, std::string, std::string) */

void __cdecl createColdfireIn(undefined4 param_1,undefined4 param_2,string *param_3)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  void *pvVar4;
  int iVar5;
  _func_ostream_ptr_ostream_ptr *p_Var6;
  vector<std::string,std::allocator<std::string>> *this;
  allocator<std::string> *this_00;
  ifstream *this_01;
  string *this_02;
  ios *this_03;
  ofstream *this_04;
  ostream *this_05;
  string *this_06;
  istream *extraout_ECX;
  istream *piVar7;
  ios *this_07;
  ifstream *this_08;
  string *this_09;
  allocator<char> *this_10;
  string *this_11;
  allocator<char> *this_12;
  string *this_13;
  string *this_14;
  string *this_15;
  string *this_16;
  string *this_17;
  string *this_18;
  string *this_19;
  string *this_20;
  string *this_21;
  string *this_22;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_00;
  vector<std::string,std::allocator<std::string>> *this_23;
  vector<std::string,std::allocator<std::string>> *this_24;
  __normal_iterator *extraout_ECX_01;
  vector<std::string,std::allocator<std::string>> *this_25;
  string *extraout_ECX_02;
  string *this_26;
  istream *extraout_ECX_03;
  ostream *this_27;
  ostream *this_28;
  ostream *this_29;
  ostream *this_30;
  ostream *this_31;
  ostream *this_32;
  ostream *this_33;
  ostream *this_34;
  ostream *this_35;
  vector<std::string,std::allocator<std::string>> *this_36;
  ostream *this_37;
  ostream *this_38;
  vector<std::string,std::allocator<std::string>> *this_39;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_04;
  vector<std::string,std::allocator<std::string>> *this_40;
  __normal_iterator *extraout_ECX_05;
  ostream *this_41;
  string *this_42;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_43;
  string *this_44;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_45;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_06;
  ostream *this_46;
  ifstream *this_47;
  string *this_48;
  istream *extraout_ECX_07;
  ios *this_49;
  ifstream *this_50;
  ostream *this_51;
  istream *extraout_ECX_08;
  ofstream *this_52;
  ifstream *this_53;
  ofstream *this_54;
  ifstream *this_55;
  vector<std::string,std::allocator<std::string>> *this_56;
  undefined8 uVar8;
  string *psVar9;
  char local_57c [268];
  undefined4 local_470;
  undefined4 local_46c;
  undefined4 local_468;
  undefined4 local_464;
  undefined4 local_460;
  undefined1 local_45c [16];
  string local_44c [16];
  allocator local_43c [512];
  ostream local_23c [256];
  char local_13c [256];
  string local_3c [16];
  allocator local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<std::string>::allocator();
  std::vector<std::string,std::allocator<std::string>>::vector(this,local_2c);
  std::allocator<std::string>::~allocator(this_00);
  std::ifstream::ifstream(this_01);
  std::string::c_str(this_02);
  std::ifstream::open();
  cVar1 = std::ios::operator!(this_03);
  if (cVar1 != '\0') {
    poVar3 = std::operator<<((ostream *)&std::cerr,"Couldn\'t open file summary.out");
    std::ostream::operator<<(this_05,(_func_ostream_ptr_ostream_ptr *)poVar3);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::ofstream::ofstream(this_04);
  std::operator|();
  std::string::c_str(this_06);
  std::ofstream::open();
  piVar7 = extraout_ECX;
  while( true ) {
    std::istream::getline(piVar7,local_13c,(int)local_43c);
    pvVar4 = std::ios::operator_cast_to_void_(this_07);
    if (pvVar4 == (void *)0x0) break;
    std::allocator<char>::allocator();
    std::string::string(this_09,(char *)local_3c,local_43c);
    std::allocator<char>::~allocator(this_10);
    std::allocator<char>::allocator();
    std::string::string(this_11,(char *)local_44c,(allocator *)&DAT_004be03f);
    std::allocator<char>::~allocator(this_12);
    iVar5 = std::string::find(this_13,(char *)local_3c,0x4be041);
    psVar9 = this_14;
    if (iVar5 != -1) {
      std::string::find(this_14,(char *)local_3c,0x4be045);
      std::string::substr(this_15,(uint)local_45c,(uint)local_3c);
      std::string::operator=(this_16,local_44c);
      std::string::~string(this_17);
      iVar5 = std::string::find(this_18,(char *)local_44c,0x4be03f);
      psVar9 = this_19;
      if (iVar5 != -1) {
        std::string::find(this_19,(char *)local_44c,0x4be03f);
        std::string::substr(this_20,(uint)local_45c,(uint)local_44c);
        std::string::operator=(this_21,local_44c);
        std::string::~string(this_22);
        psVar9 = (string *)extraout_ECX_00;
      }
      local_464 = std::vector<std::string,std::allocator<std::string>>::end
                            ((vector<std::string,std::allocator<std::string>> *)psVar9);
      local_468 = std::vector<std::string,std::allocator<std::string>>::begin(this_23);
      local_460 = std::
                  find<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,std::string>
                            ();
      uVar8 = std::vector<std::string,std::allocator<std::string>>::end(this_24);
      local_46c = (undefined4)uVar8;
      bVar2 = __gnu_cxx::operator==(extraout_ECX_01,(__normal_iterator *)((ulonglong)uVar8 >> 0x20))
      ;
      psVar9 = (string *)this_25;
      if (bVar2) {
        std::vector<std::string,std::allocator<std::string>>::push_back(this_25,(string *)local_2c);
        psVar9 = extraout_ECX_02;
      }
    }
    std::string::~string(psVar9);
    std::string::~string(this_26);
    piVar7 = extraout_ECX_03;
  }
  std::ifstream::close(this_08);
  poVar3 = std::operator<<(local_23c,"Screen temperature unit = C");
  std::ostream::operator<<(this_27,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Calculation type = 1");
  std::ostream::operator<<(this_28,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Type = ");
  poVar3 = std::operator<<(poVar3,param_3);
  std::ostream::operator<<(this_29,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Number of properties = 8");
  std::ostream::operator<<(this_30,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Properties = PR YM BM SM TC D MV VISC");
  std::ostream::operator<<(this_31,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Number of grain sizes = 1");
  std::ostream::operator<<(this_32,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Grain sizes = -1.0");
  std::ostream::operator<<(this_33,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Number of temperatures = 1");
  std::ostream::operator<<(this_34,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Temperatures = -1.0");
  std::ostream::operator<<(this_35,(_func_ostream_ptr_ostream_ptr *)poVar3);
  std::vector<std::string,std::allocator<std::string>>::size(this_36);
  poVar3 = std::operator<<(local_23c,"Number of Phases = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_37,(uint)poVar3);
  std::ostream::operator<<(this_38,p_Var6);
  std::operator<<(local_23c,"Phases =");
  local_460 = std::vector<std::string,std::allocator<std::string>>::begin(this_39);
  this_40 = extraout_ECX_04;
  while( true ) {
    uVar8 = std::vector<std::string,std::allocator<std::string>>::end(this_40);
    local_470 = (undefined4)uVar8;
    bVar2 = __gnu_cxx::operator!=(extraout_ECX_05,(__normal_iterator *)((ulonglong)uVar8 >> 0x20));
    if (!bVar2) break;
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator*((__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
                 *)this_41);
    std::string::string(this_42,local_3c);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator*(this_43);
    psVar9 = (string *)0x40412d;
    poVar3 = std::operator<<(local_23c," ");
    std::operator<<(poVar3,psVar9);
    std::string::~string(this_44);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_45,(int)&local_460);
    this_40 = extraout_ECX_06;
  }
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_41,(_func_ostream_ptr_ostream_ptr *)local_23c);
  std::ostream::operator<<(this_46,p_Var6);
  std::ifstream::ifstream(this_47);
  std::string::c_str(this_48);
  std::ifstream::open();
  piVar7 = extraout_ECX_07;
  while( true ) {
    std::istream::getline(piVar7,local_57c,(int)local_43c);
    pvVar4 = std::ios::operator_cast_to_void_(this_49);
    if (pvVar4 == (void *)0x0) break;
    poVar3 = std::operator<<(local_23c,(char *)local_43c);
    std::ostream::operator<<(this_51,(_func_ostream_ptr_ostream_ptr *)poVar3);
    piVar7 = extraout_ECX_08;
  }
  std::ifstream::close(this_50);
  std::ofstream::close(this_52);
  std::ifstream::~ifstream(this_53);
  std::ofstream::~ofstream(this_54);
  std::ifstream::~ifstream(this_55);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_56);
  __Unwind_SjLj_Unregister();
  return;
}

