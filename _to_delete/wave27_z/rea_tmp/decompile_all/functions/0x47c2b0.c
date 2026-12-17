// rea decompile_all
// name: ___divdi3
// address: 0x47c2b0
// body: available
// range: 0x47c2b0-0x47c31d inclusive
// range: 0x47c320-0x47c404 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 ___divdi3(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  byte bVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  byte local_24;
  uint local_1c;
  uint local_14;
  
  local_14 = 0;
  if ((int)param_2 < 0) {
    local_14 = 0xffffffff;
    bVar9 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(param_2 + bVar9);
  }
  if ((int)param_4 < 0) {
    local_14 = ~local_14;
    bVar9 = param_3 != 0;
    param_3 = -param_3;
    param_4 = -(param_4 + bVar9);
  }
  if (param_4 == 0) {
    if (param_3 <= param_2) {
      if (param_3 == 0) {
        param_3 = 1 / 0;
      }
      local_1c = param_2 / param_3;
      iVar6 = (int)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) /
                   (ulonglong)param_3);
      goto LAB_0047c2fe;
    }
    iVar6 = (int)(CONCAT44(param_2,param_1) / (ulonglong)param_3);
  }
  else {
    local_1c = 0;
    iVar6 = 0;
    if (param_2 < param_4) goto LAB_0047c2fe;
    uVar7 = 0x1f;
    if (param_4 != 0) {
      for (; param_4 >> uVar7 == 0; uVar7 = uVar7 - 1) {
      }
    }
    if ((uVar7 ^ 0x1f) == 0) {
      iVar6 = 1;
      if (param_2 <= param_4 && param_1 < param_3) {
        iVar6 = 0;
      }
    }
    else {
      bVar5 = (byte)(uVar7 ^ 0x1f);
      local_24 = 0x20 - bVar5;
      uVar1 = (ulonglong)(param_4 << (bVar5 & 0x1f) | param_3 >> (local_24 & 0x1f));
      uVar2 = CONCAT44(param_2 >> (local_24 & 0x1f),
                       param_2 << (bVar5 & 0x1f) | param_1 >> (local_24 & 0x1f));
      uVar3 = uVar2 / uVar1;
      iVar6 = (int)uVar3;
      uVar7 = (uint)(uVar2 % uVar1);
      lVar4 = (uVar3 & 0xffffffff) * (ulonglong)(param_3 << (bVar5 & 0x1f));
      uVar8 = (uint)((ulonglong)lVar4 >> 0x20);
      if ((uVar7 < uVar8) || (uVar8 == uVar7 && param_1 << (bVar5 & 0x1f) < (uint)lVar4)) {
        iVar6 = iVar6 + -1;
      }
    }
  }
  local_1c = 0;
LAB_0047c2fe:
  if (local_14 != 0) {
    bVar9 = iVar6 != 0;
    iVar6 = -iVar6;
    local_1c = -(local_1c + bVar9);
  }
  return CONCAT44(local_1c,iVar6);
}

