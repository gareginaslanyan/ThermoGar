// rea decompile_all
// name: ys_to_ts
// address: 0x405fd4
// body: available
// range: 0x405fd4-0x4060ba inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ys_to_ts(double, double) */

float10 __cdecl ys_to_ts(double param_1,double param_2)

{
  float10 fVar1;
  float10 fVar2;
  double local_1c;
  
  fVar1 = (float10)exp(__coefB * param_1);
  local_1c = ((param_2 - 298.15) * (param_2 - 298.15) * __coefE + (param_2 - 298.15) * __coefD + 1.0
             ) * (double)(fVar1 * (float10)__coefA);
  if (param_2 < 298.15) {
    local_1c = (double)(fVar1 * (float10)__coefA);
  }
  if (local_1c < 0.0001) {
    local_1c = 0.0001;
  }
  fVar1 = (float10)pow(0x4044000000000000,local_1c);
  fVar2 = (float10)pow((local_1c * 12.5) / (1.0 - local_1c),local_1c);
  return (float10)(double)(fVar2 * (float10)(double)((float10)((1.0 - local_1c) * param_1) * fVar1))
  ;
}

