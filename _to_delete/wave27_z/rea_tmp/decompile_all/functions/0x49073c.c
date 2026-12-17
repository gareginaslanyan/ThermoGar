// rea decompile_all
// name: std::money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get
// address: 0x49073c
// body: available
// range: 0x49073c-0x490914 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::money_get<char, std::istreambuf_iterator<char, std::char_traits<char> >
   >::do_get(std::istreambuf_iterator<char, std::char_traits<char> >, std::istreambuf_iterator<char,
   std::char_traits<char> >, bool, std::ios_base&, std::_Ios_Iostate&, std::string&) const */

undefined8 __cdecl
std::money_get<char,std::istreambuf_iterator<char,std::char_traits<char>>>::do_get
          (size_t param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5,char param_6,int param_7,undefined4 param_8,char *param_9)

{
  string *extraout_ECX;
  string *extraout_ECX_00;
  string *this;
  string *extraout_ECX_01;
  char *extraout_EDX;
  undefined1 auStackY_13c [128];
  size_t sVar1;
  int local_90;
  undefined8 local_8c;
  ctype *local_84;
  undefined4 local_80;
  int local_7c;
  char local_75;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  size_t local_64;
  undefined4 local_5c;
  code *local_48;
  undefined *local_44;
  undefined1 *local_40;
  undefined *local_3c;
  undefined1 *local_38;
  int local_2c [4];
  undefined1 local_1c [12];
  
  local_38 = auStackY_13c + 0x80;
  local_48 = ___gxx_personality_sj0;
  local_64 = param_1;
  local_6c = param_2;
  local_74 = param_4;
  local_70 = param_5;
  local_68 = param_3;
  local_7c = param_7;
  local_40 = local_1c;
  local_75 = param_6;
  local_80 = param_8;
  local_44 = &DAT_004b9831;
  local_3c = &DAT_0049091c;
  __Unwind_SjLj_Register();
  local_5c = 0xffffffff;
  local_84 = use_facet<std::ctype<char>>((locale *)(local_7c + 0x6c));
  std::string::string((string *)local_2c);
  sVar1 = local_64;
  if (local_75 == '\0') {
    local_5c = 1;
    local_8c = _M_extract<false>();
    this = extraout_ECX_01;
  }
  else {
    local_5c = 1;
    local_8c = _M_extract<true>();
    this = extraout_ECX;
  }
  local_90 = *(int *)(local_2c[0] + -0xc);
  if (local_90 != 0) {
    __alloca(sVar1);
    local_5c = 1;
    ctype<char>::widen((ctype<char> *)&local_90,(char *)local_84,extraout_EDX,
                       extraout_EDX + local_90);
    std::string::assign((string *)&local_90,param_9,(uint)&local_90);
    this = extraout_ECX_00;
  }
  local_5c = 0xffffffff;
  std::string::~string(this);
  __Unwind_SjLj_Unregister();
  return local_8c;
}

