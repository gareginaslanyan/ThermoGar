// rea decompile_all
// name: std::money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get
// address: 0x49095c
// body: available
// range: 0x49095c-0x490ad7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::do_get(std::istreambuf_iterator<char, std::char_traits<char> >, std::istreambuf_iterator<char,
   std::char_traits<char> >, bool, std::ios_base&, std::_Ios_Iostate&, long double&) const */

undefined8 __cdecl
std::money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get(void)

{
  string *this;
  string *this_00;
  undefined8 uVar1;
  char in_stack_00000018;
  _Ios_Iostate *in_stack_00000020;
  longdouble *in_stack_00000024;
  undefined1 auStackY_12c [128];
  int *local_64 [2];
  undefined4 local_5c;
  code *local_48;
  undefined *local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  char *local_2c;
  undefined1 local_1c [12];
  
  local_38 = auStackY_12c + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_44 = &DAT_004b9837;
  local_40 = local_1c;
  local_3c = &DAT_00490adc;
  __Unwind_SjLj_Register();
  local_5c = 0xffffffff;
  std::string::string(this);
  if (in_stack_00000018 == '\0') {
    local_5c = 1;
    uVar1 = _M_extract<false>();
  }
  else {
    local_5c = 1;
    uVar1 = _M_extract<true>();
  }
  local_5c = 1;
  local_64[0] = (int *)locale::facet::_S_get_c_locale();
  __convert_to_v<long_double>(local_2c,in_stack_00000024,in_stack_00000020,local_64);
  local_5c = 0xffffffff;
  std::string::~string(this_00);
  __Unwind_SjLj_Unregister();
  return uVar1;
}

