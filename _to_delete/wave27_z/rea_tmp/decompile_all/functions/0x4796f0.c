// rea decompile_all
// name: std::__convert_to_v<long_double>
// address: 0x4796f0
// body: available
// range: 0x4796f0-0x4797bb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* void std::__convert_to_v<long double>(char const*, long double&, std::_Ios_Iostate&, int* const&)
    */

void std::__convert_to_v<long_double>
               (char *param_1,longdouble *param_2,_Ios_Iostate *param_3,int **param_4)

{
  undefined4 uVar1;
  int *piVar2;
  int iVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  if (((byte)*param_3 & 4) != 0) {
    return;
  }
  uVar1 = setlocale(0,0);
  uVar1 = strdup(uVar1);
  setlocale(0,&DAT_004c4c9c);
  piVar2 = __errno();
  *piVar2 = 0;
  iVar3 = sscanf(param_1,&PTR_DAT_004c4ca4,&local_2c);
  piVar2 = __errno();
  if (((*piVar2 == 0x22) || (iVar3 == 0)) || (iVar3 == -1)) {
    *(uint *)param_3 = *(uint *)param_3 | 4;
  }
  else {
    *(undefined4 *)param_2 = local_2c;
    *(undefined4 *)((int)param_2 + 4) = local_28;
    *(undefined4 *)(param_2 + 1) = local_24;
  }
  setlocale(0,uVar1);
  free(uVar1);
  return;
}

