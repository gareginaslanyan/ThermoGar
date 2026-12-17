// rea decompile_all
// name: setMatType
// address: 0x46c31e
// body: available
// range: 0x46c31e-0x46c380 inclusive
// range: 0x46c3aa-0x46c636 inclusive
// range: 0x46c67c-0x46c6a0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* setMatType(char const*) */

void __cdecl setMatType(char *param_1)

{
  int iVar1;
  string *this;
  allocator<char> *this_00;
  string *this_01;
  string *this_02;
  string *this_03;
  string *this_04;
  string *this_05;
  string *this_06;
  string *this_07;
  string *this_08;
  string *this_09;
  string *this_10;
  string *this_11;
  string *this_12;
  string *extraout_ECX;
  string *this_13;
  string *this_14;
  char local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<char>::allocator();
  std::string::string(this,local_2c,(allocator *)&_rdata);
  std::allocator<char>::~allocator(this_00);
  _dbname = operator_new__(1000);
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_01,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_02,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_03,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_04,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_05,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_06,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_07,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_08,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_09,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_10,local_2c);
  }
  iVar1 = strcmp();
  if (iVar1 == 0) {
    std::string::operator=(this_11,local_2c);
  }
  iVar1 = strcmp();
  this_13 = this_12;
  if (iVar1 == 0) {
    std::string::operator=(this_12,local_2c);
    this_13 = extraout_ECX;
  }
  std::string::c_str(this_13);
  strcpy();
  std::string::~string(this_14);
  __Unwind_SjLj_Unregister();
  return;
}

