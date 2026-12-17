// rea decompile_all
// name: std::ios::widen
// address: 0x48da0c
// body: available
// range: 0x48da0c-0x48dacd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* std::ios::widen(char) const */

int __thiscall std::ios::widen(ios *this,char param_1)

{
  int *piVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  undefined1 uVar7;
  undefined3 in_stack_00000005;
  byte in_stack_00000008;
  char local_11c [256];
  undefined1 local_1c [12];
  
  piVar1 = *(int **)(_param_1 + 0x7c);
  if (piVar1 == (int *)0x0) {
    __throw_bad_cast();
  }
  uVar3 = 0;
  if ((char)piVar1[7] != '\0') {
    return (int)*(char *)(in_stack_00000008 + 0x1d + (int)piVar1);
  }
  do {
    local_11c[uVar3] = (char)uVar3;
    uVar3 = uVar3 + 1;
    uVar7 = uVar3 == 0xff;
  } while (uVar3 < 0x100);
  (**(code **)(*piVar1 + 0x1c))(piVar1,local_11c,local_1c,(char *)((int)piVar1 + 0x1d));
  *(undefined1 *)(piVar1 + 7) = 1;
  iVar4 = 0x100;
  pcVar5 = local_11c;
  pcVar6 = (char *)((int)piVar1 + 0x1d);
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    uVar7 = *pcVar5 == *pcVar6;
    pcVar5 = pcVar5 + 1;
    pcVar6 = pcVar6 + 1;
  } while ((bool)uVar7);
  if (!(bool)uVar7) {
    *(undefined1 *)(piVar1 + 7) = 2;
  }
  cVar2 = (**(code **)(*piVar1 + 0x18))(piVar1,(int)(char)in_stack_00000008);
  return (int)cVar2;
}

