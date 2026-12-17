// rea decompile_all
// name: setMatType_S
// address: 0x46c6a2
// body: available
// range: 0x46c6a2-0x46c704 inclusive
// range: 0x46c72e-0x46ca1a inclusive
// range: 0x46ca60-0x46ca84 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* setMatType_S(std::string) */

void __cdecl setMatType_S(void)

{
  int iVar1;
  string *this;
  allocator<char> *this_00;
  string *this_01;
  string *this_02;
  string *extraout_ECX;
  string *this_03;
  string *extraout_ECX_00;
  string *this_04;
  string *extraout_ECX_01;
  string *this_05;
  string *extraout_ECX_02;
  string *this_06;
  string *extraout_ECX_03;
  string *this_07;
  string *extraout_ECX_04;
  string *this_08;
  string *extraout_ECX_05;
  string *this_09;
  string *extraout_ECX_06;
  string *this_10;
  string *extraout_ECX_07;
  string *this_11;
  string *extraout_ECX_08;
  string *this_12;
  string *extraout_ECX_09;
  string *this_13;
  string *extraout_ECX_10;
  string *psVar2;
  string *this_14;
  char local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<char>::allocator();
  std::string::string(this,local_2c,(allocator *)&_rdata);
  std::allocator<char>::~allocator(this_00);
  _dbname = operator_new__(200);
  std::string::c_str(this_01);
  iVar1 = strcmp();
  psVar2 = this_02;
  if (iVar1 == 0) {
    std::string::operator=(this_02,local_2c);
    psVar2 = extraout_ECX;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_03;
  if (iVar1 == 0) {
    std::string::operator=(this_03,local_2c);
    psVar2 = extraout_ECX_00;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_04;
  if (iVar1 == 0) {
    std::string::operator=(this_04,local_2c);
    psVar2 = extraout_ECX_01;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_05;
  if (iVar1 == 0) {
    std::string::operator=(this_05,local_2c);
    psVar2 = extraout_ECX_02;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_06;
  if (iVar1 == 0) {
    std::string::operator=(this_06,local_2c);
    psVar2 = extraout_ECX_03;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_07;
  if (iVar1 == 0) {
    std::string::operator=(this_07,local_2c);
    psVar2 = extraout_ECX_04;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_08;
  if (iVar1 == 0) {
    std::string::operator=(this_08,local_2c);
    psVar2 = extraout_ECX_05;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_09;
  if (iVar1 == 0) {
    std::string::operator=(this_09,local_2c);
    psVar2 = extraout_ECX_06;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_10;
  if (iVar1 == 0) {
    std::string::operator=(this_10,local_2c);
    psVar2 = extraout_ECX_07;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_11;
  if (iVar1 == 0) {
    std::string::operator=(this_11,local_2c);
    psVar2 = extraout_ECX_08;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_12;
  if (iVar1 == 0) {
    std::string::operator=(this_12,local_2c);
    psVar2 = extraout_ECX_09;
  }
  std::string::c_str(psVar2);
  iVar1 = strcmp();
  psVar2 = this_13;
  if (iVar1 == 0) {
    std::string::operator=(this_13,local_2c);
    psVar2 = extraout_ECX_10;
  }
  std::string::c_str(psVar2);
  strcpy();
  std::string::~string(this_14);
  __Unwind_SjLj_Unregister();
  return;
}

