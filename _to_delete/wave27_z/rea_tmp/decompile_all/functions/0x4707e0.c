// rea decompile_all
// name: ___cxa_begin_catch
// address: 0x4707e0
// body: available
// range: 0x4707e0-0x47089d inclusive
// range: 0x4708a0-0x4708b6 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4708b2 to 0x4726c0 std::terminate (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int ___cxa_begin_catch(int *param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined1 *local_5c [5];
  int local_48;
  undefined1 local_44 [4];
  undefined4 local_40;
  code *local_2c;
  undefined **local_28;
  undefined1 *local_24;
  undefined *local_20;
  undefined1 *local_1c;
  undefined1 auStack_18 [8];
  
  local_24 = auStack_18 + 8;
  local_1c = (undefined1 *)local_5c;
  local_5c[0] = local_44;
  local_2c = ___gxx_personality_sj0;
  local_28 = &_gcc_except_table;
  local_20 = &DAT_004708b7;
  __Unwind_SjLj_Register();
  piVar3 = (int *)___cxa_get_globals();
  piVar1 = (int *)*piVar3;
  piVar4 = param_1 + -0xc;
  if (param_1[1] == 0x474e5543 && *param_1 == 0x432b2b00) {
    iVar2 = param_1[-7];
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    else {
      piVar3[1] = piVar3[1] + -1;
    }
    param_1[-7] = iVar2 + 1;
    if (piVar4 != piVar1) {
      param_1[-8] = (int)piVar1;
      *piVar3 = (int)piVar4;
    }
    local_48 = param_1[-2];
    local_5c[0] = local_44;
    __Unwind_SjLj_Unregister();
    return local_48;
  }
  if (piVar1 != (int *)0x0) {
    local_40 = 1;
                    /* WARNING: Subroutine does not return */
    std::terminate();
  }
  *piVar3 = (int)piVar4;
  local_5c[0] = local_44;
  local_48 = 0;
  __Unwind_SjLj_Unregister();
  return local_48;
}

