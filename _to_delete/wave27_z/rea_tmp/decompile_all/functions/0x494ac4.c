// rea decompile_all
// name: std::istream::sentry::sentry
// address: 0x494ac4
// body: available
// range: 0x494ac4-0x494bd0 inclusive
// range: 0x494bd4-0x494c18 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::istream::sentry::sentry(std::istream&, bool) */

void __thiscall std::istream::sentry::sentry(sentry *this,istream *param_1,bool param_2)

{
  int *piVar1;
  byte *pbVar2;
  ostream *poVar3;
  uint uVar4;
  ios *piVar5;
  uint uVar6;
  int iVar7;
  undefined3 in_stack_00000009;
  char in_stack_0000000c;
  uint local_18;
  
  local_18 = 0;
  *param_1 = (istream)0x0;
  iVar7 = *_param_2;
  poVar3 = (ostream *)((int)_param_2 + (int)*(ostream **)(iVar7 + -0xc));
  if (*(int *)(poVar3 + 0x14) == 0) {
    if (*(int *)(poVar3 + 0x70) != 0) {
      ostream::flush(*(ostream **)(iVar7 + -0xc));
      iVar7 = *_param_2;
    }
    if ((in_stack_0000000c == '\0') &&
       ((*(byte *)((int)_param_2 + *(int *)(iVar7 + -0xc) + 0xd) & 0x10) != 0)) {
      piVar1 = *(int **)((int)_param_2 + *(int *)(iVar7 + -0xc) + 0x78);
      if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
        uVar4 = (uint)*(byte *)piVar1[2];
      }
      else {
        uVar4 = (**(code **)(*piVar1 + 0x24))(piVar1);
        iVar7 = *_param_2;
      }
      iVar7 = *(int *)((int)_param_2 + *(int *)(iVar7 + -0xc) + 0x7c);
      if (iVar7 == 0) {
        __throw_bad_cast();
      }
      while (uVar4 != 0xffffffff) {
        if ((*(byte *)(*(int *)(iVar7 + 0x18) + (uVar4 & 0xff) * 2) & 8) == 0) goto LAB_00494b92;
        pbVar2 = (byte *)piVar1[2];
        uVar4 = 0xffffffff;
        if (pbVar2 < (byte *)piVar1[3]) {
          uVar6 = (uint)*pbVar2;
          piVar1[2] = (int)(pbVar2 + 1);
        }
        else {
          uVar6 = (**(code **)(*piVar1 + 0x28))(piVar1);
        }
        if (uVar6 != 0xffffffff) {
          if ((byte *)piVar1[2] < (byte *)piVar1[3]) {
            uVar4 = (uint)*(byte *)piVar1[2];
          }
          else {
            uVar4 = (**(code **)(*piVar1 + 0x24))(piVar1);
          }
        }
      }
      local_18 = 2;
LAB_00494b92:
      iVar7 = *_param_2;
    }
  }
  if ((*(int *)((int)_param_2 + *(int *)(iVar7 + -0xc) + 0x14) == 0) && (local_18 == 0)) {
    *param_1 = (istream)0x1;
    return;
  }
  piVar5 = (ios *)((int)_param_2 + (int)*(ios **)(iVar7 + -0xc));
  ios::clear(*(ios **)(iVar7 + -0xc),piVar5,local_18 | 4 | *(uint *)(piVar5 + 0x14));
  return;
}

