// rea decompile_all
// name: std::__int_to_char<char,unsigned_long_long>
// address: 0x4b0ce8
// body: available
// range: 0x4b0ce8-0x4b0e3d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* int std::__int_to_char<char, unsigned long long>(char*, unsigned long long, char const*,
   std::_Ios_Fmtflags, bool) */

int std::__int_to_char<char,unsigned_long_long>
              (int param_1,uint param_2_00,uint param_2,undefined1 *param_4,uint param_3,
              char param_6)

{
  bool bVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  longlong lVar7;
  
  lVar7 = CONCAT44(param_2,param_2_00);
  bVar1 = false;
  if (((param_3 & 0x200) != 0) && (param_2 != 0 || param_2_00 != 0)) {
    bVar1 = true;
  }
  uVar4 = param_3 & 0x4a;
  puVar5 = (undefined1 *)(param_1 + -1);
  if (uVar4 == 0x40 || uVar4 == 8) {
    if (uVar4 == 0x40) {
      do {
        uVar4 = param_2_00 & 7;
        param_2_00 = param_2_00 >> 3 | param_2 << 0x1d;
        param_2 = param_2 >> 3;
        *puVar5 = param_4[uVar4 + 4];
        puVar5 = puVar5 + -1;
      } while (param_2 != 0 || param_2_00 != 0);
      if (!bVar1) goto LAB_004b0d93;
      uVar2 = param_4[4];
    }
    else {
      do {
        puVar6 = puVar5;
        uVar4 = param_2_00 & 0xf;
        param_2_00 = param_2_00 >> 4 | param_2 << 0x1c;
        param_2 = param_2 >> 4;
        *puVar6 = param_4[(-(uint)((param_3 & 0x4000) == 0) & 0xfffffff0) + 0x14 + uVar4];
        puVar5 = puVar6 + -1;
      } while (param_2 != 0 || param_2_00 != 0);
      if (!bVar1) goto LAB_004b0d93;
      *puVar5 = param_4[((param_3 & 0x4000) != 0) + 2];
      puVar5 = puVar6 + -2;
      uVar2 = param_4[4];
    }
  }
  else {
    do {
      iVar3 = ___umoddi3(lVar7,10,0);
      *puVar5 = param_4[iVar3 + 4];
      puVar5 = puVar5 + -1;
      lVar7 = ___udivdi3(lVar7,10,0);
    } while (lVar7 != 0);
    if (param_6 == '\0') {
      if ((param_3 & 0x800) == 0) goto LAB_004b0d93;
      uVar2 = param_4[1];
    }
    else {
      uVar2 = *param_4;
    }
  }
  *puVar5 = uVar2;
  puVar5 = puVar5 + -1;
LAB_004b0d93:
  return (param_1 - (int)puVar5) + -1;
}

