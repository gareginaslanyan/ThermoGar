// rea decompile_all
// name: read_encoded_value_with_base
// address: 0x46ed50
// body: available
// range: 0x46ed50-0x46ed79 inclusive
// range: 0x46ed80-0x46edac inclusive
// range: 0x46edb0-0x46edce inclusive
// range: 0x46edd0-0x46ee18 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x46edd7 to 0x47c740 abort (external=false, thunk=false, hasNoReturn=true); fallthrough is excluded by Ghidra's flow model. This records Ghidra's FunctionManager flag, not an independent verification that the callee cannot return.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* read_encoded_value_with_base(unsigned char, unsigned int, unsigned char const*, unsigned int*) */

ushort * __fastcall
read_encoded_value_with_base(uchar param_1,uint param_2,uchar *param_3,uint *param_4)

{
  byte in_AL;
  undefined4 *puVar1;
  ushort *puVar2;
  undefined3 in_register_00000005;
  ushort *puVar3;
  undefined4 *local_18;
  undefined4 *local_14;
  
  puVar3 = (ushort *)CONCAT31(in_register_00000005,param_1);
  if (in_AL == 0x50) {
    puVar1 = (undefined4 *)((int)puVar3 + 3U & 0xfffffffc);
    *(undefined4 *)param_3 = *puVar1;
    return (ushort *)(puVar1 + 1);
  }
  switch(in_AL & 0xf) {
  case 0:
  case 3:
  case 0xb:
    local_18 = *(undefined4 **)puVar3;
    puVar2 = puVar3 + 2;
    break;
  case 1:
    puVar2 = (ushort *)read_uleb128((uchar *)puVar3,(uint *)&local_14);
    local_18 = local_14;
    break;
  case 2:
    local_18 = (undefined4 *)(uint)*puVar3;
    puVar2 = puVar3 + 1;
    break;
  case 4:
  case 0xc:
    local_18 = *(undefined4 **)puVar3;
    puVar2 = puVar3 + 4;
    break;
  default:
                    /* WARNING: Subroutine does not return */
    abort();
  case 9:
    puVar2 = (ushort *)read_sleb128((uchar *)puVar3,(int *)&local_18);
    break;
  case 10:
    local_18 = (undefined4 *)(int)(short)*puVar3;
    puVar2 = puVar3 + 1;
  }
  if (local_18 != (undefined4 *)0x0) {
    if ((in_AL & 0x70) != 0x10) {
      puVar3 = (ushort *)param_2;
    }
    local_18 = (undefined4 *)((int)local_18 + (int)puVar3);
    if ((char)in_AL < '\0') {
      local_18 = (undefined4 *)*local_18;
    }
  }
  *(undefined4 **)param_3 = local_18;
  return puVar2;
}

