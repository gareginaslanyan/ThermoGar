// rea decompile_all
// name: print_screen_results
// address: 0x45a02e
// body: available
// range: 0x45a02e-0x45a392 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* print_screen_results */

undefined4 __cdecl print_screen_results(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  ostream *this;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar8;
  double dVar7;
  undefined4 uVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined8 uVar13;
  int iVar14;
  int local_38;
  int local_28;
  int local_24;
  int local_10;
  int local_c;
  int local_8;
  
  dVar7 = __h - __t * __s;
  if (param_1 == 1) {
    uVar4 = SUB84(__t,0);
    uVar6 = (undefined4)((ulonglong)__t >> 0x20);
    dVar10 = __h;
    dVar12 = __s;
    uVar13 = __plg;
    iVar5 = _npha;
    dVar11 = dVar7;
    printf("\nT=%-7.2f G=%-7.0f H=%-7.0f S=%-7.1f P=%-7.0f Nos.Phases = %i\n",uVar4,uVar6,dVar7,__h,
           __s,__plg,_npha);
    uVar9 = (undefined4)((ulonglong)dVar11 >> 0x20);
    dVar11 = (double)CONCAT44(SUB84(dVar11,0),uVar6);
    for (local_8 = 1; local_8 <= _npha; local_8 = local_8 + 1) {
      dVar11 = *(double *)(&_aphas + local_8 * 8) * *(double *)(&DAT_01526d40 + local_8 * 8);
      uVar4 = *(undefined4 *)(&_phase_name_db + *(int *)(&_jpha + local_8 * 4) * 4);
      printf("%-12s Moles = %-6.4f\n ",uVar4,dVar11,uVar9,dVar10,dVar12,uVar13,iVar5);
      local_38 = 0;
      for (local_c = 1; local_c <= _ncomp; local_c = local_c + 1) {
        if ((*(double *)(&_cmat + (local_c * 0x20 + local_8) * 8) != 0.0) ||
           (NAN(*(double *)(&_cmat + (local_c * 0x20 + local_8) * 8)))) {
          local_38 = local_38 + 1;
          uVar6 = (undefined4)*(undefined8 *)(&_cmat + (local_c * 0x20 + local_8) * 8);
          uVar8 = (undefined4)
                  ((ulonglong)*(undefined8 *)(&_cmat + (local_c * 0x20 + local_8) * 8) >> 0x20);
          uVar4 = (&_elem_name_in)[local_c];
          printf("%-2s=%-6.5f ",uVar4,uVar6,uVar8,uVar9,dVar10,dVar12,uVar13,iVar5);
          dVar11 = (double)CONCAT44(uVar8,uVar6);
          if (local_38 == 7) {
            printf(&DAT_004c3313,uVar4,uVar6,uVar8);
            std::ostream::flush(this);
            dVar11 = (double)CONCAT44(uVar8,uVar6);
          }
        }
      }
      printf(&DAT_004c3316,uVar4,dVar11,uVar9,dVar10,dVar12,uVar13,iVar5);
    }
    printf(&DAT_004c3316,uVar4,dVar11,uVar9,dVar10,dVar12,uVar13,iVar5);
  }
  if (param_1 == 2) {
    iVar5 = SUB84(__t,0);
    uVar4 = (undefined4)((ulonglong)__t >> 0x20);
    dVar11 = __h;
    dVar10 = __s;
    uVar13 = __plg;
    iVar14 = _npha;
    printf("T=%-7.2f G=%-7.0f H=%-7.0f S=%-7.1f P=%-7.0f Nos.Phases = %i\n",iVar5,uVar4,dVar7,__h,
           __s,__plg,_npha);
    uVar6 = (undefined4)((ulonglong)dVar7 >> 0x20);
    dVar7 = (double)CONCAT44(SUB84(dVar7,0),uVar4);
    local_28 = 1;
    for (local_8 = 1; local_8 <= _npha; local_8 = local_8 + 1) {
      dVar7 = *(double *)(&_aphas + local_8 * 8) * *(double *)(&DAT_01526d40 + local_8 * 8);
      iVar5 = *(int *)(&_phase_name_db + *(int *)(&_jpha + local_8 * 4) * 4);
      printf("%-12s Moles = %-6.4f\n",iVar5,dVar7,uVar6,dVar11,dVar10,uVar13,iVar14);
      local_38 = 0;
      local_10 = *(int *)(&DAT_00530ba8 + *(int *)(&_jpha + local_8 * 4) * 0x28);
      iVar2 = local_10 + *(int *)(&DAT_00530ba4 + *(int *)(&_jpha + local_8 * 4) * 0x28);
      for (; local_10 <= iVar2 + -1; local_10 = local_10 + 1) {
        local_38 = local_38 + 1;
        iVar1 = *(int *)(&DAT_0053ee68 + local_10 * 0x1c);
        iVar3 = iVar1 + *(int *)(&DAT_0053ee64 + local_10 * 0x1c) + -1;
        iVar5 = local_38;
        printf(" S%i ",local_38,dVar7,uVar6,dVar11,dVar10,uVar13,iVar14);
        for (local_24 = local_28; local_24 <= (iVar3 + local_28) - iVar1; local_24 = local_24 + 1) {
          if ((*(double *)(&_conc + local_24 * 8) != 0.0) ||
             (NAN(*(double *)(&_conc + local_24 * 8)))) {
            uVar4 = (undefined4)*(undefined8 *)(&_conc + local_24 * 8);
            uVar9 = (undefined4)((ulonglong)*(undefined8 *)(&_conc + local_24 * 8) >> 0x20);
            iVar5 = *(int *)(&_ntext_db + *(int *)(local_24 * 0x10 + 0xb2ad8c) * 4);
            printf("%-2s=%-5.4f ",iVar5,uVar4,uVar9);
            dVar7 = (double)CONCAT44(uVar9,uVar4);
          }
        }
        local_28 = ((iVar3 + local_28) - iVar1) + 1;
        printf(&DAT_004c3316,iVar5,dVar7);
      }
    }
    printf(&DAT_004c3313,iVar5,dVar7,uVar6,dVar11,dVar10,uVar13,iVar14);
  }
  return 0;
}

