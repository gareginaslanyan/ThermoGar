// rea decompile_all
// name: createColdfireIn
// address: 0x401fee
// body: available
// range: 0x401fee-0x40205a inclusive
// range: 0x402096-0x402209 inclusive
// range: 0x402235-0x40227c inclusive
// range: 0x4022a8-0x402355 inclusive
// range: 0x40238b-0x40243e inclusive
// range: 0x402474-0x402523 inclusive
// range: 0x402556-0x40256f inclusive
// range: 0x4025a2-0x4029a3 inclusive
// range: 0x4029d6-0x402b04 inclusive
// range: 0x402bdd-0x402bf6 inclusive
// range: 0x402c29-0x402c42 inclusive
// range: 0x402c75-0x402c8e inclusive
// range: 0x402cd4-0x402cfe inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x402128 to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* createColdfireIn(std::string, std::string, std::string, int, std::vector<std::string,
   std::allocator<std::string > >, std::vector<double, std::allocator<double> >) */

void __cdecl createColdfireIn(undefined4 param_1,undefined4 param_2,string *param_3)

{
  char cVar1;
  bool bVar2;
  ostream *poVar3;
  void *pvVar4;
  int iVar5;
  _func_ostream_ptr_ostream_ptr *p_Var6;
  string *psVar7;
  undefined8 *puVar8;
  vector<std::string,std::allocator<std::string>> *this;
  allocator<std::string> *this_00;
  ifstream *this_01;
  string *this_02;
  ios *this_03;
  ofstream *this_04;
  ostream *this_05;
  string *this_06;
  istream *extraout_ECX;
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
  vector<std::string,std::allocator<std::string>> *this_27;
  vector<double,std::allocator<double>> *this_28;
  ostream *this_29;
  ostream *this_30;
  ostream *this_31;
  ostream *this_32;
  ostream *this_33;
  ostream *this_34;
  ostream *extraout_ECX_04;
  ostream *extraout_ECX_05;
  ostream *this_35;
  ostream *this_36;
  ostream *extraout_ECX_06;
  ostream *this_37;
  ostream *extraout_ECX_07;
  ostream *this_38;
  ostream *this_39;
  vector<std::string,std::allocator<std::string>> *this_40;
  ostream *this_41;
  ostream *this_42;
  vector<std::string,std::allocator<std::string>> *this_43;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_08;
  vector<std::string,std::allocator<std::string>> *this_44;
  __normal_iterator *extraout_ECX_09;
  ostream *this_45;
  string *this_46;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_47;
  string *this_48;
  __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>> *this_49;
  vector<std::string,std::allocator<std::string>> *extraout_ECX_10;
  ostream *this_50;
  ifstream *this_51;
  string *this_52;
  istream *extraout_ECX_11;
  istream *piVar9;
  ios *this_53;
  ifstream *this_54;
  ostream *this_55;
  istream *extraout_ECX_12;
  ofstream *this_56;
  ifstream *this_57;
  ofstream *this_58;
  ifstream *this_59;
  vector<std::string,std::allocator<std::string>> *this_60;
  undefined8 uVar10;
  char local_57c [260];
  undefined4 local_478;
  int local_474;
  int local_470;
  undefined4 local_46c;
  undefined4 local_468;
  undefined4 local_464;
  int local_460;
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
  piVar9 = extraout_ECX;
  while( true ) {
    std::istream::getline(piVar9,local_13c,(int)local_43c);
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
        std::string::find(this_19,(char *)local_44c,0x4be03f);
        std::string::substr(this_20,(uint)local_45c,(uint)local_44c);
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
      uVar10 = std::vector<std::string,std::allocator<std::string>>::end(this_24);
      local_46c = (undefined4)uVar10;
      bVar2 = __gnu_cxx::operator==
                        (extraout_ECX_01,(__normal_iterator *)((ulonglong)uVar10 >> 0x20));
      psVar7 = (string *)this_25;
      if (bVar2) {
        std::vector<std::string,std::allocator<std::string>>::push_back(this_25,(string *)local_2c);
        psVar7 = extraout_ECX_02;
      }
    }
    std::string::~string(psVar7);
    std::string::~string(this_26);
    piVar9 = extraout_ECX_03;
  }
  std::ifstream::close(this_08);
  local_460 = std::vector<std::string,std::allocator<std::string>>::size(this_27);
  local_470 = std::vector<double,std::allocator<double>>::size(this_28);
  poVar3 = std::operator<<(local_23c,"Screen temperature unit = C");
  std::ostream::operator<<(this_29,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Calculation type = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_30,(int)poVar3);
  std::ostream::operator<<(this_31,p_Var6);
  poVar3 = std::operator<<(local_23c,"Type = ");
  poVar3 = std::operator<<(poVar3,param_3);
  std::ostream::operator<<(this_32,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Number of properties = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_33,(int)poVar3);
  std::ostream::operator<<(this_34,p_Var6);
  std::operator<<(local_23c,"Properties = ");
  poVar3 = extraout_ECX_04;
  for (local_474 = 0; local_474 < local_460; local_474 = local_474 + 1) {
    psVar7 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[]((uint)poVar3);
    poVar3 = std::operator<<(local_23c," ");
    std::operator<<(poVar3,psVar7);
    poVar3 = extraout_ECX_05;
  }
  std::ostream::operator<<(poVar3,(_func_ostream_ptr_ostream_ptr *)local_23c);
  poVar3 = std::operator<<(local_23c,"Number of grain sizes = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_35,(int)poVar3);
  std::ostream::operator<<(this_36,p_Var6);
  std::operator<<(local_23c,"Grain sizes = ");
  poVar3 = extraout_ECX_06;
  for (local_474 = 0; local_474 < local_470; local_474 = local_474 + 1) {
    puVar8 = (undefined8 *)std::vector<double,std::allocator<double>>::operator[]((uint)poVar3);
    poVar3 = std::operator<<(local_23c," ");
    std::ostream::operator<<(this_37,(double)CONCAT44((int)*puVar8,poVar3));
    poVar3 = extraout_ECX_07;
  }
  std::ostream::operator<<(poVar3,(_func_ostream_ptr_ostream_ptr *)local_23c);
  poVar3 = std::operator<<(local_23c,"Number of temperatures = 1");
  std::ostream::operator<<(this_38,(_func_ostream_ptr_ostream_ptr *)poVar3);
  poVar3 = std::operator<<(local_23c,"Temperatures = -1.0");
  std::ostream::operator<<(this_39,(_func_ostream_ptr_ostream_ptr *)poVar3);
  std::vector<std::string,std::allocator<std::string>>::size(this_40);
  poVar3 = std::operator<<(local_23c,"Number of Phases = ");
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)std::ostream::operator<<(this_41,(uint)poVar3);
  std::ostream::operator<<(this_42,p_Var6);
  std::operator<<(local_23c,"Phases =");
  local_474 = std::vector<std::string,std::allocator<std::string>>::begin(this_43);
  this_44 = extraout_ECX_08;
  while( true ) {
    uVar10 = std::vector<std::string,std::allocator<std::string>>::end(this_44);
    local_478 = (undefined4)uVar10;
    bVar2 = __gnu_cxx::operator!=(extraout_ECX_09,(__normal_iterator *)((ulonglong)uVar10 >> 0x20));
    if (!bVar2) break;
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator*((__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
                 *)this_45);
    std::string::string(this_46,local_3c);
    psVar7 = (string *)
             __gnu_cxx::
             __normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>::
             operator*(this_47);
    poVar3 = std::operator<<(local_23c," ");
    std::operator<<(poVar3,psVar7);
    std::string::~string(this_48);
    __gnu_cxx::__normal_iterator<std::string*,std::vector<std::string,std::allocator<std::string>>>
    ::operator++(this_49,(int)&local_474);
    this_44 = extraout_ECX_10;
  }
  p_Var6 = (_func_ostream_ptr_ostream_ptr *)
           std::ostream::operator<<(this_45,(_func_ostream_ptr_ostream_ptr *)local_23c);
  std::ostream::operator<<(this_50,p_Var6);
  std::ifstream::ifstream(this_51);
  std::string::c_str(this_52);
  std::ifstream::open();
  piVar9 = extraout_ECX_11;
  while( true ) {
    std::istream::getline(piVar9,local_57c,(int)local_43c);
    pvVar4 = std::ios::operator_cast_to_void_(this_53);
    if (pvVar4 == (void *)0x0) break;
    poVar3 = std::operator<<(local_23c,(char *)local_43c);
    std::ostream::operator<<(this_55,(_func_ostream_ptr_ostream_ptr *)poVar3);
    piVar9 = extraout_ECX_12;
  }
  std::ifstream::close(this_54);
  std::ofstream::close(this_56);
  std::ifstream::~ifstream(this_57);
  std::ofstream::~ofstream(this_58);
  std::ifstream::~ifstream(this_59);
  std::vector<std::string,std::allocator<std::string>>::~vector(this_60);
  __Unwind_SjLj_Unregister();
  return;
}

