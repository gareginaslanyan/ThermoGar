// rea decompile_all
// name: std::streambuf::xsgetn
// address: 0x4a395c
// body: available
// range: 0x4a395c-0x4a39e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::streambuf::xsgetn(char*, int) */

int __thiscall std::streambuf::xsgetn(streambuf *this,char *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  int iVar4;
  undefined1 *puVar5;
  int in_stack_0000000c;
  uint local_18;
  uint local_14;
  
  iVar4 = 0;
  if (0 < in_stack_0000000c) {
    iVar4 = 0;
    do {
      local_14 = *(int *)(param_1 + 0xc) - *(int *)(param_1 + 8);
      puVar5 = (undefined1 *)param_2;
      if (local_14 != 0) {
        puVar3 = &local_18;
        local_18 = in_stack_0000000c - iVar4;
        if (local_14 <= (uint)(in_stack_0000000c - iVar4)) {
          puVar3 = &local_14;
        }
        uVar1 = *puVar3;
        iVar4 = iVar4 + uVar1;
        puVar5 = (undefined1 *)(param_2 + uVar1);
        memcpy(param_2,*(int *)(param_1 + 8),uVar1);
        *(uint *)(param_1 + 8) = *(int *)(param_1 + 8) + uVar1;
      }
      if (in_stack_0000000c <= iVar4) {
        return iVar4;
      }
      iVar2 = (**(code **)(*(int *)param_1 + 0x28))(param_1);
      if (iVar2 == -1) {
        return iVar4;
      }
      iVar4 = iVar4 + 1;
      param_2 = (int)(puVar5 + 1);
      *puVar5 = (char)iVar2;
    } while (iVar4 < in_stack_0000000c);
  }
  return iVar4;
}

