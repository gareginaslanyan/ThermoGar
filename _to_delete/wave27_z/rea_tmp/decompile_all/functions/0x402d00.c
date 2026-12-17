// rea decompile_all
// name: createColdfireIn
// address: 0x402d00
// body: available
// range: 0x402d00-0x402d6c inclusive
// range: 0x402da8-0x402f1b inclusive
// range: 0x402f47-0x402f8e inclusive
// range: 0x402fba-0x403067 inclusive
// range: 0x40309d-0x403150 inclusive
// range: 0x403186-0x403235 inclusive
// range: 0x403268-0x403281 inclusive
// range: 0x4032b4-0x403589 inclusive
// range: 0x4035bc-0x4036ea inclusive
// range: 0x4037c3-0x4037dc inclusive
// range: 0x40380f-0x403828 inclusive
// range: 0x40385b-0x403874 inclusive
// range: 0x4038ba-0x4038e4 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x402e3a to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* createColdfireIn(std::string, std::string, std::string, int, std::string, double) */

void __cdecl
createColdfireIn(undefined4 param_1,undefined4 param_2,string *param_3,undefined4 param_4,
                string *param_5,undefined4 param_6)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  void *pvVar4;
  int iVar5;
  _func_ostream_ptr_ostream_ptr *p_Var6;
  string *psVar7;
  vector<std::string,std::allocator<std::string>> *this;
  allocator<std::string> *this_00;
  ifstream *this_01;
  string *this_02;
  ios *this_03;
  ofstream *this_04;
  ostream *this_05;
  string *this_06;
  istream *extraout_ECX;
  istream *piVar8;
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
  ostream *this_36;
  ostream *this_37;
  vector<std::string,std::allocator<std::string>> *this_38;
  ostream *this_39;
  ostream *this_40;
  vector<std::string,std::allocator<std::string>> *this_41;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_04;
  vector<std::string,std::allocator<std::string>> *this_42;
  __normal_iterator *extraout_ECX_05;
  ostream *this_43;
  string *this_44;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_45;
  string *this_46;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_47;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_06;
  ostream *this_48;
  ifstream *this_49;
  string *this_50;
  istream *extraout_ECX_07;
  ios *this_51;
  ifstream *this_52;
  ostream *this_53;
  istream *extraout_ECX_08;
  ofstream *this_54;
  ifstream *this_55;
  ofstream *this_56;
  ifstream *this_57;
  vector<std::string,std::allocator<std::string>> *this_58;
  undefined8 uVar9;
  undefined1 *puVar10;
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
  piVar8 = extraout_ECX;
  while( true ) {
    std::istream::getline(piVar8,local_13c,(int)local_43c);
    pvVar4 = std::ios::operator_cast_to_void_(this_07);
    if (pvVar4 == (void *)0x0) break;
    std::allocator<char>::allocator();
    std::string::string(this_09,(char *)local_3c,local_43c);
    std::allocator<char>::~allocator(this_10);
    std::allocator<char>::allocator();
    std::string::string(this_11,(char *)local_44c,(allocator *)&DAT_004be03f);
    std::allocator<char>::~allocator(this_12);
    iVar5 = std::string::find(this_13,(char *)local_3c,0x4be041);
    psVar7 = this_14;
    if (iVar5 != -1) {
      std::string::find(this_14,(char *)local_3c,0x4be045);
      std::string::substr(this_15,(uint)local_45c,(uint)local_3c);
      std::string::operator=(this_16,local_44c);
      std::string::~string(this_17);
      iVar5 = std::string::find(this_18,(char *)local_44c,0x4be03f);
      psVar7 = this_19;
      if (iVar5 != -1) {
        puVar10 = local_45c;
        std::string::find(this_19,(char *)local_44c,0x4be03f);
        std::string::substr(this_20,(uint)puVar10,(uint)local_44c);
        std::string::operator=(this_21,local_44c);
        std::string::~string(this_22);
        psVar7 = (string *)extraout_ECX_00;
      }
      local_464 = std::vector<std::string,std::allocator<std::string>>::end
                            ((vector<std::string,std::allocator<std::string>> *)psVar7);
      local_468 = std::vector<std::string,std::allocator<std::string>>::begin(this_23);
      local_460 = std::
                  find<__gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>,std::string>
                            ();
      uVar9 = std::vector<std::string,std::allocator<std::string>>::end(this_24);
      local_46c = (undefined4)uVar9;
      bVar2 = __gnu_cxx::operator==(extraout_ECX_01,(__normal_iterator *)((ulonglong)uVar9 >> 0x20))
      ;
      psVar7 = (string *)this_25;
      if (bVar2) {
        std::vector<std::string,std::allocator<std::string>>::push_back(this_25,(string *)local_2c);
        psVar7 = extraout_ECX_02;
      }
    }
    std::string::~string(psVar7);
    std::string::~string(this_26);
    piVar8 = extraout_ECX_03;
  }
  std::ifstream::close(this_08);
  poVar3 = std::operator<<(local_23c,"Screen temperature unit = C");
  std::ostream::operator<<(this_27,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Calculation type = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_28,(int)poVar3);
  std::ostream::operator<<(this_29,p_Var6);
  poVar3 = std::operator<<(local_23c,"Type = ");
  poVar3 = std::operator<<(poVar3,param_3);
  std::ostream::operator<<(this_30,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Number of properties = 1");
  std::ostream::operator<<(this_31,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Properties = ");
  poVar3 = std::operator<<(poVar3,param_5);
  std::ostream::operator<<(this_32,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Number of grain sizes = 1");
  std::ostream::operator<<(this_33,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Grain sizes = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_34,(double)CONCAT44(param_6,poVar3));
  std::ostream::operator<<(this_35,p_Var6);
  poVar3 = std::operator<<(local_23c,"Number of temperatures = 1");
  std::ostream::operator<<(this_36,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Temperatures = -1.0");
  std::ostream::operator<<(this_37,(_func_ostream_ptr_ostream_ptr *)poVar3);
  std::vector<std::string,std::allocator<std::string>>::size(this_38);
  poVar3 = std::operator<<(local_23c,"Number of Phases = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_39,(uint)poVar3);
  std::ostream::operator<<(this_40,p_Var6);
  std::operator<<(local_23c,"Phases =");
  local_460 = std::vector<std::string,std::allocator<std::string>>::begin(this_41);
  this_42 = extraout_ECX_04;
  while( true ) {
    uVar9 = std::vector<std::string,std::allocator<std::string>>::end(this_42);
    local_470 = (undefined4)uVar9;
    bVar2 = __gnu_cxx::operator!=(extraout_ECX_05,(__normal_iterator *)((ulonglong)uVar9 >> 0x20));
    if (!bVar2) break;
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator*((__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
                 *)this_43);
    std::string::string(this_44,local_3c);
    psVar7 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_45);
    poVar3 = std::operator<<(local_23c," ");
    std::operator<<(poVar3,psVar7);
    std::string::~string(this_46);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_47,(int)&local_460);
    this_42 = extraout_ECX_06;
  }
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_43,(_func_ostream_ptr_ostream_ptr *)local_23c);
  std::ostream::operator<<(this_48,p_Var6);
  std::ifstream::ifstream(this_49);
  std::string::c_str(this_50);
  std::ifstream::open();
  piVar8 = extraout_ECX_07;
  while( true ) {
    std::istream::getline(piVar8,local_57c,(int)local_43c);
    pvVar4 = std::ios::operator_cast_to_void_(this_51);
    if (pvVar4 == (void *)0x0) break;
    poVar3 = std::operator<<(local_23c,(char *)local_43c);
    std::ostream::operator<<(this_53,(_func_ostream_ptr_ostream_ptr *)poVar3);
    piVar8 = extraout_ECX_08;
  }
  std::ifstream::close(this_52);
  std::ofstream::close(this_54);
  std::ifstream::~ifstream(this_55);
  std::ofstream::~ofstream(this_56);
  std::ifstream::~ifstream(this_57);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_58);
  __Unwind_SjLj_Unregister();
  return;
}

