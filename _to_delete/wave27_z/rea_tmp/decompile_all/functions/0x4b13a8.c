// rea decompile_all
// name: std::__copy_streambufs<char,std::char_traits<char>>
// address: 0x4b13a8
// body: available
// range: 0x4b13a8-0x4b1479 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* int std::__copy_streambufs<char, std::char_traits<char> >(std::streambuf*, std::streambuf*) */

int std::__copy_streambufs<char,std::char_traits<char>>(streambuf *param_1,streambuf *param_2)

{
  byte *pbVar1;
  uint uVar2;
  uint uVar3;
  int local_14;
  
  local_14 = 0;
  if (*(byte **)(param_1 + 0xc) <= *(byte **)(param_1 + 8)) goto LAB_004b1444;
  uVar2 = (uint)**(byte **)(param_1 + 8);
  do {
    if (uVar2 == 0xffffffff) {
      return local_14;
    }
    while( true ) {
      uVar3 = *(int *)(param_1 + 0xc) - *(int *)(param_1 + 8);
      if (1 < uVar3) break;
      if (*(undefined1 **)(param_2 + 0x14) < *(undefined1 **)(param_2 + 0x18)) {
        **(undefined1 **)(param_2 + 0x14) = (char)uVar2;
        uVar2 = uVar2 & 0xff;
        *(int *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + 1;
      }
      else {
        uVar2 = (**(code **)(*(int *)param_2 + 0x34))(param_2,uVar2 & 0xff);
      }
      if (uVar2 == 0xffffffff) {
        return local_14;
      }
      local_14 = local_14 + 1;
      uVar2 = 0xffffffff;
      pbVar1 = *(byte **)(param_1 + 8);
      if (pbVar1 < *(byte **)(param_1 + 0xc)) {
        uVar3 = (uint)*pbVar1;
        *(byte **)(param_1 + 8) = pbVar1 + 1;
      }
      else {
        uVar3 = (**(code **)(*(int *)param_1 + 0x28))(param_1);
      }
      if (uVar3 != 0xffffffff) {
        if (*(byte **)(param_1 + 8) < *(byte **)(param_1 + 0xc)) {
          uVar2 = (uint)**(byte **)(param_1 + 8);
        }
        else {
          uVar2 = (**(code **)(*(int *)param_1 + 0x24))(param_1);
        }
      }
      if (uVar2 == 0xffffffff) {
        return local_14;
      }
    }
    uVar2 = (**(code **)(*(int *)param_2 + 0x30))(param_2,*(int *)(param_1 + 8),uVar3);
    *(uint *)(param_1 + 8) = *(int *)(param_1 + 8) + uVar2;
    local_14 = local_14 + uVar2;
    if (uVar2 < uVar3) {
      return local_14;
    }
LAB_004b1444:
    uVar2 = (**(code **)(*(int *)param_1 + 0x24))(param_1);
  } while( true );
}

