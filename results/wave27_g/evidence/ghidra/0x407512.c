// rea decompile_all
// name: calculateDiffusionF
// address: 0x407512
// body: available
// range: 0x407512-0x40770c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* calculateDiffusionF(double) */

float10 __cdecl calculateDiffusionF(double param_1)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = std::__cmath_power<double>
                    ((double)(((float)__Cr * 5.0 * (float)__Ni * (float)__C) / 2.5),5);
  fVar1 = pow(10.0,(double)((float10)1 - fVar1));
  __extra = (double)(((float10)1 - fVar1 / (float10)10.0) * (float10)4000.0);
  fVar1 = std::__cmath_power<double>((__Cr * 0.5 + __Cr * __Mo * 0.3) / 2.5,5);
  fVar1 = pow(10.0,(double)((float10)1 - fVar1));
  __extra = (double)(((float10)1 - fVar1 / (float10)10.0) * (float10)5000.0 + (float10)__extra);
  fVar1 = std::__cmath_power<double>(((__Cr * 0.175 + __Mo + __W) * 0.5) / 2.5,5);
  fVar1 = pow(10.0,(double)((float10)1 - fVar1));
  __extra = (double)(((float10)1 - fVar1 / (float10)10.0) * (float10)7500.0 + (float10)__extra);
  fVar1 = std::__cmath_power<double>((double)(((float)__Mn * 5.0 * (float)__Mo) / 2.5),5);
  fVar1 = pow(10.0,(double)((float10)1 - fVar1));
  fVar1 = ((float10)1 - fVar1 / (float10)10.0) * (float10)7000.0 + (float10)__extra;
  __extra = (double)fVar1;
  fVar2 = std::__cmath_power<double>((double)((float)__sum_elements / 2.5),5);
  fVar2 = pow(10.0,(double)((float10)1 - fVar2));
  fVar1 = exp((double)((((float10)(-23500.0 - (float)fVar1) -
                        ((float10)1 - fVar2 / (float10)10.0) * (float10)7500.0) * (float10)4.1868) /
                      ((float10)param_1 * (float10)8.3144)));
  return fVar1 / (float10)__dBoronEffectF;
}

