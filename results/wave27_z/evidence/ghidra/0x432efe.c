// rea decompile_all
// name: readGUI
// address: 0x432efe
// body: available
// range: 0x432efe-0x433065 inclusive
// range: 0x43309b-0x43312b inclusive
// range: 0x433161-0x43326d inclusive
// range: 0x4332a3-0x43335e inclusive
// range: 0x4333ed-0x433406 inclusive
// range: 0x433432-0x433816 inclusive
// range: 0x43385f-0x43387a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x432fde to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* readGUI(char*) */

undefined4 __cdecl readGUI(char *param_1)

{
  char cVar1;
  ostream *poVar2;
  string *psVar3;
  ifstream *this;
  istream *this_00;
  ostream *this_01;
  string *this_02;
  string *this_03;
  istream *this_04;
  string *this_05;
  string *this_06;
  istream *this_07;
  istream *this_08;
  istream *this_09;
  istream *this_10;
  istream *this_11;
  string *this_12;
  string *this_13;
  istream *this_14;
  istream *this_15;
  string *this_16;
  vector<std::string,std::allocator<std::string>> *this_17;
  string *this_18;
  allocator<char> *this_19;
  istream *this_20;
  vector<double,std::allocator<double>> *extraout_ECX;
  vector<double,std::allocator<double>> *extraout_ECX_00;
  istream *this_21;
  vector<double,std::allocator<double>> *extraout_ECX_01;
  vector<double,std::allocator<double>> *pvVar4;
  istream *this_22;
  vector<double,std::allocator<double>> *extraout_ECX_02;
  istream *this_23;
  istream *extraout_ECX_03;
  istream *this_24;
  istream *extraout_ECX_04;
  istream *this_25;
  istream *this_26;
  istream *this_27;
  vector<double,std::allocator<double>> *this_28;
  istream *extraout_ECX_05;
  istream *piVar5;
  istream *this_29;
  istream *extraout_ECX_06;
  istream *this_30;
  istream *this_31;
  istream *this_32;
  istream *this_33;
  istream *this_34;
  ifstream *this_35;
  ifstream *this_36;
  int local_660;
  string local_64c [16];
  undefined1 local_63c [800];
  istream local_31c [780];
  
  __Unwind_SjLj_Register();
  strcpy();
  strcat();
  std::ifstream::ifstream();
  cVar1 = std::ifstream::is_open(this);
  if (cVar1 == '\0') {
    poVar2 = std::operator<<((ostream *)&std::cerr,"Couldn\'t open file GUI.in");
    std::ostream::operator<<(this_01,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  std::istream::getline(this_00,(char *)local_31c,(int)local_63c,' ');
  std::getline<char,std::char_traits<char>,std::allocator<char>>(local_31c,(string *)&_sMatType);
  trim(local_64c);
  std::string::operator=(this_02,(string *)&_sMatType);
  std::string::~string(this_03);
  std::istream::getline(this_04,(char *)local_31c,(int)local_63c,' ');
  std::getline<char,std::char_traits<char>,std::allocator<char>>(local_31c,(string *)&_sCalName);
  trim(local_64c);
  std::string::operator=(this_05,(string *)&_sCalName);
  std::string::~string(this_06);
  std::istream::getline(this_07,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_08,(int *)local_31c);
  std::istream::getline(this_09,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_10,(int *)local_31c);
  std::istream::getline(this_11,(char *)local_31c,(int)local_63c,' ');
  std::getline<char,std::char_traits<char>,std::allocator<char>>(local_31c,(string *)&_sAlloyName);
  trim(local_64c);
  std::string::operator=(this_12,(string *)&_sAlloyName);
  std::string::~string(this_13);
  std::istream::getline(this_14,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_15,(int *)local_31c);
  std::allocator<char>::allocator();
  std::string::string(this_16,(char *)local_64c,(allocator *)&DAT_004c18a7);
  std::vector<std::string,std::allocator<std::string>>::resize(this_17,0x4c72cc,_nEleNumMat);
  std::string::~string(this_18);
  std::allocator<char>::~allocator(this_19);
  std::istream::getline(this_20,(char *)local_31c,(int)local_63c,' ');
  pvVar4 = extraout_ECX;
  for (local_660 = 0; local_660 < (int)_nEleNumMat; local_660 = local_660 + 1) {
    psVar3 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[]((uint)pvVar4);
    std::operator>>(local_31c,psVar3);
    pvVar4 = extraout_ECX_00;
  }
  std::vector<double,std::allocator<double>>::resize(pvVar4,0x4c72e4,(double *)_nEleNumMat);
  std::istream::getline(this_21,(char *)local_31c,(int)local_63c,' ');
  pvVar4 = extraout_ECX_01;
  for (local_660 = 0; local_660 < (int)_nEleNumMat; local_660 = local_660 + 1) {
    std::vector<double,std::allocator<double>>::operator[]((uint)pvVar4);
    std::istream::operator>>(this_22,(double *)local_31c);
    pvVar4 = extraout_ECX_02;
  }
  std::vector<double,std::allocator<double>>::resize(pvVar4,0x4c72d8,(double *)_nEleNumMat);
  std::istream::getline(this_23,(char *)local_31c,(int)local_63c,' ');
  piVar5 = extraout_ECX_03;
  for (local_660 = 0; local_660 < (int)_nEleNumMat; local_660 = local_660 + 1) {
    std::vector<double,std::allocator<double>>::operator[]((uint)piVar5);
    std::istream::operator>>(this_24,(double *)local_31c);
    piVar5 = extraout_ECX_04;
  }
  std::istream::getline(piVar5,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_25,(double *)local_31c);
  std::istream::getline(this_26,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_27,(int *)local_31c);
  std::vector<double,std::allocator<double>>::resize(this_28,0x4c72f0,_NosHeatingRates);
  piVar5 = extraout_ECX_05;
  for (local_660 = 0; local_660 < (int)_NosHeatingRates; local_660 = local_660 + 1) {
    std::vector<double,std::allocator<double>>::operator[]((uint)piVar5);
    std::istream::operator>>(this_29,(double *)local_31c);
    piVar5 = extraout_ECX_06;
  }
  std::istream::getline(piVar5,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_30,(double *)local_31c);
  std::istream::getline(this_31,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_32,(int *)local_31c);
  std::istream::getline(this_33,(char *)local_31c,(int)local_63c,' ');
  std::istream::operator>>(this_34,(int *)local_31c);
  std::ifstream::close(this_35);
  std::ifstream::~ifstream(this_36);
  __Unwind_SjLj_Unregister();
  return 0;
}

