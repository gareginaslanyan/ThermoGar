// rea decompile_all
// name: ___umoddi3
// address: 0x47bfa0
// body: available
// range: 0x47bfa0-0x47c01d inclusive
// range: 0x47c020-0x47c08e inclusive
// range: 0x47c090-0x47c172 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 ___umoddi3(uint param_1,uint param_2,uint param_3,uint param_4)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  undefined1 uStack00000000;
  uint local_38;
  byte local_34;
  byte local_30;
  uint local_2c;
  uint local_24;
  uint local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  local_2c = param_1;
  local_38 = param_2;
  if (param_4 == 0) {
    if (param_2 < param_3) {
      local_24 = (uint)(CONCAT44(param_2,param_1) % (ulonglong)param_3);
    }
    else {
      if (param_3 == 0) {
        param_3 = 1 / 0;
      }
      local_24 = (uint)(((ulonglong)param_2 % (ulonglong)param_3 << 0x20 | (ulonglong)param_1) %
                       (ulonglong)param_3);
    }
    if (&uStack00000000 != (undefined1 *)0x1c) {
      local_20 = 0;
LAB_0047c001:
      return CONCAT44(local_20,local_24);
    }
  }
  else {
    if (param_2 < param_4) {
      local_24 = param_1;
LAB_0047c02b:
      return CONCAT44(param_2,local_24);
    }
    uVar3 = 0x1f;
    if (param_4 != 0) {
      for (; param_4 >> uVar3 == 0; uVar3 = uVar3 - 1) {
      }
    }
    if ((uVar3 ^ 0x1f) == 0) {
      if (param_4 < param_2 || param_3 <= param_1) {
        local_2c = param_1 - param_3;
        local_38 = (param_2 - param_4) - (uint)(param_1 < param_3);
      }
      if (&uStack00000000 != (undefined1 *)0x1c) {
        local_24 = local_2c;
        param_2 = local_38;
        goto LAB_0047c02b;
      }
    }
    else {
      local_34 = (byte)(uVar3 ^ 0x1f);
      local_30 = 0x20 - local_34;
      uVar3 = param_4 << (local_34 & 0x1f) | param_3 >> (local_30 & 0x1f);
      param_3 = param_3 << (local_34 & 0x1f);
      uVar1 = CONCAT44(param_2 >> (local_30 & 0x1f),
                       param_2 << (local_34 & 0x1f) | param_1 >> (local_30 & 0x1f));
      uVar4 = (uint)(uVar1 % (ulonglong)uVar3);
      param_1 = param_1 << (local_34 & 0x1f);
      lVar2 = (uVar1 / uVar3 & 0xffffffff) * (ulonglong)param_3;
      uVar5 = (uint)((ulonglong)lVar2 >> 0x20);
      if ((uVar4 < uVar5) || (uVar5 == uVar4 && param_1 < (uint)lVar2)) {
        lVar2 = lVar2 - CONCAT44(uVar3,param_3);
      }
      if (&uStack00000000 != (undefined1 *)0x1c) {
        local_20 = (uVar4 - (int)((ulonglong)lVar2 >> 0x20)) - (uint)(param_1 < (uint)lVar2);
        local_24 = local_20 << (local_30 & 0x1f) | param_1 - (uint)lVar2 >> (local_34 & 0x1f);
        local_20 = local_20 >> (local_34 & 0x1f);
        goto LAB_0047c001;
      }
    }
  }
  return CONCAT44(local_18,local_1c);
}

