// rea decompile_all
// name: Newton
// address: 0x4051d8
// body: available
// range: 0x4051d8-0x4052e3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* Newton(double (*)(double, double), double, double, double, int*, bool, double) */

float10 __cdecl
Newton(_func_double_double_double *param_1,double param_2,double param_3,double param_4,int *param_5
      ,bool param_6,double param_7)

{
  double dVar1;
  double dVar2;
  float10 fVar3;
  float10 fVar4;
  undefined4 in_stack_00000008;
  undefined3 in_stack_00000029;
  int local_28;
  double local_1c;
  
  local_28 = 0;
  *param_4._4_4_ = 0;
  local_1c = (double)CONCAT44(param_3._0_4_,param_2._4_4_);
  do {
    dVar2 = local_1c;
    local_28 = local_28 + 1;
    fVar3 = (float10)(*param_1)(local_1c * 1.01,(double)CONCAT44(param_7._0_4_,_param_6));
    fVar4 = (float10)(*param_1)(local_1c * 0.99,(double)CONCAT44(param_7._0_4_,_param_6));
    dVar1 = (double)(((float10)(double)fVar3 - fVar4) / ((float10)0.02 * (float10)local_1c));
    if (local_28 < 0x3e9) {
      if (dVar1 == 0.0) {
        *param_4._4_4_ = 1;
      }
      else {
        fVar3 = (float10)(*param_1)(local_1c,(double)CONCAT44(param_7._0_4_,_param_6));
        local_1c = (double)((float10)local_1c -
                           (fVar3 - (float10)(double)CONCAT44(param_2._0_4_,in_stack_00000008)) /
                           (float10)dVar1);
        if (((char)param_5 != '\0') && (local_1c <= 0.0)) {
          local_1c = 0.1;
        }
      }
    }
    else {
      *param_4._4_4_ = 1;
    }
  } while ((*param_4._4_4_ == 0) &&
          ((double)CONCAT44(param_4._0_4_,param_3._4_4_) <= ABS(local_1c - dVar2)));
  return (float10)local_1c;
}

