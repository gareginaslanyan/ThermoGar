// rea decompile_all
// name: std::filebuf::pbackfail
// address: 0x4a022c
// body: available
// range: 0x4a022c-0x4a0352 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004a033b) */
/* std::filebuf::pbackfail(int) */

uint __thiscall std::filebuf::pbackfail(filebuf *this,int param_1)

{
  char cVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 *puVar4;
  undefined1 uStack00000008;
  int local_1c;
  int local_18;
  
  uVar3 = 0xffffffff;
  if (((*(byte *)(param_1 + 0x30) & 8) != 0) && (*(char *)(param_1 + 0x4a) == '\0')) {
    cVar1 = *(char *)(param_1 + 0x54);
    uVar3 = *(uint *)(param_1 + 8);
    if (*(uint *)(param_1 + 4) < uVar3) {
      *(uint *)(param_1 + 8) = uVar3 - 1;
      uVar3 = (uint)*(byte *)(uVar3 - 1);
    }
    else {
      (**(code **)(*(int *)param_1 + 0x10))(&local_1c,param_1,0xffffffff,0xffffffff,1,0x18);
      if (local_1c == -1 && local_18 == -1) {
        return 0xffffffff;
      }
      uVar3 = (**(code **)(*(int *)param_1 + 0x24))(param_1);
      if (uVar3 == 0xffffffff) {
        return 0xffffffff;
      }
    }
    if (_uStack00000008 == 0xffffffff) {
      uVar3 = 0;
    }
    else {
      if (_uStack00000008 != uVar3) {
        if (cVar1 != '\0') {
          return 0xffffffff;
        }
        if (*(char *)(param_1 + 0x54) == '\0') {
          *(undefined1 *)(param_1 + 0x54) = 1;
          *(undefined4 *)(param_1 + 0x4c) = *(undefined4 *)(param_1 + 8);
          uVar2 = *(undefined4 *)(param_1 + 0xc);
          *(int *)(param_1 + 0xc) = param_1 + 0x4c;
          *(undefined4 *)(param_1 + 0x50) = uVar2;
          puVar4 = (undefined1 *)(param_1 + 0x4b);
          *(undefined1 **)(param_1 + 4) = puVar4;
          *(undefined1 **)(param_1 + 8) = puVar4;
        }
        else {
          puVar4 = *(undefined1 **)(param_1 + 8);
        }
        *(undefined1 *)(param_1 + 0x49) = 1;
        *puVar4 = uStack00000008;
      }
      uVar3 = _uStack00000008;
    }
  }
  return uVar3;
}

