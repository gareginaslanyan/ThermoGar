// rea decompile_all
// name: std::__convert_to_v<float>
// address: 0x479550
// body: available
// range: 0x479550-0x479626 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* void std::__convert_to_v<float>(char const*, float&, std::_Ios_Iostate&, int* const&) */

void std::__convert_to_v<float>(char *param_1,float *param_2,_Ios_Iostate *param_3,int **param_4)

{
  float fVar1;
  undefined4 uVar2;
  int *piVar3;
  float10 fVar4;
  char *local_18;
  float local_14;
  
  if (((byte)*param_3 & 4) != 0) {
    return;
  }
  uVar2 = setlocale(0,0);
  uVar2 = strdup(uVar2);
  setlocale(0,&DAT_004c4c9c);
  piVar3 = __errno();
  *piVar3 = 0;
  fVar4 = (float10)strtod(param_1,&local_18);
  fVar1 = (float)fVar4;
  local_14 = fVar1;
  if ((float10)3.4028235e+38 < ABS(fVar4)) {
    piVar3 = __errno();
    *piVar3 = 0x22;
  }
  if (local_18 != param_1) {
    piVar3 = __errno();
    if (*piVar3 != 0x22) {
      *param_2 = fVar1;
      goto LAB_004795f0;
    }
  }
  *(uint *)param_3 = *(uint *)param_3 | 4;
LAB_004795f0:
  setlocale(0,uVar2);
  free(uVar2);
  return;
}

