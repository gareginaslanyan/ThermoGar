// rea decompile_all
// name: std::__int_to_char<char,unsigned_long>
// address: 0x4b0bc8
// body: available
// range: 0x4b0bc8-0x4b0c1a inclusive
// range: 0x4b0c28-0x4b0cdd inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* int std::__int_to_char<char, unsigned long>(char*, unsigned long, char const*,
   std::_Ios_Fmtflags, bool) */

int std::__int_to_char<char,unsigned_long>
              (int param_1,uint param_2,undefined1 *param_3,uint param_4,char param_5)

{
  bool bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  
  bVar1 = false;
  if (((param_4 & 0x200) != 0) && (param_2 != 0)) {
    bVar1 = true;
  }
  uVar5 = param_4 & 0x4a;
  puVar3 = (undefined1 *)(param_1 + -1);
  if (uVar5 == 0x40 || uVar5 == 8) {
    if (uVar5 == 0x40) {
      do {
        *puVar3 = param_3[(param_2 & 7) + 4];
        puVar3 = puVar3 + -1;
        param_2 = param_2 >> 3;
      } while (param_2 != 0);
      if (!bVar1) goto LAB_004b0c50;
      uVar2 = param_3[4];
    }
    else {
      do {
        puVar4 = puVar3;
        *puVar4 = param_3[(-(uint)((param_4 & 0x4000) == 0) & 0xfffffff0) + 0x14 + (param_2 & 0xf)];
        puVar3 = puVar4 + -1;
        param_2 = param_2 >> 4;
      } while (param_2 != 0);
      if (!bVar1) goto LAB_004b0c50;
      *puVar3 = param_3[((param_4 & 0x4000) != 0) + 2];
      puVar3 = puVar4 + -2;
      uVar2 = param_3[4];
    }
  }
  else {
    do {
      uVar5 = param_2 / 10;
      *puVar3 = param_3[param_2 % 10 + 4];
      puVar3 = puVar3 + -1;
      param_2 = uVar5;
    } while (uVar5 != 0);
    if (param_5 == '\0') {
      if ((param_4 & 0x800) == 0) goto LAB_004b0c50;
      uVar2 = param_3[1];
    }
    else {
      uVar2 = *param_3;
    }
  }
  *puVar3 = uVar2;
  puVar3 = puVar3 + -1;
LAB_004b0c50:
  return (param_1 - (int)puVar3) + -1;
}

