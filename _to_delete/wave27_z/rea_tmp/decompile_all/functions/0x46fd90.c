// rea decompile_all
// name: std::ios_base::sync_with_stdio
// address: 0x46fd90
// body: available
// range: 0x46fd90-0x46ff63 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* std::ios_base::sync_with_stdio(bool) */

char std::ios_base::sync_with_stdio(bool param_1)

{
  char cVar1;
  Init *this;
  locale *this_00;
  locale *this_01;
  locale *this_02;
  ios *this_03;
  ios *this_04;
  ios *this_05;
  ios *this_06;
  Init *this_07;
  
  __Unwind_SjLj_Register();
  cVar1 = Init::_S_synced_with_stdio;
  if ((!param_1) && (Init::_S_synced_with_stdio != '\0')) {
    Init::Init(this);
    Init::_S_synced_with_stdio = '\0';
    _buf_cout_sync = &PTR__streambuf_004c6440;
    locale::~locale(this_00);
    _buf_cin_sync = &PTR__streambuf_004c6440;
    locale::~locale(this_01);
    _buf_cerr_sync = &PTR__streambuf_004c6440;
    locale::~locale(this_02);
    __gnu_cxx::stdio_filebuf<char,std::char_traits<char>>::stdio_filebuf();
    __gnu_cxx::stdio_filebuf<char,std::char_traits<char>>::stdio_filebuf();
    __gnu_cxx::stdio_filebuf<char,std::char_traits<char>>::stdio_filebuf();
    ios::rdbuf(this_03,(streambuf *)&DAT_01c3a3f4);
    ios::rdbuf(this_04,(streambuf *)&DAT_01c3a498);
    ios::rdbuf(this_05,(streambuf *)&DAT_01c3a354);
    ios::rdbuf(this_06,(streambuf *)&DAT_01c3a2b4);
    Init::~Init(this_07);
  }
  __Unwind_SjLj_Unregister();
  return cVar1;
}

