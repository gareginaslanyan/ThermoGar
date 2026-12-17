// rea decompile_all
// name: std::operator+
// address: 0x4b6978
// body: available
// range: 0x4b6978-0x4b6a79 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::string std::TEMPNAMEPLACEHOLDERVALUE(char, std::string const&) */

string * std::operator+(char param_1,string *param_2)

{
  string *this;
  undefined3 in_stack_00000005;
  string *in_stack_0000000c;
  string local_64;
  
  __Unwind_SjLj_Register();
  *(undefined **)_param_1 = &DAT_004bd51c;
  string::reserve(_param_1,(uint)_param_1);
  this = *(string **)(*(int *)_param_1 + -0xc);
  if (this == (string *)0x3ffffffc) {
    __throw_length_error("basic_string::_M_replace_aux");
  }
  string::_M_mutate(this,(uint)_param_1,(uint)this,0);
  local_64 = SUB41(param_2,0);
  this[*(int *)_param_1] = local_64;
  string::append(in_stack_0000000c,_param_1);
  __Unwind_SjLj_Unregister();
  return _param_1;
}

