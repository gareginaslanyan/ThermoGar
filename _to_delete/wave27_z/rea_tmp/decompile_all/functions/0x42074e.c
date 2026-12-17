// rea decompile_all
// name: getAllPropInfo
// address: 0x42074e
// body: available
// range: 0x42074e-0x4208fd inclusive
// range: 0x420929-0x420a0e inclusive
// range: 0x420a44-0x420ad6 inclusive
// range: 0x420b0c-0x420b99 inclusive
// range: 0x420bcf-0x420d48 inclusive
// range: 0x420d7e-0x420e72 inclusive
// range: 0x420f1e-0x42100c inclusive
// range: 0x421085-0x4210a0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x42085e to 0x47c580 exit (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* getAllPropInfo(char*, std::string, strPropInfo*) */

undefined4 __cdecl getAllPropInfo(undefined4 param_1,string *param_2)

{
  char cVar1;
  ostream *poVar2;
  int iVar3;
  string *psVar4;
  double *pdVar5;
  string *this;
  ifstream *this_00;
  vector<double,std::allocator<double>> *this_01;
  ostream *this_02;
  uint extraout_ECX;
  vector<double,std::allocator<double>> *this_03;
  istream *this_04;
  string *this_05;
  allocator<char> *this_06;
  string *extraout_ECX_00;
  string *this_07;
  string *this_08;
  uint extraout_ECX_01;
  string *this_09;
  string *this_10;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  string *this_11;
  string *this_12;
  string *this_13;
  string *this_14;
  string *this_15;
  string *this_16;
  string *extraout_ECX_04;
  string *this_17;
  ifstream *extraout_ECX_05;
  string *this_18;
  string *extraout_ECX_06;
  string *this_19;
  string *this_20;
  string *this_21;
  string *this_22;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  string *extraout_ECX_09;
  string *extraout_ECX_10;
  string *this_23;
  string *this_24;
  string *this_25;
  string *extraout_ECX_11;
  uint extraout_ECX_12;
  uint extraout_ECX_13;
  ifstream *extraout_ECX_14;
  string *this_26;
  ifstream *this_27;
  size_t unaff_EBX;
  float10 fVar6;
  int local_2a84;
  int local_2a80;
  undefined1 local_2a7c [5016];
  int local_16e4;
  int local_16e0;
  string local_16dc [16];
  string local_16cc [16];
  allocator local_16bc [5016];
  undefined4 local_324;
  int local_320;
  char local_31c [776];
  undefined4 uStackY_14;
  
  uStackY_14 = 0x42075e;
  __alloca(unaff_EBX);
  uStackY_14 = 0x420796;
  __Unwind_SjLj_Register();
  uStackY_14 = 0x4207b5;
  strcpy();
  uStackY_14 = 0x4207cb;
  strcat();
  uStackY_14 = 0x4207d6;
  std::string::c_str(this);
  uStackY_14 = 0x4207e8;
  strcat();
  uStackY_14 = 0x420808;
  std::ifstream::ifstream();
  uStackY_14 = 0x420820;
  cVar1 = std::ifstream::is_open(this_00);
  if (cVar1 == '\0') {
    uStackY_14 = 0x420838;
    poVar2 = std::operator<<((ostream *)&std::cout,"Couldn\'t open ");
    uStackY_14 = 0x420847;
    poVar2 = std::operator<<(poVar2,param_2);
    uStackY_14 = 0x420857;
    std::ostream::operator<<(this_02,(_func_ostream_ptr_ostream_ptr *)poVar2);
                    /* WARNING: Subroutine does not return */
    exit();
  }
  uStackY_14 = 0x420878;
  local_320 = std::vector<double,std::allocator<double>>::size(this_01);
  uStackY_14 = 0x420894;
  std::
  vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
  ::operator[](extraout_ECX);
  uStackY_14 = 0x42089c;
  local_324 = std::vector<double,std::allocator<double>>::size(this_03);
  uStackY_14 = 0x4208c2;
  std::istream::getline(this_04,local_31c,(int)local_16bc);
  uStackY_14 = 0x4208d0;
  std::allocator<char>::allocator();
  uStackY_14 = 0x4208fc;
  std::string::string(this_05,(char *)local_16cc,local_16bc);
  uStackY_14 = 0x420937;
  std::allocator<char>::~allocator(this_06);
  local_16e0 = 0;
  local_16e4 = 0;
  psVar4 = extraout_ECX_00;
  while( true ) {
    uStackY_14 = 0x420973;
    iVar3 = std::string::find(psVar4,(char)local_16cc,0x20);
    if (iVar3 == -1) break;
    uStackY_14 = 0x4209a6;
    std::string::find(this_07,(char)local_16cc,0x20);
    uStackY_14 = 0x4209ca;
    std::string::substr(this_08,(uint)local_16dc,(uint)local_16cc);
    uStackY_14 = 0x4209fb;
    psVar4 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_01);
    uStackY_14 = 0x420a0d;
    std::string::operator=(this_09,psVar4);
    uStackY_14 = 0x420a5c;
    std::string::~string(this_10);
    uStackY_14 = 0x420a80;
    std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_02);
    uStackY_14 = 0x420a92;
    trim(local_16dc);
    uStackY_14 = 0x420ac3;
    psVar4 = (string *)
             std::vector<std::string,std::allocator<std::string>>::operator[](extraout_ECX_03);
    uStackY_14 = 0x420ad5;
    std::string::operator=(this_11,psVar4);
    uStackY_14 = 0x420b24;
    std::string::~string(this_12);
    uStackY_14 = 0x420b4e;
    std::string::find(this_13,(char)local_16cc,0x20);
    uStackY_14 = 0x420b73;
    std::string::substr(this_14,(uint)local_16dc,(uint)local_16cc);
    uStackY_14 = 0x420b98;
    std::string::operator=(this_15,local_16cc);
    uStackY_14 = 0x420be7;
    std::string::~string(this_16);
    local_16e0 = local_16e0 + 1;
    psVar4 = extraout_ECX_04;
  }
  uStackY_14 = 0x420c16;
  psVar4 = (string *)std::vector<std::string,std::allocator<std::string>>::operator[]((uint)this_07)
  ;
  uStackY_14 = 0x420c2a;
  std::string::operator=(this_17,psVar4);
  local_16e4 = local_16e0 + 1;
  psVar4 = (string *)extraout_ECX_05;
  for (local_2a80 = 0; local_2a80 < local_320; local_2a80 = local_2a80 + 1) {
    uStackY_14 = 0x420c7d;
    std::istream::getline((istream *)psVar4,local_31c,(int)local_2a7c);
    uStackY_14 = 0x420c95;
    std::string::operator=(this_18,(char *)local_16cc);
    local_2a84 = 0;
    psVar4 = extraout_ECX_06;
    while( true ) {
      uStackY_14 = 0x420cc7;
      iVar3 = std::string::find(psVar4,(char)local_16cc,0x20);
      if (iVar3 == -1) break;
      uStackY_14 = 0x420cfa;
      std::string::find(this_19,(char)local_16cc,0x20);
      uStackY_14 = 0x420d1e;
      std::string::substr(this_20,(uint)local_16dc,(uint)local_16cc);
      uStackY_14 = 0x420d39;
      std::string::c_str(this_21);
      uStackY_14 = 0x420d41;
      fVar6 = (float10)atof();
      uStackY_14 = 0x420d96;
      std::string::~string(this_22);
      uStackY_14 = 0x420dae;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_07);
      uStackY_14 = 0x420dc2;
      pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_08);
      *pdVar5 = (double)fVar6;
      psVar4 = extraout_ECX_09;
      if (local_2a84 == 0) {
        uStackY_14 = 0x420de8;
        pdVar5 = (double *)
                 std::vector<double,std::allocator<double>>::operator[]((uint)extraout_ECX_09);
        *pdVar5 = (double)fVar6;
        psVar4 = extraout_ECX_10;
      }
      uStackY_14 = 0x420e24;
      std::string::find(psVar4,(char)local_16cc,0x20);
      uStackY_14 = 0x420e49;
      std::string::substr(this_23,(uint)local_16dc,(uint)local_16cc);
      uStackY_14 = 0x420e6e;
      std::string::operator=(this_24,local_16cc);
      uStackY_14 = 0x420f36;
      std::string::~string(this_25);
      local_2a84 = local_2a84 + 1;
      psVar4 = extraout_ECX_11;
    }
    psVar4 = this_19;
    if (local_16e4 + -1 == local_2a84) {
      uStackY_14 = 0x420f6a;
      std::string::c_str(this_19);
      uStackY_14 = 0x420f72;
      fVar6 = (float10)atof();
      uStackY_14 = 0x420f90;
      std::
      vector<std::vector<double,std::allocator<double>>,std::allocator<std::vector<double,std::allocator<double>>>>
      ::operator[](extraout_ECX_12);
      uStackY_14 = 0x420fa4;
      pdVar5 = (double *)std::vector<double,std::allocator<double>>::operator[](extraout_ECX_13);
      *pdVar5 = (double)fVar6;
      psVar4 = (string *)extraout_ECX_14;
    }
  }
  uStackY_14 = 0x420fd1;
  std::ifstream::close((ifstream *)psVar4);
  uStackY_14 = 0x420fe9;
  std::string::~string(this_26);
  uStackY_14 = 0x421001;
  std::ifstream::~ifstream(this_27);
  uStackY_14 = 0x421093;
  __Unwind_SjLj_Unregister();
  return 0;
}

