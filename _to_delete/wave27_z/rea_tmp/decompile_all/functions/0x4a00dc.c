// rea decompile_all
// name: std::filebuf::overflow
// address: 0x4a00dc
// body: available
// range: 0x4a00dc-0x4a01b7 inclusive
// range: 0x4a01bc-0x4a0229 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::filebuf::overflow(int) */

int __thiscall std::filebuf::overflow(filebuf *this,int param_1)

{
  char cVar1;
  filebuf *this_00;
  undefined1 *puVar2;
  int iVar3;
  bool bVar4;
  undefined1 uStack00000008;
  undefined1 local_d;
  
  bVar4 = _uStack00000008 == -1;
  this_00 = (filebuf *)CONCAT31((int3)((uint)this >> 8),bVar4);
  iVar3 = -1;
  if (((*(byte *)(param_1 + 0x30) & 0x10) != 0) && (*(char *)(param_1 + 0x49) == '\0')) {
    puVar2 = *(undefined1 **)(param_1 + 0x10);
    if (puVar2 < *(undefined1 **)(param_1 + 0x14)) {
      if (!bVar4) {
        **(undefined1 **)(param_1 + 0x14) = uStack00000008;
        puVar2 = *(undefined1 **)(param_1 + 0x10);
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      }
      cVar1 = _M_convert_to_external(this_00,(char *)param_1,(int)puVar2);
      if (cVar1 == '\0') {
        return -1;
      }
      iVar3 = *(int *)(param_1 + 0x40);
      *(int *)(param_1 + 4) = iVar3;
      *(int *)(param_1 + 8) = iVar3;
      *(int *)(param_1 + 0xc) = iVar3;
      if (((*(byte *)(param_1 + 0x30) & 0x10) == 0) || (*(uint *)(param_1 + 0x44) < 2)) {
        *(undefined4 *)(param_1 + 0x14) = 0;
        *(undefined4 *)(param_1 + 0x10) = 0;
        *(undefined4 *)(param_1 + 0x18) = 0;
      }
      else {
        *(int *)(param_1 + 0x14) = iVar3;
        *(int *)(param_1 + 0x10) = iVar3;
        *(uint *)(param_1 + 0x18) = iVar3 + -1 + *(uint *)(param_1 + 0x44);
      }
    }
    else if (*(uint *)(param_1 + 0x44) < 2) {
      local_d = uStack00000008;
      if ((!bVar4) &&
         (cVar1 = _M_convert_to_external(this_00,(char *)param_1,(int)&local_d), cVar1 == '\0')) {
        return -1;
      }
      *(undefined1 *)(param_1 + 0x4a) = 1;
    }
    else {
      *(undefined1 *)(param_1 + 0x4a) = 1;
      puVar2 = *(undefined1 **)(param_1 + 0x40);
      *(undefined1 **)(param_1 + 4) = puVar2;
      *(undefined1 **)(param_1 + 8) = puVar2;
      *(undefined1 **)(param_1 + 0xc) = puVar2;
      *(undefined1 **)(param_1 + 0x14) = puVar2;
      *(undefined1 **)(param_1 + 0x10) = puVar2;
      *(undefined1 **)(param_1 + 0x18) = puVar2 + (*(uint *)(param_1 + 0x44) - 1);
      if (!bVar4) {
        *puVar2 = uStack00000008;
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      }
    }
    if (_uStack00000008 == -1) {
      _uStack00000008 = 0;
    }
    iVar3 = _uStack00000008;
  }
  return iVar3;
}

