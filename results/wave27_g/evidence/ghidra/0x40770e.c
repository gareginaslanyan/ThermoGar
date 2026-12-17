// rea decompile_all
// name: calculateDiffusionP
// address: 0x40770e
// body: available
// range: 0x40770e-0x40781e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* calculateDiffusionP(double) */

float10 __cdecl calculateDiffusionP(double param_1)

{
  double dVar1;
  float10 fVar2;
  float10 fVar3;
  
  __Cr_1 = __Cr;
  fVar2 = std::__cmath_power<double>((double)((float)__Ni * 0.5),3);
  __Ni_1 = (double)fVar2;
  __C_1 = __C;
  if (1.0 < __Cr_1) {
    __Cr_1 = 1.0;
  }
  if (4.0 < __Ni_1) {
    __Ni_1 = 4.0;
  }
  __CrNiC = __Ni_1 * 0.01 * __Cr_1 * __C;
  fVar2 = exp(115137.0 / (param_1 * 8.3144));
  dVar1 = (__Mo + __Mo + __Cr + __W) * 0.015 + __CrNiC;
  fVar3 = exp(154911.6 / (param_1 * 8.3144));
  return ((float10)1.0 / (fVar3 * (float10)dVar1 + (float10)(double)fVar2)) /
         (float10)__dBoronEffectP;
}

