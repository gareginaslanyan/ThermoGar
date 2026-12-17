// rea decompile_all
// name: std::istream::ignore
// address: 0x4947b4
// body: available
// range: 0x4947b4-0x4948f1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::ignore(int, int) */

int __thiscall std::istream::ignore(istream *this,int param_1,int param_2)

{
  int *piVar1;
  byte *pbVar2;
  sentry *this_00;
  uint in_stack_0000000c;
  undefined1 auStackY_fc [128];
  uint local_5c;
  istream local_45 [5];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = auStackY_fc + 0x80;
  local_2c = ___gxx_personality_sj0;
  local_28 = &PTR_DAT_004b8ff8;
  local_20 = &DAT_004948f2;
  __Unwind_SjLj_Register();
  *(undefined4 *)(param_1 + 4) = 0;
  local_40 = 0xffffffff;
  sentry::sentry(this_00,local_45,SUB41(param_1,0));
  if ((local_45[0] != (istream)0x0) && (0 < param_2)) {
    piVar1 = *(int **)(*(int *)(*(int *)param_1 + -0xc) + param_1 + 0x78);
    if (param_2 != 0x7fffffff) {
      param_2 = param_2 + -1;
    }
    while (*(int *)(param_1 + 4) <= param_2) {
      pbVar2 = (byte *)piVar1[2];
      if (pbVar2 < (byte *)piVar1[3]) {
        local_5c = (uint)*pbVar2;
        piVar1[2] = (int)(pbVar2 + 1);
      }
      else {
        local_40 = 2;
        local_5c = (**(code **)(*piVar1 + 0x28))();
      }
      if ((local_5c == 0xffffffff) ||
         (*(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1, local_5c == in_stack_0000000c)) break;
    }
    if (local_5c == 0xffffffff) {
      local_40 = 0xffffffff;
      ios::clear();
    }
  }
  __Unwind_SjLj_Unregister();
  return param_1;
}

