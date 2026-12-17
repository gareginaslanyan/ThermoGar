// rea decompile_all
// name: getAllPhasesInDatabase
// address: 0x46cc40
// body: available
// range: 0x46cc40-0x46ccab inclusive
// range: 0x46cce7-0x46cd61 inclusive
// range: 0x46cd8a-0x46cdb2 inclusive
// range: 0x46ce20-0x46ce6d inclusive
// range: 0x46ceb3-0x46cee0 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* getAllPhasesInDatabase() */

void getAllPhasesInDatabase(void)

{
  ostream *poVar1;
  string *this;
  allocator<char> *this_00;
  string *extraout_ECX;
  string *this_01;
  string *this_02;
  allocator<char> *this_03;
  string *this_04;
  string *this_05;
  string *extraout_ECX_00;
  ostream *this_06;
  string *this_07;
  int local_40;
  char local_3c [16];
  string local_2c [28];
  
  __Unwind_SjLj_Register();
  std::allocator<char>::allocator();
  std::string::string(this,(char *)local_2c,(allocator *)&_rdata);
  std::allocator<char>::~allocator(this_00);
  this_01 = extraout_ECX;
  for (local_40 = 1; local_40 <= _np_db; local_40 = local_40 + 1) {
    if (local_40 != 1) {
      std::string::operator+=(this_01,(char *)local_2c);
    }
    std::allocator<char>::allocator();
    std::string::string(this_02,local_3c,*(allocator **)(&_phase_name_db + local_40 * 4));
    std::allocator<char>::~allocator(this_03);
    std::string::operator+=(this_04,local_2c);
    std::string::~string(this_05);
    this_01 = extraout_ECX_00;
  }
  poVar1 = std::operator<<((ostream *)&std::cout,local_2c);
  std::ostream::operator<<(this_06,(_func_ostream_ptr_ostream_ptr *)poVar1);
  std::string::~string(this_07);
  __Unwind_SjLj_Unregister();
  return;
}

