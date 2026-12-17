// rea decompile_all
// name: defpha
// address: 0x44242e
// body: available
// range: 0x44242e-0x4428c9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x004428a6) */
/* WARNING: Removing unreachable block (ram,0x004427f9) */
/* WARNING: Removing unreachable block (ram,0x00442867) */
/* defpha */

undefined4 __cdecl defpha(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  double local_74;
  int local_58;
  int local_54;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  undefined1 local_3c [16];
  undefined1 local_2c [30];
  char local_e;
  char local_d;
  
  for (local_54 = 1; local_54 <= _npha; local_54 = local_54 + 1) {
    iVar2 = *(int *)(&_jpha + local_54 * 4);
    *(undefined4 *)(&_numspe + local_54 * 4) = 0;
    *(undefined4 *)(&_numsl + local_54 * 4) = *(undefined4 *)(&DAT_00530ba4 + iVar2 * 0x28);
    *(undefined4 *)(&_specie + local_54 * 0x168) = 0;
    local_40 = 0;
    for (local_44 = 1; local_44 <= _ncomp; local_44 = local_44 + 1) {
      *(undefined4 *)(&_compre + (local_54 * 0x1d + *(int *)(&_jcomp + local_44 * 4)) * 4) = 0;
    }
    iVar1 = *(int *)(&DAT_00530ba8 + iVar2 * 0x28);
    iVar2 = iVar1 + *(int *)(&DAT_00530ba4 + iVar2 * 0x28) + -1;
    local_74 = 0.0;
    local_48 = 0;
    for (local_58 = iVar1; local_58 <= iVar2; local_58 = local_58 + 1) {
      local_e = '\0';
      *(int *)(&_specie + local_54 * 0x168) =
           *(int *)(&DAT_0053ee64 + local_58 * 0x1c) + *(int *)(&_specie + local_54 * 0x168);
      iVar3 = (local_58 - iVar1) + 1;
      *(undefined4 *)(&_offset + (local_54 * 5 + iVar3) * 4) =
           *(undefined4 *)(&_numspe + local_54 * 4);
      *(undefined4 *)(&_sublat + (local_54 * 5 + iVar3) * 4) = 0;
      *(undefined8 *)(&_subcnc + (local_54 * 5 + iVar3) * 8) =
           *(undefined8 *)(&_asubl + local_58 * 8);
      local_74 = local_74 + *(double *)(&_asubl + local_58 * 8);
      local_4c = *(int *)(&DAT_0053ee68 + local_58 * 0x1c);
      iVar4 = local_4c + *(int *)(&DAT_0053ee64 + local_58 * 0x1c);
      for (; local_4c <= iVar4 + -1; local_4c = local_4c + 1) {
        local_48 = local_48 + 1;
        local_d = '\0';
        strcpy(local_2c,*(undefined4 *)(&_ntext_db + local_4c * 4));
        for (local_44 = 1; local_44 <= _ncomp; local_44 = local_44 + 1) {
          strcpy(local_3c,*(undefined4 *)(&_elem_name_db + *(int *)(&_jcomp + local_44 * 4) * 4));
          iVar5 = strcmp(local_3c,local_2c);
          if (iVar5 == 0) {
            local_40 = local_40 + 1;
            *(int *)(&_compre + (local_54 * 0x1d + *(int *)(&_jcomp + local_44 * 4)) * 4) =
                 *(int *)(&_compre + (local_54 * 0x1d + *(int *)(&_jcomp + local_44 * 4)) * 4) + 1;
            local_d = '\x01';
            *(int *)(&_majarr + (local_54 * 0x5a + local_40) * 4) = local_44;
          }
        }
        iVar5 = strcmp(*(undefined4 *)(&_ntext_db + local_4c * 4),&_rdata);
        if (iVar5 == 0) {
          local_40 = local_40 + 1;
          local_d = '\x01';
          *(undefined4 *)(&_majarr + (local_54 * 0x5a + local_40) * 4) = 9999;
          local_e = '\0';
        }
        if (local_d != '\0') {
          *(int *)(&_numspe + local_54 * 4) = *(int *)(&_numspe + local_54 * 4) + 1;
          *(int *)(&_sublat + (local_54 * 5 + iVar3) * 4) =
               *(int *)(&_sublat + (local_54 * 5 + iVar3) * 4) + 1;
          *(int *)(&_specie + (local_54 * 0x5a + local_40) * 4) = local_48;
          if (*(int *)(&_major + local_4c * 4) == 1) {
            *(int *)(&_majarr + (local_54 * 0x5a + local_40) * 4) =
                 -*(int *)(&_majarr + (local_54 * 0x5a + local_40) * 4);
          }
        }
      }
      if ((*(int *)(&_sublat + (local_54 * 5 + iVar3) * 4) == 0) && (local_e == '\0')) {
        (&_phapre)[local_54] = 0xfffffffe;
      }
    }
    for (local_58 = iVar1; local_58 <= iVar2; local_58 = local_58 + 1) {
      *(double *)(&_stoich + (local_54 * 5 + (local_58 - iVar1) + 1) * 8) =
           *(double *)(&_asubl + local_58 * 8) / local_74;
    }
  }
  return 0;
}

