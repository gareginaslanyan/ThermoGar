// rea decompile_all
// name: setPhases_S
// address: 0x46da48
// body: available
// range: 0x46da48-0x46db22 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* setPhases_S(std::string*, int) */

void __thiscall setPhases_S(void *this,string *param_1,int param_2)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  string *this_00;
  string *extraout_ECX;
  int local_c;
  
  for (local_c = 1; local_c <= param_2; local_c = local_c + 1) {
    uVar2 = std::string::c_str(this);
    iVar3 = strlen(uVar2);
    uVar2 = malloc(iVar3 + 1);
    (&_phase_name_in)[local_c] = uVar2;
    uVar2 = std::string::c_str(this_00);
    strcpy((&_phase_name_in)[local_c],uVar2);
    bVar1 = std::operator==(param_1 + local_c * 4 + -4,"LIQUID");
    if (bVar1) {
      __phase_liquid_in = local_c;
    }
    (&_exist)[local_c] = 0;
    (&_dormant)[local_c] = 0;
    (&_stop_when_present)[local_c] = 0;
    this = extraout_ECX;
  }
  _npha = param_2;
  _dormant_flag = 0;
  return;
}

