// rea decompile_all
// name: gMag
// address: 0x41521c
// body: available
// range: 0x41521c-0x4153bd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* gMag(double, double, double, double) */

float10 __cdecl gMag(double param_1,double param_2,double param_3,double param_4)

{
  double dVar1;
  double dVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  double local_14;
  
  dVar1 = param_3 / param_1;
  dVar2 = (1.0 / param_4 - 1.0) * 0.7318935837245696 + 0.46044444444444443;
  if (dVar1 <= 1.0) {
    fVar5 = (float10)pow(dVar1,0x4008000000000000);
    fVar3 = (float10)pow(dVar1,0x4022000000000000);
    fVar4 = (float10)pow(dVar1,0x402e000000000000);
    fVar5 = (float10)1 -
            (float10)(1.0 / dVar2) *
            ((fVar4 / (float10)600.0 +
             (float10)(double)((float10)(double)(fVar5 / (float10)6.0) + fVar3 / (float10)135.0)) *
             (float10)((1.0 / param_4 - 1.0) * 0.9537223340040242) +
            (float10)(((1.0 / dVar1) * 79.0) / (param_4 * 140.0)));
  }
  else {
    fVar5 = (float10)pow(dVar1,0xc014000000000000);
    fVar3 = (float10)pow(dVar1,0xc02e000000000000);
    fVar4 = (float10)pow(dVar1,0xc039000000000000);
    fVar5 = -(fVar4 / (float10)1500.0 +
             (float10)(double)((float10)(double)(fVar5 / (float10)10.0) + fVar3 / (float10)315.0)) /
            (float10)dVar2;
  }
  local_14 = (double)fVar5;
  fVar5 = (float10)log(param_2 + 1.0);
  return (float10)(double)(fVar5 * (float10)(param_3 * 8.31451) * (float10)local_14);
}

