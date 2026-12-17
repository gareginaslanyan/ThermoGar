// rea decompile_all
// name: std::__verify_grouping
// address: 0x45cdf0
// body: available
// range: 0x45cdf0-0x45ceec inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* std::__verify_grouping(char const*, unsigned int, std::string const&) */

bool std::__verify_grouping(char *param_1,uint param_2,string *param_3)

{
  int iVar1;
  uint *puVar2;
  char *pcVar3;
  char *pcVar4;
  string *in_ECX;
  string *extraout_ECX;
  string *extraout_ECX_00;
  string *this;
  string *extraout_ECX_01;
  bool local_1d;
  uint local_1c;
  bool local_15;
  uint local_14;
  uint local_10;
  uint local_c;
  uint local_8;
  
  iVar1 = string::size(in_ECX);
  local_8 = iVar1 - 1;
  local_10 = param_2 - 1;
  puVar2 = min<unsigned_int>(&local_8,&local_10);
  local_c = *puVar2;
  local_14 = local_8;
  local_1c = 0;
  local_15 = true;
  this = extraout_ECX;
  while ((local_1c < local_c && (local_15 != false))) {
    pcVar3 = (char *)string::operator[](this,(uint)param_3);
    pcVar4 = param_1 + local_1c;
    local_14 = local_14 - 1;
    local_1c = local_1c + 1;
    this = extraout_ECX_00;
    local_15 = *pcVar3 == *pcVar4;
  }
  while ((local_14 != 0 && (local_15 != false))) {
    pcVar3 = (char *)string::operator[](this,(uint)param_3);
    local_14 = local_14 - 1;
    this = extraout_ECX_01;
    local_15 = *pcVar3 == param_1[local_c];
  }
  pcVar3 = (char *)string::operator[](this,(uint)param_3);
  if (param_1[local_c] < *pcVar3) {
    local_1d = false;
  }
  else {
    local_1d = local_15;
  }
  return local_1d;
}

